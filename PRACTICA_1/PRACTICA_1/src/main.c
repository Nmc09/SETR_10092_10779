#include <stdio.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"

#include "esp_log.h"
#include "esp_system.h"
#include "esp_heap_caps.h"


#define LED_PIN         GPIO_NUM_2
#define BUTTON_PIN      GPIO_NUM_15

#define ADC_CHANNEL     ADC_CHANNEL_4   
typedef enum
{
    ESTADO_LED_RAPIDO = 0,
    ESTADO_LED_LENTO,
    ESTADO_IDLE
} estado_t;


volatile estado_t g_estado = ESTADO_LED_RAPIDO;

volatile bool g_botonPres = false;
volatile bool g_realizarLecturaADC = false;

TaskHandle_t xLedTaskHandle = NULL;

static const char *TAG = "PRACTICA_1";

void vTaskLed(void *pvParameters);
void vTaskSensor(void *pvParameters);
void vTaskMonitor(void *pvParameters);
void vApplicationIdleHook(void);

void app_main(void)
{
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    gpio_reset_pin(BUTTON_PIN);
    gpio_set_direction(BUTTON_PIN, GPIO_MODE_INPUT);
    gpio_pullup_en(BUTTON_PIN);

    xTaskCreate(vTaskLed,
                "TaskLED",
                2048,
                NULL,
                2,
                &xLedTaskHandle);

    xTaskCreate(vTaskSensor,
                "TaskSensor",
                4096,
                NULL,
                1,
                NULL);

    xTaskCreate(vTaskMonitor,
                "TaskMonitor",
                4096,
                NULL,
                3,
                NULL);

    ESP_LOGI(TAG, "Sistema iniciado");
}


void vTaskLed(void *pvParameters)
{
    TickType_t inicioEstado = xTaskGetTickCount();

    while (1)
    {
        TickType_t ahora = xTaskGetTickCount();

        switch (g_estado)
        {
            case ESTADO_LED_RAPIDO:

                gpio_set_level(LED_PIN, 1);
                vTaskDelay(pdMS_TO_TICKS(100));

                gpio_set_level(LED_PIN, 0);
                vTaskDelay(pdMS_TO_TICKS(100));

                if ((ahora - inicioEstado) >= pdMS_TO_TICKS(5000))
                {
                    ESP_LOGI(TAG, "Cambio a LED LENTO");
                    g_estado = ESTADO_LED_LENTO;
                    inicioEstado = xTaskGetTickCount();
                }
                break;


            case ESTADO_LED_LENTO:

                gpio_set_level(LED_PIN, 1);
                vTaskDelay(pdMS_TO_TICKS(500));

                gpio_set_level(LED_PIN, 0);
                vTaskDelay(pdMS_TO_TICKS(500));

                if ((ahora - inicioEstado) >= pdMS_TO_TICKS(5000))
                {
                    ESP_LOGI(TAG, "Cambio a IDLE");
                    g_estado = ESTADO_IDLE;
                    inicioEstado = xTaskGetTickCount();
                }
                break;


            case ESTADO_IDLE:

                gpio_set_level(LED_PIN, 0);

                if ((ahora - inicioEstado) >= pdMS_TO_TICKS(5000))
                {
                    ESP_LOGI(TAG, "IDLE terminado -> LED RAPIDO");
                    g_estado = ESTADO_LED_RAPIDO;
                    inicioEstado = xTaskGetTickCount();
                }

                vTaskDelay(pdMS_TO_TICKS(100));
                break;
        }
    }
}


