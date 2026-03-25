#include "stm32f446xx.h"


void delay()
{
	for(uint32_t i = 0 ; i<500000 ; i++);
}


int main(void)
{
	/*toggling the led on pin 5 on the port A PA5 using push-pull output mode*/
	GPIO_Handle_t GpioLed;
	GpioLed.pGPIOx = GPIOA;
#if 0
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;  //because it is push pull

#endif
	/*toggling the led on pin 5 on the port A PA5 using Open drain output mode*/

	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_OD; //open drain
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	// we must use pull up resistor with open drain but external one (470Ohm for example) for blinking Led as the the internal on is very high around 40Kohm
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;


	GPIO_Init(&GpioLed);

	while(1)
	{
		GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_NO_5);
		delay();
	}

	return 0;
}

