#pragma once

#include "types.h"

#include <chrono>
#include <cstdint>
#include <string>

enum class CommunicationStatus
{
    ESPERANDO,
    ACTIVA,
    TIMEOUT,
    SHUTDOWN
};

enum class RazonSafeState
{
    NINGUNA,
    SENAL_CRITICA,
    COMMUNICATION_TIMEOUT
};

struct diagnosticoEcu
{
    CommunicationStatus communicationStatus =
        CommunicationStatus::ESPERANDO;

    estadosEcu estadoAnterior = estadosEcu::INIT;

    estadosEcu estadoActual = estadosEcu::INIT;

    bool tieneTransicion = false;

    std::string razonTransicion = "SIN TRANSICIONES";

    bool hasReceivedMessage = false;

    std::uint64_t lastSequence = 0;

    std::chrono::milliseconds timeSinceLastMessage{ 0 };

    RazonSafeState razonSafeState =
        RazonSafeState::NINGUNA;
};