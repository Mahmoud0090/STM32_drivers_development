#ifndef INC_STM32F446XX_H_
#define INC_STM32F446XX_H_

#include <stdint.h>
#include <stddef.h>

#define __vo volatile

/***************** PROCESSOR SPECIFIC DETAILS *****************/

/*
 * ARM Cortex Mx Processor NVIC Interrupt Set-enable Register Addresses
 */
#define NVIC_ISER0			((volatile uint32_t*)0xE000E100)
#define NVIC_ISER1			((volatile uint32_t*)0xE000E104)
#define NVIC_ISER2			((volatile uint32_t*)0xE000E108)
#define NVIC_ISER3			((volatile uint32_t*)0xE000E10C)


/*
 * ARM Cortex Mx Processor NVIC Interrupt Clear-enable Register Addresses
 */
#define NVIC_ICER0			((volatile uint32_t*)0XE000E180)
#define NVIC_ICER1			((volatile uint32_t*)0XE000E184)
#define NVIC_ICER2			((volatile uint32_t*)0xE000E188)
#define NVIC_ICER3			((volatile uint32_t*)0xE000E18C)


/*
 * ARM Cortex Mx Processor NVIC Interrupt Priority Register Base Address
 */
#define NVIC_IPR_BASE_ADDR	((volatile uint32_t*)0xE000E400)


#define NUM_PR_BITS_IMPLEMENTED		4

/*
 * base addresses of Flash and SRAM memories
 * */

#define FLASH_BASEADDR  		0x08000000U
#define SRAM1_BASEADDR			0x20000000U //112KB
#define SRAM2_BASEADDR			0x2001C000U
#define ROM						0x1FFF0000U //system memory base address
#define SRAM  					SRAM1_BASEADDR

/*************************************************************************************************************************************************/

/*
 * AHBx and APBx Bus Peripherals base addresses
 * */

#define PERIPH_BASEADDR			0x40000000U
#define APB1_BASEADDR			PERIPH_BASEADDR
#define APB2_BASEADDR			0x40010000U
#define AHB1_BASEADDR			0x40020000U
#define AHB2_BASEADDR			0x50000000U
#define AHB3_BASEADDR			0x60000000U

/*************************************************************************************************************************************************/

/*
 * Base addresses of Peripherals which are hanging on AHB1 Bus (only GPIOx)
 * */

#define GPIOA_BASEADDR		(AHB1_BASEADDR + 0x0000)
#define GPIOB_BASEADDR		(AHB1_BASEADDR + 0x0400)
#define GPIOC_BASEADDR		(AHB1_BASEADDR + 0x0800)
#define GPIOD_BASEADDR		(AHB1_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR		(AHB1_BASEADDR + 0x1000)
#define GPIOF_BASEADDR		(AHB1_BASEADDR + 0x1400)
#define GPIOG_BASEADDR		(AHB1_BASEADDR + 0x1800)
#define GPIOH_BASEADDR		(AHB1_BASEADDR + 0x1C00)

#define RCC_BASEADDR		(AHB1_BASEADDR + 0x3800)
/*************************************************************************************************************************************************/


/*
 * Base addresses of Peripherals which are hanging on APB1 Bus
 * */

#define I2C1_BASEADDR		(APB1_BASEADDR + 0x5400)
#define I2C2_BASEADDR		(APB1_BASEADDR + 0x5800)
#define I2C3_BASEADDR		(APB1_BASEADDR + 0x5C00)

#define USART2_BASEADDR		(APB1_BASEADDR + 0x4400)
#define USART3_BASEADDR		(APB1_BASEADDR + 0x4800)
#define UART4_BASEADDR		(APB1_BASEADDR + 0x4C00)
#define UART5_BASEADDR		(APB1_BASEADDR + 0x5000)


#define SPI2_BASEADDR		(APB1_BASEADDR + 0x3800)
#define SPI3_BASEADDR		(APB1_BASEADDR + 0x3C00)

/*************************************************************************************************************************************************/


/*
 * Base addresses of Peripherals which are hanging on APB2 Bus
 * */
