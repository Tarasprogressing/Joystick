#include "nrf24.h"

extern SPI_HandleTypeDef hspi1;

#define NRF24_CMD_R_REGISTER 0x00
#define NRF24_CMD_W_REGISTER 0x20

#define NRF24_CMD_R_RX_PAYLOAD 0x61
#define NRF24_CMD_W_TX_PAYLOAD 0xA0

#define NRF24_CMD_FLUSH_TX     0xE1
#define NRF24_CMD_FLUSH_RX     0xE2

#define NRF24_REG_CONFIG 0x00
#define NRF24_REG_EN_AA 0x01
#define NRF24_REG_ENRXADDR 0x02
#define NRF24_REG_SETUP_AW 0x03
#define NRF24_REG_SETUP_RETR 0x04
#define NRF24_REG_RF_CH 0x05
#define NRF24_REG_RF_SETUP 0x06
#define NRF24_REG_REG_STATUS 0x07

#define NRF24_REG_RX_ADDR_P0  0x0A
#define NRF24_REG_TX_ADDR     0x10
#define NRF24_REG_FIFO_STATUS  0x17

#define NRF24_REG_RX_PW_P0 0x11

static void NRF24_CSN_Low(void)
{
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
}

static void NRF24_CSN_High(void)
{
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
}

uint8_t NRF24_ReadRegister(uint8_t reg)
{
	uint8_t cmd = NRF24_CMD_R_REGISTER | reg;
	uint8_t value = 0;

	NRF24_CSN_Low();

	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

	HAL_SPI_Receive(&hspi1, &value, 1, HAL_MAX_DELAY);

	NRF24_CSN_High();

	return value;
}

void NRF24_WriteRegister(uint8_t reg, uint8_t value)
{
	uint8_t cmd = NRF24_CMD_W_REGISTER | reg;

	NRF24_CSN_Low();

	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

	HAL_SPI_Transmit(&hspi1, &value, 1, HAL_MAX_DELAY);

	NRF24_CSN_High();

}

bool NRF24_Init(void)
{
	HAL_Delay(100);

	NRF24_WriteRegister(NRF24_REG_CONFIG, 0x0E);

	NRF24_WriteRegister(NRF24_REG_EN_AA, 0x01);

	NRF24_WriteRegister(NRF24_REG_ENRXADDR, 0x01);

	NRF24_WriteRegister(NRF24_REG_SETUP_AW, 0x03);

	NRF24_WriteRegister(NRF24_REG_SETUP_RETR, 0x03);

	NRF24_WriteRegister(NRF24_REG_RF_CH, 76);

	NRF24_WriteRegister(NRF24_REG_RF_SETUP, 0x07);

	NRF24_WriteRegister(NRF24_REG_RX_PW_P0, 5);

	if(NRF24_ReadRegister(NRF24_REG_CONFIG) != 0x0E)
	{
		return false;
	}

	return true;
}

void NRF24_WriteBuffer(uint8_t reg, uint8_t *data, uint8_t size)
{
	uint8_t cmd = NRF24_CMD_W_REGISTER | reg;

	NRF24_CSN_Low();

	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

	HAL_SPI_Transmit(&hspi1, data, size, HAL_MAX_DELAY);

	NRF24_CSN_High();
}

void NRF24_ReadBuffer(uint8_t reg, uint8_t *data, uint8_t size)
{
	uint8_t cmd = NRF24_CMD_R_REGISTER | reg;
	uint8_t dummy = 0xFF;

	NRF24_CSN_Low();

	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

	for(uint8_t i = 0; i < size; i++)
	{
		HAL_SPI_TransmitReceive(&hspi1, &dummy, &data[i], 1, HAL_MAX_DELAY);
	}

	NRF24_CSN_High();
}

static void NRF24_CE_Low(void)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0, GPIO_PIN_RESET);
}

static void NRF24_CE_High(void)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0, GPIO_PIN_SET);
}

void NRF24_SetTxAdress(uint8_t *adress)
{
	NRF24_WriteBuffer(0x10, adress, 5);
}

void NRF24_SetRxAdress(uint8_t *adress)
{
	NRF24_WriteBuffer(0x0A, adress, 5);
}

void NRF24_SetTxAddress(uint8_t *address)
{
    NRF24_WriteBuffer(0x10, address, 5);
}

void NRF24_SetRxAddress(uint8_t *address)
{
    NRF24_WriteBuffer(0x0A, address, 5);
}

void NRF24_FlushTX(void)
{
	uint8_t cmd = NRF24_CMD_FLUSH_TX;

	NRF24_CSN_Low();

	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

	NRF24_CSN_High();
}

void NRF24_WritePayload(uint8_t *data, uint8_t size)
{
	uint8_t cmd = NRF24_CMD_W_TX_PAYLOAD;

	NRF24_CSN_Low();

	HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

	HAL_SPI_Transmit(&hspi1, data, size, HAL_MAX_DELAY);

	NRF24_CSN_High();
}

uint8_t NRF24_GetStatus(void)
{
	return NRF24_ReadRegister(0x07);
}

void NRF24_Send(void)
{
	NRF24_CE_High();

	HAL_Delay(1);

	NRF24_CE_Low();
}

void NRF24_ClearMaxRt(void)
{
	NRF24_WriteRegister(0x07, 0x10);
}

uint8_t NRF24_GetFifoStatus(void)
{
	return NRF24_ReadRegister(NRF24_REG_FIFO_STATUS);
}

void NRF24_ClearInterrupts(void)
{
	NRF24_WriteRegister(0x07, 0x70);
}
