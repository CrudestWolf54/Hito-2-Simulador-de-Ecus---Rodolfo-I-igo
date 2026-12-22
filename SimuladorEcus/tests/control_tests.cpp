#include <iostream>
#include <string>

#include "control.h"

// Crear señales normales para las pruebas
senalesVehiculo createNormalSignals()
{
    senalesVehiculo signals{};

    signals.velocidad.valorActual = 80.0;
    signals.temperatura.valorActual = 85.0;
    signals.rpm.valorActual = 3000.0;
    signals.voltaje.valorActual = 13.8;
    signals.presionAceite.valorActual = 3.0;

    signals.velocidad.status = estadoSenal::VALIDA;
    signals.temperatura.status = estadoSenal::VALIDA;
    signals.rpm.status = estadoSenal::VALIDA;
    signals.voltaje.status = estadoSenal::VALIDA;
    signals.presionAceite.status = estadoSenal::VALIDA;

    return signals;
}

// Comprobar el resultado
bool checkState(
    const std::string& testName,
    estadosEcu actual,
    estadosEcu expected)
{
    if (actual == expected)
    {
        std::cout << "[OK] "
            << testName
            << std::endl;

        return true;
    }

    std::cout << "[ERROR] "
        << testName
        << " | Esperado: "
        << static_cast<int>(expected)
        << " | Obtenido: "
        << static_cast<int>(actual)
        << std::endl;

    return false;
}

int main()
{
    int passed = 0;
    int total = 0;

    // PRUEBAS 1 Y 2:
    // Inicialización y operación normal

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);

        total++;
        if (checkState(
            "INIT a SELF_TEST",
            control.getState(),
            estadosEcu::SELF_TEST))
        {
            passed++;
        }

        control.update(signals);

        total++;
        if (checkState(
            "SELF_TEST a OPERATIONAL",
            control.getState(),
            estadosEcu::OPERATIONAL))
        {
            passed++;
        }
    }

    // PRUEBAS 3 Y 4:
    // Funcionamiento degradado y recuperación

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        signals.temperatura.valorActual = 122.0;

        control.update(signals);

        total++;
        if (checkState(
            "OPERATIONAL a DEGRADED",
            control.getState(),
            estadosEcu::DEGRADED))
        {
            passed++;
        }

        signals.temperatura.valorActual = 85.0;

        control.update(signals);

        total++;
        if (checkState(
            "DEGRADED a OPERATIONAL",
            control.getState(),
            estadosEcu::OPERATIONAL))
        {
            passed++;
        }
    }

    // PRUEBAS 5 Y 6:
    // Falla crítica y permanencia en SAFE_STATE

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        signals.rpm.valorActual = 12000.0;
        signals.rpm.status = estadoSenal::FUERA_DE_RANGO;

        control.update(signals);

        total++;
        if (checkState(
            "RPM critica a SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }

        signals = createNormalSignals();

        control.update(signals);

        total++;
        if (checkState(
            "Permanencia en SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    // PRUEBA 7:
    // Dos señales inválidas

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        signals.velocidad.status = estadoSenal::INVALIDA;
        signals.temperatura.status = estadoSenal::INVALIDA;

        control.update(signals);

        total++;
        if (checkState(
            "Dos señales invalidas",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    // PRUEBA 8:
// Solicitud de apagado desde OPERATIONAL

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        control.solicitarShutdown();

        total++;

        if (checkState(
            "OPERATIONAL a SHUTDOWN",
            control.getState(),
            estadosEcu::SHUTDOWN))
        {
            passed++;
        }
    }

    // PRUEBA 9:
// Permanencia en SHUTDOWN

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        control.solicitarShutdown();

        // Intentar actualizar nuevamente
        control.update(signals);

        total++;

        if (checkState(
            "Permanencia en SHUTDOWN",
            control.getState(),
            estadosEcu::SHUTDOWN))
        {
            passed++;
        }
    }

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        signals.velocidad.status = estadoSenal::INVALIDA;

        control.update(signals);

        total++;

        if (checkState(
            "Perdida de velocidad a DEGRADED",
            control.getState(),
            estadosEcu::DEGRADED))
        {
            passed++;
        }
    }

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        signals.rpm.status = estadoSenal::INVALIDA;

        control.update(signals);

        total++;

        if (checkState(
            "Perdida de RPM a SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        signals.temperatura.status =
            estadoSenal::INVALIDA;

        control.update(signals);

        total++;

        if (checkState(
            "Perdida de temperatura a SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        signals.voltaje.status = estadoSenal::INVALIDA;

        control.update(signals);

        total++;

        if (checkState(
            "Perdida de voltaje a DEGRADED",
            control.getState(),
            estadosEcu::DEGRADED))
        {
            passed++;
        }
    }

    {
        Control control;
        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        signals.presionAceite.status =
            estadoSenal::INVALIDA;

        control.update(signals);

        total++;

        if (checkState(
            "Perdida de presion a SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    std::cout << "\n========================="
        << std::endl;

    std::cout << "RESULTADO: "
        << passed << "/" << total
        << " pruebas correctas"
        << std::endl;

    std::cout << "========================="
        << std::endl;

    return passed == total ? 0 : 1;
}