#define USART1_BASEADDR		(APB2_BASEADDR + 0x1000)
#define USART6_BASEADDR		(APB2_BASEADDR + 0x1400)
#define SPI1_BASEADDR		(APB2_BASEADDR + 0x3000)
#define SPI4_BASEADDR		(APB2_BASEADDR + 0x3400)
#define SYSCFG_BASEADDR		(APB2_BASEADDR + 0x3800)
#define EXTI_BASEADDR		(APB2_BASEADDR + 0x3C00)

/*************************************************************************************************************************************************/
/*************************************************** Peripheral register definition structures ***************************************************/
/*************************************************************************************************************************************************/


/*
 * GPIO Register Definition Structure
 * */
typedef struct
{
	__vo uint32_t MODER;		//Mode Reg address offset 0x00
	__vo uint32_t OTYPER; 		//output type Reg offset 0x04
	__vo uint32_t OSPEEDR;		//output speed Reg offset 0x08
	__vo uint32_t PUPDR;		//pull up/down Reg offset 0x0C
	__vo uint32_t IDR;			//Input data Reg offset 0x10
	__vo uint32_t ODR;			//output data Reg offset 0x14
	__vo uint32_t BSRR;			//bit set reset Reg offset 0x18
	__vo uint32_t LCKR;			//configuration lock Reg offset 0x1C
	__vo uint32_t AFR[2];		//alternate function 2 registers Reg offset 0x20
}GPIO_RegDef_t;

/*
 * SPI Register Definition Structure
 * */

typedef struct
{
	__vo uint32_t CR1;    		// control register 1					OFFSET: 0x00
	__vo uint32_t CR2;	 		// control register 2					OFFSET: 0x04
	__vo uint32_t SR;			// status register						OFFSET: 0x08
	__vo uint32_t DR;			// data register 						OFFSET: 0x0C
	__vo uint32_t CRCPR;		// CRC polynomial register 				OFFSET: 0x10
	__vo uint32_t RXCRCR;		// RX CRC register						OFFSET: 0x14
	__vo uint32_t TXCRCR;		// TX CRC register						OFFSET: 0x18
	__vo uint32_t I2SCFGR;		// configuration register				OFFSET: 0x1C
	__vo uint32_t I2SPR;		// prescaler register					OFFSET: 0x20

}SPI_RegDef_t;

/*
 * RCC Register Definition Structure
 * */
typedef struct
{
	__vo uint32_t CR;
	__vo uint32_t PLLCFGR;
	__vo uint32_t CFGR;
	__vo uint32_t CIR;
	__vo uint32_t AHB1RSTR;
	__vo uint32_t AHB2RSTR;
	__vo uint32_t AHB3RSTR;
	uint32_t RESERVED0;
	__vo uint32_t APB1RSTR;
	__vo uint32_t APB2RSTR;
	uint32_t RESERVED1[2];
	__vo uint32_t AHB1ENR;
	__vo uint32_t AHB2ENR;
	__vo uint32_t AHB3ENR;
	uint32_t RESERVED2;
	__vo uint32_t APB1ENR;
	__vo uint32_t APB2ENR;
	uint32_t RESERVED3[2];
	__vo uint32_t AHB1LPENR;
	__vo uint32_t AHB2LPENR;
	__vo uint32_t AHB3LPENR;
	uint32_t RESERVED4;
	__vo uint32_t APB1LPENR;
	__vo uint32_t APB2LPENR;
	uint32_t RESERVED5[2];
	__vo uint32_t BDCR;
	__vo uint32_t CSR;
	uint32_t RESERVED6[2];
	__vo uint32_t SSCGR;
	__vo uint32_t PLLI2SCFGR;
	__vo uint32_t PLLSAICFGR;
	__vo uint32_t DCKCFGR;
	__vo uint32_t CKGATENR;
	__vo uint32_t DCKCFGR2;
}RCC_RegDef_t;



/*
 * Peripheral Register Definition Structure for EXTI
 */
