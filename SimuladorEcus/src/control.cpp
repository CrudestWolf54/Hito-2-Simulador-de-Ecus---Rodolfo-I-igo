#include "control.h"
#include <chrono>
#include <stdexcept>

Control::Control(
    std::chrono::milliseconds timeout)
    : state(estadosEcu::INIT),
    communicationTimeout(timeout),
    lastMessageTime(
        std::chrono::steady_clock::now()),
    communicationStarted(false),
    sequenceInitialized(false),
    lastSequence(0)
{
    if (timeout.count() <= 0)
    {
        throw std::invalid_argument(
            "Communication timeout must be positive");
    }
}

std::string Control::getFaultReason(
    const senalesVehiculo& signals) const
{
    if (signals.temperatura.status ==
        estadoSenal::INVALIDA)
    {
        return "Temperatura sin comunicacion";
    }

    if (signals.rpm.status ==
        estadoSenal::INVALIDA)
    {
        return "RPM sin comunicacion";
    }

    if (signals.presionAceite.status ==
        estadoSenal::INVALIDA)
    {
        return "Presion de aceite sin comunicacion";
    }

    if (signals.temperatura.valorActual >= 125.0)
    {
        return "Temperatura critica: " +
            std::to_string(
                signals.temperatura.valorActual);
    }

    if (signals.rpm.valorActual >= 7800.0)
    {
        return "RPM critica: " +
            std::to_string(
                signals.rpm.valorActual);
    }

    if (signals.presionAceite.valorActual <= 0.6)
    {
        return "Presion de aceite critica: " +
            std::to_string(
                signals.presionAceite.valorActual);
    }

    if (signals.temperatura.status ==
        estadoSenal::FUERA_DE_RANGO)
    {
        return "Temperatura fuera de rango";
    }

    if (signals.rpm.status ==
        estadoSenal::FUERA_DE_RANGO)
    {
        return "RPM fuera de rango";
    }

    if (signals.presionAceite.status ==
        estadoSenal::FUERA_DE_RANGO)
    {
        return "Presion de aceite fuera de rango";
    }

    if (signals.velocidad.status !=
        estadoSenal::VALIDA)
    {
        return "Velocidad invalida";
    }

    if (signals.voltaje.status !=
        estadoSenal::VALIDA)
    {
        return "Voltaje invalido";
    }

    if (signals.temperatura.valorActual >= 120.0)
        return "Temperatura elevada: " +
        std::to_string(signals.temperatura.valorActual);

    if (signals.rpm.valorActual >= 7000.0)
        return "RPM elevadas: " +
        std::to_string(signals.rpm.valorActual);

    if (signals.velocidad.valorActual >= 210.0)
        return "Velocidad elevada: " +
        std::to_string(signals.velocidad.valorActual);

    if (signals.voltaje.valorActual <= 10.5 ||
        signals.voltaje.valorActual >= 15.0)
        return "Voltaje cercano al limite: " +
        std::to_string(signals.voltaje.valorActual);

    if (signals.presionAceite.valorActual <= 0.9)
        return "Presion de aceite baja: " +
        std::to_string(signals.presionAceite.valorActual);

    return "Condiciones de funcionamiento modificadas";
}

bool Control::tieneFallaCritica(
    const senalesVehiculo& signals)
{
    int senalesInvalidas = 0;

    // Contar señales inválidas
    if (signals.velocidad.status != estadoSenal::VALIDA)
        senalesInvalidas++;

    if (signals.temperatura.status != estadoSenal::VALIDA)
        senalesInvalidas++;

    if (signals.rpm.status != estadoSenal::VALIDA)
        senalesInvalidas++;

    if (signals.voltaje.status != estadoSenal::VALIDA)
        senalesInvalidas++;

    if (signals.presionAceite.status != estadoSenal::VALIDA)
        senalesInvalidas++;

    // Dos o más señales inválidas
    if (senalesInvalidas >= 2)
        return true;

    // Pérdida de señales críticas
    if (signals.temperatura.status == estadoSenal::INVALIDA)
        return true;

    if (signals.rpm.status == estadoSenal::INVALIDA)
        return true;

    if (signals.presionAceite.status == estadoSenal::INVALIDA)
        return true;

    // Valores físicos críticos
    if (signals.temperatura.valorActual >= 125.0)
        return true;

    if (signals.rpm.valorActual >= 7800.0)
        return true;

    if (signals.presionAceite.valorActual <= 0.6)
        return true;

    // Señales críticas fuera de rango
    if (signals.temperatura.status == estadoSenal::FUERA_DE_RANGO)
        return true;

    if (signals.rpm.status == estadoSenal::FUERA_DE_RANGO)
        return true;

    if (signals.presionAceite.status == estadoSenal::FUERA_DE_RANGO)
        return true;

    return false;
}


