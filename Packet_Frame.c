/*
 * File:   packet_Frame.c
 * Author: dell
 *
 * Created on June 21, 2025, 3:30 PM
 */

#include <stdint.h>
#include <stdbool.h>
#include "Packet_Frame.h"

/*-----------------------------------------------------------------------------*
 *  NAME
 *     createDataTxFormat
 *
 *  DESCRIPTION
 *     This function creates the frame format of version_1.0  
 *     
 *  PARAMETERS
 *     pv_CreateFrame: Update frame format 
 *     pv_PayLoad :    payload data 
 *     PayloadLen :    payload data length
 *
 *  RETURNS
 *      Returns nothing (update on reference address)
 *----------------------------------------------------------------------------*/
void createDataTxFormat(uint8_t *const pv_CreateFrame ,uint8_t *pv_PayLoad, int PayloadLen)                       //make frame format of data message
{
    #if(USART_MODULE==ENABLE)
    #endif
    uint8_t Index_u8 = 0;
    int i = 0;

    pv_CreateFrame[Index_u8++] = _SOF;
    pv_CreateFrame[Index_u8++] = _SYS;
    pv_CreateFrame[Index_u8++] = _PFV;
    pv_CreateFrame[Index_u8++] = _CRC1;
    pv_CreateFrame[Index_u8++] = _CRC2;
    pv_CreateFrame[Index_u8++] = PayloadLen;
    for(i=0;i<PayloadLen;i++)
    {
       pv_CreateFrame[Index_u8++] = pv_PayLoad[i];
    }    
    pv_CreateFrame[Index_u8] = _EOF;
//    sprint(pv_CreateFrame);
}

