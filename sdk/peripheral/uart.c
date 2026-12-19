/****************************************************************************
 *   $Id:: uart.c 2020-06-03 19:47:02
 *   Project: Gecko uart driver
 *
 *   Description:
 *     This file contains uart code example,
****************************************************************************/
//#include "gecko1108.h"			/* Gecko Peripheral Registers */
//it's different to ordinary uart interface. pay attention to 5V IO for data exchange@ACTION.
//LEFT			UART0
//MIDDLE		UART1
//RIGHT 		UART2
//port 1,uart1;2,uart2
//16B FIFO
//single line,first transmit mode and then switch to receive mode
//baud rate:9600bps or lower than 9600bps
//set it as 5V GPIO port
/**************************************************************************************/
//5V GPIO
//VOUT(5V)/UART_TX_RX/GPIO
//uart default receive mode, because most of time,it is standby for receiving,
//user should switch to transmit mode when need to send command.
//
/**************************************************************************************/

#include "platform_config.h"
#include "hci.h"
#include <stdarg.h>
#include <stdio.h>
#include "string.h"
#include "bsr1901.h"
#include "uart.h"

#include "dma.h"



/*---------------------------------------------------------------------------------------------------------*/
/* Global variables                                                                                        */
/*---------------------------------------------------------------------------------------------------------*/
volatile uint8 comRXbuf[RXBUFSIZE];
bt_uart_ptr  *bt_tws_uart;



extern void NVIC_EnableIRQ(IRQn_Type IRQn);
extern void NVIC_DisableIRQ(IRQn_Type IRQn);





void uart_delay_us(uint32 units_of_u_secs)
{
	//volatile uint32 ii=0;
	//for(ii=0;ii<units_of_u_secs;ii++)
	while(units_of_u_secs--)
	{
		//ii++;
	}
	
	//ii=0;
	
}






void gecko_uart0_init(uint16 uart_setting)
{
		Gecko_Uart_Shutdown();
		Gecko_Uart_Restart();
		HWreg_UART_0_SET_REG(GECKO_UART_LCR, uart_setting|GECKO_LCR_8DIV);				
		//uint32 trx_fifo_trigger_length;
		HWreg_UART_0_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(1)|UART_RX_FIFO_TRIGGER(1));	
	
		//HWreg_UART_0_SET_REG(GECKO_UART_MCR, 0x00);    /* close auto baudrate detect module*/
	
	  //Gecko_Set_BaudRate(1,115200);
	  //HAL_UART_0
	  Gecko_Set_BaudRate(HAL_UART_0,115200);
	
	
}


void gecko_uart1_init(uint16 uart_setting)
{
		//Gecko_Uart_Shutdown();
	   HWreg_UART_1_SET_REG(GECKO_UART_IER,0); 
	
		//Gecko_Uart_Restart();
	  HWreg_UART_1_SET_REG(GECKO_UART_IER,1);
	
		HWreg_UART_1_SET_REG(GECKO_UART_LCR, uart_setting|GECKO_LCR_8DIV);				
		//uint32 trx_fifo_trigger_length;
		HWreg_UART_1_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(1)|UART_RX_FIFO_TRIGGER(1));	
	
		//HWreg_UART_1_SET_REG(GECKO_UART_MCR, 0x00);    /* close auto baudrate detect module*/
	
	  //Gecko_Set_BaudRate(HAL_UART_1,115200);
	  //HAL_UART_1
	  Gecko_Set_BaudRate(HAL_UART_1,115200);
}


void gecko_uart2_init(uint16 uart_setting)
{
		//Gecko_Uart_Shutdown();
	   HWreg_UART_2_SET_REG(GECKO_UART_IER,0); 
	
		//Gecko_Uart_Restart();
	  HWreg_UART_2_SET_REG(GECKO_UART_IER,1);
	
		HWreg_UART_2_SET_REG(GECKO_UART_LCR, uart_setting|GECKO_LCR_8DIV);				
		//uint32 trx_fifo_trigger_length;
		HWreg_UART_2_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(1)|UART_RX_FIFO_TRIGGER(1));	
	
		//HWreg_UART_2_SET_REG(GECKO_UART_MCR, 0x00);    /* close auto baudrate detect module*/
	
	  //Gecko_Set_BaudRate(2,115200);
	  //HAL_UART_2
	  Gecko_Set_BaudRate(HAL_UART_2,115200);
}


void Uart_16550_Initialise(HAL_UART_ID_T id,uint32 baud_rate, uint16 uart_setting)
{
	
		//uint16 baud_divisor;
	  //uint8 _fifo_ctrl;
	
	
    /*
     * Clear the fptr in case an MSR interrupt happens before the upper layer
     * has initialised the pointer via a call to Tx_Block. We can validly
     * check against NULL.
     */
    uint8 mcr_value;
	
	
	 	if(id==HAL_UART_0)
		{
				Gecko_Uart_Shutdown();
				Gecko_Uart_Restart();
				//hcit_chimera_16550_tx_fptr = 0x0;

#if 0
				/* Initial UART Buffer Manager */
				bt_tws_uart->st = (uint8_t *) comRXbuf;
				bt_tws_uart->in = bt_tws_uart->st;
				bt_tws_uart->out = bt_tws_uart->st;
				bt_tws_uart->end = bt_tws_uart->st + RXBUFSIZE - 1;
#endif
				HWreg_UART_0_SET_REG(GECKO_UART_IER,0);             /* Disable 16550 Interrupts */

				/*
				 * An awkward implementation of UARTs on the Chimera board
				 * means that the NCO (Numerically Controlled Oscillator) used
				 * to generate the baud rate, is shared between both UARTs.
				 * To properly program the chosen UART, the DLAB for UART1 (the
				 * first UART, often incorrectly referred to as UART0) must first
				 * be set to access the DLM. To access the DLL, the DLAB for the _chosen_
				 * UART must also be set.
				 */

				//sys_hcit_uart_info.uart_setting = (XR7_LCR_8BITS | XR7_LCR_1STOP);
				HWreg_UART_0_SET_REG(GECKO_UART_LCR, uart_setting|GECKO_LCR_8DIV);
				
				
				//uint32 trx_fifo_trigger_length;
				HWreg_UART_0_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(1)|UART_RX_FIFO_TRIGGER(1));
				
				
				mcr_value = HWreg_UART_0_GET_REG(GECKO_UART_MCR);
				HWreg_UART_0_SET_REG(GECKO_UART_MCR, 0x00);    /* close auto baudrate detect module*/
				//#define XR7_MCR_PLSEL               0x100    /* 1:48M   0:24M */		
				HWreg_UART_0_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL);  /*set UART clk  48MHz*/
				HWreg_UART_0_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL|XR7_MCR_RTS); /* set RTS to 1*/
				if(mcr_value & 0x20)
						HWreg_UART_0_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL|XR7_MCR_RTS|XR7_MCR_AFCE); /* set RTS to 1*/

				//HCIT_Chimera_16550_Set_BaudRate(baud_rate);
				Gecko_Set_BaudRate(id,baud_rate);
				/* Set UARTs int mask */
				HWreg_UART_0_SET_REG(GECKO_UART_IER, GECKO_IER_ERBFI );
				/*
				 * Interrupts enabled above:
				 * Received Data available
				 * Receiver line status interrupt
				 * Modem Status interrupt
				 */
				

#if 0				
				/******* configure the UART NVIC ********************************/
				hal_nvic_clear_pending_irq(UART0_IRQn);
				hal_nvic_set_priority(UART0_IRQn, 0);
				hal_nvic_enable_irq(UART0_IRQn);						
