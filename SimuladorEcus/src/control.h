#pragma once
#include <string>
#include "types.h"
#include "diagnostics.h"
#include <chrono>
#include <cstdint>

class Control
{
private:

    RazonSafeState razonSafeState =
        RazonSafeState::NINGUNA;

    estadosEcu state;

    std::chrono::milliseconds communicationTimeout;

    std::chrono::steady_clock::time_point
        lastMessageTime;

    bool communicationStarted;

    bool sequenceInitialized;

    std::uint64_t lastSequence;

    bool tieneFallaCritica(
        const senalesVehiculo& signals);

    bool tieneFallaRecuperable(
        const senalesVehiculo& signals);

    bool selfTestPassed(
        const senalesVehiculo& signals);

    void evaluarSenales(
        const senalesVehiculo& signals);

    estadosEcu estadoAnterior = estadosEcu::INIT;

    bool tieneTransicion = false;

    std::string razonTransicion = "SIN TRANSICIONES";

    void guardarTransicion(
        estadosEcu oldState,
        estadosEcu newState,
        const std::string& reason);

    std::string getFaultReason(
        const senalesVehiculo& signals) const;

public:

    diagnosticoEcu getDiagnostics() const;

    explicit Control(
        std::chrono::milliseconds timeout =
        std::chrono::milliseconds{ 1000 });

    // Compatibilidad con el simulador actual
    void update(
        const senalesVehiculo& signals);

    // Nueva interfaz supervisada
    void receiveMessage(
        const senalesVehiculo& signals,
        std::uint64_t sequence);

    void checkCommunication();

    void checkCommunicationAt(
        std::chrono::steady_clock::time_point now);

    void solicitarShutdown();

    estadosEcu getState() const;
};