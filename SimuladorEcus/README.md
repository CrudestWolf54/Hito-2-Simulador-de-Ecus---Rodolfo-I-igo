# SIMULADOR DE ECU'S

Este proyecto es un simulador de unidades de control electrónico desarrollado en **C++**, con compilación en **Linux mediante WSL y CMake**. El proyecto simula la generación de señales de un vehículo, su validación, el intercambio de mensajes entre dos ECU's, la supervisión de fallos y un panel de diagnóstico en consola.

## OBJETIVO

El objetivo es mostrar de primera mano cómo es que se comunican las ECU's de Control y Gateway; cómo es que funcionan internamente, y todos los procesos que se llevan a cabo desde que se genera la señal, hasta que llega a la pantalla del usuario. Toda la información necesaria para este proyecto se mostrará en el Dashboard.

## ARQUITECTURA

**Simulador → Gateway → CanalComunicacion → Control → Dashboard**

* **Simulador (`simulador.\*`)**: Simula señales.
* **Gateway (`gateway.\*`)**: valida rangos y señales, conserva el valor anterior y la hora de recepción, detecta señales no actualizadas mediante timeouts.
* **CanalComunicacion (`canal\_comunicacion.\*`)**: entrega mensajes con números de secuencia y permite simular pérdidas, duplicados y retrasos.
* **Control (`control.\*`)**: implementa la máquina de estados, evalúa fallos críticos y recuperables, y supervisa la comunicación con un Watchdog.
* **Dashboard (`dashboard.\*`)**: presenta señales, validez, estado de la ECU y diagnósticos en consola.

## Señales Utilizadas

|Señal|Rango de validación|Unidad|
|-|-:|-|
|Velocidad|0 a 220|km/h|
|Temperatura|-20 a 130|°C|
|RPM|0 a 8000|rpm|
|Voltaje|10 a 15,5|V|
|Presión de aceite|0,5 a 6|bar|

Cada señal conserva un valor actual, un valor anterior, un estado de validez y un timestamp.

## Máquina de Estados

|Valor|Estado|Significado|
|-:|-|-|
|0|`INIT`|Inicialización|
|1|`SELF\_TEST`|Autocomprobación inicial|
|2|`OPERATIONAL`|Funcionamiento normal|
|3|`DEGRADED`|Funcionamiento anormal recuperable o anomalía|
|4|`SAFE\_STATE`|Fallo crítico o pérdida prolongada de comunicación|
|5|`SHUTDOWN`|Apagado solicitado|

La ECU puede volver de `DEGRADED` a `OPERATIONAL` cuando desaparece la anomalía. `SAFE\_STATE` permanece activo una vez alcanzado; `SHUTDOWN` se solicita explícitamente.

## Pruebas (TESTS)

Se codificaron pruebas para facilitar el desarrollo del proyecto, ya no son necesarias para el funcionamiento de este código.

## Estructura del proyecto

```text
SimuladorEcus/
├── CMakeLists.txt
├── main.cpp
├── src/
│   ├── types.h
│   ├── sensor.h / sensor.cpp
│   ├── simulador.h / simulador.cpp
│   ├── gateway.h / gateway.cpp
│   ├── control.h / control.cpp
│   ├── communication\_channel.h / communication\_channel.cpp
│   ├── diagnostics.h
│   └── dashboard.h / dashboard.cpp
└── tests/
    ├── control\_tests.cpp
    ├── gateway\_tests.cpp
    ├── integration\_tests.cpp
    ├── communication\_tests.cpp
    ├── watchdog\_tests.cpp
    └── channel\_tests.cpp
```

## Compilación en WSL/LINUX y Visual Studio

Desde la raíz del proyecto en Linux:

```bash
cmake -S . -B out/build/linux-debug -DCMAKE\_BUILD\_TYPE=Debug
cmake --build out/build/linux-debug
```

En Visual Studio

```bash
cd \~/.vs/SimuladorEcus/out/build/linux-debug
cmake -S ../../.. -B .
cmake --build .
```

## Ejecutar el simulador

Desde el directorio de compilación:

```bash
./SimuladorEcus
```

El Dashboard muestra los valores y estados de las señales, el estado numérico de la ECU y el diagnóstico de comunicación y transiciones. Los valores concretos pueden variar porque el simulador genera lecturas semialeatorias.

```

## Ejemplo de Funcionamiento

|DASHBOARD|DIAGNOSTICO|
|-|-:|
|`Velocidad`|Comunicación Gateway-Control|
|`Temperatura`|Ultima secuencia recibida|
|`RPM`|Tiempo desde el ultimo mensaje|
|`Voltaje`|Ultima transicion|
|`Presion de Aceite`|Motivo|
|`Estado de la ECU`|Señales invalidas|



## 