#endif	
				return;
	  }
		else if(id==HAL_UART_1) //AHB_UART1 ---> New UART --->2022-09-04
		{
			
		    #if 0
			  HWreg_UART_1_SET_REG(GECKO_UART_IER,0);   /* Disable 16550 Interrupts */
			
				HWreg_UART_1_SET_REG(GECKO_UART_IER,1);	  /* Enable 16550 Interrupts */
			
			  HWreg_UART_1_SET_REG(GECKO_UART_IER,0);   /* Disable 16550 Interrupts */


				/*
				 * An awkward implementation of UARTs on the Chimera board
				 * means that the NCO (Numerically Controlled Oscillator) used
				 * to generate the baud rate, is shared between both UARTs.
				 * To properly program the chosen UART, the DLAB for UART1 (the
				 * first UART, often incorrectly referred to as UART0) must first
				 * be set to access the DLM. To access the DLL, the DLAB for the _chosen_
				 * UART must also be set.
				 */
			
					/* Set the baud rate */
					
					switch (baud_rate)
					{
							case 1200:
									baud_divisor = 0x2F55;
									break;

							case 9600:
									baud_divisor = 0x2F88;
									break;

							case 38400:
									baud_divisor = 0x2FCC;
									break;

							case 57600:
									baud_divisor = 0x2FDD;
									break;

							case 115200:
									baud_divisor = 0x2FEE;
									break;    
					}			


				/* Enable access to DLM (common) using UART 1 */
				HWreg_UART_1_SET_REG(GECKO_UART_LCR, HWreg_UART_1_GET_REG(GECKO_UART_LCR) | GECKO_LCR_DLAB );
				
				/* Program MSB of baud rate divisor */				
				HWreg_UART_1_SET_REG(XR7_COMMON_DLM, baud_divisor >> 8);

	      HWreg_UART_1_SET_REG(XR7_COMMON_LCR, HWreg_UART_1_GET_REG(XR7_COMMON_LCR) & ~GECKO_LCR_DLAB );
    



				/* Enable access to DLL of chosen UART */		 
				HWreg_UART_1_SET_REG(GECKO_UART_LCR, GECKO_LCR_DLAB);

				/* Program the LSB of baud rate */
				HWreg_UART_1_SET_REG(XR7_HCIT_DLL, baud_divisor & 0xFF);

				/* Set the word length select bits to 1,1 = 8 bits , 1 stop bit, no parity and clear DLAB */
				HWreg_UART_1_SET_REG(GECKO_UART_LCR, GECKO_LCR_8DIV | GECKO_LCR_1STOP );

					
				//sys_hcit_uart_info.uart_setting = (XR7_LCR_8BITS | XR7_LCR_1STOP);
				HWreg_UART_1_SET_REG(GECKO_UART_LCR, uart_setting|GECKO_LCR_8DIV);





				/* Interrupt & FIFO section */				
				/* Enable fifo */
				_fifo_ctrl = XR7_FCR_ENABLE;
				
				
				/* Clear transmit and receive fifos */				
				_fifo_ctrl |= XR7_FCR_TX_FIFO_RESET;
				_fifo_ctrl |= XR7_FCR_RX_FIFO_RESET;

				/*
				 * The following figures relate to the UART with the 16 byte
				 * FIFO (UART1). In the case of UART2 or UART3, these numbers
				 * are wired to the FIFO locations of 1 2 3 and 4.
				 */
				#if HCI_CHIMERA_16550_RECV_FIFO_TRIGGER ==   14

						_fifo_ctrl |= XR7_FCR_RECV_TRIGL_14;
						_fifo_ctrl |= XR7_FCR_RECV_TRIGM_14;
				#endif

				HWreg_UART_1_SET_REG(GECKO_UART_FCR,_fifo_ctrl);

				/* Set UARTs int mask */
				HWreg_UART_1_SET_REG(GECKO_UART_IER, GECKO_IER_ERBFI | GECKO_IER_ELSI);
	



#if 0
				//uint32 trx_fifo_trigger_length;
				HWreg_UART_1_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(1)|UART_RX_FIFO_TRIGGER(1));			
			
			

				mcr_value = HWreg_UART_1_GET_REG(GECKO_UART_MCR);
				HWreg_UART_1_SET_REG(GECKO_UART_MCR, 0x00);    /* close auto baudrate detect module*/
				//#define XR7_MCR_PLSEL               0x100    /* 1:48M   0:24M */		
				HWreg_UART_1_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL);  /*set UART clk  48MHz*/
				HWreg_UART_1_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL|XR7_MCR_RTS); /* set RTS to 1*/
				if(mcr_value & 0x20)
						HWreg_UART_1_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL|XR7_MCR_RTS|XR7_MCR_AFCE); /* set RTS to 1*/

				
				
				//HCIT_Chimera_16550_Set_BaudRate(baud_rate);
				Gecko_Set_BaudRate(id,baud_rate);
				
		
				/* Set UARTs int mask */
				HWreg_UART_1_SET_REG(GECKO_UART_IER, GECKO_IER_ERBFI );
#endif
        #endif
				
			  HWreg_UART_1_SET_REG(GECKO_UART_IER,0);   /* Disable 16550 Interrupts */
			
				HWreg_UART_1_SET_REG(GECKO_UART_IER,1);	  /* Enable 16550 Interrupts */
			
			  HWreg_UART_1_SET_REG(GECKO_UART_IER,0);     /* Disable 16550 Interrupts */
			
				//sys_hcit_uart_info.uart_setting = (XR7_LCR_8BITS | XR7_LCR_1STOP);
				HWreg_UART_1_SET_REG(GECKO_UART_LCR, uart_setting|GECKO_LCR_8DIV);

			
				//uint32 trx_fifo_trigger_length;
				HWreg_UART_1_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(1)|UART_RX_FIFO_TRIGGER(1));			
			
			

				mcr_value = HWreg_UART_1_GET_REG(GECKO_UART_MCR);
				HWreg_UART_1_SET_REG(GECKO_UART_MCR, 0x00);    /* close auto baudrate detect module*/
				//#define XR7_MCR_PLSEL               0x100    /* 1:48M   0:24M */		
				HWreg_UART_1_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL);  /*set UART clk  48MHz*/
				HWreg_UART_1_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL|XR7_MCR_RTS); /* set RTS to 1*/
				if(mcr_value & 0x20)
						HWreg_UART_1_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL|XR7_MCR_RTS|XR7_MCR_AFCE); /* set RTS to 1*/

				
				
				//HCIT_Chimera_16550_Set_BaudRate(baud_rate);
				Gecko_Set_BaudRate(id,baud_rate);
				
		
				/* Set UARTs int mask */
				HWreg_UART_1_SET_REG(GECKO_UART_IER, GECKO_IER_ERBFI );

#if 0				
				
				/******* configure the UART NVIC ********************************/
				hal_nvic_clear_pending_irq(UART1_IRQn);
				hal_nvic_set_priority(UART1_IRQn, 0);
				hal_nvic_enable_irq(UART1_IRQn);						
#endif			
		}		
		else if(id==HAL_UART_2)
		{
			  HWreg_UART_2_SET_REG(GECKO_UART_IER,0);   /* Disable 16550 Interrupts */
			
				HWreg_UART_2_SET_REG(GECKO_UART_IER,1);	  /* Enable 16550 Interrupts */
			
			  HWreg_UART_2_SET_REG(GECKO_UART_IER,0);     /* Disable 16550 Interrupts */
			
				//sys_hcit_uart_info.uart_setting = (XR7_LCR_8BITS | XR7_LCR_1STOP);
				HWreg_UART_2_SET_REG(GECKO_UART_LCR, uart_setting|GECKO_LCR_8DIV);

			
				//uint32 trx_fifo_trigger_length;
				HWreg_UART_2_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(1)|UART_RX_FIFO_TRIGGER(1));			
			
			

				mcr_value = HWreg_UART_2_GET_REG(GECKO_UART_MCR);
				HWreg_UART_2_SET_REG(GECKO_UART_MCR, 0x00);    /* close auto baudrate detect module*/
				//#define XR7_MCR_PLSEL               0x100    /* 1:48M   0:24M */		
				HWreg_UART_2_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL);  /*set UART clk  48MHz*/
				HWreg_UART_2_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL|XR7_MCR_RTS); /* set RTS to 1*/
				if(mcr_value & 0x20)
						HWreg_UART_2_SET_REG(GECKO_UART_MCR, XR7_MCR_PLSEL|XR7_MCR_RTS|XR7_MCR_AFCE); /* set RTS to 1*/

				
				
				//HCIT_Chimera_16550_Set_BaudRate(baud_rate);
				Gecko_Set_BaudRate(id,baud_rate);
				
		
				/* Set UARTs int mask */
				HWreg_UART_2_SET_REG(GECKO_UART_IER, GECKO_IER_ERBFI );

#if 0				
				
				/******* configure the UART NVIC ********************************/
				hal_nvic_clear_pending_irq(UART2_IRQn);
				hal_nvic_set_priority(UART2_IRQn, 0);
				hal_nvic_enable_irq(UART2_IRQn);						
#endif			
		}
		
}





/*------------------------------------------------------------------------------
 * UART register helpers
 *------------------------------------------------------------------------------*/
static volatile uint32 *uart_reg_base(HAL_UART_ID_T id)
{
    if (id == HAL_UART_0) return (volatile uint32 *)GECKO_AHB_UART_0_BASE;
    if (id == HAL_UART_1) return (volatile uint32 *)GECKO_AHB_UART_1_BASE;
    if (id == HAL_UART_2) return (volatile uint32 *)GECKO_AHB_UART_2_BASE;
    return (volatile uint32 *)0;
}

/*
 * Program the baud-rate divisor.
 *   divisor : integer part (DLL/DLH); one bclk = divisor sclk periods
 *   adjust  : fractional trim written to DL2 (divsr_adjust)
 * LCR is left with DLAB cleared.
 */
static void uart_program_divisor(volatile uint32 *base, uint32 divisor, uint8 adjust)
{
    uint32 lcr = base[GECKO_UART_LCR / 4];

    base[GECKO_UART_LCR / 4] = lcr | GECKO_LCR_DLAB;    /* DLAB = 1 */
    base[XR7_HCIT_DLL / 4]   = divisor & 0xFF;          /* DLL */
    base[XR7_HCIT_DLH / 4]   = (divisor >> 8) & 0xFF;   /* DLH */
    base[XR7_HCIT_DL2 / 4]   = adjust;                  /* fractional trim */
    base[GECKO_UART_LCR / 4] = lcr & ~GECKO_LCR_DLAB;   /* DLAB = 0 */
}

#if 1

