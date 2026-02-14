/*
 * stm32f407xx.h
 *
 *  Created on: Jul 14, 2025
 *      Author: Emmett Dennis
 */

#include <stdint.h>
#include <stddef.h>

#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#define __vo volatile
#define __weak __attribute__((weak ))

//													processor specfic details

//ARM cortex m4 processor nvic iserx addresses

#define NVIC_ISER0			((__vo uint32_t*)0xE000E100)
#define NVIC_ISER1			((__vo uint32_t*)0xE000E104)
#define NVIC_ISER2			((__vo uint32_t*)0xE000E108)
#define NVIC_ISER3			((__vo uint32_t*)0xE000E10C)

//ARM cortex m4 processor nvic icerx addresses

#define NVIC_ICER0			((__vo uint32_t*)0xE000E180)
#define NVIC_ICER1			((__vo uint32_t*)0xE000E184)
#define NVIC_ICER2			((__vo uint32_t*)0xE000E188)
#define NVIC_ICER3			((__vo uint32_t*)0xE000E18C)


//arm cortex m4 processor priority register address calculation
#define NVIC_PR_BASE_ADDR	((__vo uint32_t*)0xE000E400)


#define NO_PR_BITS_IMPLEMENTED 4


//microcontroller specific details - describes the microcontroller

#define FLASH_BASEADDR 		0x08000000U //base addres of flash memory
#define SRAM1_BASEADDR 		0x20000000U //base address of sram1
#define SRAM2_BASEADDR		0x2001C000U //base address of sram2
#define ROM_BASEADDR 		0x1FFF0000U // system memory
#define SRAM 				SRAM1_BASEADDR

// base addresses of busses

#define PERIPH_BASE			0x40000000U
#define APB1PERIPH_BASE		PERIPH_BASE
#define APB2PERIPH_BASE		0x40010000U
#define AHB1PERIPH_BASE		0x40020000U
#define AHB2PERIPH_BASE		0x50000000U

//base addresses of AHB1 Peripherals

#define GPIOA_BASEADDR		(AHB1PERIPH_BASE + 0x0000)
#define GPIOB_BASEADDR		(AHB1PERIPH_BASE + 0x0400)
#define GPIOC_BASEADDR		(AHB1PERIPH_BASE + 0x0800)
#define GPIOD_BASEADDR		(AHB1PERIPH_BASE + 0x0C00)
#define GPIOE_BASEADDR		(AHB1PERIPH_BASE + 0x1000)
#define GPIOF_BASEADDR		(AHB1PERIPH_BASE + 0x1400)
#define GPIOG_BASEADDR		(AHB1PERIPH_BASE + 0x1800)
#define GPIOH_BASEADDR		(AHB1PERIPH_BASE + 0x1C00)
#define GPIOI_BASEADDR		(AHB1PERIPH_BASE + 0x2000)
#define RCC_BASEADDR		(AHB1PERIPH_BASE + 0x3800)

//base addresses of APB1 Peripherals

#define SPI2_BASEADDR 		(APB1PERIPH_BASE + 0x3800)
#define SPI3_BASEADDR 		(APB1PERIPH_BASE + 0x3C00)
#define USART2_BASEADDR 	(APB1PERIPH_BASE + 0x4400)
#define USART3_BASEADDR 	(APB1PERIPH_BASE + 0x4800)
#define UART4_BASEADDR 		(APB1PERIPH_BASE + 0x4C00)
#define UART5_BASEADDR 		(APB1PERIPH_BASE + 0x5000)
#define I2C1_BASEADDR 		(APB1PERIPH_BASE + 0x5400)
#define I2C2_BASEADDR 		(APB1PERIPH_BASE + 0x5800)
#define I2C3_BASEADDR 		(APB1PERIPH_BASE + 0x5C00)

//base addresses of APB2 Peripherals
#define USART1_BASEADDR 	(APB2PERIPH_BASE + 0x1000)
#define USART6_BASEADDR 	(APB2PERIPH_BASE + 0x1400)
#define SPI1_BASEADDR 		(APB2PERIPH_BASE + 0x3000)
#define EXTI_BASEADDR 		(APB2PERIPH_BASE + 0x3C00)
#define SYSCFG_BASEADDR 	(APB2PERIPH_BASE + 0x3800)

//gpio peripheral structure