typedef struct{
	volatile uint32_t IMR;				// Interrupt Mask Register					OFFSET: 0x00
	volatile uint32_t EMR;				// Event Mask Register						OFFSET: 0x04
	volatile uint32_t RTSR;				// Rising Trigger Selection Register		OFFSET: 0x08
	volatile uint32_t FTSR;				// Falling Trigger Selection Register		OFFSET: 0x0C
	volatile uint32_t SWIER;			// Software Interrupt Event Register		OFFSET: 0x10
	volatile uint32_t PR;				// Pending Register							OFFSET: 0x14
} EXTI_RegDef_t;



/*
 * Peripheral Register Definition Structure for SYSCFG
 */
typedef struct{
	volatile uint32_t MEMRMP;			// Memory Remap Register								OFFSET: 0x00
	volatile uint32_t PMC;				// Peripheral Mode Configuration Register				OFFSET: 0x04
	volatile uint32_t EXTICR[4];		// External Interrupt Configuration Registers 1-4		OFFSET: 0x08-0x14
	uint32_t RESERVED1[2];				// Reserved												OFFSET: 0x18-1C
	volatile uint32_t CMPCR;			// Compensation Cell Control Register					OFFSET: 0x20
	uint32_t RESERVED2[2];				// Reserved												OFFSET: 0x24-28
	volatile uint32_t CFGR;				// Configuration Register								OFFSET: 0x2C
} SYSCFG_RegDef_t;



/*
 * peripheral register definition structure for I2C
 */
typedef struct
{
  __vo uint32_t CR1;        /*!<    		Address offset: 0x00 */
  __vo uint32_t CR2;        /*!<    		Address offset: 0x04 */
  __vo uint32_t OAR1;       /*!<    		Address offset: 0x08 */
  __vo uint32_t OAR2;       /*!<      		Address offset: 0x0C */
  __vo uint32_t DR;         /*!<    		Address offset: 0x10 */
  __vo uint32_t SR1;        /*!<    		Address offset: 0x14 */
  __vo uint32_t SR2;        /*!<      		Address offset: 0x18 */
  __vo uint32_t CCR;        /*!<    		Address offset: 0x1C */
  __vo uint32_t TRISE;      /*!<     		Address offset: 0x20 */
  __vo uint32_t FLTR;       /*!<    		Address offset: 0x24 */
}I2C_RegDef_t;

/*
 * peripheral register definition structure for USART
 */
typedef struct
{
	__vo uint32_t SR;         /*!< TODO,     										Address offset: 0x00 */
	__vo uint32_t DR;         /*!< TODO,     										Address offset: 0x04 */
	__vo uint32_t BRR;        /*!< TODO,     										Address offset: 0x08 */
	__vo uint32_t CR1;        /*!< TODO,     										Address offset: 0x0C */
	__vo uint32_t CR2;        /*!< TODO,     										Address offset: 0x10 */
	__vo uint32_t CR3;        /*!< TODO,     										Address offset: 0x14 */
	__vo uint32_t GTPR;       /*!< TODO,     										Address offset: 0x18 */
} USART_RegDef_t;


/*************************************************************************************************************************************************/

/*
 * peripheral definitions (Peripheral base addresses typecasted tp xxx_RegDef_t )
 * */
#define GPIOA 		((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB 		((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC 		((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD 		((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE 		((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF 		((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG 		((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH 		((GPIO_RegDef_t*)GPIOH_BASEADDR)

#define RCC			((RCC_RegDef_t*)RCC_BASEADDR)
#define EXTI		((EXTI_RegDef_t*) EXTI_BASEADDR)
#define SYSCFG		((SYSCFG_RegDef_t*) SYSCFG_BASEADDR)


#define SPI1		((SPI_RegDef_t*) SPI1_BASEADDR)
#define SPI2		((SPI_RegDef_t*) SPI2_BASEADDR)
#define SPI3		((SPI_RegDef_t*) SPI3_BASEADDR)
#define SPI4		((SPI_RegDef_t*) SPI4_BASEADDR)


#define I2C1  		((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2  		((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3  		((I2C_RegDef_t*)I2C3_BASEADDR)


#define USART1  	((USART_RegDef_t*)USART1_BASEADDR)
#define USART2  	((USART_RegDef_t*)USART2_BASEADDR)
#define USART3  	((USART_RegDef_t*)USART3_BASEADDR)
#define UART4  		((USART_RegDef_t*)UART4_BASEADDR)
#define UART5  		((USART_RegDef_t*)UART5_BASEADDR)
#define USART6  			((USART_RegDef_t*)USART6_BASEADDR)

