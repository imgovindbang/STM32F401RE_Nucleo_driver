//In this testing example I am using STM32F401RE as a master and ESP32 as a slave

#include<stdint.h>
#include<string.h>
#include "STM32_driver.h"

void I2C1_GPIOInit(void);
void I2C1_Init(void);
void GPIO_Btn_Init(void);
void LED_Init(void);
void delay(void);

I2C_Handle I2C;

uint8_t msg[] = "I am from STM32";

#define SLAVE_ADDRESS	0x08

int main()
{

	I2C1_GPIOInit();

	I2C1_Init();

	GPIO_Btn_Init();

	I2C_Enable(I2C1);

	while(1)
	{
		GPIO_PinWrite(GPIOA, GPIO_PIN_NO_5, DISABLE);
		while(! (GPIO_PinRead(GPIOC, GPIO_PIN_NO_13) == LOW));

		LED_Init();

		I2C_MasterSendData(&I2C, msg, strlen((char *)msg), SLAVE_ADDRESS);
	}


	while(1);
}

void I2C1_GPIOInit(void)
{
	GPIO_Peri_Clk_Enable(GPIOB);

	GPIO_Handle I2C_Pins;

	I2C_Pins.pGPIO = GPIOB;
	I2C_Pins.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_8;		//I2C1 -> SCL
	I2C_Pins.GPIO_PinConfig.GPIO_PinMode = GPIO_ALTFUN_MODE;
	I2C_Pins.GPIO_PinConfig.GPIO_AltFun = AF4;
	I2C_Pins.GPIO_PinConfig.GPIO_PinOTY = GPIO_OT_OD;
	I2C_Pins.GPIO_PinConfig.GPIO_PLPD_Control = GPIO_PU;
	I2C_Pins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_VHIGH_SPEED;

	GPIO_Init(&I2C_Pins);

	I2C_Pins.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_9;		//I2C1 -> SDA

	GPIO_Init(&I2C_Pins);
}

void GPIO_Btn_Init(void)
{
	//Turn on the RCC clock for GPIOC
	GPIO_Peri_Clk_Enable(GPIOC);

	//User Button is connected to PC13


	GPIO_Handle Gpio_Btn;

	Gpio_Btn.pGPIO = GPIOC;
	Gpio_Btn.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_13;
	Gpio_Btn.GPIO_PinConfig.GPIO_PinMode = GPIO_IN_MODE;
	Gpio_Btn.GPIO_PinConfig.GPIO_PLPD_Control = GPIO_NOPUPD;
	Gpio_Btn.GPIO_PinConfig.GPIO_PinSpeed = GPIO_LOW_SPEED;

	GPIO_Init(&Gpio_Btn);


}

void LED_Init(void)
{
	//Turn on the RCC clock for GPIOC
	GPIO_Peri_Clk_Enable(GPIOA);

	//On-borad LED  -> PA5

	GPIO_Handle Gpio_Led;

	Gpio_Led.pGPIO = GPIOA;
	Gpio_Led.GPIO_PinConfig.GPIO_PinNum = GPIO_PIN_NO_5;
	Gpio_Led.GPIO_PinConfig.GPIO_PinOTY = GPIO_OT_PP;
	Gpio_Led.GPIO_PinConfig.GPIO_PinMode = GPIO_OUT_MODE;
	Gpio_Led.GPIO_PinConfig.GPIO_PLPD_Control = GPIO_NOPUPD;
	Gpio_Led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_LOW_SPEED;

	GPIO_Init(&Gpio_Led);

	GPIO_PinWrite(GPIOA, GPIO_PIN_NO_5, ENABLE);

}


void I2C1_Init(void)
{


	I2C.pI2C = I2C1;
	I2C.I2C_Handle.I2C_ACK = I2C_ACK_ENABLE;
	//Devide address is only required when it working as slave other wise not required and we need to check the I2C documentation for address because we cannot assign some special value
	I2C.I2C_Handle.I2C_DeviceAddr = 0x66;
	//We are not using FM duty cycle so we can keep this anything
	I2C.I2C_Handle.I2C_FMDutyCycle = I2C_FMDUTY_MODE2;
	I2C.I2C_Handle.I2C_SCLSpeed = I2C_SPEED_SM;

	I2C_Init(&I2C);
}

void delay(void)
{
	for(uint32_t i = 0; i < 500000/2; i++);
}
