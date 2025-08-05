// audio.c
#include "audio.h"
#include "i2s_interface.h"
#include "tusb.h"

// Buffer de áudio para transmissão e recepção (full duplex, 2 canais, 24 bits = 3 bytes)
#define AUDIO_BUFFER_SIZE  192  // tamanho em bytes (ajuste conforme EP size)
static uint8_t audio_tx_buffer[AUDIO_BUFFER_SIZE]; // dados para enviar ao host (captura ADC via I2S)
static uint8_t audio_rx_buffer[AUDIO_BUFFER_SIZE]; // dados recebidos do host (para DAC via I2S)

// Variável para indicar se há dados prontos para envio USB
static volatile bool audio_tx_ready = false;

// Inicializa o módulo de áudio
void audio_init(void)
{
    i2s_init(); // Inicializa I2S (ADC + DAC)
}

// Função chamada pelo TinyUSB para ler dados do host (USB OUT endpoint)
// Dados recebidos do PC para saída no DAC via I2S
uint16_t audio_usb_read(uint8_t *buffer, uint16_t bufsize)
{
    if (bufsize > AUDIO_BUFFER_SIZE) bufsize = AUDIO_BUFFER_SIZE;
    for (uint16_t i = 0; i < bufsize; i++)
    {
        audio_rx_buffer[i] = buffer[i];
    }
    i2s_send(audio_rx_buffer, bufsize);
    return bufsize;
}

// Função chamada periodicamente para capturar dados do ADC via I2S e enviar ao host (USB IN endpoint)
void audio_usb_write_task(void)
{
    if (tud_audio_ready())
    {
        i2s_receive(audio_tx_buffer, AUDIO_BUFFER_SIZE);
        tud_audio_write(audio_tx_buffer, AUDIO_BUFFER_SIZE);
        tud_audio_write_flush(); // força envio imediato
    }
}

// Callback que pode ser usado para eventos USB (não obrigatório)
void audio_usb_task(void)
{
    tud_task();
    audio_usb_write_task();
}
