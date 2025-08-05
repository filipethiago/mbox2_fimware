// audio.h - Header para operações relacionadas ao processamento de áudio
#ifndef AUDIO_H
#define AUDIO_H

#include <stdint.h>
#include <stdbool.h>

// Tamanho dos buffers de áudio (exemplo: 48kHz * 2 canais * 3 bytes = 288 bytes por ms)
#define AUDIO_BUFFER_SIZE 288

// Buffers para transmissão (TX) e recepção (RX) de áudio
extern uint8_t audio_rx_buffer[AUDIO_BUFFER_SIZE]; // Dados do host (playback)
extern uint8_t audio_tx_buffer[AUDIO_BUFFER_SIZE]; // Dados para o host (captura)

// Inicializa o pipeline de áudio
void audio_init(void);

// Chamado quando o host envia dados de áudio USB (playback)
void audio_usb_rx_callback(const uint8_t* data, uint16_t len);

// Chamado quando o host requisita dados de áudio (captura)
uint16_t audio_usb_tx_callback(uint8_t* buffer, uint16_t max_len);

// Chamado quando uma recepção I2S é completada (ADC)
void audio_i2s_rx_complete_callback(void);

// Chamado quando uma transmissão I2S é completada (DAC)
void audio_i2s_tx_complete_callback(void);

#endif // AUDIO_H
