#pragma once

#include <chrono>

enum class estadoSenal
{
    VALIDA,
    INVALIDA,
    FUERA_DE_RANGO
};

enum class estadosEcu
{
    INIT,
    SELF_TEST,
    OPERATIONAL,
    DEGRADED,
    SAFE_STATE,
    SHUTDOWN
};

struct Signal
{
    double valorActual = 0.0;

    double ultimoValor = 0.0;

    estadoSenal status =
        estadoSenal::INVALIDA;

    std::chrono::system_clock::time_point timestamp;
};

struct senalesVehiculo
{
    Signal velocidad;

    Signal temperatura;

    Signal rpm;

    Signal voltaje;

    Signal presionAceite;
};