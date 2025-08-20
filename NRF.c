/*
 * File:   NRF.c
 * Author: dell
 *
 * Created on June 21, 2025, 3:26 PM
 */


/*=============================================================================*
 *  BSW User defined Header Files
 *============================================================================*/
#include "NRF.h"
#include "mcc_generated_files/spi1.h"
#include "mcc_generated_files/mcc.h"
#define MAX_TRANSMISSIONS 10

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

void Nrf_Command_Write( uint8_t v_Address_u8r, uint8_t v_Data_u8r)
{    
    /*SPI SPI_CSN pin has to toggle every time to write Into it*/
    SPI_CSN = LOW;
    /*Writing Register address of Nrf*/
    Spi_Byte_Write(W_REGISTER|v_Address_u8r);
    /*Writing Command into above Registers Address*/
    Spi_Byte_Write(v_Data_u8r); 
   /*SPI SPI_CSN pin has to toggle every time to write Into it*/
    SPI_CSN = HIGH;    
}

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
uint8_t nrf_cmd_read( uint8_t v_Address_u8r)
{
    uint8_t v_Readvalue_u8r;
    SPI_CSN = LOW;
    Spi_Byte_Write(R_REGISTER|v_Address_u8r); 
    v_Readvalue_u8r=Spi_Byte_Read(); 
    SPI_CSN = HIGH;
    return v_Readvalue_u8r;
    
}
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

void Nrf_TX_RX_Init(uint8_t v_NrfOpMode_u8r)
{
    uint8_t v_Status_u8r;
    #if(PIC16LF18344 == ENABLE)
        NRF_POWER = ENABLE;
    #endif
    /*SPI Chip Selection*/
    SPI_CE = LOW; // puts the module in standby mode, which is required before you configure or write to it.
    __delay_ms(1); //A short delay to allow the CE pin state to take effect.
    /*SPI SPI_CSN pin has to toggle every time to write Into it*/
    SPI_CSN = HIGH; //SPI communication is end
    __delay_ms(10);  
    /*Pass weather Nrf has to goto TX mode or RX mode*/
    switch(v_NrfOpMode_u8r)
    {
        case 'T':                                                       
        {
            Flag_Nrf_TxRx_ISR = 't';                                       
            Nrf_Command_Write(CONFIG_REG,TX_PW_UP);   
            #if(DEBUG == ENABLE)
                //v_Status_u8r=nrf_cmd_read(CONFIG_REG); // 00 - 0A 
            #endif
            /*Auto ACK handling*/
            Nrf_Command_Write(SETUP_RETR_REG,ARC);
            #if(DEBUG == ENABLE)
                // v_Status_u8r = nrf_cmd_read(SETUP_RETR_REG); // 04 - 00
            #endif
            //PQRST pairing address is sent using the function
            nrf_Add_Data_write(WR_TX_ADDR_REG,Address,RX_FIFO_ADDR_LENGTH);        
        }; break;

//        case 'R':
//        {
//            /*PRX, CRC enabled,XXX unmasked interrupts */
//            /*From RX, ISR receive mode block*/
//            Flag_Nrf_TxRx_ISR = 'r';  
//            /*Nrf goto Receive mode*/
//            Nrf_Command_Write(CONFIG_REG,RX_MODE);
//            #if(DEBUG == ENABLE)
//                v_Status_u8r=nrf_cmd_read(CONFIG_REG); // 00 - 09 
//            #endif
//            // Status register 
//            Nrf_Command_Write(STATUS_REG ,CLEAR_ACK_INT);  // Data send TX FIFO  interrupt clear
//            #if(DEBUG == ENABLE)
//                v_Status_u8r = nrf_cmd_read(STATUS_REG); // 07 - 30
//            #endif
//            Nrf_Command_Write(CONFIG_REG ,RX_PW_UP); 
//            #if(DEBUG == ENABLE)
//                v_Status_u8r = nrf_cmd_read(RF_CH_REG); // 00 - 0B
//            #endif
//            nrf_Add_Data_write(RX_ADDR_P0_REG_WR,Address,RX_FIFO_ADDR_LENGTH);
//        }; break;
    }
    
    /*Disable auto-ACK for all channels (ENAA_P0=0)*/
    Nrf_Command_Write(EN_AutoAck_REG,ENAA_P0);
    #if(DEBUG == ENABLE)
        v_Status_u8r = nrf_cmd_read(EN_AutoAck_REG); // 01 - 00   
    #endif
    /*Address width = 5 bytes (Set up Address of Pipes, 5 Bytes)*/
    Nrf_Command_Write(SETUP_AW_REG,AW5); 
    #if(DEBUG == ENABLE)
        v_Status_u8r = nrf_cmd_read(SETUP_AW_REG); // 03 - 03 
    #endif
    /*-6 dB RF power (data rate = 1MB)*/
    Nrf_Command_Write(RF_SETUP_REG ,RF_PWR );
    #if(DEBUG ==ENABLE)
        v_Status_u8r = nrf_cmd_read(RF_SETUP_REG); // 06 - 06 
    #endif
    /*12 byte payload (data pipe 0)*/
    Nrf_Command_Write(RX_PW_P0_REG,BYTES_12);
    #if(DEBUG == ENABLE)
        v_Status_u8r = nrf_cmd_read(RX_PW_P0_REG); // 11 - 0C
    #endif
    /*XXX changed to channel 5*/
    Nrf_Command_Write(RF_CH_REG ,RF_CH_DATA); 
    #if(DEBUG == ENABLE)
        v_Status_u8r = nrf_cmd_read(RF_CH_REG); // 05 - 05
    #endif   
    SPI_CE = HIGH;     
}    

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