/*************************************************************************************************************************************************/
/************************************************************** Clock Enable Macros **************************************************************/
/*************************************************************************************************************************************************/
/*
 * Clock Enable Macros for GPIOx peripherals
 */
#define GPIOA_PCLK_EN() 		( RCC->AHB1ENR |= ( 1 << 0 ) )
#define GPIOB_PCLK_EN() 		( RCC->AHB1ENR |= ( 1 << 1 ) )
#define GPIOC_PCLK_EN() 		( RCC->AHB1ENR |= ( 1 << 2 ) )
#define GPIOD_PCLK_EN() 		( RCC->AHB1ENR |= ( 1 << 3 ) )
#define GPIOE_PCLK_EN() 		( RCC->AHB1ENR |= ( 1 << 4 ) )
#define GPIOF_PCLK_EN() 		( RCC->AHB1ENR |= ( 1 << 5 ) )
#define GPIOG_PCLK_EN() 		( RCC->AHB1ENR |= ( 1 << 6 ) )
#define GPIOH_PCLK_EN() 		( RCC->AHB1ENR |= ( 1 << 7 ) )

/*
 * Clock Enable MAcros for I2Cx peripherals
 */
#define I2C1_PCLK_EN()			( RCC->APB1ENR |= ( 1 << 21 ) )
#define I2C2_PCLK_EN() 			( RCC->APB1ENR |= ( 1 << 22 ) )
#define I2C3_PCLK_EN() 			( RCC->APB1ENR |= ( 1 << 23 ) )

/*
 * Clock Enable Macros for USARTx peripherals
 */
#define USART1_PCCK_EN() 		( RCC->APB2ENR |= ( 1 << 4 ) )
#define USART2_PCCK_EN() 		( RCC->APB1ENR |= ( 1 << 17 ) )
#define USART3_PCCK_EN() 		( RCC->APB1ENR |= ( 1 << 18 ) )
#define UART4_PCCK_EN()  		( RCC->APB1ENR |= ( 1 << 19 ) )
#define UART5_PCCK_EN()  		( RCC->APB1ENR |= ( 1 << 20 ) )
#define USART6_PCCK_EN() 		( RCC->APB1ENR |= ( 1 << 5 ) )


/*
 * Clock Enable MAcros for SPIx peripherals
 */
#define SPI1_PCLK_EN()			( RCC->APB2ENR |= ( 1 << 12 ) )
#define SPI2_PCLK_EN()			( RCC->APB1ENR |= ( 1 << 14 ) )
#define SPI3_PCLK_EN()			( RCC->APB1ENR |= ( 1 << 15 ) )
#define SPI4_PCLK_EN()			( RCC->APB2ENR |= ( 1 << 13 ) )
/*
 * Clock Enable MAcros for USARTx peripherals
 */
#define USART1_PCLK_EN()		( RCC->APB2ENR |= ( 1 << 4 ) )
/*
 * Clock Enable MAcros for SYSCFG peripheral
 */
#define SYSCFG_PCLK_EN()		( RCC->APB2ENR |= ( 1 << 14 ) )

/*************************************************************************************************************************************************/
/************************************************************* Clock Disable Macros **************************************************************/
/*************************************************************************************************************************************************/
/*
 * Clock Disable Macros for GPIOx peripherals
 */
#define GPIOA_PCLK_DI() 		( RCC->AHB1ENR &= ~( 1 << 0 ) )
#define GPIOB_PCLK_DI() 		( RCC->AHB1ENR &= ~( 1 << 1 ) )
#define GPIOC_PCLK_DI() 		( RCC->AHB1ENR &= ~( 1 << 2 ) )
#define GPIOD_PCLK_DI() 		( RCC->AHB1ENR &= ~( 1 << 3 ) )
#define GPIOE_PCLK_DI() 		( RCC->AHB1ENR &= ~( 1 << 4 ) )
#define GPIOF_PCLK_DI() 		( RCC->AHB1ENR &= ~( 1 << 5 ) )
#define GPIOG_PCLK_DI() 		( RCC->AHB1ENR &= ~( 1 << 6 ) )
#define GPIOH_PCLK_DI() 		( RCC->AHB1ENR &= ~( 1 << 7 ) )
/*
 * Clock Disable MAcros for I2Cx peripherals
 */
