#include "STM32F407xx_spi_driver.h"

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnOrDi)
{
    if(EnOrDi == ENABLE)
    {
        if(pSPIx == SPI1) SPI1_PCLK_EN();
    }
}

void SPI_Init(SPI_Handle_t *pSPIHandle)
{
    uint32_t temp = 0;

    temp |= pSPIHandle->SPIConfig.SPI_DeviceMode << 2;
    temp |= pSPIHandle->SPIConfig.SPI_BusConfig << 15;
    temp |= pSPIHandle->SPIConfig.SPI_SclkSpeed << 3;
    temp |= (1 << 6); // SPE

    pSPIHandle->pSPIx->CR1 = temp;
}

void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
    while(Len > 0)
    {
        while(!(pSPIx->SR & (1 << 1)));
        pSPIx->DR = *pTxBuffer;
        pTxBuffer++;
        Len--;
    }
}
