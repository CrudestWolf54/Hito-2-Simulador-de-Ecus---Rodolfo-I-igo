#include <iostream>
#include <chrono>
#include <thread>

#include "gateway.h"
#include "control.h"

senalesVehiculo createNormalSignals()
{
    senalesVehiculo signals{};

    signals.velocidad.valorActual = 80.0;
    signals.temperatura.valorActual = 85.0;
    signals.rpm.valorActual = 3500.0;
    signals.voltaje.valorActual = 13.8;
    signals.presionAceite.valorActual = 3.0;

    return signals;
}

bool checkState(
    const char* testName,
    estadosEcu actual,
    estadosEcu expected)
{
    if (actual == expected)
    {
        std::cout << "[OK] "
            << testName << '\n';

        return true;
    }

    std::cout << "[ERROR] "
        << testName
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
    // Timeout de RPM -> SAFE_STATE

    {
        Gateway gateway(
            std::chrono::milliseconds{ 100 });

        Control control;

        auto input = createNormalSignals();

        auto signals = gateway.process(input);

        control.update(signals);
        control.update(signals);

        signalPresence presence;
        presence.rpm = false;

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        signals = gateway.processPartial(
            input, presence);

        control.update(signals);

        total++;

        if (checkState(
            "Timeout RPM a SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    // PRUEBA 2:
    // Timeout de velocidad -> DEGRADED

    {
        Gateway gateway(
            std::chrono::milliseconds{ 100 });

        Control control;

        auto input = createNormalSignals();

        auto signals = gateway.process(input);

        control.update(signals);
        control.update(signals);

        signalPresence presence;
        presence.velocidad = false;

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        signals = gateway.processPartial(
            input, presence);

        control.update(signals);

        total++;

        if (checkState(
            "Timeout velocidad a DEGRADED",
            control.getState(),
            estadosEcu::DEGRADED))
        {
            passed++;
        }
    }

    // PRUEBA 3:
    // Recuperación de velocidad

    {
        Gateway gateway(
            std::chrono::milliseconds{ 100 });

        Control control;

        auto input = createNormalSignals();

        auto signals = gateway.process(input);

        control.update(signals);
        control.update(signals);

        signalPresence presence;
        presence.velocidad = false;

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        signals = gateway.processPartial(
            input, presence);

        control.update(signals);

        // Recuperar la comunicación
        signals = gateway.process(input);

        control.update(signals);

        total++;

        if (checkState(
            "Recuperacion de velocidad",
            control.getState(),
            estadosEcu::OPERATIONAL))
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