bool Control::tieneFallaRecuperable(
    const senalesVehiculo& signals)
{
    // Señales inválidas
    if (signals.velocidad.status != estadoSenal::VALIDA)
        return true;

    if (signals.temperatura.status != estadoSenal::VALIDA)
        return true;

    if (signals.rpm.status != estadoSenal::VALIDA)
        return true;

    if (signals.voltaje.status != estadoSenal::VALIDA)
        return true;

    if (signals.presionAceite.status != estadoSenal::VALIDA)
        return true;

    // Valores cercanos a límites críticos
    if (signals.temperatura.valorActual >= 120.0)
        return true;

    if (signals.rpm.valorActual >= 7000.0)
        return true;

    if (signals.velocidad.valorActual >= 210.0)
        return true;

    if (signals.voltaje.valorActual <= 10.5 ||
        signals.voltaje.valorActual >= 15.0)
        return true;

    if (signals.presionAceite.valorActual <= 0.9)
        return true;

    return false;
}

bool Control::selfTestPassed(
    const senalesVehiculo& signals)
{
    if (tieneFallaCritica(signals))
        return false;

    return true;
}

void Control::evaluarSenales(
    const senalesVehiculo& signals)
{
    switch (state)
    {
    case estadosEcu::INIT:

        guardarTransicion(
            estadosEcu::INIT,
            estadosEcu::SELF_TEST,
            "Inicio de autodiagnostico");

        break;

    case estadosEcu::SELF_TEST:

        if (!selfTestPassed(signals))
        {
            razonSafeState =
                RazonSafeState::SENAL_CRITICA;

            guardarTransicion(
                estadosEcu::SELF_TEST,
                estadosEcu::SAFE_STATE,
                getFaultReason(signals));
        }
        else if (tieneFallaRecuperable(signals))
        {
            guardarTransicion(
                estadosEcu::SELF_TEST,
                estadosEcu::DEGRADED,
                getFaultReason(signals));
        }
        else
        {
            guardarTransicion(
                estadosEcu::SELF_TEST,
                estadosEcu::OPERATIONAL,
                "Autodiagnostico completado");
        }

        break;

    case estadosEcu::OPERATIONAL:

        if (tieneFallaCritica(signals))
        {
            razonSafeState =
                RazonSafeState::SENAL_CRITICA;

            guardarTransicion(
                estadosEcu::OPERATIONAL,
                estadosEcu::SAFE_STATE,
                getFaultReason(signals));
        }
        else if (tieneFallaRecuperable(signals))
        {
            guardarTransicion(
                estadosEcu::OPERATIONAL,
                estadosEcu::DEGRADED,
                getFaultReason(signals));
        }

        break;

    case estadosEcu::DEGRADED:

        if (tieneFallaCritica(signals))
        {
            razonSafeState =
                RazonSafeState::SENAL_CRITICA;

            guardarTransicion(
                estadosEcu::DEGRADED,
                estadosEcu::SAFE_STATE,
                getFaultReason(signals));
        }
        else if (!tieneFallaRecuperable(signals))
        {
            guardarTransicion(
                estadosEcu::DEGRADED,
                estadosEcu::OPERATIONAL,
                "Condiciones normales recuperadas");
        }

        break;

    case estadosEcu::SAFE_STATE:
        break;

    case estadosEcu::SHUTDOWN:
        break;
    }
}

