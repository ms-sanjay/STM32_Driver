#include "STM32F407xx_i2c_driver.h"

static void I2C_GenerateStart(I2C_RegDef_t *pI2Cx)
{
    pI2Cx->CR1 |= (1 << 8);
    while(!(pI2Cx->SR1 & (1 << 0)));
}

static void I2C_SendAddress(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr, uint8_t rw)
{
    pI2Cx->DR = (SlaveAddr << 1) | rw;
    while(!(pI2Cx->SR1 & (1 << 1)));
    (void)pI2Cx->SR2;
}

void I2C_Init(I2C_Handle_t *pI2CHandle)
{
    I2C1_PCLK_EN();

    pI2CHandle->pI2Cx->CR2 = 16;
    pI2CHandle->pI2Cx->CCR = 80;
    pI2CHandle->pI2Cx->TRISE = 17;
    pI2CHandle->pI2Cx->CR1 |= (1 << 0);
}

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,
                        uint8_t *pTxBuffer,
                        uint32_t Len,
                        uint8_t SlaveAddr)
{
    I2C_GenerateStart(pI2CHandle->pI2Cx);
    I2C_SendAddress(pI2CHandle->pI2Cx, SlaveAddr, 0);

    while(Len > 0)
    {
        while(!(pI2CHandle->pI2Cx->SR1 & (1 << 7)));
        pI2CHandle->pI2Cx->DR = *pTxBuffer++;
        Len--;
    }

    while(!(pI2CHandle->pI2Cx->SR1 & (1 << 2)));
    pI2CHandle->pI2Cx->CR1 |= (1 << 9);
}
