#include "dashboard.h"
#include <string>
#include <iostream>

static const char* CommunicationStatusToString(
    CommunicationStatus status)
{
    switch (status)
    {
    case CommunicationStatus::ESPERANDO:
        return "ESPERANDO";

    case CommunicationStatus::ACTIVA:
        return "ACTIVA";

    case CommunicationStatus::TIMEOUT:
        return "TIMEOUT";

    case CommunicationStatus::SHUTDOWN:
        return "SHUTDOWN";

    default:
        return "DESCONOCIDA";
    }
}

static const char* RazonSafeStateToString(
    RazonSafeState reason)
{
    switch (reason)
    {
    case RazonSafeState::NINGUNA:
        return "NINGUNA";

    case RazonSafeState::SENAL_CRITICA:
        return "FALLA CRITICA DE SENAL";

    case RazonSafeState::COMMUNICATION_TIMEOUT:
        return "TIMEOUT DE COMUNICACION";

    default:
        return "DESCONOCIDO";
    }
}

static std::string estadoSenalToString(
    estadoSenal status)
{
    switch (status)
    {
    case estadoSenal::VALIDA:
        return "VALIDA";

    case estadoSenal::INVALIDA:
        return "INVALIDA";

    case estadoSenal::FUERA_DE_RANGO:
        return "FUERA_DE_RANGO";

    default:
        return "WHAT";
    }
}

static const char* ecuStateToString(
    estadosEcu state)
{
    switch (state)
    {
    case estadosEcu::INIT:
        return "INIT";

    case estadosEcu::SELF_TEST:
        return "SELF_TEST";

    case estadosEcu::OPERATIONAL:
        return "OPERATIONAL";

    case estadosEcu::DEGRADED:
        return "DEGRADED";

    case estadosEcu::SAFE_STATE:
        return "SAFE_STATE";

    case estadosEcu::SHUTDOWN:
        return "SHUTDOWN";

    default:
        return "UNKNOWN";
    }
}

static void showInvalidSignals(
    const senalesVehiculo& signals)
{
    auto showIfInvalid =
        [](const char* name, const Signal& signal)
        {
            if (signal.status == estadoSenal::VALIDA)
                return;

            std::cout << "- " << name << ": ";

            switch (signal.status)
            {
            case estadoSenal::INVALIDA:
                std::cout << "INVALIDA";
                break;

            case estadoSenal::FUERA_DE_RANGO:
                std::cout << "FUERA_DE_RANGO";
                break;

            default:
                std::cout << "DESCONOCIDO";
                break;
            }

            std::cout << '\n';
        };

    showIfInvalid("Velocidad", signals.velocidad);
    showIfInvalid("Temperatura", signals.temperatura);
    showIfInvalid("RPM", signals.rpm);
    showIfInvalid("Voltaje", signals.voltaje);
    showIfInvalid("Presion aceite", signals.presionAceite);
}

void Dashboard::show(
    const senalesVehiculo& signals,
    estadosEcu state)
{
    std::cout << std::endl;

    std::cout
        << "================================="
        << std::endl;

    std::cout
        << "         DASHBOARD"
        << std::endl;

    std::cout
        << "================================="
        << std::endl;

    std::cout
        << "Velocidad: "
        << signals.velocidad.valorActual
        << " km/h"
        << " ["
        << estadoSenalToString(
            signals.velocidad.status)
        << "]"
        << std::endl;

    std::cout
        << "Temperatura: "
        << signals.temperatura.valorActual
        << " C"
        << " ["
        << estadoSenalToString(
            signals.temperatura.status)
        << "]"
        << std::endl;

    std::cout
        << "RPM: "
        << signals.rpm.valorActual
        << " | Anterior: "
        << signals.rpm.ultimoValor
        << " ["
        << estadoSenalToString(
            signals.rpm.status)
        << "]"
        << std::endl;

    std::cout
        << "Voltaje: "
        << signals.voltaje.valorActual
        << " V"
        << " ["
        << estadoSenalToString(
            signals.voltaje.status)
        << "]"
        << std::endl;

    std::cout
        << "Presion aceite: "
        << signals.presionAceite.valorActual
        << " bar"
        << " ["
        << estadoSenalToString(
            signals.presionAceite.status)
        << "]"
        << std::endl;

    std::cout
        << "Estado ECU: "
        << static_cast<int>(state)
        << std::endl;

    std::cout
        << "================================="
        << std::endl;
}

void Dashboard::show(
    const senalesVehiculo& signals,
    estadosEcu state,
    const diagnosticoEcu& diagnostics)
{
    // Conservar la visualización original
    show(signals, state);

    std::cout
        << "\n========== DIAGNOSTICO ECU ==========\n";

    std::cout
        << "Comunicacion Gateway-Control: "
        << CommunicationStatusToString(
            diagnostics.communicationStatus)
        << '\n';

    std::cout
        << "Ultima secuencia recibida: ";

    if (diagnostics.hasReceivedMessage)
    {
        std::cout << diagnostics.lastSequence;
    }
    else
    {
        std::cout << "SIN MENSAJES";
    }

    std::cout << '\n';

    std::cout
        << "Tiempo desde ultimo mensaje: "
        << diagnostics.timeSinceLastMessage.count()
        << " ms\n";

    std::cout
        << "Motivo SAFE_STATE: "
        << RazonSafeStateToString(
            diagnostics.razonSafeState)
        << '\n';

    if (diagnostics.communicationStatus ==
        CommunicationStatus::TIMEOUT)
    {
        std::cout
            << "[ALERTA] PERDIDA DE COMUNICACION\n";
    }

    if (state == estadosEcu::SAFE_STATE)
    {
        std::cout
            << "[ALERTA] ECU EN SAFE_STATE\n";
    }

    std::cout
        << "\n--- ULTIMA TRANSICION ---\n";

    if (diagnostics.tieneTransicion)
    {
        std::cout
            << "De: "
            << ecuStateToString(
                diagnostics.estadoAnterior)
            << '\n';

        std::cout
            << "A: "
            << ecuStateToString(
                diagnostics.estadoActual)
            << '\n';

        std::cout
            << "Razon: "
            << diagnostics.razonTransicion
            << '\n';
    }
    else
    {
        std::cout
            << "Sin transiciones registradas\n";
    }

    showInvalidSignals(signals);

    std::cout
        << "====================================\n";
}