typedef struct{
	__vo uint32_t MODER;			//GPIO port mode register
	__vo uint32_t OTYPER;		//GPIO port output type register
	__vo uint32_t OSPEEDR;		//GPIO port output speed register
	__vo uint32_t PUPDR;			//GPIO port pull-up/pull-down register
	__vo uint32_t IDR;			//GPIO port input data register
	__vo uint32_t ODR;			//GPIO port output data register
	__vo uint32_t BSRR;			//GPIO port bit set/reset register
	__vo uint32_t LCKR;			//GPIO port configuration lock register
	__vo uint32_t AFR[2];		//AFR[0]: GPIO alternate function low register, AFR[1]: GPIO alternate function high register
}GPIO_RegDef_t;

typedef struct{
	__vo uint32_t RCC_CR;
	__vo uint32_t RCC_PLLCFGR;
	__vo uint32_t RCC_CFGR;
	__vo uint32_t RCC_CIR;
	__vo uint32_t RCC_AHB1RSTR;
	__vo uint32_t RCC_AHB2RSTR;
	__vo uint32_t RCC_AHB3RSTR;
	uint32_t RESERVED0;
	__vo uint32_t RCC_APB1RSTR;
	__vo uint32_t RCC_APB2RSTR;
	uint32_t RESERVED1[2];
	__vo uint32_t RCC_AHB1ENR;
	__vo uint32_t RCC_AHB2ENR;
	__vo uint32_t RCC_AHB3ENR;
	uint32_t RESERVED2;
	__vo uint32_t RCC_APB1ENR;
	__vo uint32_t RCC_APB2ENR;
	uint32_t RESERVED3[2];
	__vo uint32_t RCC_AHB1LPENR;
	__vo uint32_t RCC_AHB2LPENR;
	__vo uint32_t RCC_AHB3LPENR;
	__vo uint32_t RESERVED4;
	__vo uint32_t RCC_APB1LPENR;
	__vo uint32_t RCC_APB2LPENR;
	uint32_t RESERVED5[2];
	__vo uint32_t RCC_BDCR;
	__vo uint32_t RCC_CSR;
	uint32_t RESERVED6[2];
	__vo uint32_t RCC_SSCGR;
	__vo uint32_t RCC_PLLI2SCFGR;

}RCC_RegDef_t;

//peripheral register defintion structure for EXTI

typedef struct{
	__vo uint32_t IMR;
	__vo uint32_t EMR;
	__vo uint32_t RTSR;
	__vo uint32_t FTSR;
	__vo uint32_t SWIER;
	__vo uint32_t PR;
}EXTI_RegDef_t;

//peripheral register definition structure for SYSCFG

typedef struct{
	__vo uint32_t MEMRMP;
	__vo uint32_t PMC;
	__vo uint32_t EXTICR[4];
	uint32_t RESERVED2[2];
	__vo uint32_t CMPCR;
}SYSCFG_RegDef_t;

//peripheral register definition structure for SPI

typedef struct{
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t SR;
	__vo uint32_t DR;
	__vo uint32_t CRCPR;
	__vo uint32_t RXCRCR;
	__vo uint32_t TXCRCR;
	__vo uint32_t I2SCFGR;
	__vo uint32_t I2SPR;
}SPI_RegDef_t;

//peripheral register definition structure for i2c

typedef struct{
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t OAR1;
	__vo uint32_t OAR2;
	__vo uint32_t DR;
	__vo uint32_t SR1;
	__vo uint32_t SR2;
	__vo uint32_t CCR;
	__vo uint32_t TRISE;
	__vo uint32_t FLTR;

}I2C_RegDef_t;

//peripheral definitions (peripheral base addresses typecasted to regdef type pointers)

#define GPIOA 				((GPIO_RegDef_t*)GPIOA_BASEADDR)
#define GPIOB 				((GPIO_RegDef_t*)GPIOB_BASEADDR)
#define GPIOC 				((GPIO_RegDef_t*)GPIOC_BASEADDR)
#define GPIOD 				((GPIO_RegDef_t*)GPIOD_BASEADDR)
#define GPIOE 				((GPIO_RegDef_t*)GPIOE_BASEADDR)
#define GPIOF 				((GPIO_RegDef_t*)GPIOF_BASEADDR)
#define GPIOG 				((GPIO_RegDef_t*)GPIOG_BASEADDR)
#define GPIOH 				((GPIO_RegDef_t*)GPIOH_BASEADDR)
#define GPIOI 				((GPIO_RegDef_t*)GPIOI_BASEADDR)
#define RCC					((RCC_RegDef_t*)RCC_BASEADDR)

#define EXTI 				((EXTI_RegDef_t*)EXTI_BASEADDR)

#define SYSCFG				((SYSCFG_RegDef_t*)SYSCFG_BASEADDR)

#define SPI1				((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2				((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3				((SPI_RegDef_t*)SPI3_BASEADDR)

#define I2C1				((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2				((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3				((I2C_RegDef_t*)I2C3_BASEADDR)