#define I2C1_PCLK_DI()			( RCC->APB1ENR &= ~( 1 << 21 ) )
/*
 * Clock Disable MAcros for SPIx peripherals
 */
#define SPI1_PCLK_DI()			( RCC->APB2ENR &= ~( 1 << 12 ) )
#define SPI2_PCLK_DI()			( RCC->APB1ENR &= ~( 1 << 14 ) )
#define SPI3_PCLK_DI()			( RCC->APB1ENR &= ~( 1 << 15 ) )
#define SPI4_PCLK_DI()			( RCC->APB2ENR &= ~( 1 << 13 ) )
/*
 * Clock Disable MAcros for USARTx peripherals
 */
#define USART1_PCLK_DI()		( RCC->APB2ENR &= ~( 1 << 4 ) )
/*
 * Clock Disable MAcros for SYSCFG peripheral
 */
#define SYSCFG_PCLK_DI()		( RCC->APB2ENR &= ~( 1 << 14 ) )


/*
 * Macros to reset GPIOx peripheral
 */

#define GPIOA_REG_RESET()			do{ ( RCC->AHB1RSTR |= ( 1 << 0 )); ( RCC->AHB1RSTR &= ~( 1 << 0 )); }while(0)
#define GPIOB_REG_RESET()			do{ ( RCC->AHB1RSTR |= ( 1 << 1 )); ( RCC->AHB1RSTR &= ~( 1 << 1 )); }while(0)
#define GPIOC_REG_RESET()			do{ ( RCC->AHB1RSTR |= ( 1 << 2 )); ( RCC->AHB1RSTR &= ~( 1 << 2 )); }while(0)
#define GPIOD_REG_RESET()			do{ ( RCC->AHB1RSTR |= ( 1 << 3 )); ( RCC->AHB1RSTR &= ~( 1 << 3 )); }while(0)
#define GPIOE_REG_RESET()			do{ ( RCC->AHB1RSTR |= ( 1 << 4 )); ( RCC->AHB1RSTR &= ~( 1 << 4 )); }while(0)
#define GPIOF_REG_RESET()			do{ ( RCC->AHB1RSTR |= ( 1 << 5 )); ( RCC->AHB1RSTR &= ~( 1 << 5 )); }while(0)
#define GPIOG_REG_RESET()			do{ ( RCC->AHB1RSTR |= ( 1 << 6 )); ( RCC->AHB1RSTR &= ~( 1 << 6 )); }while(0)
#define GPIOH_REG_RESET()			do{ ( RCC->AHB1RSTR |= ( 1 << 7 )); ( RCC->AHB1RSTR &= ~( 1 << 7 )); }while(0)

/*
 *Macros to RESET SPI Peripherals
 */
#define SPI1_REG_RESET() 		do{(RCC -> APB2RSTR |= (1 << 12)); (RCC -> APB2RSTR &= ~(1 << 12));}while(0)
#define SPI2_REG_RESET() 		do{(RCC -> APB1RSTR |= (1 << 14)); (RCC -> APB1RSTR &= ~(1 << 14));}while(0)
#define SPI3_REG_RESET() 		do{(RCC -> APB1RSTR |= (1 << 15)); (RCC -> APB1RSTR &= ~(1 << 15));}while(0)
#define SPI4_REG_RESET() 		do{(RCC -> APB2RSTR |= (1 << 13)); (RCC -> APB2RSTR &= ~(1 << 13));}while(0)


/*
 * Return Port Code for Given GPIOx Base Address
 */
#define GPIO_BASEADDR_TO_PORTCODE(x)		(   (x == GPIOA) ? 0 :\
											  	(x == GPIOB) ? 1 :\
											  	(x == GPIOC) ? 2 :\
											  	(x == GPIOD) ? 3 :\
											  	(x == GPIOE) ? 4 :\
											  	(x == GPIOF) ? 5 :\
											  	(x == GPIOG) ? 6 : 0)