void vTaskSensor(void *pvParameters)
{
    adc_oneshot_unit_handle_t adc1_handle;

    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc1_handle));

   adc_oneshot_chan_cfg_t chan_config = {
    .bitwidth = ADC_BITWIDTH_12,
    .atten = ADC_ATTEN_DB_12
};

    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL, &chan_config));


    while (1)
    {
        if (g_realizarLecturaADC)
        {
            int adcRaw = 0;

            ESP_ERROR_CHECK(
                adc_oneshot_read(adc1_handle, ADC_CHANNEL, &adcRaw)
            );

            float voltaje = ((float)adcRaw * 3.3f) / 4095.0f;

            printf("ADC Raw  : %d\n", adcRaw);
            printf("Voltaje  : %.2f V\n", voltaje);
            vTaskDelay(pdMS_TO_TICKS(100));

            g_realizarLecturaADC = false;

            ESP_LOGI(TAG, "Retornando a LED RAPIDO");
            g_estado = ESTADO_LED_RAPIDO;
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }

    adc_oneshot_del_unit(adc1_handle);
}


void vTaskMonitor(void *pvParameters)
{
    bool estadoAnterior = false;

    while (1)
    {
        bool estadoActual = gpio_get_level(BUTTON_PIN);

        if (estadoActual && !estadoAnterior)
        {
            ESP_LOGI(TAG, "Boton presionado");
            g_botonPres = true;

            if (g_estado == ESTADO_IDLE)
            {
                ESP_LOGI(TAG, "Solicitud lectura ADC");
                g_realizarLecturaADC = true;
            }
        }

        estadoAnterior = estadoActual;

        ESP_LOGI(TAG, "Heap libre: %lu bytes", esp_get_free_heap_size());

        if (xLedTaskHandle != NULL)
        {
            ESP_LOGI(TAG, "Stack watermark LED: %lu",
                     uxTaskGetStackHighWaterMark(xLedTaskHandle));
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}


void vApplicationIdleHook(void)
{
    static uint32_t contador = 0;

    contador++;

    if (contador >= 500000)
    {
        printf("[IDLE HOOK] CPU libre\n");
        contador = 0;
    }
}

/*
INTEGRANTES:
Jenifer Cervantes, Norma Martinez

PREGUNTAS
1.¿Por qué la variable g_ledRapido debe declararse como volatile? ¿Qué ocurre si se omite esa palabra clave?
Porque varias tareas pueden leer o modificar esa variable y si no se declara como volatile, el compilador podría usar un valor almacenado y
no detectar los cambios realizados por otra tarea

2.¿En qué momento exacto aparece el mensaje [IDLE] en la terminal? Describe el estado de las cuatro tareas en ese instante.
El mensaje aparece cuando todas las tareas de usuario están bloqueadas al mismo tiempo
En ese momento ninguna tarea está ejecutándose y FreeRTOS ejecuta el Idle Hook

3.¿Qué diferencia existe entre vTaskDelay() y vTaskDelayUntil()? ¿En cuál de las tareas de esta práctica sería más apropiado usar vTaskDelayUntil()?
vTaskDelay() espera un tiempo contado desde el momento en que se llama. 
vTaskDelayUntil() mantiene una ejecución periódica más precisa. 
En la práctica sería más útil en vTaskSensor, ya que debe leer el ADC cada cierto tiempo fijo.

4.¿Por qué vTaskLedRapido tiene prioridad menor que vTaskMonitor? Describe qué ocurriría si se invirtieran esas prioridades.
Porque es más importante detectar rápidamente el botón y supervisar el sistema que parpadear un LED y si se invirtieran las prioridades, la respuesta al botón podría ser menos rápida.

5.¿Qué riesgo existe al leer una variable volatile desde dos tareas distintas sin protección? Investiga el concepto de sección crítica.
Puede ocurrir que una tarea lea la variable mientras otra la está modificando, obteniendo datos incorrectos o inconsistentes.
Una sección crítica evita esto bloqueando temporalmente el acceso concurrente a la variable.

CONCLUSIONES
En esta práctica se aprendimos a crear y controlar varias tareas en FreeRTOS utilizando prioridades, suspensión y reanudación de tareas.
También vimos como las variables compartidas permiten la comunicación entre tareas. Sin embargo lo que mas se nos complico fue la implementacion del Idle Hook, pero al final 
si logramos integrar el control del LED, un botón y la lectura de un sensor ADC.
*/