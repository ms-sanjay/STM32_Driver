#include "STM32F407xx_i2c_driver.h"

/* ---------- Private helper functions ---------- */

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << 8);
}

static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << 9);
}

static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr &= ~(1);
	pI2Cx->DR = SlaveAddr;
}

static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr |= 1;
	pI2Cx->DR = SlaveAddr;
}

static void I2C_ClearADDRFlag(I2C_RegDef_t *pI2Cx)
{
	uint32_t dummyRead;
	dummyRead = pI2Cx->SR1;
	dummyRead = pI2Cx->SR2;
	(void)dummyRead;
}

/* ---------- API implementations ---------- */

void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pI2Cx == I2C1) I2C1_PCLK_EN();
		else if(pI2Cx == I2C2) I2C2_PCLK_EN();
		else if(pI2Cx == I2C3) I2C3_PCLK_EN();
	}
	else
	{
		if(pI2Cx == I2C1) I2C1_PCLK_DI();
		else if(pI2Cx == I2C2) I2C2_PCLK_DI();
		else if(pI2Cx == I2C3) I2C3_PCLK_DI();
	}
}

void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	uint32_t tempreg = 0;

	I2C_PeriClockControl(pI2CHandle->pI2Cx, ENABLE);

	/* ACK control */
	tempreg |= pI2CHandle->I2C_Config.I2C_ACKControl << 10;
	pI2CHandle->pI2Cx->CR1 = tempreg;

	/* CR2 FREQ configuration */
	tempreg = RCC_GetPCLK1Value() / 1000000U;
	pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3F);

	/* Own address */
	tempreg = 0;
	tempreg |= pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;
	tempreg |= (1 << 14);
	pI2CHandle->pI2Cx->OAR1 = tempreg;

	/* CCR calculation */
	uint16_t ccr_value = 0;
	tempreg = 0;

	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		ccr_value = RCC_GetPCLK1Value() /
				(2 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		tempreg |= (ccr_value & 0xFFF);
	}
	else
	{
		tempreg |= (1 << 15);
		tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);

		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
		{
			ccr_value = RCC_GetPCLK1Value() /
					(3 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		else
		{
			ccr_value = RCC_GetPCLK1Value() /
					(25 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		tempreg |= (ccr_value & 0xFFF);
	}

	pI2CHandle->pI2Cx->CCR = tempreg;

	/* TRISE */
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		pI2CHandle->pI2Cx->TRISE =
				(RCC_GetPCLK1Value() / 1000000U) + 1;
	}
	else
	{
		pI2CHandle->pI2Cx->TRISE =
				((RCC_GetPCLK1Value() * 300) / 1000000000U) + 1;
	}

	/* Enable I2C */
	pI2CHandle->pI2Cx->CR1 |= (1 << 0);
}

void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{
	if(pI2Cx == I2C1) I2C1_REG_RESET();
	else if(pI2Cx == I2C2) I2C2_REG_RESET();
	else if(pI2Cx == I2C3) I2C3_REG_RESET();
}

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,
						uint8_t *pTxBuffer,
						uint32_t Len,
						uint8_t SlaveAddr)
{
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	while(!(pI2CHandle->pI2Cx->SR1 & (1 << 0)));

	I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, SlaveAddr);

	while(!(pI2CHandle->pI2Cx->SR1 & (1 << 1)));

	I2C_ClearADDRFlag(pI2CHandle->pI2Cx);

	while(Len > 0)
	{
		while(!(pI2CHandle->pI2Cx->SR1 & (1 << 7)));
		pI2CHandle->pI2Cx->DR = *pTxBuffer;
		pTxBuffer++;
		Len--;
	}

	while(!(pI2CHandle->pI2Cx->SR1 & (1 << 2)));

	I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
}

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,
						   uint8_t *pRxBuffer,
						   uint32_t Len,
						   uint8_t SlaveAddr)
{
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	while(!(pI2CHandle->pI2Cx->SR1 & (1 << 0)));

	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, SlaveAddr);

	while(!(pI2CHandle->pI2Cx->SR1 & (1 << 1)));

	if(Len == 1)
	{
		pI2CHandle->pI2Cx->CR1 &= ~(1 << 10);
		I2C_ClearADDRFlag(pI2CHandle->pI2Cx);
		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		while(!(pI2CHandle->pI2Cx->SR1 & (1 << 6)));
		*pRxBuffer = pI2CHandle->pI2Cx->DR;
	}
	else
	{
		I2C_ClearADDRFlag(pI2CHandle->pI2Cx);

		while(Len > 0)
		{
			while(!(pI2CHandle->pI2Cx->SR1 & (1 << 6)));

			if(Len == 2)
			{
				pI2CHandle->pI2Cx->CR1 &= ~(1 << 10);
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
			}

			*pRxBuffer = pI2CHandle->pI2Cx->DR;
			pRxBuffer++;
			Len--;
		}
	}

	pI2CHandle->pI2Cx->CR1 |= (1 << 10);
}
