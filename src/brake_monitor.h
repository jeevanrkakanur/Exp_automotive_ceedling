#ifndef BRAKE_MONITOR_H
#define BRAKE_MONITOR_H

#include <stdint.h>

typedef enum
{
    BRAKE_RELEASED = 0,
    BRAKE_PRESSED,
    BRAKE_SENSOR_FAULT
} BrakeState_t;

typedef enum
{
    DTC_NONE = 0,
    DTC_BRAKE_SENSOR_STUCK_HIGH,
    DTC_BRAKE_SENSOR_OUT_OF_RANGE
} DTC_t;

void BrakeMonitor_Init(void);

BrakeState_t BrakeMonitor_Update(uint16_t adcValue);

BrakeState_t BrakeMonitor_GetState(void);

DTC_t BrakeMonitor_GetDTC(void);

uint8_t BrakeMonitor_GetFaultCounter(void);

#endif