void Control::update(
    const senalesVehiculo& signals)
{
    if (state == estadosEcu::SAFE_STATE ||
        state == estadosEcu::SHUTDOWN)
    {
        return;
    }

    const auto now =
        std::chrono::steady_clock::now();

    checkCommunicationAt(now);

    if (state == estadosEcu::SAFE_STATE)
    {
        return;
    }

    lastMessageTime = now;
    communicationStarted = true;

    evaluarSenales(signals);
}

void Control::receiveMessage(
    const senalesVehiculo& signals,
    std::uint64_t sequence)
{
    if (state == estadosEcu::SAFE_STATE ||
        state == estadosEcu::SHUTDOWN)
    {
        return;
    }

    const auto now =
        std::chrono::steady_clock::now();

    checkCommunicationAt(now);

    if (state == estadosEcu::SAFE_STATE)
    {
        return;
    }

    // Rechazar mensajes repetidos o antiguos
    if (sequenceInitialized &&
        sequence <= lastSequence)
    {
        return;
    }

    lastSequence = sequence;
    sequenceInitialized = true;

    lastMessageTime = now;
    communicationStarted = true;

    evaluarSenales(signals);
}

void Control::checkCommunication()
{
    checkCommunicationAt(
        std::chrono::steady_clock::now());
}

void Control::checkCommunicationAt(
    std::chrono::steady_clock::time_point now)
{
    if (state == estadosEcu::SAFE_STATE ||
        state == estadosEcu::SHUTDOWN)
    {
        return;
    }

    const auto elapsed =
        now - lastMessageTime;

    if (elapsed >= communicationTimeout)
    {
        const estadosEcu oldState = state;

        razonSafeState =
            RazonSafeState::COMMUNICATION_TIMEOUT;

        guardarTransicion(
            oldState,
            estadosEcu::SAFE_STATE,
            "Timeout de comunicacion Gateway-Control");
    }
}

void Control::solicitarShutdown()
{
    guardarTransicion(
        state,
        estadosEcu::SHUTDOWN,
        "Solicitud de apagado");
}

estadosEcu Control::getState() const
{
    return state;
}

diagnosticoEcu Control::getDiagnostics() const
{
    diagnosticoEcu diagnostics;

    diagnostics.hasReceivedMessage =
        communicationStarted;

    diagnostics.lastSequence =
        lastSequence;

    diagnostics.razonSafeState =
        razonSafeState;

    const auto now =
        std::chrono::steady_clock::now();

    const auto elapsed =
        now - lastMessageTime;

    diagnostics.timeSinceLastMessage =
        std::chrono::duration_cast<
        std::chrono::milliseconds>(elapsed);

    if (state == estadosEcu::SHUTDOWN)
    {
        diagnostics.communicationStatus =
            CommunicationStatus::SHUTDOWN;
    }
    else if (razonSafeState ==
        RazonSafeState::COMMUNICATION_TIMEOUT)
    {
        diagnostics.communicationStatus =
            CommunicationStatus::TIMEOUT;
    }
    else if (!communicationStarted)
    {
        diagnostics.communicationStatus =
            CommunicationStatus::ESPERANDO;
    }
    else if (elapsed >= communicationTimeout)
    {
        diagnostics.communicationStatus =
            CommunicationStatus::TIMEOUT;
    }
    else
    {
        diagnostics.communicationStatus =
            CommunicationStatus::ACTIVA;
    }

    diagnostics.estadoAnterior =
        estadoAnterior;

    diagnostics.estadoActual =
        state;

    diagnostics.tieneTransicion =
        tieneTransicion;

    diagnostics.razonTransicion =
        razonTransicion;

    return diagnostics;
}

void Control::guardarTransicion(
    estadosEcu oldState,
    estadosEcu newState,
    const std::string& reason)
{
    if (oldState == newState)
    {
        return;
    }

    estadoAnterior = oldState;

    razonTransicion = reason;

    tieneTransicion = true;

    state = newState;
}