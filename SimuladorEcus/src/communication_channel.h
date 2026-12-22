#pragma once

#include "types.h"
#include "control.h"

#include <cstdint>
#include <chrono>

class CanalComunicacion
{
private:

    Control& control;

    std::uint64_t nextSequence;

public:

    explicit CanalComunicacion(
        Control& control);

    void send(
        const senalesVehiculo& signals);

    void sendLost(
        const senalesVehiculo& signals);

    void sendDuplicated(
        const senalesVehiculo& signals);

    void sendDelayed(
        const senalesVehiculo& signals,
        std::chrono::milliseconds delay);

    void checkCommunication();
};