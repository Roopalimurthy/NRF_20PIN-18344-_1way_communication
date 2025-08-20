/* 
 * File:   ISR_Handlers1.h
 * Author: dell
 *
 * Created on July 9, 2025, 5:20 PM
 */

#ifndef ISR_HANDLERS_H
#define	ISR_HANDLERS_H


/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Manages all the ISR related to the IOC.
 * @Example
    PIN_MANAGER_IOC();                 
 *  */


/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Interrupt on Change Handling routine
 * @Example
    PIN_MANAGER_IOC();
 */
void PIN_MANAGER_IOC(void);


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
void IOCCF0_ISR(void);                                                          // Column 1 IOC 

/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Interrupt on Change Handler for the IOCCF1 pin functionality
 * @Example
    IOCCF1_ISR();
 */
void IOCCF1_ISR(void);                                                          // Column 2 IOC  

/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Interrupt on Change Handler for the IOCCF2 pin functionality
 * @Example
    IOCCF2_ISR();
 */
void IOCCF2_ISR(void);                                                          // Column 3 IOC

/**
 * @Param
    none
 * @Returns
    none
 * @Description
    Interrupt on Change Handler for the IOCCF5 pin functionality
 * @Example
    IOCCF5_ISR();
 */
void IOCCF5_ISR(void);                                                          // NRF IOQ 

bool get_Hexkeypad_IOCStatus(void);

bool get_NRF_IRQ_IOCStatus(void);

void key_ioc_enable(void);

void key_ioc_disable(void);


#ifdef	__cplusplus
}
#endif

#endif	/* ISR_HANDLERS_H */


