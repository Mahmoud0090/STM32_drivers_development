


#include "stm32f446xx.h"
#include <string.h>

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000 ; i ++);
}

/*
 * PB14 --> SPI2_MISO
 * PB15 --> SPI2_MOSI
 * PB13 -> SPI2_SCLK
 * PB12 --> SPI2_NSS
 * ALT function mode : 5
 */

/* SPI Slave Demo (arduino as Slave)

 *
 * SPI pin numbers:
 * SCK   13  // Serial Clock.
 * MISO  12  // Master In Slave Out.
 * MOSI  11  // Master Out Slave In.
 * SS    10  // Slave Select . Arduino SPI pins respond only if SS pulled low by the master
 *
*/

//the code for setting arduino as slave:

//#include <SPI.h>
//#include<stdint.h>
//#define SPI_SCK 13
//#define SPI_MISO 12
//#define SPI_MOSI 11
//#define SPI_SS 10
//
//char dataBuff[500];
//
////Initialize SPI slave.
//void SPI_SlaveInit(void)
//{
//  // Initialize SPI pins.
//  pinMode(SCK, INPUT);
//  pinMode(MOSI, INPUT);
//  pinMode(MISO, OUTPUT);
//  pinMode(SS, INPUT);
//  //make SPI as slave
//
//  // Enable SPI as slave.
//  SPCR = (1 << SPE);
//}
//
////This function returns SPDR Contents
//uint8_t SPI_SlaveReceive(void)
//{
//  /* Wait for reception complete */
//  while(!(SPSR & (1<<SPIF)));
//  /* Return Data Register */
//  return SPDR;
//}
//
//
////sends one byte of data
//void SPI_SlaveTransmit(char data)
//{
//  /* Start transmission */
//  SPDR = data;
//  /* Wait for transmission complete */
//  while(!(SPSR & (1<<SPIF)));
//}
//
//
//// The setup() function runs right after reset.
//void setup()
//{
//  // Initialize serial communication
//  Serial.begin(9600);
//  // Initialize SPI Slave.
//  SPI_SlaveInit();
//  Serial.println("Slave Initialized");
//}
//
//// The loop function runs continuously after setup().
//void loop()
//{
//  uint32_t i;
//  uint16_t dataLen = 0;
//  Serial.println("Slave waiting for ss to go low");
//  while(digitalRead(SS));
//
//  i = 0;
//  dataLen = SPI_SlaveReceive();
//  for(i = 0 ; i < dataLen ; i++ )
//  {
//    dataBuff[i] =  SPI_SlaveReceive();
//  }
//
//
//  //  Serial.println(String(i,HEX));
//  dataBuff[i] = '\0';
//
//  Serial.println("Rcvd:");
//  Serial.println(dataBuff);
//  Serial.print("Length:");
//  Serial.println(dataLen);
//}



void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFUN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

	//1. Intializing PB14 -> SPI2_MISO
	//SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_14;
	//GPIO_Init(&SPIPins);

	//2. Intializing PB15 -> SPI2_MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	//3. Intializing PB13 -> SPI2_SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	//4. Intializing PB12 -> SPI2_NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);

}
void SPI2_Inits(void)
{
	SPI_Handle_t SPI2handle;
	memset(&SPI2handle,0,sizeof(SPI2handle));

	SPI2handle.pSPIx = SPI2;
	SPI2handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8; //generate sclk of 2Mhz
	SPI2handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
	SPI2handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	SPI2handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
	SPI2handle.SPIConfig.SPI_SSM = SPI_SSM_DI; //we are using hardware for NSS


	SPI_Init(&SPI2handle);
}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn;

	//this is btn gpio configuration
	GPIOBtn.pGPIOx = GPIOC;
	GPIOBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIOBtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_INPUT;
	GPIOBtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

	GPIO_Init(&GPIOBtn);
}


int main()
{
	char user_data[] = "testing SPI protocol using arduino as a slave";

	GPIO_ButtonInit();

	//Intialize the GPIO pins to behave as SPI2 Pins
	SPI2_GPIOInits();

	//Intialize the SPI2 Pins
	SPI2_Inits();


	/*
	* making SSOE 1 does NSS output enable.
	* The NSS pin is automatically managed by the hardware.
	* i.e when SPE=1 , NSS will be pulled to low
	* and NSS pin will be high when SPE=0
	*/
	SPI_SSOEConfig(SPI2,ENABLE);

	while(1)
	{
		//wait till button is pressed
		while(  GPIO_ReadFromInputPin(GPIOC,GPIO_PIN_NO_13) );

		//to avoid button de-bouncing related issues 200ms of delay
		delay();

		//enable the SPI2 peripheral
 		SPI_PeripheralControl(SPI2,ENABLE);

		//first send length information
		uint8_t dataLen = strlen(user_data);
		SPI_SendData(SPI2,&dataLen,1);

		//to send data
		SPI_SendData(SPI2,(uint8_t*)user_data,strlen(user_data));

		//lets confirm SPI is not busy
		while( SPI_GetFlagsStatus(SPI2,SPI_BSY_FLAG) );

		//Disable the SPI2 peripheral
		SPI_PeripheralControl(SPI2,DISABLE);
	}

	return 0;
}


