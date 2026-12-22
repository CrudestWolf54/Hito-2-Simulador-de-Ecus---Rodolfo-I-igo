#include <iostream>
#include <chrono>
#include <thread>

#include "gateway.h"

senalesVehiculo createValidSignals()
{
    senalesVehiculo signals{};

    signals.velocidad.valorActual = 80.0;
    signals.temperatura.valorActual = 85.0;
    signals.rpm.valorActual = 3500.0;
    signals.voltaje.valorActual = 13.8;
    signals.presionAceite.valorActual = 3.0;

    return signals;
}

int main()
{
    int passed = 0;
    int total = 0;

    // Timeout corto para las pruebas
    Gateway gateway(std::chrono::milliseconds{ 100 });

    auto input = createValidSignals();

    // PRUEBA 1: Recepción válida
    auto result = gateway.process(input);

    total++;

    if (result.rpm.status == estadoSenal::VALIDA)
    {
        std::cout
            << "[OK] Recepcion valida\n";
        passed++;
    }

    // PRUEBA 2: Valor anterior
    input.rpm.valorActual = 4000.0;

    result = gateway.process(input);

    total++;

    if (result.rpm.ultimoValor == 3500.0)
    {
        std::cout
            << "[OK] Ultimo valor conservado\n";
        passed++;
    }

    // PRUEBA 3: Timeout por ausencia de datos
    std::this_thread::sleep_for(
        std::chrono::milliseconds{ 150 });

    result = gateway.checkTimeouts();

    total++;

    if (result.rpm.status == estadoSenal::INVALIDA)
    {
        std::cout
            << "[OK] Timeout detectado\n";
        passed++;
    }

    // PRUEBA 4: Recuperación
    input.rpm.valorActual = 3000.0;

    result = gateway.process(input);

    total++;

    if (result.rpm.status == estadoSenal::VALIDA &&
        result.rpm.ultimoValor == 4000.0)
    {
        std::cout
            << "[OK] Recuperacion tras timeout\n";
        passed++;
    }

    // PRUEBA 5: Pérdida individual de RPM
    signalPresence presence;
    presence.rpm = false;

    std::this_thread::sleep_for(
        std::chrono::milliseconds{ 150 });

    result = gateway.processPartial(input, presence);

    total++;

    if (result.rpm.status == estadoSenal::INVALIDA &&
        result.temperatura.status == estadoSenal::VALIDA &&
        result.rpm.valorActual == 3000.0)
    {
        std::cout
            << "[OK] Perdida individual de RPM\n";
        passed++;
    }

    std::cout
        << "\nRESULTADO: "
        << passed << "/" << total
        << " pruebas correctas\n";

    return passed == total ? 0 : 1;
}