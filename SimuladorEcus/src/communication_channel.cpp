#include "communication_channel.h"

#include <thread>
#include <stdexcept>

CanalComunicacion::CanalComunicacion(
    Control& control)
    : control(control),
    nextSequence(1)
{
}

void CanalComunicacion::send(
    const senalesVehiculo& signals)
{
    control.receiveMessage(
        signals,
        nextSequence);

    nextSequence++;
}

void CanalComunicacion::sendLost(
    const senalesVehiculo& signals)
{
    // Reservar una secuencia,
    // pero no entregar el mensaje.

    (void)signals;

    nextSequence++;
}

void CanalComunicacion::sendDuplicated(
    const senalesVehiculo& signals)
{
    const auto sequence = nextSequence++;

    // Entrega original
    control.receiveMessage(
        signals,
        sequence);

    // Entrega duplicada
    control.receiveMessage(
        signals,
        sequence);
}

void CanalComunicacion::sendDelayed(
    const senalesVehiculo& signals,
    std::chrono::milliseconds delay)
{
    if (delay.count() < 0)
    {
        throw std::invalid_argument(
            "Delay cannot be negative");
    }

    const auto sequence = nextSequence++;

    std::this_thread::sleep_for(delay);

    control.receiveMessage(
        signals,
        sequence);
}

void CanalComunicacion::checkCommunication()
{
    control.checkCommunication();
}