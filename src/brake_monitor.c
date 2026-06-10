#include "brake_monitor.h"

#define BRAKE_THRESHOLD          2000U
#define ADC_MAX_VALUE            4095U

#define FAULT_LIMIT              3U

static BrakeState_t brakeState;
static DTC_t currentDTC;
static uint8_t faultCounter;

void BrakeMonitor_Init(void)
{
    brakeState = BRAKE_RELEASED;
    currentDTC = DTC_NONE;
    faultCounter = 0;
}

BrakeState_t BrakeMonitor_Update(uint16_t adcValue)
{
    /* Sensor range validation */

    if(adcValue > ADC_MAX_VALUE)
    {
        faultCounter++;

        if(faultCounter >= FAULT_LIMIT)
        {
            brakeState = BRAKE_SENSOR_FAULT;
            currentDTC = DTC_BRAKE_SENSOR_OUT_OF_RANGE;
        }

        return brakeState;
    }

    /* Stuck high detection */

    if(adcValue > 4000U)
    {
        faultCounter++;

        if(faultCounter >= FAULT_LIMIT)
        {
            brakeState = BRAKE_SENSOR_FAULT;
            currentDTC = DTC_BRAKE_SENSOR_STUCK_HIGH;
        }

        return brakeState;
    }

    faultCounter = 0;
    currentDTC = DTC_NONE;

    if(adcValue >= BRAKE_THRESHOLD)
    {
        brakeState = BRAKE_PRESSED;
    }
    else
    {
        brakeState = BRAKE_RELEASED;
    }

    return brakeState;
}

BrakeState_t BrakeMonitor_GetState(void)
{
    return brakeState;
}

DTC_t BrakeMonitor_GetDTC(void)
{
    return currentDTC;
}

uint8_t BrakeMonitor_GetFaultCounter(void)
{
    return faultCounter;
}