//clock enable macros for GPIOx peripherals

#define GPIOA_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 0))
#define GPIOB_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 1))
#define GPIOC_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 2))
#define GPIOD_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 3))
#define GPIOE_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 4))
#define GPIOF_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 5))
#define GPIOG_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 6))
#define GPIOH_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 7))
#define GPIOI_PCLK_EN()		(RCC->RCC_AHB1ENR |= (1 << 8))

//clock enable macros for I2C peripherals

#define I2C1_PCLK_EN()		(RCC->RCC_APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN()		(RCC->RCC_APB1ENR |= (1 << 22))
#define I2C3_PCLK_EN()		(RCC->RCC_APB1ENR |= (1 << 23))


//clock enable macros for SPI peripherals

#define SPI1_PCLK_EN()		(RCC->RCC_APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN()		(RCC->RCC_APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN()		(RCC->RCC_APB1ENR |= (1 << 15))

//clock enable macros for USART peripherals

#define USART1_PCLK_EN()		(RCC->RCC_APB2ENR |= (1 << 4))
#define USART2_PCLK_EN()		(RCC->RCC_APB1ENR |= (1 << 17))
#define USART3_PCLK_EN()		(RCC->RCC_APB1ENR |= (1 << 18))
#define UART4_PCLK_EN()			(RCC->RCC_APB1ENR |= (1 << 19))
#define UART5_PCLK_EN()			(RCC->RCC_APB1ENR |= (1 << 20))
#define USART6_PCLK_EN()		(RCC->RCC_APB2ENR |= (1 << 5))


//complete for rest

//clock enable macros for SYSCFG peripherals

#define SYSCFG_PCLK_EN()		(RCC->RCC_APB2ENR |= (1 << 14))


//clock disable macros for GPIOx peripherals
#define GPIOA_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 4))
#define GPIOF_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 5))
#define GPIOG_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 6))
#define GPIOH_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 7))
#define GPIOI_PCLK_DI()		(RCC->RCC_AHB1ENR &= ~(1 << 8))


//clock disable macros for I2C peripherals

#define I2C1_PCLK_DI()		(RCC->RCC_APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI()		(RCC->RCC_APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DI()		(RCC->RCC_APB1ENR &= ~(1 << 23))


//clock disable macros for SPI peripherals

#define SPI1_PCLK_DI()		(RCC->RCC_APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DI()		(RCC->RCC_APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DI()		(RCC->RCC_APB1ENR &= ~(1 << 15))


//clock disable macros for USART peripherals

#define USART1_PCLK_DI()		(RCC->RCC_APB2ENR &= ~(1 << 4))
#define USART2_PCLK_DI()		(RCC->RCC_APB1ENR &= ~(1 << 17))
#define USART3_PCLK_DI()		(RCC->RCC_APB1ENR &= ~(1 << 18))
#define UART4_PCLK_DI()			(RCC->RCC_APB1ENR &= ~(1 << 19))
#define UART5_PCLK_DI()			(RCC->RCC_APB1ENR &= ~(1 << 20))
#define USART6_PCLK_DI()		(RCC->RCC_APB2ENR &= ~(1 << 5))

//clock disable macros for SYSCFG peripherals

#define SYSCFG_PCLK_DI()		(RCC->RCC_APB2ENR &= ~(1 << 14))

//Macros the reset GPIOx peripherals

#define GPIOA_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<0)); (RCC->RCC_AHB1RSTR &= ~(1<<0));} while(0)
#define GPIOB_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<1)); (RCC->RCC_AHB1RSTR &= ~(1<<1));} while(0)
#define GPIOC_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<2)); (RCC->RCC_AHB1RSTR &= ~(1<<2));} while(0)
#define GPIOD_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<3)); (RCC->RCC_AHB1RSTR &= ~(1<<3));} while(0)
#define GPIOE_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<4)); (RCC->RCC_AHB1RSTR &= ~(1<<4));} while(0)
#define GPIOF_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<5)); (RCC->RCC_AHB1RSTR &= ~(1<<5));} while(0)
#define GPIOG_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<6)); (RCC->RCC_AHB1RSTR &= ~(1<<6));} while(0)
#define GPIOH_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<7)); (RCC->RCC_AHB1RSTR &= ~(1<<7));} while(0)
#define GPIOI_REG_RESET()		do{(RCC->RCC_AHB1RSTR |= (1<<8)); (RCC->RCC_AHB1RSTR &= ~(1<<8));} while(0)