/* Enable/disable the hardware auto-baudrate detector (MCR bit7). */
void Gecko_Uart_Set_AutoBaudRate_Enable(HAL_UART_ID_T id, BOOL enable)
{
    volatile uint32 *base = uart_reg_base(id);

    if (base == 0)
        return;

    if (enable)
        base[GECKO_UART_MCR / 4] |=  XR7_MCR_AUTODETECTBAUDRATE;
    else
        base[GECKO_UART_MCR / 4] &= ~XR7_MCR_AUTODETECTBAUDRATE;
}

#else

void Gecko_Uart_Set_AutoBaudRate_Enable(BOOL enable)
{
    if(enable)
    {
        HWreg_UART_0_SET_REG(GECKO_UART_MCR, HWreg_UART_0_GET_REG(GECKO_UART_MCR) | XR7_MCR_AUTODETECTBAUDRATE);
    }
    else
    {
        HWreg_UART_0_SET_REG(GECKO_UART_MCR, HWreg_UART_0_GET_REG(GECKO_UART_MCR) & ~XR7_MCR_AUTODETECTBAUDRATE);
    }
}
#endif



/*
 * Configure the detection window from the expected baud-rate range.
 *
 * The detector accepts a start bit whose measured width (in sclk cycles)
 * satisfies:   7 <= count <= 4*div_real + 3
 * where count = sclk_freq / baud and, with clk_p = 0,
 *       dl_slow[15:1] = div_real  ->  dl_slow = div_real << 1
 *
 * Call this before Gecko_Uart_AutoBaudRate_Detect() when the probe rate is
 * outside the default window (0x20 -> div_real = 16, roughly 0.75..7 Mbaud
 * for a 50 MHz sclk).
 */
void Gecko_Uart_Set_AutoBaudRate_Window(HAL_UART_ID_T id, uint32 min_baud, uint32 max_baud)
{
    volatile uint32 *base = uart_reg_base(id);
    uint32 sclk_freq = UART_AUTOBAUD_SCLK_HZ;
    uint32 count_max;
    uint32 div_real;
    uint32 dl_val;

    if (base == 0 || min_baud == 0 || max_baud == 0 || max_baud < min_baud)
        return;

    count_max = sclk_freq / min_baud;      /* widest start bit to accept */
    div_real  = (count_max + 3) / 4;       /* count <= 4*div_real + 3 */
    if (div_real < 4)
        div_real = 4;
    if (div_real > 0x7FFF)
        div_real = 0x7FFF;

    dl_val = div_real << 1;                /* clk_p = 0 */

    base[GECKO_UART_DL_SLOW / 4]  = dl_val;
    base[GECKO_UART_DL_FAST / 4]  = dl_val;
    base[GECKO_UART_DL_FAST2 / 4] = dl_val;
}



/*==============================================================================
 * Auto-baudrate Detection
 *==============================================================================
 * Flow:
 *   1. 8N1 + 8x oversampling, DLL = 2 so bclk runs during detection.
 *   2. Program the detection window (dl_slow/dl_fast/dl_fast2).
 *   3. Flush FIFOs so probe bytes do not leak into the data path.
 *   4. Enable auto_det (MCR bit7), loopback OFF.
 *   5. Wait until DET_2ND (count_real is valid at DET_2ND).
 *   6. Read count_real BEFORE disabling auto_det: clr_det clears it.
 *   7. Disable auto_det.
 *   8. Restore normal mode: divisor = count_real / 8 (8x oversampling),
 *      fractional part trimmed through DL2.
 *
 * Notes:
 *   - count_real is measured in sclk cycles, so the divisor is independent
 *     of the actual sclk frequency; UART_AUTOBAUD_SCLK_HZ is only used to
 *     report the detected baud rate.
 *   - Probe bytes should contain several falling edges (0x55 / 0xFF).
 *============================================================================*/
uint32 Gecko_Uart_AutoBaudRate_Detect(HAL_UART_ID_T id, uint32 *detected_baud_rate)
{
    volatile uint32 *base = uart_reg_base(id);
    uint32 det;
    uint32 det_stat;
    uint32 count_real;
    uint32 divisor;
    uint32 rem;
    uint32 adjust;
    uint32 timeout = UART_AUTOBAUD_TIMEOUT;

    if (base == 0 || detected_baud_rate == 0)
        return 0xE;// return error here

    *detected_baud_rate = 0;

    /* Step 1: keep 8N1/8x, clear DLAB, load DLL = 2 for detection bclk */
    base[GECKO_UART_LCR / 4] = (base[GECKO_UART_LCR / 4] & ~GECKO_LCR_DLAB)
                               | GECKO_LCR_8DIV;
    uart_program_divisor(base, UART_AUTOBAUD_DLL_VALUE, 0);

    /* Step 2: detection window */
    base[GECKO_UART_DL_SLOW / 4]  = UART_AUTOBAUD_DL_SLOW_VALUE;
    base[GECKO_UART_DL_FAST / 4]  = UART_AUTOBAUD_DL_FAST_VALUE;
    base[GECKO_UART_DL_FAST2 / 4] = UART_AUTOBAUD_DL_FAST2_VALUE;

    /* Step 3: flush both FIFOs */
    base[GECKO_UART_FCR / 4] = GECKO_FCR_ENABLE
                             | GECKO_FCR_RX_FIFO_RESET
                             | GECKO_FCR_TX_FIFO_RESET;

    /* Step 4: enable auto-detect (loopback must stay disabled) */
    base[GECKO_UART_MCR / 4] &= ~XR7_MCR_LOOP;
    Gecko_Uart_Set_AutoBaudRate_Enable(id, TRUE);

    /* Step 5: wait for DET_2ND (count_real already valid) */
    det      = 0;
    det_stat = UART_DET_STAT_IDLE;
    while (timeout-- > 0)
    {
        det      = base[GECKO_UART_DET_RESULT / 4];
        det_stat = (det & UART_DET_STAT_MASK) >> UART_DET_STAT_SHIFT;
        if (det_stat >= UART_DET_STAT_DET_2ND)
            break;
    }

    /* Step 6: latch the result BEFORE disabling auto-detect */
    count_real = det & UART_COUNT_REAL_MASK;

    /* Step 7: disable auto-detect (this triggers clr_det) */
    Gecko_Uart_Set_AutoBaudRate_Enable(id, FALSE);

    if (det_stat < UART_DET_STAT_DET_2ND || count_real == 0)
        return (det_stat < UART_DET_STAT_DET_2ND) ? 1 : 2;

    /* Step 8: normal mode. In 8x mode a bit is 8 bclk periods, so
     * divisor = count_real / 8; DL2 trims the two adjustable bclk slots. */
    divisor = count_real >> 3;
    rem     = count_real & 0x7;
    /* DL2[7:4] and DL2[3:0] each trim one bclk slot, so splitting the
     * remainder across the two nibbles adds exactly "rem" sclk per bit. */
    adjust  = ((rem >> 1) << 4) | (rem - (rem >> 1));

    if (divisor == 0)
        return 2;

    uart_program_divisor(base, divisor, (uint8)adjust);

    /* Drop the probe bytes captured during detection */
    base[GECKO_UART_FCR / 4] = GECKO_FCR_ENABLE
                             | GECKO_FCR_RX_FIFO_RESET
                             | GECKO_FCR_TX_FIFO_RESET;

    *detected_baud_rate = UART_AUTOBAUD_SCLK_HZ / count_real;
    return 0;   /* success */
}







