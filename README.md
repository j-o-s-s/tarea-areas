## PRIMERA TAREA CON RTOS 

1. En XLAB usamos principalmente PlatformIO, debes de tenerlo instalado en tu computadora https://platformio.org/install 

2. Ya esta un ejemplo de como se debe de ver un platformio para un ESP32. Una vez que compile y funcione correctamente, empezarás a implementar un sistema en FreeRTOS. 

3. Tu tarea es implementar este sistema, en `src/main.cpp`, (usando las funciones de Arduino: `xTaskCreate`, `vTaskDelay`, etc.) que simule un **productor-consumidor con alerta**. No se necesita ningún componente físico adicional: todo se controla y se observa desde el Monitor Serial (115200 baudios). El LED que se menciona es el integrado de la placa (opcional)

   Debes crear las siguientes tareas:

   - **Task Sensor**: cada 1 segundo genera un valor simulado (por ejemplo con `random()`) y lo envía a una **Queue**.
   - **Task Logger**: recibe los valores de esa Queue y los imprime por Serial, tomando un **Mutex** antes de escribir (para proteger el acceso compartido a Serial).
   - **Task Escucha Serial**: revisa `Serial.available()` para leer texto escrito por el usuario en el Monitor Serial. Cuando reciba el comando `alerta` (seguido de Enter), debe despertar a la Task Alerta usando una **Task Notification** (`xTaskNotify` / `ulTaskNotifyTake`).
   - **Task Alerta**: tiene **prioridad más alta** que las demás. Permanece bloqueada esperando la notificación (espera indefinida, sin busy-waiting). Al recibirla, toma el mismo Mutex que usa Logger y escribe un mensaje de alerta por Serial, de forma que se note que interrumpe (preempt) a las demás tareas.
   - **Task Heartbeat** *(opcional)*: si tienes LED integrado en tu placa, puedes agregar una tarea que lo parpadee a su propio ritmo, solo para mostrar que corre de forma concurrente e independiente de las demás. Si no quieres usar el LED, reemplázala por otro `Serial.println` con marca de tiempo (`millis()`).

   Con este ejercicio debes poder identificar y explicar en tu código (con comentarios breves) los siguientes conceptos de RTOS:

   - Creación de tareas y asignación de prioridades.
   - Diferencia entre `delay()` y `vTaskDelay()`.
   - Comunicación entre tareas mediante **Queues**.
   - Exclusión mutua con **Mutex** (evitar que dos tareas escriban a Serial al mismo tiempo).
   - **Task Notifications** como mecanismo ligero de sincronización.
   - **Preemption**: cómo una tarea de mayor prioridad interrumpe a una de menor prioridad.

   **Entrega**: sube tu `src/main.cpp` funcional a este repositorio, en esta misma branch, en un Pull Request, incluyendo una breve descripción de cómo probarlo (qué escribir en el Monitor Serial y qué deberías observar).

   Si tienes alguna pregunta no dudes en contactarnos:))
