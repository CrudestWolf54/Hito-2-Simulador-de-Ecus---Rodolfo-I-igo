#include <iostream>
#include <chrono>
#include <thread>

#include "communication_channel.h"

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

    // PRUEBA 1: Comunicación normal
    {
        Control control(
            std::chrono::milliseconds{ 100 });

        CanalComunicacion channel(control);

        auto signals = createNormalSignals();

        channel.send(signals);
        channel.send(signals);

        total++;

        if (checkState(
            "Comunicacion normal",
            control.getState(),
            estadosEcu::OPERATIONAL))
        {
            passed++;
        }
    }

    // PRUEBA 2: Mensaje perdido
    {
        Control control(
            std::chrono::milliseconds{ 100 });

        CanalComunicacion channel(control);

        auto signals = createNormalSignals();

        channel.send(signals);
        channel.send(signals);

        channel.sendLost(signals);

        std::this_thread::sleep_for(
            std::chrono::milliseconds{ 150 });

        channel.checkCommunication();

        total++;

        if (checkState(
            "Mensaje perdido a SAFE_STATE",
            control.getState(),
            estadosEcu::SAFE_STATE))
        {
            passed++;
        }
    }

    // PRUEBA 3: Mensaje duplicado
    {
        Control control(
            std::chrono::milliseconds{ 100 });

        CanalComunicacion channel(control);

        auto signals = createNormalSignals();

        channel.send(signals);
        channel.send(signals);

        channel.sendDuplicated(signals);

        total++;

        if (checkState(
            "Mensaje duplicado rechazado",
            control.getState(),
            estadosEcu::OPERATIONAL))
        {
            passed++;
        }
    }

    // PRUEBA 4: Mensaje retrasado
    {
        Control control(
            std::chrono::milliseconds{ 100 });

        CanalComunicacion channel(control);

        auto signals = createNormalSignals();

        channel.send(signals);
        channel.send(signals);

        channel.sendDelayed(
            signals,
            std::chrono::milliseconds{ 150 });

        total++;

        if (checkState(
            "Mensaje retrasado a SAFE_STATE",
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