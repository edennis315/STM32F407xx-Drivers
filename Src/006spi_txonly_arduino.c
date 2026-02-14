/*
 * 007spi_txonly_arduino.c
 *
 *  Created on: Jul 19, 2025
 *      Author: Emmett Dennis
 */

//PB15 SPI2_MOSI
//PB14 SPI2_MISO
//PB13 SPI2_SLCK
//PB12 SPI2_NSS
//alt function mode:5

#include <string.h>
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_gpio_driver.h"
#include "stm32f407xx.h"

void delay(){
	for (volatile uint32_t i = 0; i< 500000/2; i++);
}

void SPI2_GPIOInits(){
	GPIO_Handle_t SPIPins;

	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	//SCLK

	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	//MOSI

	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	//MISO
	//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	//GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);

}

void SPI2_Inits(){
	SPI_Handle_t SPI2Handle;

	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8; // generates sclk of 8 mhz
	SPI2Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPIConfig.SPI_SSM = SPI_SSM_DI; // hardware slave management enabled for nss pin

	SPI_Init(&SPI2Handle);
}

void GPIO_ButtonInit(){

	GPIO_Handle_t GPIOBtn;

	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD; //already has a pull down resistor in the circuit.

	GPIO_PeriClockControl(GPIOA,ENABLE);
	GPIO_Init(&GPIOBtn);
}

int main(){

	char user_data[] = "Hello world";

	GPIO_ButtonInit();

	//this function is used to initialize the gpio pins to behave as spi2 pins
	SPI2_GPIOInits();

	//this function is used to initialize the spi2 peripheral parameters
	SPI2_Inits();

	//this function is used to initialize the ssoe
	SPI_SSOEConfig(SPI2, ENABLE);

	// this makes nss signal internally high and avoids modf error (ONLY FOR SOFTWARE SLAVE MANAGEMENT)
	//SPI_SSIConfig(SPI2, ENABLE);
	while(1){
		//wait till button is pressed
		while(!GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0));

		//to avoid button debouncing related issues 200ms of delay
		delay();

		//enable the spi2 peripheral

		SPI_PeripheralControl(SPI2, ENABLE);

		//first send length information

		uint8_t dataLen = strlen(user_data);
		SPI_SendData(SPI2, &dataLen, 1);


		//to send data

		SPI_SendData(SPI2,(uint8_t*)user_data, strlen(user_data));

		//disable the spi peripheral

		//lets confirm spi is not busy
		while(SPI_GetFlagStatus(SPI2, SPI_BUSY_FLAG));

		SPI_PeripheralControl(SPI2, DISABLE);

	}
	return 0;
}