void Gecko_Set_BaudRate(HAL_UART_ID_T id,uint32 baud_rate)
{
    uint32 baud_divisor;
    uint32 baud_mod;
    uint32 dec_cnt;
    baud_divisor = (HCI_clock_frequency / baud_rate) / 8;
    baud_mod = (HCI_clock_frequency / baud_rate) % 8;
    dec_cnt = (HCI_clock_frequency*10/baud_rate) % 10;

	 	if(id==HAL_UART_0)
		{	
	
			HWreg_UART_0_SET_REG(GECKO_UART_IER,0);			   /* Disable Uart Interrupts */
		
			HWreg_UART_0_SET_REG(GECKO_UART_LCR, HWreg_UART_0_GET_REG(GECKO_UART_LCR) | GECKO_LCR_DLAB);		
			HWreg_UART_0_SET_REG(XR7_HCIT_DLL, baud_divisor & 0xFF);
			HWreg_UART_0_SET_REG(XR7_HCIT_DLH, (baud_divisor & 0xFF00)>>8);		
			
			//HWreg_UART_0_SET_REG(XR7_HCIT_DL2, ((baud_mod >> 0x1)+((baud_mod+(baud_mod&1)) << 0x3)));
				HWreg_UART_0_SET_REG(XR7_HCIT_DL2, ((baud_mod >> 0x1)+((baud_mod+(baud_mod&1)) << 0x3) + 0x11 )); 	
			//HWreg_UART_0_SET_REG(XR7_HCIT_DL2, 0x43);//8bit register		

			
		  HWreg_UART_0_SET_REG(XR7_DEC_CNT, (HWreg_UART_0_GET_REG(XR7_DEC_CNT)&(~0xf))|dec_cnt);		
			HWreg_UART_0_SET_REG(GECKO_UART_LCR, HWreg_UART_0_GET_REG(GECKO_UART_LCR) & ~ GECKO_LCR_DLAB);
			
			
			//HWreg_UART_0_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);
			#if 1
					/* Interrupt & FIFO section */
					
					/* Enable fifo */
			
					uint8 _fifo_ctrl;
			
					_fifo_ctrl = GECKO_FCR_ENABLE;
					
					
					/* Clear transmit and receive fifos */
					
					_fifo_ctrl |= GECKO_FCR_TX_FIFO_RESET;
					_fifo_ctrl |= GECKO_FCR_RX_FIFO_RESET;

					/*
					 * The following figures relate to the UART with the 16 byte
					 * FIFO (UART1). In the case of UART2 or UART3, these numbers
					 * are wired to the FIFO locations of 1 2 3 and 4.
					 */

			#if GECKO_16550_RECV_FIFO_TRIGGER ==   14

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_14;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_14;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 8

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_8;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_8;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 4

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_4;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_4;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 1

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_1;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_1;

			#else
					#error Please define GECKO_RECV_FIFO_LENGTH
			#endif

					HWreg_UART_0_SET_REG(GECKO_UART_FCR,_fifo_ctrl);
			#endif
			
			HWreg_UART_0_SET_REG(GECKO_UART_IER,1);
			
		}
		else if(id==HAL_UART_1)
		{
			HWreg_UART_1_SET_REG(GECKO_UART_IER,0);			   /* Disable Uart Interrupts */
		
			HWreg_UART_1_SET_REG(GECKO_UART_LCR, HWreg_UART_1_GET_REG(GECKO_UART_LCR) | GECKO_LCR_DLAB);		
			HWreg_UART_1_SET_REG(XR7_HCIT_DLL, baud_divisor & 0xFF);
			HWreg_UART_1_SET_REG(XR7_HCIT_DLH, (baud_divisor & 0xFF00)>>8);
			
			//HWreg_UART_1_SET_REG(XR7_HCIT_DL2, ((baud_mod >> 0x1)+((baud_mod+(baud_mod&1)) << 0x3)));
			HWreg_UART_1_SET_REG(XR7_HCIT_DL2, ((baud_mod >> 0x1)+((baud_mod+(baud_mod&1)) << 0x3) + 0x11 )); 	
			
			HWreg_UART_1_SET_REG(XR7_DEC_CNT, (HWreg_UART_1_GET_REG(XR7_DEC_CNT)&(~0xf))|dec_cnt);		
			HWreg_UART_1_SET_REG(GECKO_UART_LCR, HWreg_UART_1_GET_REG(GECKO_UART_LCR) & ~ GECKO_LCR_DLAB);
			
			//HWreg_UART_1_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);
			
			#if 1
					/* Interrupt & FIFO section */
					
					/* Enable fifo */
			
					uint8 _fifo_ctrl;
			
					_fifo_ctrl = GECKO_FCR_ENABLE;
					
					
					/* Clear transmit and receive fifos */
					
					_fifo_ctrl |= GECKO_FCR_TX_FIFO_RESET;
					_fifo_ctrl |= GECKO_FCR_RX_FIFO_RESET;

					/*
					 * The following figures relate to the UART with the 16 byte
					 * FIFO (UART1). In the case of UART2 or UART3, these numbers
					 * are wired to the FIFO locations of 1 2 3 and 4.
					 */

			#if GECKO_16550_RECV_FIFO_TRIGGER ==   14

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_14;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_14;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 8

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_8;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_8;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 4

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_4;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_4;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 1

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_1;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_1;

			#else
					#error Please define GECKO_RECV_FIFO_LENGTH
			#endif

					HWreg_UART_1_SET_REG(GECKO_UART_FCR,_fifo_ctrl);
			#endif
			
			HWreg_UART_1_SET_REG(GECKO_UART_IER,1);
		}		
		else if(id==HAL_UART_2)
		{
			HWreg_UART_2_SET_REG(GECKO_UART_IER,0);			   /* Disable Uart Interrupts */
		
			HWreg_UART_2_SET_REG(GECKO_UART_LCR, HWreg_UART_2_GET_REG(GECKO_UART_LCR) | GECKO_LCR_DLAB);		
			HWreg_UART_2_SET_REG(XR7_HCIT_DLL, baud_divisor & 0xFF);
			HWreg_UART_2_SET_REG(XR7_HCIT_DLH, (baud_divisor & 0xFF00)>>8);
			
			//HWreg_UART_2_SET_REG(XR7_HCIT_DL2, ((baud_mod >> 0x1)+((baud_mod+(baud_mod&1)) << 0x3)));
			HWreg_UART_2_SET_REG(XR7_HCIT_DL2, ((baud_mod >> 0x1)+((baud_mod+(baud_mod&1)) << 0x3) + 0x11 )); 	
			
			HWreg_UART_2_SET_REG(XR7_DEC_CNT, (HWreg_UART_2_GET_REG(XR7_DEC_CNT)&(~0xf))|dec_cnt);		
			HWreg_UART_2_SET_REG(GECKO_UART_LCR, HWreg_UART_2_GET_REG(GECKO_UART_LCR) & ~ GECKO_LCR_DLAB);
			
			//HWreg_UART_2_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);
			
			#if 1
					/* Interrupt & FIFO section */
					
					/* Enable fifo */
			
					uint8 _fifo_ctrl;
			
					_fifo_ctrl = GECKO_FCR_ENABLE;
					
					
					/* Clear transmit and receive fifos */
					
					_fifo_ctrl |= GECKO_FCR_TX_FIFO_RESET;
					_fifo_ctrl |= GECKO_FCR_RX_FIFO_RESET;

					/*
					 * The following figures relate to the UART with the 16 byte
					 * FIFO (UART1). In the case of UART2 or UART3, these numbers
					 * are wired to the FIFO locations of 1 2 3 and 4.
					 */

			#if GECKO_16550_RECV_FIFO_TRIGGER ==   14

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_14;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_14;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 8

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_8;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_8;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 4

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_4;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_4;

			#elif GECKO_16550_RECV_FIFO_TRIGGER == 1

					_fifo_ctrl |= GECKO_FCR_RECV_TRIGL_1;
					_fifo_ctrl |= GECKO_FCR_RECV_TRIGM_1;

			#else
					#error Please define GECKO_RECV_FIFO_LENGTH
			#endif

					HWreg_UART_2_SET_REG(GECKO_UART_FCR,_fifo_ctrl);
			#endif
			
			HWreg_UART_2_SET_REG(GECKO_UART_IER,1);
		}
		
		
}


void Gecko_Uart_Shutdown(void)
{
    HWreg_UART_0_SET_REG(GECKO_UART_IER,0);   /* Disable 16550 Interrupts */
}


void Gecko_Uart_Restart(void)
{
    HWreg_UART_0_SET_REG(GECKO_UART_IER,1);
}


#if 0

void Gecko_Uart0_Tx_Block(volatile uint8 **buf, volatile uint32 *length, uint8 flag, void (*txcb)(void))
{
        uint32 count = *length;
        //hcit_chimera_16550_tx_fptr = txcb;
        if(count >= UART_TX_FIFO_LENGTH)
            count = UART_TX_FIFO_LENGTH;

        (*length)-= count;

        do
        {
            HWreg_UART_0_SETBYTE_REG(GECKO_UART_RBRTHR,*((*buf)++));
            count--;
        }
        while(count);

        /*
         * Turn on transmitter interrupts
         */
        HWreg_UART_0_SET_REG(GECKO_UART_IER, HWreg_UART_0_GET_REG(GECKO_UART_IER) | GECKO_IER_ETBEI);
}



//void Gecko_16550_DMA_Tx_Char_Polled(volatile uint8 **buf, volatile uint32 *length, uint8 flag)
void Gecko_16550_DMA_Tx_Char(uint16 *pData, uint16 DataLen)
{
				//uint32 count = *length;
				//volatile uint8 *temp_buf;
				//uint32 temp;

uint16 count = DataLen;	
//uint16 rd_data;
volatile uint16 *temp_buf;	
temp_buf = pData;
	
/*
		uint16 *p2;
	  p2=(uint16 *)sine12bit;//pointer cast	
*/
	
if(count >= GEK_16550_TX_FIFO_LENGTH)
count = GEK_16550_TX_FIFO_LENGTH;	
	
				//temp_buf = *buf;

				//while(!(HWreg_UART_GET_REG(GECKO_UART_LSR) & GECKO_LSR_THRE));    /* Wait until the UART transmitter is empty */

				/*
				 * Once the transmitter is empty, fill the FIFO with characters
				 */

//				if(count >= GEK_16550_TX_FIFO_LENGTH/2)
//						count = GEK_16550_TX_FIFO_LENGTH/2;


//				(*length)-= count;		
		
#if GEK_DMA_ENABLE
        //if(count > GECKO_DMA_MIN_SIZE)
        if(count > 0)
        {
            Gecko_DMA_Transport((volatile uint32 *)(GECKO_AHB_UART_BASE + GECKO_UART_RBRTHR ),
                pData, count, AHB_DMA_CONTROL_BYTE_TR, AHB_DMA_CONTROL_SRC_INC_DES_NOINC);
            //temp_buf += count;
        }
        else
#endif
        {
            while(count > 0)
            {
                HWreg_UART_SETBYTE_REG(GECKO_UART_RBRTHR,*(temp_buf));
                temp_buf ++ ;
                count--;
            }
        }
				
				
        //*buf = temp_buf;		
		
	
}

