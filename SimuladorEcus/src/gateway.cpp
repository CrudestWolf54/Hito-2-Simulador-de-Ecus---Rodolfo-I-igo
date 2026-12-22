#include "gateway.h"
#include <chrono>
#include <stdexcept>

Gateway::Gateway(
    std::chrono::milliseconds configuredTimeout)
    : timeout(configuredTimeout)
{
    if (timeout.count() <= 0)
    {
        throw std::invalid_argument(
            "Gateway timeout must be positive");
    }
}

void Gateway::validarVelocidad(
    Signal& signal)
{
    if (signal.valorActual >= 0.0 &&
        signal.valorActual <= 220.0)
    {
        signal.status = estadoSenal::VALIDA;
    }
    else
    {
        signal.status =
            estadoSenal::FUERA_DE_RANGO;
    }
}

void Gateway::validarTemperatura(
    Signal& signal)
{
    if (signal.valorActual >= -20.0 &&
        signal.valorActual <= 130.0)
    {
        signal.status =
            estadoSenal::VALIDA;
    }
    else
    {
        signal.status =
            estadoSenal::FUERA_DE_RANGO;
    }
}

void Gateway::validarRpm(
    Signal& signal)
{
    if (signal.valorActual >= 0.0 &&
        signal.valorActual <= 8000.0)
    {
        signal.status =
            estadoSenal::VALIDA;
    }
    else
    {
        signal.status =
            estadoSenal::FUERA_DE_RANGO;
    }
}

void Gateway::validarVoltaje(
    Signal& signal)
{
    if (signal.valorActual >= 10.0 &&
        signal.valorActual <= 15.5)
    {
        signal.status =
            estadoSenal::VALIDA;
    }
    else
    {
        signal.status =
            estadoSenal::FUERA_DE_RANGO;
    }
}

void Gateway::validarPresionAceite(
    Signal& signal)
{
    if (signal.valorActual >= 0.5 &&
        signal.valorActual <= 6.0)
    {
        signal.status =
            estadoSenal::VALIDA;
    }
    else
    {
        signal.status =
            estadoSenal::FUERA_DE_RANGO;
    }
}

bool Gateway::refreshSignal(
    Signal& stored,
    const Signal& incoming,
    bool present,
    signalTracking& tracking,
    std::chrono::steady_clock::time_point now)
{
    if (present)
    {
        // El valor anterior solo cambia
        // cuando llega una muestra nueva.

        stored.ultimoValor =
            tracking.received
            ? stored.valorActual
            : 0.0;

        stored.valorActual =
            incoming.valorActual;

        // Fecha y hora de recepción
        stored.timestamp =
            std::chrono::system_clock::now();

        // Tiempo monotónico para timeout
        tracking.lastReception = now;

        tracking.received = true;

        // Se debe validar el nuevo valor
        return true;
    }

    // Nunca se recibió esta señal
    if (!tracking.received)
    {
        stored.status = estadoSenal::INVALIDA;
        return false;
    }

    // Comprobar tiempo transcurrido
    if (now - tracking.lastReception >= timeout)
    {
        stored.status = estadoSenal::INVALIDA;
    }

    return false;
}

senalesVehiculo Gateway::process(
    const senalesVehiculo& input)
{
    return processPartial(
        input,
        signalPresence{});
}

senalesVehiculo Gateway::processPartial(
    const senalesVehiculo& input,
    const signalPresence& presence)
{
    const auto now =
        std::chrono::steady_clock::now();

    if (refreshSignal(
        lastSignals.velocidad,
        input.velocidad,
        presence.velocidad,
        velocidadTracking,
        now))
    {
        validarVelocidad(lastSignals.velocidad);
    }

    if (refreshSignal(
        lastSignals.temperatura,
        input.temperatura,
        presence.temperatura,
        temperaturaTracking,
        now))
    {
        validarTemperatura(
            lastSignals.temperatura);
    }

    if (refreshSignal(
        lastSignals.rpm,
        input.rpm,
        presence.rpm,
        rpmTracking,
        now))
    {
        validarRpm(lastSignals.rpm);
    }

    if (refreshSignal(
        lastSignals.voltaje,
        input.voltaje,
        presence.voltaje,
        voltajeTracking,
        now))
    {
        validarVoltaje(lastSignals.voltaje);
    }

    if (refreshSignal(
        lastSignals.presionAceite,
        input.presionAceite,
        presence.presionAceite,
        aceiteTracking,
        now))
    {
        validarPresionAceite(
            lastSignals.presionAceite);
    }

    return lastSignals;
}

senalesVehiculo Gateway::checkTimeouts()
{
    senalesVehiculo emptyInput{};

    signalPresence missing;

    missing.velocidad = false;
    missing.temperatura = false;
    missing.rpm = false;
    missing.voltaje = false;
    missing.presionAceite = false;

    return processPartial(
        emptyInput,
        missing);
}