void Nrf_Data_Write(uint8_t *const  v_DataAddress_u8r)
{   
    /*Set Nrf as TX mode*/
    Nrf_TX_RX_Init(TRANSMIT);
    /*Write 12-bit Data to Nrf*/
    nrf_Add_Data_write(W_TX_PAYLOAD,v_DataAddress_u8r,NRF_TXDATA_SIZE);
    /*Clearing Interrupt pin after Transmission*/
    get_NRF_IRQ_IOCStatus();
    /*RX should go to Receive mode*/
#if(PIC16F18856 == ENABLE)  
	Nrf_TX_RX_Init(RECEIVE);
#endif
}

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
uint8_t nrf_Add_Data_write(uint8_t v_CommandReg_u8r,uint8_t *const v_DataAddress_u8r,uint8_t v_DataSize_u8r)
{
    uint8_t v_loopCount_u8r;
    /*CSN pin pull to Low for enable SPI communication*/
    SPI_CSN = LOW;
    /*CMD write to Tx for 1 - 32 Bytes*/
    Spi_Byte_Write(v_CommandReg_u8r);
    /////////////////////////////////////////////////////////////////////////////////////////////////
    for(v_loopCount_u8r=0; v_loopCount_u8r< v_DataSize_u8r; v_loopCount_u8r++)
    {
        if((v_DataAddress_u8r[v_loopCount_u8r]== '\0')&&(v_loopCount_u8r != v_DataSize_u8r))
        {
            return FALSE;
        }
        /*Write one char byte to transmission*/
        Spi_Byte_Write(v_DataAddress_u8r[v_loopCount_u8r]);
    }

    if(v_CommandReg_u8r == W_TX_PAYLOAD)
    {
        SPI_CSN = HIGH;
        SPI_CE = HIGH;
        __delay_ms(1);
        SPI_CE = LOW;
    }
    else
    {
        SPI_CSN = HIGH;
    }
    return TRUE;      
}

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
 *-----------------------------------------------
 * -----------------------------*/
 void Buffer_Read(uint8_t *const v_ReadAddress_u8r, uint8_t v_ByteSize_u8r )
 {
     uint16_t v_LoopCount_u8r, v_Status_u8r;
     /*CSN pull low to enable communication*/
     SPI_CSN = LOW;
     /*CMD write to request data*/
      Spi_Byte_Write(R_RX_PAYLOAD);                                                                                   //R_RX_PAYLOAD
    __delay_us(4);                                                                                                    //us means 4 microseconds or ms means millisecond
    for(v_LoopCount_u8r=0; v_LoopCount_u8r < v_ByteSize_u8r; v_LoopCount_u8r++)                                      // Repeat the count from 0th to N th size.
    { 
        v_ReadAddress_u8r[v_LoopCount_u8r]= Spi_Byte_Read();
    } 
    v_ReadAddress_u8r[v_LoopCount_u8r]='\0';
    
     __delay_us(20);
     /*End of communication line*/
      SPI_CSN = HIGH;
    __delay_ms(1);
    
    
     Nrf_Command_Write(STATUS_REG ,RX_FIFO_READY); 
#if(DEBUG == ENABLE)
    v_Status_u8r = nrf_cmd_read(STATUS_REG); // 00 - 0B
#endif
   
   
 }
 
 //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Roopa
uint8_t nrf_reg_write(uint8_t *const v_DataAddress_u8r,uint8_t v_DataSize_u8r)
{ 
    uint8_t v_loopCount_u8r;

    for(v_loopCount_u8r=0; v_loopCount_u8r< v_DataSize_u8r; v_loopCount_u8r++)
    {
        if((v_DataAddress_u8r[v_loopCount_u8r]== '\0')&&(v_loopCount_u8r != v_DataSize_u8r))
        {
            return false;
        }
        Spi_Byte_Write(v_DataAddress_u8r[v_loopCount_u8r]);
    }
    return true;

}
 
/*-----------------------------------------------------------------------------*
 *  NAME
 *     Spi_Byte_Write()
 *
 *  DESCRIPTION
 *     write Data to SPI 
 *     
 *  PARAMETERS
 *     writing data to Nrf register
 *
 *  RETURNS
 *      Returns nothing void
 *-----------------------------------------------
 * -----------------------------*/
void Spi_Byte_Write(uint8_t v_SpiDataWrite_u8r)
{
    SPI1_ExchangeByte(v_SpiDataWrite_u8r);
}


void sprint(char *txData)
{
    while(*txData != '\0')
    {
        EUSART_Write(*txData);                                                  
        txData++;
    }
}
