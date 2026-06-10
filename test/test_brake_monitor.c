#include "unity.h"
#include "brake_monitor.h"

void setUp(void)
{
    BrakeMonitor_Init();
}

void tearDown(void)
{
}

/* Test 1 */
void test_Init_Should_Set_Default_State(void)
{
    TEST_ASSERT_EQUAL(BRAKE_RELEASED,
                      BrakeMonitor_GetState());

    TEST_ASSERT_EQUAL(DTC_NONE,
                      BrakeMonitor_GetDTC());
}

/* Test 2 */
void test_BrakeReleased_When_ADC_Below_Threshold(void)
{
    TEST_ASSERT_EQUAL(BRAKE_RELEASED,
                      BrakeMonitor_Update(1000));
}

/* Test 3 */
void test_BrakePressed_When_ADC_Above_Threshold(void)
{
    TEST_ASSERT_EQUAL(BRAKE_PRESSED,
                      BrakeMonitor_Update(2500));
}

/* Test 4 */
void test_FaultCounter_Increments_For_StuckHigh(void)
{
    BrakeMonitor_Update(4050);
    BrakeMonitor_Update(4050);

    TEST_ASSERT_EQUAL(2,
                      BrakeMonitor_GetFaultCounter());
}

/* Test 5 */
void test_DTC_Set_After_Three_StuckHigh_Samples(void)
{
    BrakeMonitor_Update(4050);
    BrakeMonitor_Update(4050);
    BrakeMonitor_Update(4050);

    TEST_ASSERT_EQUAL(BRAKE_SENSOR_FAULT,
                      BrakeMonitor_GetState());

    TEST_ASSERT_EQUAL(DTC_BRAKE_SENSOR_STUCK_HIGH,
                      BrakeMonitor_GetDTC());
}

/* Test 6 */
void test_FaultCounter_Reset_When_Signal_Normal(void)
{
    BrakeMonitor_Update(4050);
    BrakeMonitor_Update(4050);

    BrakeMonitor_Update(1000);

    TEST_ASSERT_EQUAL(0,
                      BrakeMonitor_GetFaultCounter());
}

/* Test 7 */
void test_State_Transitions_From_Released_To_Pressed(void)
{
    TEST_ASSERT_EQUAL(BRAKE_RELEASED,
                      BrakeMonitor_Update(500));

    TEST_ASSERT_EQUAL(BRAKE_PRESSED,
                      BrakeMonitor_Update(2500));
}

/* Test 8 */
void test_GetState_Returns_Current_State(void)
{
    BrakeMonitor_Update(3000);

    TEST_ASSERT_EQUAL(BRAKE_PRESSED,
                      BrakeMonitor_GetState());
}