/*
 * IRQ (Interrupt Request) Numbers of STM32F446xx MCU
 */
#define IRQ_NUM_EXTI0			6
#define IRQ_NUM_EXTI1			7
#define IRQ_NUM_EXTI2			8
#define IRQ_NUM_EXTI3			9
#define IRQ_NUM_EXTI4			10
#define IRQ_NUM_EXTI9_5			23
#define IRQ_NUM_EXTI15_10		40

#define IRQ_NO_SPI1				35
#define IRQ_NO_SPI2         	36
#define IRQ_NO_SPI3         	51
#define IRQ_NO_SPI4         	84

#define IRQ_NO_I2C1_EV     		31
#define IRQ_NO_I2C1_ER     		32
#define IRQ_NO_I2C2_EV     		33
#define IRQ_NO_I2C2_ER     		34
#define IRQ_NO_I2C3_EV     		72
#define IRQ_NO_I2C3_ER     		73

/*
 * IRQ (Interrupt Request) Priority Numbers of STM32F446xx MCU
 */
#define NVIC_IRQ_PRIO1			1
#define NVIC_IRQ_PRIO2			2
#define NVIC_IRQ_PRIO3			3
#define NVIC_IRQ_PRIO4			4
#define NVIC_IRQ_PRIO5			5
#define NVIC_IRQ_PRIO6			6
#define NVIC_IRQ_PRIO7			7
#define NVIC_IRQ_PRIO8			8
#define NVIC_IRQ_PRIO9			9
#define NVIC_IRQ_PRIO10			10
#define NVIC_IRQ_PRIO11			11
#define NVIC_IRQ_PRIO12			12
#define NVIC_IRQ_PRIO13			13
#define NVIC_IRQ_PRIO14			14
#define NVIC_IRQ_PRIO15			15

/*
 * Generic Macros
 */
#define ENABLE 					1
#define DISABLE 				0
#define SET 					ENABLE
#define RESET 					DISABLE
#define GPIO_PIN_SET			SET
#define GPIO_PIN_RESET			RESET
#define FLAG_SET				SET
#define FLAG_RESET				RESET

/*******************************************************************************************************************
 * 								Bit Positions of SPI Peripheral
 *******************************************************************************************************************/

/*
 *  SPI_CR1 Bit Position Definitions
 */
#define SPI_CR1_CPHA		0
#define SPI_CR1_CPOL		1
#define SPI_CR1_MSTR		2
#define SPI_CR1_BR			3
#define SPI_CR1_SPE			6
#define SPI_CR1_LSBFIRST	7
#define SPI_CR1_SSI			8
#define SPI_CR1_SSM			9
#define SPI_CR1_RXONLY		10
#define SPI_CR1_DFF			11
#define SPI_CR1_CRCNEXT		12
#define SPI_CR1_CRCEN		13
#define SPI_CR1_BIDIOE		14
#define SPI_CR1_BIDIMODE	15


/*
 *  SPI_CR2 Bit Position Definitions
 */
#define SPI_CR2_RXDMAEN		0
#define SPI_CR2_TXDMAEN		1
#define SPI_CR2_SSOE		2
// 3 bit is Reserved
#define SPI_CR2_FRF			4
#define SPI_CR2_ERRIE		5
#define SPI_CR2_RXNEIE		6
#define SPI_CR2_TXEIE		7


/*
 *  SPI_SR Bit Position Definitions
 */
#define SPI_SR_RXNE			0
#define SPI_SR_TXE			1
#define SPI_SR_CHSIDE		2
#define SPI_SR_UDR			3
#define SPI_SR_CRCERR		4
#define SPI_SR_MODF			5
#define SPI_SR_OVR			6
#define SPI_SR_BSY			7
#define SPI_SR_FRE			8

/******************************************************************************************
 *Bit position definitions of I2C peripheral
 ******************************************************************************************/

/*
 * Bit position definitions I2C_CR1
 */
#define I2C_CR1_PE						0
#define I2C_CR1_NOSTRETCH  				7
#define I2C_CR1_START 					8
#define I2C_CR1_STOP  				 	9
#define I2C_CR1_ACK 				 	10
#define I2C_CR1_SWRST  				 	15

