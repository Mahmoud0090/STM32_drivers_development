#include "stm32f446xx.h"
#include "string.h"

#define LOW  0
#define High 1

//this will introduce a delay of ~200ms in case the clock frequency is 16Mhz (true in our case HSI)
void delay()
{
	for(uint32_t i = 0 ; i<500000/2 ; i++);
}


int main(void)
{
	/*toggling the led on pin 13 on the port B PB13 when pressing the button connected
	 *  to pin 3 on port C PC3 , PC3 is connected with external pull up resistor*/
	GPIO_Handle_t GpioLed , Gpiobtn;

	memset(&GpioLed , 0 , sizeof(GpioLed));
	memset(&Gpiobtn , 0 , sizeof(Gpiobtn));

	GpioLed.pGPIOx = GPIOB;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_13;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
	GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;  //because it is push pull


	Gpiobtn.pGPIOx = GPIOC;
	Gpiobtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
	Gpiobtn.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT; //falling trigger selection up->down
	Gpiobtn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	Gpiobtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;


	GPIO_Init(&GpioLed);

	GPIO_Init(&Gpiobtn);

	//IRQ configuration
	GPIO_IRQPriorityConfig(IRQ_NUM_EXTI3, NVIC_IRQ_PRIO15);
	GPIO_IRQInterruptConfig(IRQ_NUM_EXTI3, ENABLE);

	return 0;
}

void EXTI3_IRQHandler(void)
{
	delay();
	GPIO_IRQHandling(GPIO_PIN_NO_3); // clear the pending event from EXTI line
	GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_NO_13);
}