#endif



void Gecko_Uart0_Send_Char(char s)
{

	HWreg_UART_0_SET_REG(GECKO_UART_RBRTHR,s);
  while(!((HWreg_UART_0_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT));    /* Wait until the UART transmitter is finished */
	//////uart_delay_us(20);//comment this line //2022-02-24
	
}


void Gecko_Uart1_Send_Char(char s)
{
	
	HWreg_UART_1_SET_REG(GECKO_UART_RBRTHR,s);
  while(!((HWreg_UART_1_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT));    /* Wait until the UART transmitter is finished */
	//uart_delay_us(20);
	
}


void Gecko_Uart2_Send_Char(char s)
{
	
	HWreg_UART_2_SET_REG(GECKO_UART_RBRTHR,s);
  while(!((HWreg_UART_2_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT));    /* Wait until the UART transmitter is finished */
	//uart_delay_us(20);
	
}



#if 1

/*
 * Send DataLen bytes through THR.
 *
 * The TX FIFO is not necessarily 4 deep (UART1 uses a much larger FIFO), so
 * throttle on LSR.THRE instead of writing a fixed number of bytes; the whole
 * DataLen is always transmitted.
 */
void Gecko_Uart_Tx_Data(HAL_UART_ID_T id,uint8 *pData, uint16 DataLen)
{
    volatile uint32 *base = uart_reg_base(id);
    uint16 i;

    if (base == 0 || pData == 0)
        return;

    for (i = 0; i < DataLen; i++)
    {
        while (!(base[GECKO_UART_LSR / 4] & GECKO_LSR_THRE))
        {
        }
        base[GECKO_UART_RBRTHR / 4] = pData[i];
    }

    while (!(base[GECKO_UART_LSR / 4] & GECKO_LSR_TEMT))
    {
    }
}



#else 
//uart fifo depth is 4,  check tx_count before writing fifo 
void Gecko_Uart_Tx_Data(HAL_UART_ID_T id,uint8 *pData, uint16 DataLen)
{

    uint16 count = DataLen;	
    volatile uint8 *temp_buf;
    volatile uint8 status;	
    temp_buf = pData;
	  //int timeout=0;

	 	if(id==HAL_UART_0)
		{		
	
				//uart_delay_us(10);
			  #if 0
			  timeout=0;
				//while(!(HWreg_UART_0_GET_REG(GECKO_UART_LSR) & GECKO_LSR_THRE))    /* Wait until the UART transmitter is empty */
			  while(1)					
				{  
					 #if 0
					 status = HWreg_UART_0_GET_REG(GECKO_UART_LSR);
					 status = status & GECKO_LSR_THRE;
					 status = !!status;//convert it to bool type
           if(status == 1)
           break;
					 #endif
					 
					 if(timeout++>100)
					 break;
				}
			  #endif
				/*
				 * Once the transmitter is empty, fill the FIFO with characters
				 */
				if(count>=4)
					count=4;//GECKO1108_TX_FIFO_LENGTH=4
			
				while(count > 0)
				{
						{
							HWreg_UART_0_SET_REG(GECKO_UART_RBRTHR,*(temp_buf));
						} 
						temp_buf ++ ;
						count--;
						//uart_delay_us(1);
				}

				/*
				 * Turn on transmitter interrupts
				 */
				//HWreg_UART_0_SET_REG(GECKO_UART_IER, HWreg_UART_0_GET_REG(GECKO_UART_IER) | GECKO_IER_ETBEI);	
				
				#if 0
				
				int timeout=0;
				//while(!((HWreg_UART_0_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT))    /* Wait until the UART transmitter is finished */
				while(1)
				{
					 #if 0
					 status = HWreg_UART_0_GET_REG(GECKO_UART_LSR);
					 status = status & GECKO_LSR_TEMT;
					 status = !!status;//convert it to bool type
           if(status == 1)
           break;
					 #endif
					 
					 if(timeout++>100)
					 break;
				}
				
				#endif
				//uart_delay_us(10);
				while(!((HWreg_UART_0_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT));    /* Wait until the UART transmitter is finished */
		
		}	
		else if(id==HAL_UART_1)
		{
			  #if 0
				timeout=0;
				//while(!((HWreg_UART_1_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_THRE))    /* Wait until the UART transmitter is empty */
				while(1)
				{
					
					 #if 0
					 status = HWreg_UART_1_GET_REG(GECKO_UART_LSR);
					 status = status & GECKO_LSR_THRE;
					 status = !!status;//convert it to bool type
           if(status == 1)
           break;
					 #endif					
					
					 if(timeout++>100)
					 break;					
				 }
			   #endif
			
			
				if(count>=4)
					count=4;//GECKO1108_TX_FIFO_LENGTH=4
				
				while(count > 0)
				{
						{
							HWreg_UART_1_SET_REG(GECKO_UART_RBRTHR,*(temp_buf));
						} 
						temp_buf ++ ;
						count--;
				}			 
        
				#if 0
				timeout=0;				
				//while(!((HWreg_UART_1_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT))    /* Wait until the UART transmitter is finished */
				while(1)
				{
					 #if 0
					 status = HWreg_UART_1_GET_REG(GECKO_UART_LSR);
					 status = status & GECKO_LSR_TEMT;
					 status = !!status;//convert it to bool type
           if(status == 1)
           break;
					#endif
					 
					 if(timeout++>100)
					 break;							
				}
				#endif
				//uart_delay_us(10);
				while(!((HWreg_UART_1_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT)); 
				
		}			
		else if(id==HAL_UART_2)
		{
			  #if 0
				timeout=0;
				//while(!((HWreg_UART_2_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_THRE))    /* Wait until the UART transmitter is empty */
				while(1)
				{
					
					 #if 0
					 status = HWreg_UART_2_GET_REG(GECKO_UART_LSR);
					 status = status & GECKO_LSR_THRE;
					 status = !!status;//convert it to bool type
           if(status == 1)
           break;
					 #endif					
					
					 if(timeout++>100)
					 break;					
				 }
			   #endif
			
			
				if(count>=4)
					count=4;//GECKO1108_TX_FIFO_LENGTH=4
				
				while(count > 0)
				{
						{
							HWreg_UART_2_SET_REG(GECKO_UART_RBRTHR,*(temp_buf));
						} 
						temp_buf ++ ;
						count--;
				}			 
        
				#if 0
				timeout=0;				
				//while(!((HWreg_UART_2_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT))    /* Wait until the UART transmitter is finished */
				while(1)
				{
					 #if 0
					 status = HWreg_UART_2_GET_REG(GECKO_UART_LSR);
					 status = status & GECKO_LSR_TEMT;
					 status = !!status;//convert it to bool type
           if(status == 1)
           break;
					#endif
					 
					 if(timeout++>100)
					 break;							
				}
				#endif
				//uart_delay_us(10);
				while(!((HWreg_UART_2_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_TEMT)); 
				
		}
		
		
		
}


#endif



void Gecko_Uart0_Empty_TXFinish(void)
{
    while(!(HWreg_UART_0_GET_REG(GECKO_UART_LSR) & GECKO_LSR_TEMT));    /* Wait until the UART transmitter is finished */
}

void Gecko_Uart1_Empty_TXFinish(void)
{
    while(!(HWreg_UART_1_GET_REG(GECKO_UART_LSR) & GECKO_LSR_TEMT));    /* Wait until the UART transmitter is finished */
}

void Gecko_Uart2_Empty_TXFinish(void)
{
    while(!(HWreg_UART_2_GET_REG(GECKO_UART_LSR) & GECKO_LSR_TEMT));    /* Wait until the UART transmitter is finished */
}


/*
 * UART0_Interrupt_Handler
 *
 * paramters: void
 * returns: void
 *
 * Handle interrupts from the 16550 UART
 */



void UART0_Interrupt_Handler(void)
{
    uint8 status;
    uint8 ch;
    //uint16 length = 0;
		volatile uint8  res;
	
		//Gecko_Toggle_GPIO7();
	

	
    /*
     * Level triggered interrupt, no need to clear any ICR condition
     */
    status = HWreg_UART_0_GET_REG(GECKO_UART_IIR) & GECKO_IIR_ID_MASK;   /* Not interested in upper 5 bits */

    if(!((status) & (GECKO_IIR_INT_NOT_PENDING)))                     /* While there are interrupts pending */
    {
        switch(status)
        {
            case GECKO_IIR_RLS:                                 /* This only fires with break or an error */
                ch = HWreg_UART_0_GET_REG(GECKO_UART_LSR);         /* Clear interrupt by reading LSR */

                if(ch & GECKO_LSR_FE)
								    //#error UART_FRAMING_ERROR
									#if pDEBUG
									printf("UART_FRAMING_ERROR");
								  #endif
                if(ch & GECKO_LSR_OE)
                    //#error UART_OVERRUN_ERROR
									#if pDEBUG
									printf("UART_OVERRUN_ERROR");
								  #endif								
                break;
            case GECKO_IIR_RECVBUF:
							
								//uboot receive command and DATA from uart0
						

								res=HWreg_UART_0_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
								//Earbud_comm_R_Receive(res);
						    //uboot_receive_command(res);

						
							#if 0
                if(uart_rx_buffer == NULL)
                {
                    volatile uint32 tmp_data;
                    {
                        while(((HWreg_UART_0_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_DR )&& length < uart_rx_length)
                        {
                            tmp_data=HWreg_UART_0_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
                            length ++;
                        }
                    }
                 }
								else
								{
										while(length < uart_rx_length)
										{
												*uart_rx_buffer=HWreg_UART_0_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
												uart_rx_buffer ++;
												length ++;
										}
								}
							
			
							{
							
								*(bt_tws_uart->in)=HWreg_UART_0_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
								bt_tws_uart->in++;
								if (bt_tws_uart->in > bt_tws_uart->end)
								bt_tws_uart->in = bt_tws_uart->st;
							
							}	
								#endif
								break;

            case GECKO_IIR_THRE:                                         /* Turn off tx interrupts again */

                break;
        }
				status = HWreg_UART_0_GET_REG(GECKO_UART_IIR) & 0x7;            /* Re-read status */
    }
}






void UART1_Interrupt_Handler(void)
{
    uint8 status;
    uint8 ch;
    //uint16 length = 0;
		volatile uint8  res;
	
	

	
    /*
     * Level triggered interrupt, no need to clear any ICR condition
     */
    status = HWreg_UART_1_GET_REG(GECKO_UART_IIR) & GECKO_IIR_ID_MASK;   /* Not interested in upper 5 bits */

    if(!((status) & (GECKO_IIR_INT_NOT_PENDING)))                     /* While there are interrupts pending */
    {
        switch(status)
        {
            case GECKO_IIR_RLS:                                 /* This only fires with break or an error */
                ch = HWreg_UART_1_GET_REG(GECKO_UART_LSR);         /* Clear interrupt by reading LSR */

                if(ch & GECKO_LSR_FE)
								    //#error UART_FRAMING_ERROR
									#if pDEBUG
									printf("UART_FRAMING_ERROR");
								  #endif
                if(ch & GECKO_LSR_OE)
                    //#error UART_OVERRUN_ERROR
									#if pDEBUG
									printf("UART_OVERRUN_ERROR");
								  #endif								
                break;
            case GECKO_IIR_RECVBUF:
							
								//uboot receive command and DATA from uart0
						

								res=HWreg_UART_1_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
								//Earbud_comm_M_Receive(res);
						    //uboot_receive_command(res);

						
							#if 0
                if(uart_rx_buffer == NULL)
                {
                    volatile uint32 tmp_data;
                    {
                        while(((HWreg_UART_1_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_DR )&& length < uart_rx_length)
                        {
                            tmp_data=HWreg_UART_1_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
                            length ++;
                        }
                    }
                 }
								else
								{
										while(length < uart_rx_length)
										{
												*uart_rx_buffer=HWreg_UART_1_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
												uart_rx_buffer ++;
												length ++;
										}
								}
							
			
							{
							
								*(bt_tws_uart->in)=HWreg_UART_1_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
								bt_tws_uart->in++;
								if (bt_tws_uart->in > bt_tws_uart->end)
								bt_tws_uart->in = bt_tws_uart->st;
							
							}	
								#endif
								break;

            case GECKO_IIR_THRE:                                         /* Turn off tx interrupts again */

                break;
        }
				status = HWreg_UART_1_GET_REG(GECKO_UART_IIR) & 0x7;            /* Re-read status */
    }
}







void UART2_Interrupt_Handler(void)
{
    uint8 status;
    uint8 ch;
    //uint16 length = 0;
    
    /*
     * Level triggered interrupt, no need to clear any ICR condition
     */
    status = HWreg_UART_2_GET_REG(GECKO_UART_IIR) & GECKO_IIR_ID_MASK;   /* Not interested in upper 5 bits */
	
	  //UATR0_PRINT_LOG((unsigned char *)("000000UART2_Interrupt_Handler00000"));
	
    if(!((status) & (GECKO_IIR_INT_NOT_PENDING)))                     /* While there are interrupts pending */
    {
        switch(status)
        {
            case GECKO_IIR_RLS:                                 /* This only fires with break or an error */
							
						
							  //UATR0_PRINT_LOG((unsigned char *)("UART2_Interrupt_Handler->GECKO_IIR_RLS%%%%%%"));
						
						
                ch = HWreg_UART_2_GET_REG(GECKO_UART_LSR);         /* Clear interrupt by reading LSR */

                if(ch & GECKO_LSR_FE)
								    //#error UART_FRAMING_ERROR
									#if pDEBUG
									printf("UART_FRAMING_ERROR");
								  #endif								
                if(ch & GECKO_LSR_OE)			
                    //#error UART_OVERRUN_ERROR 
									#if pDEBUG
									printf("UART_OVERRUN_ERROR");
								  #endif									
                break;
            case GECKO_IIR_RECVBUF:

							  #if 0
                if(uart_rx_buffer == NULL)
                {
                    volatile uint32 tmp_data;
                    {
                        while(((HWreg_UART_2_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_DR )&& length < uart_rx_length)
                        {
                            tmp_data=HWreg_UART_2_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
                            length ++;
                        }
                    }
                 }
								else
								{
										while(length < uart_rx_length)
										{
												*uart_rx_buffer=HWreg_UART_2_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
												uart_rx_buffer ++;
												length ++;
										}
								}
							  #endif
								#if 0
								*(bt_tws_uart->in)=HWreg_UART_2_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
								//TODO
								bt_tws_uart->in++;
								if (bt_tws_uart->in > bt_tws_uart->end)
								bt_tws_uart->in = bt_tws_uart->st;
								#endif
								ch=HWreg_UART_2_GETBYTE_REG(GECKO_UART_RBRTHR)&0xff;
								//Earbud_comm_L_Receive(ch);
								
								char *string;	
								UATR0_PRINT_LOG((unsigned char *)("\r\n"));						
								UATR0_PRINT_LOG((unsigned char *)("UART2_Interrupt_Handler->GECKO_IIR_RECVBUF = 0x"));
								string=my_itoa(ch);
								UATR0_PRINT_LOG((unsigned char *)(string));
								UATR0_PRINT_LOG((unsigned char *)("\r\n"));
            break;

            case GECKO_IIR_THRE:                                         /* Turn off tx interrupts again */
                UATR0_PRINT_LOG((unsigned char *)("UART2_Interrupt_Handler->GECKO_IIR_THRE####")); 
                break;
        }//end switch status
				status = HWreg_UART_2_GET_REG(GECKO_UART_IIR) & 0x7;            /* Re-read status */
    }
}






/*******************************************************************************
*	bit5 and bit4
*
*	sout_cfg[1:0]
*	sout_cfg[1]---dr
*	sout_cfg[0]---reg
*
*	sout_cfg[1]=0,hardware auto;other wise software controll sout,sout_cfg[1]=1,
**********************************************************************************/

uint8 Switch_UartTxRx_Mode(HAL_UART_ID_T id,uint8 mode)
{
		uint8 val;	
		if(id==HAL_UART_2)
		{	
				val = HWreg_UART_2_GET_REG(GECKO_UART_SOUT_CFG);
			
				val = val| GECKO_UART_SOUT_CFG_1; //set sout_cfg[1]=1
			
				HWreg_UART_2_SET_REG(GECKO_UART_SOUT_CFG,val);
			
				switch(mode)
				{
					case UART_TX_MODE:
						
						val = HWreg_UART_2_GET_REG(GECKO_UART_SOUT_CFG);
					
						val = val & (~GECKO_UART_SOUT_CFG_0); //set sout_cfg[0]=0	
					
						HWreg_UART_2_SET_REG(GECKO_UART_SOUT_CFG,val);
					
					  //UATR0_PRINT_LOG((unsigned char *)("Switch_UartTxRx_Mode->NVIC_DisableIRQ####")); 
					
					  HWreg_UART_2_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(0x1FF)|UART_RX_FIFO_TRIGGER(0x1FF));
					  HWreg_UART_2_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);

					  //hal_nvic_clear_pending_irq(UART2_IRQn);					    					
					  //NVIC_DisableIRQ(UART2_IRQn);
					
						break;
					case UART_RX_MODE:
						
						val = HWreg_UART_2_GET_REG(GECKO_UART_SOUT_CFG);
					
						val = val | GECKO_UART_SOUT_CFG_0; //set sout_cfg[0]=1	
					
						HWreg_UART_2_SET_REG(GECKO_UART_SOUT_CFG,val);	

					  //UATR0_PRINT_LOG((unsigned char *)("Switch_UartTxRx_Mode->NVIC_EnableIRQ####")); 
					  
					  #if 1
					  //while(!(HWreg_UART_2_GET_REG(GECKO_UART_LSR)) & GECKO_LSR_DR); /* Read all characters out of the fifo */

					  //while(!(HWreg_UART_2_GET_REG(GECKO_UART_LSR) & GECKO_LSR_THRE));/* Wait until the UART transmitter is empty */
					
					  //while(!(HWreg_UART_2_GET_REG(GECKO_UART_LSR) & GECKO_LSR_TEMT));/* Wait until the UART transmitter is finished */
						#endif
		
						//UATR0_PRINT_LOG((unsigned char *)("Switch_UartTxRx_Mode->NVIC_EnableIRQ####222222")); 
	
					  HWreg_UART_2_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(0x1FF)|UART_RX_FIFO_TRIGGER(1));	
					  HWreg_UART_2_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);
						
				    //hal_nvic_clear_pending_irq(UART2_IRQn);	
						//hal_nvic_set_priority(UART2_IRQn, 0);						
					  //NVIC_EnableIRQ(UART2_IRQn);					
					
						break;
					default:
						break;			
				}
				
		}		
		
		else if(id==HAL_UART_1)
		{
				val = HWreg_UART_1_GET_REG(GECKO_UART_SOUT_CFG);
			
				val = val| GECKO_UART_SOUT_CFG_1; //set sout_cfg[1]=1
			
				HWreg_UART_1_SET_REG(GECKO_UART_SOUT_CFG,val);
			
				switch(mode)
				{
					case UART_TX_MODE:
						
						val = HWreg_UART_1_GET_REG(GECKO_UART_SOUT_CFG);//
					
						val = val & (~GECKO_UART_SOUT_CFG_0); //set sout_cfg[0]=0	
					
						HWreg_UART_1_SET_REG(GECKO_UART_SOUT_CFG,val);
					
					  HWreg_UART_1_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(0x1FF)|UART_RX_FIFO_TRIGGER(0x1FF));
					  HWreg_UART_1_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);

					  hal_nvic_clear_pending_irq(UART1_IRQn);					    					
					  NVIC_DisableIRQ(UART1_IRQn);
					
						break;
					case UART_RX_MODE:
						
						val = HWreg_UART_1_GET_REG(GECKO_UART_SOUT_CFG);
					
						val = val | GECKO_UART_SOUT_CFG_0; //set sout_cfg[0]=1	
					
						HWreg_UART_1_SET_REG(GECKO_UART_SOUT_CFG,val);			


					  HWreg_UART_1_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(0x1FF)|UART_RX_FIFO_TRIGGER(1));	
					  HWreg_UART_1_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);
						
				    hal_nvic_clear_pending_irq(UART1_IRQn);	
						hal_nvic_set_priority(UART1_IRQn, 0);						
					  NVIC_EnableIRQ(UART1_IRQn);							
						break;
					default:
						break;			
				}				
		}		
		else if(id==HAL_UART_0)
		{
				val = HWreg_UART_0_GET_REG(GECKO_UART_SOUT_CFG);
			
				val = val| GECKO_UART_SOUT_CFG_1; //set sout_cfg[1]=1
			
				HWreg_UART_0_SET_REG(GECKO_UART_SOUT_CFG,val);
			
				switch(mode)
				{
					case UART_TX_MODE:
						
						val = HWreg_UART_0_GET_REG(GECKO_UART_SOUT_CFG);
					
						val = val & (~GECKO_UART_SOUT_CFG_0); //set sout_cfg[0]=0	
					
						HWreg_UART_0_SET_REG(GECKO_UART_SOUT_CFG,val);
					
					  HWreg_UART_0_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(0x1FF)|UART_RX_FIFO_TRIGGER(0x1FF));
					  HWreg_UART_0_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);

					  hal_nvic_clear_pending_irq(UART0_IRQn);					    					
					  NVIC_DisableIRQ(UART0_IRQn);
					
						break;
					case UART_RX_MODE:
						
						val = HWreg_UART_0_GET_REG(GECKO_UART_SOUT_CFG);
					
						val = val | GECKO_UART_SOUT_CFG_0; //set sout_cfg[0]=1	
					
						HWreg_UART_0_SET_REG(GECKO_UART_SOUT_CFG,val);			


					  HWreg_UART_0_SET_REG(GECKO_UART_FRR,UART_TX_FIFO_TRIGGER(0x1FF)|UART_RX_FIFO_TRIGGER(1));	
					  HWreg_UART_0_SET_REG(GECKO_UART_FCR, GECKO_FCR_ENABLE | GECKO_FCR_RX_FIFO_RESET | GECKO_FCR_TX_FIFO_RESET);
						
				    hal_nvic_clear_pending_irq(UART0_IRQn);	
						hal_nvic_set_priority(UART0_IRQn, 0);						
					  NVIC_EnableIRQ(UART0_IRQn);							
						break;
					default:
						break;			
				}			
			
			
		}
		return NOERROR;
}





