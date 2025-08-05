#ifndef I2S_H
#define I2S_H

#include <stdint.h>
#include <stdbool.h>

#define I2S_BUFFER_SIZE 384  // Exemplo: buffer para 48kHz 24-bit stereo (ajuste conforme necessidade)

// Inicializa o periférico I2S e DMA para full-duplex
void i2s_init(void);

// Inicia a recepção via DMA (ADC -> MCU)
void i2s_start_rx(void);

// Inicia a transmissão via DMA (MCU -> DAC)
void i2s_start_tx(void);

// Buffers públicos para áudio
extern uint16_t i2s_rx_buffer[I2S_BUFFER_SIZE];
extern uint16_t i2s_tx_buffer[I2S_BUFFER_SIZE];

// Funções para callbacks DMA (devem ser chamadas nas interrupções DMA)
void i2s_rx_complete_callback(void);
void i2s_tx_complete_callback(void);

#endif // I2S_H