/*
 * Bit position definitions I2C_CR2
 */
#define I2C_CR2_FREQ				 	0
#define I2C_CR2_ITERREN				 	8
#define I2C_CR2_ITEVTEN				 	9
#define I2C_CR2_ITBUFEN 			    10

/*
 * Bit position definitions I2C_OAR1
 */
#define I2C_OAR1_ADD0    				 0
#define I2C_OAR1_ADD71 				 	 1
#define I2C_OAR1_ADD98  			 	 8
#define I2C_OAR1_ADDMODE   			 	15

/*
 * Bit position definitions I2C_SR1
 */

#define I2C_SR1_SB 					 	0
#define I2C_SR1_ADDR 				 	1
#define I2C_SR1_BTF 					2
#define I2C_SR1_ADD10 					3
#define I2C_SR1_STOPF 					4
#define I2C_SR1_RXNE 					6
#define I2C_SR1_TXE 					7
#define I2C_SR1_BERR 					8
#define I2C_SR1_ARLO 					9
#define I2C_SR1_AF 					 	10
#define I2C_SR1_OVR 					11
#define I2C_SR1_TIMEOUT 				14

/*
 * Bit position definitions I2C_SR2
 */
#define I2C_SR2_MSL						0
#define I2C_SR2_BUSY 					1
#define I2C_SR2_TRA 					2
#define I2C_SR2_GENCALL 				4
#define I2C_SR2_DUALF 					7

/*
 * Bit position definitions I2C_CCR
 */
#define I2C_CCR_CCR 					 0
#define I2C_CCR_DUTY 					14
#define I2C_CCR_FS  				 	15

/******************************************************************************************
 *Bit position definitions of USART peripheral
 ******************************************************************************************/

/*
 * Bit position definitions USART_CR1
 */
#define USART_CR1_SBK					0
#define USART_CR1_RWU 					1
#define USART_CR1_RE  					2
#define USART_CR1_TE 					3
#define USART_CR1_IDLEIE 				4
#define USART_CR1_RXNEIE  				5
#define USART_CR1_TCIE					6
#define USART_CR1_TXEIE					7
#define USART_CR1_PEIE 					8
#define USART_CR1_PS 					9
#define USART_CR1_PCE 					10
#define USART_CR1_WAKE  				11
#define USART_CR1_M 					12
#define USART_CR1_UE 					13
#define USART_CR1_OVER8  				15



/*
 * Bit position definitions USART_CR2
 */
#define USART_CR2_ADD   				0
#define USART_CR2_LBDL   				5
#define USART_CR2_LBDIE  				6
#define USART_CR2_LBCL   				8
#define USART_CR2_CPHA   				9
#define USART_CR2_CPOL   				10
#define USART_CR2_STOP   				12
#define USART_CR2_LINEN   				14


/*
 * Bit position definitions USART_CR3
 */
#define USART_CR3_EIE   				0
#define USART_CR3_IREN   				1
#define USART_CR3_IRLP  				2
#define USART_CR3_HDSEL   				3
#define USART_CR3_NACK   				4
#define USART_CR3_SCEN   				5
#define USART_CR3_DMAR  				6
#define USART_CR3_DMAT   				7
#define USART_CR3_RTSE   				8
#define USART_CR3_CTSE   				9
#define USART_CR3_CTSIE   				10
#define USART_CR3_ONEBIT   				11

/*
 * Bit position definitions USART_SR
 */

#define USART_SR_PE        				0
#define USART_SR_FE        				1
#define USART_SR_NE        				2
#define USART_SR_ORE       				3
#define USART_SR_IDLE       			4
#define USART_SR_RXNE        			5
#define USART_SR_TC        				6
#define USART_SR_TXE        			7
#define USART_SR_LBD        			8
#define USART_SR_CTS        			9

#include "stm32f446xx_gpio_driver.h"
#include "stm32f446xx_spi_driver.h"
#include "stm32f446xx_i2c_driver.h"
#include "stm32f446xx_usart_driver.h"
#include "stm32f446xx_rcc_driver.h"

#endif /* INC_STM32F446XX_H_ */
