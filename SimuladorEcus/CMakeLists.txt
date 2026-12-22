cmake_minimum_required(VERSION 3.10)

project(SimuladorEcus)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
    SimuladorEcus

    main.cpp
    src/sensor.cpp
    src/simulador.cpp
    src/gateway.cpp
    src/control.cpp
    src/dashboard.cpp
    src/communication_channel.cpp
)

target_include_directories(
    SimuladorEcus
    PRIVATE
    src
)

# Pruebas de la ECU Control

add_executable(
    ControlTests

    tests/control_tests.cpp
    src/control.cpp
)

target_include_directories(
    ControlTests
    PRIVATE
    src
)

# Pruebas automatizadas del Gateway

add_executable(
    GatewayTests
    tests/gateway_tests.cpp
    src/gateway.cpp
)

target_include_directories(
    GatewayTests PRIVATE src
)

# Pruebas de integracion Gateway-Control

add_executable(
    IntegrationTests
    tests/integration_tests.cpp
    src/gateway.cpp
    src/control.cpp
)

target_include_directories(
    IntegrationTests PRIVATE src
)

# Pruebas de perdida de comunicacion

add_executable(
    CommunicationTests
    tests/communication_tests.cpp
    src/control.cpp
)

target_include_directories(
    CommunicationTests PRIVATE src
)

# Pruebas del watchdog mejorado

add_executable(
    WatchdogTests
    tests/watchdog_tests.cpp
    src/control.cpp
)

target_include_directories(
    WatchdogTests PRIVATE src
)

# Pruebas del canal de comunicacion

add_executable(
    ChannelTests
    tests/channel_tests.cpp
    src/communication_channel.cpp
    src/control.cpp
)

target_include_directories(
    ChannelTests PRIVATE src
)