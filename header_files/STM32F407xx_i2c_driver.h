#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

#include "STM32F407xx.h"

/*
 * I2C Configuration structure
 */
typedef struct
{
	uint32_t I2C_SCLSpeed;       /*!< SCL speed */
	uint8_t  I2C_DeviceAddress; /*!< Own address */
	uint8_t  I2C_ACKControl;    /*!< ACK enable/disable */
	uint8_t  I2C_FMDutyCycle;   /*!< Fast mode duty cycle */
}I2C_Config_t;

/*
 * I2C Handle structure
 */
typedef struct
{
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_Config;
}I2C_Handle_t;

/*
 * @I2C_SCLSpeed
 */
#define I2C_SCL_SPEED_SM     100000
#define I2C_SCL_SPEED_FM4K   400000

/*
 * @I2C_ACKControl
 */
#define I2C_ACK_ENABLE       1
#define I2C_ACK_DISABLE      0

/*
 * @I2C_FMDutyCycle
 */
#define I2C_FM_DUTY_2        0
#define I2C_FM_DUTY_16_9     1

/*********************** APIs ************************/

void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,
						uint8_t *pTxBuffer,
						uint32_t Len,
						uint8_t SlaveAddr);

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,
						   uint8_t *pRxBuffer,
						   uint32_t Len,
						   uint8_t SlaveAddr);

#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
