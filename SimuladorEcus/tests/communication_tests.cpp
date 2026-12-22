#include <iostream>
#include <chrono>
#include <thread>

#include "control.h"

senalesVehiculo createNormalSignals()
{
    senalesVehiculo signals{};

    signals.velocidad.valorActual = 80.0;
    signals.temperatura.valorActual = 85.0;
    signals.rpm.valorActual = 3500.0;
    signals.voltaje.valorActual = 13.8;
    signals.presionAceite.valorActual = 3.0;

    signals.velocidad.status = estadoSenal::VALIDA;
    signals.temperatura.status = estadoSenal::VALIDA;
    signals.rpm.status = estadoSenal::VALIDA;
    signals.voltaje.status = estadoSenal::VALIDA;
    signals.presionAceite.status = estadoSenal::VALIDA;

    return signals;
}

bool checkState(
    const char* name,
    estadosEcu actual,
    estadosEcu expected)
{
    if (actual == expected)
    {
        std::cout
            << "[OK] " << name << '\n';

        return true;
    }

    std::cout
        << "[ERROR] " << name
        << " | Esperado: "
        << static_cast<int>(expected)
        << " | Obtenido: "
        << static_cast<int>(actual)
        << '\n';

    return false;
}

int main()
{
    int passed = 0;
    int total = 0;

    // PRUEBA 1:
    // Comunicación normal

    {
        Control control(
            std::chrono::milliseconds{ 100 });

        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        control.checkCommunication();

        total++;

        if (checkState(
            "Comunicacion normal",
            control.getState(),
            estadosEcu::OPERATIONAL))
        {
            passed++;
        }
    }

    // PRUEBA 2:
    // Timeout de comunicación

    {
        Control control(
            std::chrono::milliseconds{ 100 });

        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        control.checkCommunication();

        total++;

        if (checkState(
            "Timeout a SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    // PRUEBA 3:
    // SAFE_STATE permanece activo

    {
        Control control(
            std::chrono::milliseconds{ 100 });

        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        control.checkCommunication();

        // Simular recuperación de comunicación
        control.update(signals);

        total++;

        if (checkState(
            "SAFE_STATE permanece activo",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    // PRUEBA 4:
    // SHUTDOWN tiene prioridad

    {
        Control control(
            std::chrono::milliseconds{ 100 });

        auto signals = createNormalSignals();

        control.update(signals);
        control.update(signals);

        control.solicitarShutdown();

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        control.checkCommunication();

        total++;

        if (checkState(
            "SHUTDOWN tiene prioridad",
            control.getState(),
            estadosEcu::SHUTDOWN))
        {
            passed++;
        }
    }

    std::cout
        << "\n=========================\n"
        << "RESULTADO: "
        << passed << "/" << total
        << " pruebas correctas\n"
        << "=========================\n";

    return passed == total ? 0 : 1;
}