int HCI_Send_Raw_PDU(uint8 type, struct st_dataBuf *pdu)
{
    switch (type) {
        case 0:
						//Gecko_Uart_Tx_Data(pdu->buf,3);
            break;
				default:
					  break;
    };
    return 0;		
}








/*
void UATR0_PRINT_LOG(unsigned char *s) {
    //int i;
    while(*s != 0)
		    Gecko_Uart_Tx_Data(HAL_UART_0,(s++),1);
}
*/


void UATR0_PRINT_LOG(unsigned char *s) {
    //int i;
    while(*s != 0)
		    Gecko_Uart_Tx_Data(HAL_UART_0,(s++),1);
}


void UATR1_PRINT_LOG(unsigned char *s) {
    //int i;
    while(*s != 0)
		    Gecko_Uart_Tx_Data(HAL_UART_1,(s++),1);
}



void UATR2_PRINT_LOG(unsigned char *s) {
    //int i;
    while(*s != 0)
		    Gecko_Uart_Tx_Data(HAL_UART_2,(s++),1);
}





void pDebugPrintfEX(char *format, ...)
{
	 va_list args;
	 unsigned char string[256];
   va_start(args, format);
	
	 char* dst = (char*)string;
	 vsprintf(dst,format,args);
	
	 UATR0_PRINT_LOG(string);
	
   vprintf(format, args);
   va_end(args);
}


