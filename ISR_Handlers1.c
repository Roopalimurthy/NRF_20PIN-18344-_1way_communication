/*
 * File:   ISR_Handlers1.c
 * Author: dell
 *
 * Created on July 9, 2025, 5:18 PM
 */


#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "ISR_Handlers1.h"
#include "NRF.h"
#include "mcc_generated_files/device_config.h"
#include "mcc_generated_files/mcc.h"


static bool V_Hexkeypad_IOCFlag_br = false;
void My_NRF_IRQ_Logic(void)
{   
 V_NRF_IRQ_IOCFlag_br = TRUE;
}
void Register_My_Custom_IOC_Handlers(void)
{
    // This replaces putting it in main.c
    IOCCF5_SetInterruptHandler(My_NRF_IRQ_Logic);
}

bool get_NRF_IRQ_IOCStatus(void)
{
    bool v_ReturnValue_br = V_NRF_IRQ_IOCFlag_br;
    V_NRF_IRQ_IOCFlag_br = false;
    return v_ReturnValue_br;
}


