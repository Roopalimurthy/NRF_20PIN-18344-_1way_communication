/**
  @Generated PIC10 / PIC12 / PIC16 / PIC18 MCUs Header File

  @Company:
    Microchip Technology Inc.

  @File Name:
    mcc.h

  @Summary:
    This is the mcc.h file generated using PIC10 / PIC12 / PIC16 / PIC18 MCUs

  @Description:
    This header file provides implementations for driver APIs for all modules selected in the GUI.
    Generation Information :
        Product Revision  :  PIC10 / PIC12 / PIC16 / PIC18 MCUs - 1.81.8
        Device            :  PIC16LF18344
        Driver Version    :  2.00
    The generated drivers are tested against the following:
        Compiler          :  XC8 2.36 and above or later
        MPLAB             :  MPLAB X 6.00
*/

/*
    (c) 2018 Microchip Technology Inc. and its subsidiaries. 
    
    Subject to your compliance with these terms, you may use Microchip software and any 
    derivatives exclusively with Microchip products. It is your responsibility to comply with third party 
    license terms applicable to your use of third party software (including open source software) that 
    may accompany Microchip software.
    
    THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS". NO WARRANTIES, WHETHER 
    EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY 
    IMPLIED WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS 
    FOR A PARTICULAR PURPOSE.
    
    IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
    WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP 
    HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO 
    THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL 
    CLAIMS IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT 
    OF FEES, IF ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS 
    SOFTWARE.
*/

#ifndef MCC_H
#define	MCC_H
#include <xc.h>
#include "device_config.h"
#include "pin_manager.h"
#include <stdint.h>
#include <stdbool.h>
#include <conio.h>
#include "interrupt_manager.h"
#include "spi1.h"



/*=============================================================================*
 *  NRF MODULE PIN Macros
 *============================================================================*/
#define SPI_CE      LATCbits.LATC7 //set port as output
#define SPI_CSN     LATCbits.LATC6 //set port as output
#define SCK_Pin     LATBbits.LATB4 //set port as output
#define MISO_Pin    PORTBbits.RB6  //set port as input
#define MOSI_Pin    LATBbits.LATB5 //set port as output
#define IRQ_Pin     PORTCbits.RC5

#define NRF_POWER   LATBbits.LATB7 //For TX NRF VCC pin

/*=============================================================================*
 *  Macros
 *============================================================================*/
#define PAYLOAD_SIZE (uint8_t)12
#define FRAME_SIZE   (uint8_t)20
#define KEY_SIZE     (uint8_t)13
#define DELAY_500MS  (uint16_t)500    //keypad scanning debounce delay
/*=============================================================================*
 *  Global variable declaration
 *============================================================================*/
uint8_t Data[] = "12345678VVVV";    // data to be transmitted
uint8_t V_Decode_Data_u8r;          // decode char data from keypad
uint8_t SPI_DATA[PAYLOAD_SIZE];     // receive spi data
uint8_t V_NVM_Key[KEY_SIZE];        // read/write 12 byte of data from/to EEPROM

uint8_t DataTxBuffer[FRAME_SIZE];   // To send nrf data
uint8_t DataRxBuffer[FRAME_SIZE];   // To receive SPI buffer
uint8_t PayLoadKey[KEY_SIZE];       // To extract payload key from universal remote
uint8_t dataFragment1[PAYLOAD_SIZE];// Universal key frame occupies 19 bytes, then we send 24 bytes in fragments 
uint8_t dataFragment2[PAYLOAD_SIZE] = "123456789VVV"; // In 2nd fragment, 5 bytes are dummy data at end of frame 
uint32_t V_Reprogram_Status_32r=DISABLE;



/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Initializes the device to the default states configured in the
 *                  MCC GUI
 * @Example
    SYSTEM_Initialize(void);
 */
void SYSTEM_Initialize(void);

/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Initializes the oscillator to the default states configured in the
 *                  MCC GUI
 * @Example
    OSCILLATOR_Initialize(void);
 */
void OSCILLATOR_Initialize(void);
/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Initializes the WDT module to the default states configured in the
 *                  MCC GUI
 * @Example
    WDT_Initialize(void);
 */
void WDT_Initialize(void);
/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Initializes the PMD module to the default states configured in the
 *                  MCC GUI
 * @Example
    PMD_Initialize(void);
 */
void PMD_Initialize(void);

#endif	/* MCC_H */
/**
 End of File
*/