void print_build_information(void) 
{
#if 1
    pDebugPrintfEX("\n");
    pDebugPrintfEX("Gecko1108 TWS Charger Solution Software, Copyright (c) 2020-2022 BraveStarr Inc.\n");
	  //printf("Gecko1108 TWS Charger Solution Software, Copyright (c) 2020-2022 BraveStarr Inc.\n");
    pDebugPrintfEX("\n");
    pDebugPrintfEX("PlatForm: "PLATFORMSTRING", compiled "__DATE__" "__TIME__"\n");
    pDebugPrintfEX("\n");
    pDebugPrintfEX("\n");
    pDebugPrintfEX("\n");
	  pDebugPrintfEX("Platform: %s\n", VERSION);
    pDebugPrintfEX("Manufacturer Name: %#04x\n\n", MANUFACTURER_NAME);
	  pDebugPrintfEX("Chip Local Name:    %s\n",   CHIP_LOCAL_NAME);

	
//    UATR0_PRINT_LOG("\r\n");
//    UATR0_PRINT_LOG("Gecko1108 TWS Charger Solution Software, Copyright (c) 2020-2022 Gecko Inc.\r\n");
//	  UATR0_PRINT_LOG("Gecko1108 TWS Charger Solution Software, Copyright (c) 2020-2022 Gecko Inc.\n");
//    UATR0_PRINT_LOG("\r\n");	
#endif	
}






#if 0
void uart_tx_test(void)
{
	uint32 baudrate = 9600;

	uint8 testdata[3]={0xaa,0x55,0x7a};

	uint16 uart_setting = (GECKO_LCR_8BITS | GECKO_LCR_1STOP);	

	Uart_16550_Initialise(HAL_UART_0,baudrate,uart_setting);

	while(1)
	{
		Gecko_Uart_Tx_Data(HAL_UART_0,testdata,3);
	}	
}
#endif





void Uart0_SendString(char string)
{
		//uart1 for debug on fpga
		volatile uint16 count=1;	
		volatile char *temp_buf;	
		*temp_buf = string;	
	

		while(!(HWreg_UART_0_GET_REG(GECKO_UART_LSR) & GECKO_LSR_THRE));    /* Wait until the UART transmitter is empty */
		/*
		 * Once the transmitter is empty, fill the FIFO with characters
		 */
		if(count>=4)
			count=4;//GECKO1108_TX_FIFO_LENGTH=4
	
		while(count > 0)
		{
				{
					HWreg_UART_0_SET_REG(GECKO_UART_RBRTHR,*(temp_buf));
				} 
				temp_buf ++ ;
				count--;

		}	


		/*
		 * Turn on transmitter interrupts
		 */
		//HWreg_UART_0_SET_REG(GECKO_UART_IER, HWreg_UART_0_GET_REG(GECKO_UART_IER) | GECKO_IER_ETBEI);				
		while(!(HWreg_UART_0_GET_REG(GECKO_UART_LSR) & GECKO_LSR_TEMT));    /* Wait until the UART transmitter is finished */
		
}







