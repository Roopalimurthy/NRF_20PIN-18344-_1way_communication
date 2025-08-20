/* 
 * File:   Packet_Frame.h
 * Author: dell
 *
 * Created on July 11, 2025, 4:31 PM
 */

/* 
 * File:   packet_Frame.h
 * Author: dell
 *
 * Created on June 21, 2025, 3:33 PM
 */
#include <stdint.h>
#include <stdbool.h>
#ifndef XC_HEADER_TEMPLATE_H
#define	XC_HEADER_TEMPLATE_H

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//#include "system_config.h"  

/////////////////////////////////////////////////  Macros  /////////////////////////////////////////////////////////////
    
#define _SOF  0x01          //Start of frame
#define _EOF  0x04          //End of frame 
#define _PFV  0x56          //Packet frame version  (For identify the packet version (future use) 
#define _SYS  0x50          //System identity (Unique number))
#define _CRC1  0x02         //crc divisor
#define _CRC2  0x03         //crc redundant bits


//uint8_t DataTxBuffer[20];   // To send nrf data
uint8_t DataRxBuffer[20];   // To receive SPI buffer
uint8_t PayLoadData[13];    // To extract payload data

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
 *      Returns nothing (update on address)
 *----------------------------------------------------------------------------*/
void createDataTxFormat(uint8_t *const pv_CreateFrame ,uint8_t *pv_PayLoad, int PayloadLen);

/*-----------------------------------------------------------------------------*
 *  NAME
 *     FetchDataFromRxFrame
 *
 *  DESCRIPTION
 *     This function fetches the data from format of version_1.0  
 *     
 *  PARAMETERS
 *     pv_FetchFrame: Fetch required data from payload 
 *     PayloadData :  payload data 
 *
 *  RETURNS
 *      Returns nothing (update on address)
 *----------------------------------------------------------------------------*/
void FetchDataFromRxFrame(uint8_t *const pv_FetchFrame, uint8_t *PayLoadData);

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef	__cplusplus
}
#endif /* __cplusplus */

#endif	/* XC_HEADER_TEMPLATE_H */


