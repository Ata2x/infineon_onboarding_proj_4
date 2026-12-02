/*******************************************************************************
* File Name: main.c
*
* Description: Basic stepper motor test for KIT_PSC3M5_EVK with
*              Infineon Stepper Motor Control Shield (IFX9201 & XMC1300)
*              and 17HS15-1684S-HG50 (50:1 geared NEMA 17 stepper motor).
*******************************************************************************/

#include "mtb_hal.h"
#include "cybsp.h"
#include "cy_pdl.h"

/* 17HS15-1684S-HG50 has a 50:1 planetary gearbox.
 * Full-step mode: 200 motor steps * 50 gear ratio = 10,000 steps per output revolution. */
#define STEPS_PER_REV       (10000U)
#define DIR_CW              (1U)
#define DIR_CCW             (0U)
#define STEP_DELAY_US       (500U)   /* 500 us high + 500 us low = 1000 steps/sec */

/**
 * @brief Moves the stepper motor by a given number of steps.
 *
 * @param steps         Number of step pulses to generate.
 * @param direction     Rotation direction (DIR_CW or DIR_CCW).
 * @param step_delay_us Half-period delay in microseconds
 */
static void stepper_move(uint32_t steps, uint32_t direction, uint16_t step_delay_us)
{
    /* Set rotation direction */
    Cy_GPIO_Write(STEPPER_DIR_PORT, STEPPER_DIR_NUM, direction);
    Cy_SysLib_DelayUs(10U); /* Short setup delay before stepping */

    /* Generate step pulses (each rising edge = 1 step) */
    for (uint32_t i = 0U; i < steps; i++)
    {
        Cy_GPIO_Write(STEPPER_STP_PORT, STEPPER_STP_NUM, 1U);
        Cy_SysLib_DelayUs(step_delay_us);

        Cy_GPIO_Write(STEPPER_STP_PORT, STEPPER_STP_NUM, 0U);
        Cy_SysLib_DelayUs(step_delay_us);
    }
}

int main(void) //almost default one (main)
{
    cy_rslt_t result;

    /* Initialize the device and board peripherals (including configured GPIO pins) */
    result = cybsp_init();
    if (result != CY_RSLT_SUCCESS) //protection
    {
        CY_ASSERT(0);
    } 

    /* Enable global interrupts */
    __enable_irq();

    /* Enable the stepper motor driver shield.
     * NOTE: If the motor does not energize during the first hardware test,
     *       try changing 1U to 0U depending on the shield firmware polarity. */
    Cy_GPIO_Write(STEPPER_DIS_PORT, STEPPER_DIS_NUM, 1U);

    for (;;)
    {
        /* Rotate half a revolution clockwise (5,000 steps) */
        stepper_move(STEPS_PER_REV / 2U, DIR_CW, STEP_DELAY_US);
        Cy_SysLib_Delay(1000U); /* Wait 1 second */

        /* Rotate half a revolution counter-clockwise (5,000 steps) */
        stepper_move(STEPS_PER_REV / 2U, DIR_CCW, STEP_DELAY_US);
        Cy_SysLib_Delay(1000U); /* Wait 1 second */
    }
}