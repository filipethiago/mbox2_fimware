/* usb_audio.c
 * Responsável por lidar com a interface USB Audio usando TinyUSB.
 * Este arquivo envia e recebe áudio USB e interage com audio.c para processar os dados.
 */

#include "tusb.h"
#include "audio.h"

// Buffer temporário para dados de saída (do host para o DAC)
static uint8_t usb_audio_rx_buffer[CFG_TUD_AUDIO_EP_SZ_OUT];

// Callback chamado quando o host envia dados de áudio (OUT)
void tud_audio_tx_done_cb(uint8_t itf, uint8_t ep_in)
{
    (void) itf;
    (void) ep_in;
    // Envia os dados de saída para o I2S (DAC via audio.c)
    audio_usb_tx_callback();
}

// Callback chamado quando o host solicita dados de entrada (IN)
// Isso envia dados capturados do ADC via I2S (preenchidos em audio.c)
uint16_t tud_audio_read_cb(uint8_t rhport, uint8_t itf, uint8_t *buffer, uint16_t bufsize)
{
    (void) rhport;
    (void) itf;

    // Recebe dados do ADC e escreve no buffer USB
    return audio_usb_read(buffer, bufsize);
}

// Callback chamado quando dados são recebidos do host (OUT endpoint)
// Preenche o buffer usb_audio_rx_buffer e passa para audio.c
void tud_audio_write_cb(uint8_t rhport, uint8_t itf, uint8_t const *data, uint16_t len)
{
    (void) rhport;
    (void) itf;

    if (len > sizeof(usb_audio_rx_buffer)) len = sizeof(usb_audio_rx_buffer);

    // Copia dados recebidos para o buffer
    memcpy(usb_audio_rx_buffer, data, len);

    // Envia para processamento (DAC)
    audio_usb_write(usb_audio_rx_buffer, len);
} 

// Opcional: chamada na inicialização USB
void usb_audio_init(void)
{
    // Inicialização do TinyUSB se necessário
    tusb_init();
} 

// Função para ser chamada no loop principal
void usb_audio_task(void)
{
    tud_task(); // TinyUSB device task handler
}
