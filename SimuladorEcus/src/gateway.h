#pragma once

#include "types.h"
#include <chrono>

// Indica qué señales llegaron realmente
struct signalPresence
{
    bool velocidad = true;
    bool temperatura = true;
    bool rpm = true;
    bool voltaje = true;
    bool presionAceite = true;
};

class Gateway
{
private:

    struct signalTracking
    {
        bool received = false;

        std::chrono::steady_clock::time_point
            lastReception{};
    };

    senalesVehiculo lastSignals{};

    std::chrono::milliseconds timeout;

    signalTracking velocidadTracking;
    signalTracking temperaturaTracking;
    signalTracking rpmTracking;
    signalTracking voltajeTracking;
    signalTracking aceiteTracking;

    bool refreshSignal(
        Signal& stored,
        const Signal& incoming,
        bool present,
        signalTracking& tracking,
        std::chrono::steady_clock::time_point now);

    void validarVelocidad(Signal& signal);
    void validarTemperatura(Signal& signal);
    void validarRpm(Signal& signal);
    void validarVoltaje(Signal& signal);
    void validarPresionAceite(Signal& signal);

public:

    explicit Gateway(
        std::chrono::milliseconds timeout =
        std::chrono::milliseconds{ 1000 });

    senalesVehiculo process(
        const senalesVehiculo& signals);

    senalesVehiculo processPartial(
        const senalesVehiculo& signals,
        const signalPresence& presence);

    senalesVehiculo checkTimeouts();
};