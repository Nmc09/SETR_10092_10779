/**
 * @file    main.c
 * @brief   Punto de entrada del sistema de control de LEDs por potenciometros.
 *
 *
 * Descripcion:
 *   Inicializa los perifericos (ADC y LEDC) y arranca tres tareas FreeRTOS.
 *   Cada tarea lee un potenciometro y ajusta el brillo del LED correspondiente.
 *
 *   La logica de negocio esta completamente encapsulada en los modulos:
 *     - adc_reader : lectura de potenciometros via ADC oneshot
 *     - leds       : control de brillo via LEDC (PWM)
 *     - tasks      : tareas FreeRTOS y sus parametros
 *
 * Plataforma : ESP32 / ESP-IDF 5.x - 6.x  / FreeRTOS
 * IDE        : VS Code + PlatformIO (framework: espidf)
 * Estandar   : C99
 */

#include "adc_reader.h"
#include "leds.h"
#include "tasks.h"
#include "freertos/freeRTOS.h"
#include "freertos/task.h"

/* ------------------------------------------------------------------ */
/*  Punto de entrada                                                   */
/* ------------------------------------------------------------------ */

void app_main(void)
{
    /* TODO 1. Inicializar subsistema ADC (tres potenciometros) */
    adc_reader_init();
    /* TODO 2. Inicializar subsistema LED PWM (tres canales LEDC) */
    leds_init();    
    /* TODO 3. Crear las tres tareas FreeRTOS e iniciar el scheduler */
    tasks_create_all();
    /* app_main retorna; FreeRTOS continua ejecutando las tareas */
}
/*
 =============================================================================
 * CONCLUSION DEL EQUIPO
 * Integrantes: Norma Martinez, Jenifer Cervantes
 * 
 * PREGUNTAS
1.¿Por qué es preferible pasar la configuración de canal mediante pvParameters en lugar de usar variables globales o funciones de tarea distintas para cada canal?
Porque permite reutilizar la misma función para varios canales cambiando únicamente los parámetros Y así se usa menos código y es más fácil de mantener.

2.¿Qué sucedería si los bloques task_params_t se declararan como variables locales en tasks_create_all() en lugar de static? ¿Cómo lo detectarías experimentalmente?
Las variables podrían desaparecer al salir de la función y las tareas recibirían datos incorrectos. 
Se detectaría observando comportamientos extraños o valores erróneos en la terminal.

3. Las tres tareas tienen el mismo periodo (50 ms) pero prioridades distintas. ¿En qué situación se hace visible la diferencia de prioridad en la salida del terminal?
Cuando varias tareas están listas para ejecutarse al mismo tiempo. FreeRTOS dará preferencia a la tarea con mayor prioridad.

4. ¿Por qué se usa vTaskDelay(pdMS_TO_TICKS(50)) en lugar de un for con retardo de software? ¿Qué diferencia implica para el planificador?
Porque libera el procesador para que otras tareas puedan ejecutarse. Un retardo con for ocupa el CPU innecesariamente.

5. ¿Qué valor esperarías en el stack watermark de la tarea con menor prioridad comparado con el de mayor prioridad? ¿Por qué podrían diferir?
Podrían ser diferentes dependiendo de cuánta memoria utilice cada tarea durante su ejecución. No necesariamente la prioridad determina el valor del watermark.

6. Si se añadiera un cuarto potenciómetro y LED, ¿qué cambios mínimos requeriría el código dado el diseño modular actual y la restricción de no modificar las firmas existentes?
Solo habría que agregar un nuevo bloque de parámetros, configurar un nuevo canal ADC y LED, y crear otra instancia de la misma tarea. No sería necesario modificar las funciones existentes.

CONCLUSIONES
En esta práctica pudimos ver que pvParameters permite reutilizar una misma tarea para controlar varios canales sin duplicar código. 
También vimos como FreeRTOS administra varias tareas de forma simultánea mediante el planificador y al final si logramos controlar el brillo de tres LEDs 
a partir de la lectura de tres potenciómetros, utilizando ADC y PWM.
 */