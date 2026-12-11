#ifndef NRF24_H
#define HRF24_H

#include "main.h"
#include <stdbool.h>

bool NRF24_Init(void);



uint8_t NRF24_ReadRegister(uint8_t reg);
void NRF24_WriteRegister(uint8_t reg, uint8_t value);
void NRF24_WriteBuffer(uint8_t reg, uint8_t *data, uint8_t size);
void NRF24_ReadBuffer(uint8_t reg, uint8_t *data, uint8_t size);
void NRF24_SetTxAddress(uint8_t *address);
void NRF24_SetRxAddress(uint8_t *address);
void NRF24_FlushTX(void);
void NRF24_WritePayload(uint8_t *data, uint8_t size);
uint8_t NRF24_GetStatus(void);
void NRF24_Send(void);
void NRF24_ClearMaxRt(void);
uint8_t NRF24_GetFifoStatus(void);
void NRF24_ClearInterrupts(void);

#endif
