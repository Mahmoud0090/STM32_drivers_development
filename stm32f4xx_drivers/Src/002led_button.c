#include "stm32f446xx.h"


#define LOW  0
#define High 1

void delay()
{
	for(uint32_t i = 0 ; i<500000/2 ; i++);
}


int main(void)
{
	/*toggling the led on pin 5 on the port A PA5 when pressing the pin 13 on port C (on board btn)*/
	GPIO_Handle_t GpioLed , Gpiobtn;

	GpioLed.pGPIOx = GPIOA;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;  //because it is push pull


	Gpiobtn.pGPIOx = GPIOC;
	Gpiobtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	Gpiobtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_INPUT;
	Gpiobtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	Gpiobtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


	GPIO_Init(&GpioLed);

	GPIO_Init(&Gpiobtn);

	while(1)
	{
		if(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_NO_13) == LOW) //the button is connected to pull up resistor
		{
			delay();
			GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);
		}


	}

	return 0;
}