#if 0
char  *myitoa(int num,char*str,int radix){
	
    const char table[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ" ;
    char*ptr=str ;
    int negative=false ;
    if(num==0){
        //num=0
        *ptr++ ='0';
        *ptr ='/0' ;
        // don`t forget the end of the string is '/0'!!!!!!!!!
        return str ;
    }
    if(num<0){
        //if num is negative ,the add '-'and change num to positive
        *ptr++='-' ;
        num*=-1 ;
        negative=true ;
    }
    while(num){
        *ptr++=table[num%radix];
        num/=radix ;
    }
    *ptr='\0' ;
    //if num is negative ,the add '-'and change num to positive
    //in the below, we have to converse the string
    char*start=(negative?str+1:str);
    //now start points the head of the string
    ptr--;
    //now prt points the end of the string
    while(start<ptr){
        char temp=*start ;
        *start=*ptr ;
        *ptr=temp ;
        start++;
        ptr--;
    }
    return str ;
}
#endif












#if 1


char *reverse(char *s)
{
	char temp;
	char *p = s;
	char *q = s;
	while(*q)
		++q;
	q--;
 

	while(q > p)
	{
		temp = *p;
		*p++ = *q;
		*q-- = temp;
	}
	return s;
}




char *my_itoa(int n)
{
	int i = 0,isNegative = 0;
	static char s[64];
	char table[]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ" ;	
	int radix=16;//HEX Mode
	if((isNegative = n) < 0)
	{
		n = -n;
	}
	
	
	do
	{
		//s[i++] = n%radix + '0';
		s[i++]=table[n%radix];
		n = n/radix;
	}while(n > 0);


	
	if(isNegative < 0)
	{
		s[i++] = '-';
	}
	s[i] = '\0';
	return reverse(s);	
}


#endif





void bsr1901_product_information(void)
{

	  //const char thing[] = "string";
	  //char *str="abcd"; 
	  //signed char *s_str = str;
	  //UATR0_PRINT_LOG(s_str);
	  //unsigned char u_str[]="abcdefg";
		//char str[64];
    //strcpy(str,(char *)u_str);
    //UATR0_PRINT_LOG(u_str);
		//char str_u[];
		//unsigned char str2[64]="hijklmn";
    //memcpy(str_u,str2,strlen(str2)+1);	
	
    //unsigned char u_str[]="********************************GEK1108**************************************";
		//UATR0_PRINT_LOG("********************************GEK1108**************************************");
	  //UATR0_PRINT_LOG(u_str);

    UATR0_PRINT_LOG((unsigned char *)("\r\n"));	
	  UATR1_PRINT_LOG((unsigned char *)("\r\n"));
	  //UATR2_PRINT_LOG((unsigned char *)("\r\n"));
	
		UATR0_PRINT_LOG((unsigned char *)("********************************###GEK1109###**************************************"));
		UATR1_PRINT_LOG((unsigned char *)("********************************###GEK1109###**************************************"));	
		//UATR2_PRINT_LOG((unsigned char *)("********************************###GEK1109###**************************************"));	
	
    UATR0_PRINT_LOG((unsigned char *)("\r\n"));	
	  UATR1_PRINT_LOG((unsigned char *)("\r\n"));
	  //UATR2_PRINT_LOG((unsigned char *)("\r\n"));
	
	  UATR0_PRINT_LOG((unsigned char *)("Gecko1108 TWS Charger Solution Software, Copyright (c) 2020-2022 Gecko Inc."));
	  UATR1_PRINT_LOG((unsigned char *)("Gecko1108 TWS Charger Solution Software, Copyright (c) 2020-2022 Gecko Inc."));	
	  //UATR2_PRINT_LOG((unsigned char *)("Gecko1108 TWS Charger Solution Software, Copyright (c) 2020-2022 Gecko Inc."));	
		
		
    UATR0_PRINT_LOG((unsigned char *)("\r\n"));	
	  UATR1_PRINT_LOG((unsigned char *)("\r\n"));		
    UATR0_PRINT_LOG((unsigned char *)("\r\n"));	
	  UATR1_PRINT_LOG((unsigned char *)("\r\n"));
    UATR0_PRINT_LOG((unsigned char *)("\r\n"));	
	  UATR1_PRINT_LOG((unsigned char *)("\r\n"));



    UATR0_PRINT_LOG((unsigned char *)("\r\n"));
    UATR1_PRINT_LOG((unsigned char *)("\r\n"));		
    UATR0_PRINT_LOG((unsigned char *)("Platform:"));
    UATR1_PRINT_LOG((unsigned char *)("Platform:"));		
	  UATR0_PRINT_LOG((unsigned char *)(PLATFORMSTRING));
	  UATR1_PRINT_LOG((unsigned char *)(PLATFORMSTRING));		
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		UATR1_PRINT_LOG((unsigned char *)("\r\n"));		
    //pDebugPrintfEX("Manufacturer Name: %#04x\n\n", MANUFACTURER_NAME);

    UATR0_PRINT_LOG((unsigned char *)("Manufacturer Name:"));		
    UATR1_PRINT_LOG((unsigned char *)("Manufacturer Name:"));		
	  UATR0_PRINT_LOG((unsigned char *)(MANUFACTURER_NAME));
	  UATR1_PRINT_LOG((unsigned char *)(MANUFACTURER_NAME));		
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		UATR1_PRINT_LOG((unsigned char *)("\r\n"));

	  UATR0_PRINT_LOG((unsigned char *)("Chip Local Name:"));
	  UATR1_PRINT_LOG((unsigned char *)("Chip Local Name:"));		
		UATR0_PRINT_LOG((unsigned char *)(CHIP_LOCAL_NAME));
		UATR1_PRINT_LOG((unsigned char *)(CHIP_LOCAL_NAME));		
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		UATR1_PRINT_LOG((unsigned char *)("\r\n"));		

    UATR0_PRINT_LOG((unsigned char *)("Time:"));
    UATR1_PRINT_LOG((unsigned char *)("Time:"));			
	  UATR0_PRINT_LOG((unsigned char *)("2024-6-21"));
	  UATR1_PRINT_LOG((unsigned char *)("2024-6-21"));		
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		UATR1_PRINT_LOG((unsigned char *)("\r\n"));		


	  #if 0
    UATR0_PRINT_LOG((unsigned char *)("\r\n"));	
		UATR0_PRINT_LOG((unsigned char *)("********************************GEK1109**************************************"));	
	  UATR0_PRINT_LOG((unsigned char *)("\r\n"));
	  UATR0_PRINT_LOG((unsigned char *)("Gecko1109 wireless microphone Charger Solution Software, Copyright (c) 2020-2022 Gecko Inc."));
    UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		
    UATR0_PRINT_LOG((unsigned char *)("Platform:"));		
	  UATR0_PRINT_LOG((unsigned char *)(PLATFORMSTRING));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
    //pDebugPrintfEX("Manufacturer Name: %#04x\n\n", MANUFACTURER_NAME);

    UATR0_PRINT_LOG((unsigned char *)("Manufacturer Name:"));		
	  UATR0_PRINT_LOG((unsigned char *)(MANUFACTURER_NAME));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
	
	  UATR0_PRINT_LOG((unsigned char *)("Chip Local Name:"));
		UATR0_PRINT_LOG((unsigned char *)(CHIP_LOCAL_NAME));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));

    UATR0_PRINT_LOG((unsigned char *)("Time:"));		
	  UATR0_PRINT_LOG((unsigned char *)("2021-4-15"));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));	
	
		UATR0_PRINT_LOG((unsigned char *)("flash base addr: 0x"));
		char *string;
    int addr_base=0x10000000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));	
		
		UATR0_PRINT_LOG((unsigned char *)("rom base addr: 0x"));
		//char *string;
    addr_base=0x00000000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		
		UATR0_PRINT_LOG((unsigned char *)("lightning base addr: 0x"));		
    addr_base=0x40017000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		
		UATR0_PRINT_LOG((unsigned char *)("pwm base addr: 0x"));		
    addr_base=0x40013000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		
		UATR0_PRINT_LOG((unsigned char *)("gpio group 0 base addr: 0x"));		
    addr_base=0x40018000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		
		UATR0_PRINT_LOG((unsigned char *)("gpio group 1 base addr: 0x"));		
    addr_base=0x40019000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));


		UATR0_PRINT_LOG((unsigned char *)("uart0 base addr: 0x"));		
    addr_base=0x40001000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		
		UATR0_PRINT_LOG((unsigned char *)("uart1 base addr: 0x"));		
    addr_base=0x40003000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));

		UATR0_PRINT_LOG((unsigned char *)("adc base addr: 0x"));		
    addr_base=0x40016000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		
		UATR0_PRINT_LOG((unsigned char *)("efuse base addr: 0x"));		
    addr_base=0x40015000;		
		string=my_itoa(addr_base);
		UATR0_PRINT_LOG((unsigned char *)(string));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));		
		
		UATR0_PRINT_LOG((unsigned char *)("********************************GEK1108**************************************"));
		UATR0_PRINT_LOG((unsigned char *)("\r\n"));
		#endif
}










/* retarget the C library printf function to the USART */
int fputc(int ch, FILE *f)
{
	Gecko_Uart1_Send_Char(ch);
	return ch;
}