#define GPIO_BASEADDR_TO_CODE(x) (  (x==GPIOA)? 0 :\
									(x==GPIOB)? 1 :\
									(x==GPIOC)? 2 :\
									(x==GPIOD)? 3 :\
									(x==GPIOE)? 0 :\
									(x==GPIOF)? 1 :\
									(x==GPIOG)? 2 :\
									(x==GPIOH)? 3 :0)

//define IRQ numbers for MCU

#define IRQ_NO_EXTI0			6
#define IRQ_NO_EXTI1			7
#define IRQ_NO_EXTI2			8
#define IRQ_NO_EXTI3			9
#define IRQ_NO_EXTI4			10
#define IRQ_NO_EXTI9_5			23
#define IRQ_NO_EXTI15_10		40

//irq priorities

#define NVIC_IRQ_PRI0			0
#define NVIC_IRQ_PRI15			15


// some generic macros

#define ENABLE 					1
#define DISABLE 				0
#define SET 					ENABLE
#define RESET 					DISABLE
#define GPIO_PIN_SET 			SET
#define GPIO_PIN_RESET 			RESET
#define FLAG_RESET				RESET
#define FLAG_SET				SET

//bit position defintions of spi_cr1 peripherals

#define SPI_CR1_CPHA			0
#define SPI_CR1_CPOL			1
#define SPI_CR1_MSTR			2
#define SPI_CR1_BR				3
#define SPI_CR1_SPE				6
#define SPI_CR1_LSBFIRST		7
#define SPI_CR1_SSI 			8
#define SPI_CR1_SSM 			9
#define SPI_CR1_RXONLY			10
#define SPI_CR1_DFF 			11
#define SPI_CR1_CRCNEXT			12
#define SPI_CR1_CRCEN			13
#define SPI_CR1_BIDIOE			14
#define SPI_CR1_BIDIMODE		15

//bit position defintions of spi_cr2 peripherals

#define SPI_CR2_RXDMAEN			0
#define SPI_CR2_TXDMAEN			1
#define SPI_CR2_SSOE			2
#define SPI_CR2_FRF				4
#define SPI_CR2_ERRIE			5
#define SPI_CR2_RXNEIE			6
#define SPI_CR2_TXEIE			7

//bit position defintions of spi_sr peripherals

#define SPI_SR_RXNE				0
#define SPI_SR_TXE				1
#define SPI_SR_CHSIDE			2
#define SPI_SR_UDR				3
#define SPI_SR_CRCERR			4
#define SPI_SR_MODF				5
#define SPI_SR_OVR				6
#define SPI_SR_BSY				7
#define SPI_SR_FRE				8

//bit position definitions of i2c_cr1

#define I2C_CR1_PE				0
#define I2C_CR1_SMBUS			1
#define I2C_CR1_SMBTYPE			3
#define I2C_CR1_ENARP			4
#define I2C_CR1_ENPEC			5
#define I2C_CR1_ENGC			6
#define I2C_CR1_NOSTRETCH		7
#define I2C_CR1_START			8
#define I2C_CR1_STOP			9
#define I2C_CR1_ACK				10
#define I2C_CR1_POS				11
#define I2C_CR1_PEC				12
#define I2C_CR1_ALERT			13
#define I2C_CR1_SWRST			15

//bit position definitions of i2c_cr2

#define I2C_CR2_FREQ			0
#define I2C_CR2_ITERREN			8
#define IRC_CR2_ITEVTEN			9
#define IRC_CR2_ITBUFEN			10
#define IRC_CR2_DMAEN			11
#define IRC_CR2_LAST			12

//bit position definitions of i2c_sr1

#define I2C_SR1_SB				0
#define I2C_SR1_ADDR			1
#define I2C_SR1_BTF				2
#define I2C_SR1_ADD10			3
#define I2C_SR1_STOPF			4
#define I2C_SR1_RxNE			6
#define I2C_SR1_TXE				7
#define I2C_SR1_BERR			8
#define I2C_SR1_ARLO			9
#define I2C_SR1_AF				10
#define I2C_SR1_OVR				11
#define I2C_SR1_PECERR			12
#define I2C_SR1_TIMEOUT			14
#define I2C_SR1_SMBALERT		15

//bit position definitions of i2c_sr2

#define I2C_SR2_MSL				0
#define I2C_SR2_BUSY			1
#define I2C_SR2_TRA				2
#define I2C_SR2_GENCALL			4
#define I2C_SR2_SMBDEFAULT		5
#define I2C_SR2_SMBHOST			6
#define I2C_SR2_DUALF			7
#define I2C_SR2_PEC				8

//bis position definitions of i2c_ccr

#define I2C_CCR_CCR				0
#define I2C_CCR_DUTY			14
#define I2C_CCR_FS				15

#endif /* INC_STM32F407XX_H_ */
