#include "simulador.h"
#include<random>
#include<chrono>

senalesVehiculo Simulador::generateSignals()
{
    senalesVehiculo signals;

    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_real_distribution<> distVel(0.0, 220.0);
    std::uniform_real_distribution<> distTemp(-20.0, 130.0);
    std::uniform_real_distribution<> distRpm(0.0, 8000.0);
    std::uniform_real_distribution<> distVol(10.0, 15.5);
    std::uniform_real_distribution<> distAce(0.5, 6.0);

    auto now = std::chrono::system_clock::now();

    signals.velocidad.valorActual = distVel(gen);
    signals.velocidad.timestamp = now;

    signals.temperatura.valorActual = distTemp(gen);
    signals.temperatura.timestamp = now;

    signals.rpm.valorActual = distRpm(gen);
    signals.rpm.timestamp = now;

    signals.voltaje.valorActual = distVol(gen);
    signals.voltaje.timestamp = now;

    signals.presionAceite.valorActual = distAce(gen);
    signals.presionAceite.timestamp = now;

    return signals;
}