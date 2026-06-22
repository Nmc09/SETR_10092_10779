#include "system_state.h"
#include "app_task.h"

void app_main(void)
{
	
	/*TODO --> Inicializar el sistema y crear tareas*/
	system_state_init();
	app_tasks_create();
}
/*
INTEGRANTES:
Jenifer Cervantes, Norma Martinez

PREGUNTAS
1.¿Qué diferencia existe entre BLOCKED y SUSPENDED?
Una tarea BLOCKED está esperando que ocurra algo (un tiempo o un evento).
Una tarea SUSPENDED está detenida y solo puede volver a ejecutarse si otra tarea la reanuda

2.¿Por qué vTaskDelay() coloca una tarea en estado BLOCKED?
Porque la tarea debe esperar cierto tiempo antes de volver a ejecutarse, por lo que FreeRTOS la bloquea temporalmente

3.¿Qué diferencia existe entre vTaskDelay() y un Software Timer?
vTaskDelay() detiene una tarea durante un tiempo. Un Software Timer ejecuta una acción cuando se cumple el tiempo sin bloquear una tarea específica

4¿Qué función cumple el Idle Task?
Se ejecuta cuando ninguna otra tarea está lista para correr y permite que el sistema aproveche el tiempo libre

5.¿Cómo decide FreeRTOS cuál tarea ejecutar cuando varias tienen la misma prioridad?
Utiliza Round Robin, repartiendo el tiempo de ejecución entre las tareas de la misma prioridad

6.¿Qué ventajas aporta pvParameters?
Permite configurar cada tarea con parámetros diferentes sin tener que crear funciones nuevas

7.¿Qué ventajas aporta TaskHandle_t?
Permite identificar una tarea y controlarla, por ej. suspendiéndola o reanudándola

8.¿Qué ocurriría si el contador se implementara con variables globales únicamente?
El código sería más difícil de organizar y podrían aparecer errores cuando varias tareas intenten modificar las mismas variables

CONCLUSIONES
En esta práctica controlamos tareas en FreeRTOS utilizando TaskHandle_t y un Task Manager.
También se pudimos ver la diferencia de que pasaba entre los estados READY, RUNNING, BLOCKED y SUSPENDED asi como
tambien logramos implementar un contador BCD capaz de cambiar dirección (de conteo), velocidad del parpadeo de los led y comnezar el estado de ejecucion a tra vez de push buttons

*/