#include <iostream>

#include "simulador.h"
#include "gateway.h"
#include "control.h"
#include "dashboard.h"
#include "communication_channel.h"

int main()
{
    Simulador simulador;
    Gateway gateway;
    Control control;
    Dashboard dashboard;

    CanalComunicacion channel(control);

    for (int i = 0; i < 5; i++)
    {
        // Generar señales
        auto signals =
            simulador.generateSignals();

        // Validar señales
        auto senalesValidadas =
            gateway.process(signals);

        // Enviar las señales mediante el canal
        channel.send(senalesValidadas);

        // Comprobar el watchdog
        channel.checkCommunication();

        // Mostrar el estado
        dashboard.show(
            senalesValidadas,
            control.getState(),
            control.getDiagnostics());
    }

    std::cout
        << "Estado ECU = "
        << static_cast<int>(
            control.getState())
        << std::endl;

    return 0;
}