/* 
 * File:   NRF.h
 * Author: dell
 *
 * Created on June 21, 2025, 3:34 PM
 */

#ifndef NRF_H
#define	NRF_H

#ifdef	__cplusplus
extern "C" {
#endif

/*=============================================================================*
*  NrfAPI User defined  Header Files
*============================================================================*/   
#include <stdint.h>
#include <stdbool.h>
#include "mcc_generated_files/device_config.h"

    /*===============================================================*/
    //NRF IRQ 
static bool V_NRF_IRQ_IOCFlag_br = FALSE; 
//void Flushi_TX(void);
//void NRF_ClearStatus(void); //used to clear the NRF FIFO of NRF
    /*===================================================================*/
/*=============================================================================*
*  Memory Map macros
*============================================================================*/    
#define CONFIG_REG          (uint8_t)0x00
#define EN_AutoAck_REG      (uint8_t)0x01
#define EN_RXADDR_REG       (uint8_t)0x02
#define SETUP_AW_REG        (uint8_t)0x03
#define SETUP_RETR_REG      (uint8_t)0x04
#define RF_CH_REG           (uint8_t)0x05
#define RF_SETUP_REG        (uint8_t)0x06
#define STATUS_REG          (uint8_t)0x07
#define OBSERVE_TX_REG      (uint8_t)0x08
#define CD_REG              (uint8_t)0x09
#define RX_ADDR_P0_REG      (uint8_t)0x0A
#define RX_ADDR_P0_REG_WR   (uint8_t)0x2A
#define RX_ADDR_P1_REG      (uint8_t)0x0B
#define RX_ADDR_P2_REG      (uint8_t)0x0C
#define RX_ADDR_P3_REG      (uint8_t)0x0D
#define RX_ADDR_P4_REG      (uint8_t)0x0E
#define RX_ADDR_P5_REG      (uint8_t)0x0F
#define TX_ADDR_REG         (uint8_t)0x10
#define WR_TX_ADDR_REG      (uint8_t)0x30
#define RX_PW_P0_REG        (uint8_t)0x11
#define RX_PW_P1_REG        (uint8_t)0x12
#define RX_PW_P2_REG        (uint8_t)0x13
#define RX_PW_P3_REG        (uint8_t)0x14
#define RX_PW_P4_REG        (uint8_t)0x15
#define RX_PW_P5_REG        (uint8_t)0x16
#define FIFO_STATUS_REG     (uint8_t)0x17
#define DYNPD_REG           (uint8_t)0x1C
#define FEATURE_REG         (uint8_t)0x1D

/*=============================================================================*
*  Bit Mnemonics macros
*============================================================================*/  
 /*bit0, bit1*/
#define MASK_RX_DR      (uint8_t)6         
#define MASK_TX_DS      (uint8_t)5
#define MASK_MAX_RT     (uint8_t)4
#define EN_CRC          (uint8_t)3
#define CRCO            (uint8_t)2
#define PWR_UP          (uint8_t)1
#define PRIM_RX         (uint8_t)0
#define ENAA_P5         (uint8_t)5
#define ENAA_P4         (uint8_t)4
#define ENAA_P3         (uint8_t)3
#define ENAA_P2         (uint8_t)2
#define ENAA_P1         (uint8_t)1
#define ENAA_P0         (uint8_t)0
#define ERX_P5          (uint8_t)5
#define ERX_P4          (uint8_t)4
#define ERX_P3          (uint8_t)3
#define ERX_P2          (uint8_t)2
#define ERX_P1          (uint8_t)1
#define ERX_P0          (uint8_t)0
#define AW              (uint8_t)0
#define ARD             (uint8_t)4   
/*Re-TX delay of 750 us*/
#define ARC             (uint8_t)0x2A
#define PLL_LOCK        (uint8_t)4
#define RF_DR           (uint8_t)3
#define RF_PWR          (uint8_t)6
#define RX_DR           (uint8_t)6
#define TX_DS           (uint8_t)5
#define MAX_RT          (uint8_t)4
#define RX_P_NO         (uint8_t)1
#define TX_FULL         (uint8_t)0
#define PLOS_CNT        (uint8_t)4
#define ARC_CNT         (uint8_t)0
#define TX_REUSE        (uint8_t)6
#define FIFO_FULL       (uint8_t)5
#define TX_EMPTY        (uint8_t)4
#define RX_FULL         (uint8_t)1
#define RX_EMPTY        (uint8_t)0
#define DPL_P5          (uint8_t)5
#define DPL_P4          (uint8_t)4
#define DPL_P3          (uint8_t)3
#define DPL_P2          (uint8_t)2
#define DPL_P1          (uint8_t)1
#define DPL_P0          (uint8_t)0
#define EN_DPL          (uint8_t)2
#define EN_ACK_PAY      (uint8_t)1
#define EN_DYN_ACK      (uint8_t)0
#define AW5             (uint8_t)3
#define BYTES_12        (uint8_t)0x0C
#define RF_CH_DATA      (uint8_t)5
#define TX_PW_UP        (uint8_t)0x0A 
#define RX_MODE         (uint8_t)0x09
#define CLEAR_ACK_INT   (uint8_t)0x30
#define RX_PW_UP        (uint8_t)0x0B
#define RX_FIFO_READY   (uint8_t)0x40
    
/*=============================================================================*
*  Instruction Mnemonics macros
*============================================================================*/
#define R_REGISTER      (uint8_t)0x00
#define W_REGISTER      (uint8_t)0x20
#define REGISTER_MASK   (uint8_t)0x1F
#define ACTIVATE        (uint8_t)0x50
#define R_RX_PL_WID     (uint8_t)0x60
#define R_RX_PAYLOAD    (uint8_t)0x61
#define W_TX_PAYLOAD    (uint8_t)0xA0
#define W_ACK_PAYLOAD   (uint8_t)0xA8
#define FLUSH_TX        (uint8_t)0xE1
#define FLUSH_RX        (uint8_t)0xE2
#define REUSE_TX_PL     (uint8_t)0xE3
#define nop             (uint8_t)0xFF
/* Non-P omissions */
#define LNA_HCURR       (uint8_t)0
/* P model memory Map */
#define RPD             (uint8_t)0x09
/* P model bit Mnemonics */
#define RF_DR_LOW       (uint8_t)5
#define RF_DR_HIGH      (uint8_t)3
#define RF_PWR_LOW      (uint8_t)1
#define RF_PWR_HIGH     (uint8_t)2


//#define NRF24
#define nrf24_ADDR_LEN          (uint8_t)5
#define nrf24_CONFIG            ((1<<EN_CRC)|(0<<CRCO))
#define NRF24_TRANSMISSON_OK    (uint8_t)0
#define NRF24_MESSAGE_LOST      (uint8_t)1

/*=============================================================================*
*  User macros
*============================================================================*/
#define TRANSMIT            (uint8_t)'T' 
#define RECEIVE             (uint8_t)'R'
#define NRF_TXDATA_SIZE     (uint8_t)12
#define NRF_RXDATA_SIZE     (uint8_t)12
#define RX_FIFO_ADDR_LENGTH (uint8_t)5
//#define HIGH                (uint8_t)1
//#define LOW                 (uint8_t)0
   
/*=============================================================================*
*  Global Variables
*============================================================================*/
uint8_t Address[]="PQRST";
/*Tell ISR in Nrf TX or RX mode*/
uint8_t Flag_Nrf_TxRx_ISR = 'r';

/*=============================================================================*
*  User defined Function declarations  
*============================================================================*/

/*-----------------------------------------------------------------------------*
 *  NAME
 *     Nrf_TX_RX_Init
 *
 *  DESCRIPTION
 *     Configuring Nrf as either Transmitter or Receiver
 *     
 *  PARAMETERS
 *     v_NrfOpMode_u8r: If v_NrfOpMode_u8r is 'T' then Nrf is Transmitter
 *     v_NrfOpMode_u8r: If v_NrfOpMode_u8r is 'R' then Nrf is Receiver
 *
 *  RETURNS
 *      Returns nothing 
 *----------------------------------------------------------------------------*/

void Nrf_TX_RX_Init(uint8_t v_NrfOpMode_u8r);

/*-----------------------------------------------------------------------------*
 *  NAME
 *     Nrf_Command_Write
 *
 *  DESCRIPTION
 *     Writing Nrf Commands to particular registers to configure Nrf 
 *     
 *  PARAMETERS
 *     v_Address_u8r: is Address of register of Nrf in which command has to write 
 *     v_Data_u8r: Commands in to appropriate registers to configure Nrf 
 *
 *  RETURNS
 *      Returns nothing 
 *----------------------------------------------------------------------------*/

void Nrf_Command_Write( uint8_t v_Address_u8r, uint8_t v_Data_u8r);

/*-----------------------------------------------------------------------------*
 *  NAME
 *     nrf_cmd_read
 *
 *  DESCRIPTION
 *     Read Nrf Commands to particular registers to check status
 *     
 *  PARAMETERS
 *     v_Address_u8r: is Address of register of Nrf in which command has to read 
 *
 *  RETURNS
 *      v_Readvalue_u8r : status of register
 *----------------------------------------------------------------------------*/
uint8_t nrf_cmd_read( uint8_t v_Address_u8r);

/*-----------------------------------------------------------------------------*
 *  NAME
 *     Nrf_Data_Write
 *
 *  DESCRIPTION
 *     Data send to Nrf
 *     
 *  PARAMETERS
 *     Constant pointer which holds data sending to Nrf
 *
 *  RETURNS
 *      Returns nothing 
 *----------------------------------------------------------------------------*/

void Nrf_Data_Write(uint8_t *const  v_DataAddress_u8r);

/*-----------------------------------------------------------------------------*
 *  NAME
 *     nrf_Add_Data_write()
 *
 *  DESCRIPTION
 *     Data send to Nrf
 *     
 *  PARAMETERS
 *     Constant pointer which holds data sending to Nrf
 *
 *  RETURNS
 *      Returns nothing 
 *----------------------------------------------------------------------------*/
uint8_t nrf_Add_Data_write(uint8_t v_CommandReg_u8r,uint8_t *const  v_DataAddress_u8r,uint8_t v_DataSize_u8r);

/*-----------------------------------------------------------------------------*
 *  NAME
 *     Buffer_Read()
 *
 *  DESCRIPTION
 *     Data read from Nrf
 *     
 *  PARAMETERS
 *     Constant pointer which holds data sending to Nrf
 *
 *  RETURNS
 *      Returns nothing(update into global variable) 
 *----------------------------------------------------------------------------*/
bool get_NRF_IRQ_IOCStatus(void);   /*polling method for checking nRF IOC*/

/**
 * @Param
    none
 * @Returns
    none
 * @Description
    This function enables the IOC pins 
 * @Example
    IOCCF5_ISR();
 */
/*=============================================================================*
 *  Global Variable Declaration
 *============================================================================*/
//uint32_t V_COUNTER_1ms_u32r = NULL;   /*Timer increment variable for every 1 ms of IOC*/
//
///**
// * @Param
//    none
// * @Returns
//    none
// * @Description
//    This macro will enable global interrupts.
// * @Example
//    INTERRUPT_GlobalInterruptEnable();
// */
#define INTERRUPT_GlobalInterruptEnable() (INTCONbits.GIE = 1)

/**
 * @Param
    none
 * @Returns
    none
 * @Description
    This macro will disable global interrupts.
 * @Example
    INTERRUPT_GlobalInterruptDisable();
 */
#define INTERRUPT_GlobalInterruptDisable() (INTCONbits.GIE = 0)
/**
 * @Param
    none
 * @Returns
    none
 * @Description
    This macro will enable peripheral interrupts.
 * @Example
    INTERRUPT_PeripheralInterruptEnable();
 */
#define INTERRUPT_PeripheralInterruptEnable() (INTCONbits.PEIE = 1)

/**
 * @Param
    none
 * @Returns
    none
 * @Description
    This macro will disable peripheral interrupts.
 * @Example
    INTERRUPT_PeripheralInterruptDisable();
 */
#define INTERRUPT_PeripheralInterruptDisable() (INTCONbits.PEIE = 0)


/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Interrupt on Change Handler for the IOCCF0 pin functionality
 * @Example
    IOCCF0_ISR();
 */


void  Buffer_Read(uint8_t *const v_ReadAddress_u8r, uint8_t v_ByteSize_u8r );

//void Flush_Rx_Fifo(void);
//void Flush_Tx_Fifo(void);


//uint8_t nrf_reg_write(uint8_t *const v_DataAddress_u8r,uint8_t v_DataSize_u8r);

//void reset_buffer();
//unsigned char writeSPIByte(unsigned char data);

//#define SPI_RX_IN_PROGRESS (uint8_t)0x0

// Defines

//#if(PIC16F18856 == ENABLE)
//
//#endif

//#define led123 PORTCbits.RC4 
//#define IRQ_Pin LATCbits.LATC5


     //Customize Flag, if required then use it.
                                // Used at Receiver ISR customize code

#ifdef	__cplusplus
}
#endif

#endif	/* NRF_H */



