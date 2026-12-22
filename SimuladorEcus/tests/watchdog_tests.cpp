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
        std::cout << "[OK] "
            << name << '\n';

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
    // Ausencia del primer mensaje

    {
        Control control(
            std::chrono::milliseconds{ 100 });

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        control.checkCommunication();

        total++;

        if (checkState(
            "Ausencia del primer mensaje",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    // PRUEBA 2:
    // Mensajes con secuencia correcta

    {
        Control control(
            std::chrono::milliseconds{ 100 });

        auto signals = createNormalSignals();

        control.receiveMessage(signals, 1);
        control.receiveMessage(signals, 2);

        total++;

        if (checkState(
            "Secuencia correcta",
            control.getState(),
            estadosEcu::OPERATIONAL))
        {
            passed++;
        }
    }

    // PRUEBA 3:
    // Mensaje duplicado no reinicia watchdog

    {
        Control control(
            std::chrono::milliseconds{ 100 });

        auto signals = createNormalSignals();

        control.receiveMessage(signals, 1);
        control.receiveMessage(signals, 2);

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 60 });

        // Mensaje repetido
        control.receiveMessage(signals, 2);

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 60 });

        control.checkCommunication();

        total++;

        if (checkState(
            "Duplicado no reinicia watchdog",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    // PRUEBA 4:
    // Mensaje tardío

    {
        Control control(
            std::chrono::milliseconds{ 100 });

        auto signals = createNormalSignals();

        control.receiveMessage(signals, 1);
        control.receiveMessage(signals, 2);

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        // Llega después del timeout
        control.receiveMessage(signals, 3);

        total++;

        if (checkState(
            "Mensaje tardio a SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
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