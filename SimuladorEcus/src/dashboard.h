#pragma once
#include "diagnostics.h"
#include "types.h"

class Dashboard
{
public:

    void show(
        const senalesVehiculo& signals,
        estadosEcu state);
    void show(
        const senalesVehiculo& signals,
        estadosEcu state,
        const diagnosticoEcu& diagnostics);
};