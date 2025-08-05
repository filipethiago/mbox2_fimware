#ifndef _TUSB_CONFIG_H_
#define _TUSB_CONFIG_H_

// MCU type
#define CFG_TUSB_MCU OPT_MCU_STM32F4

// OS none
#define CFG_TUSB_OS OPT_OS_NONE

// RHPort 0 is device mode with full speed
#define CFG_TUSB_RHPORT0_MODE OPT_MODE_DEVICE

// Audio Class 1 configs
#define CFG_TUD_AUDIO 1

#define CFG_TUD_AUDIO_EP_SZ_IN 192
#define CFG_TUD_AUDIO_EP_SZ_OUT 192

#define CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_TX 2
#define CFG_TUD_AUDIO_FUNC_1_N_CHANNELS_RX 2

#define CFG_TUD_AUDIO_FUNC_1_FORMAT_1_N_BYTES_PER_SAMPLE_TX 3
#define CFG_TUD_AUDIO_FUNC_1_FORMAT_1_N_BYTES_PER_SAMPLE_RX 3

#define CFG_TUD_AUDIO_FUNC_1_FORMAT_1_SUBSLOT_SIZE_TX 3
#define CFG_TUD_AUDIO_FUNC_1_FORMAT_1_SUBSLOT_SIZE_RX 3

#define CFG_TUD_AUDIO_ENABLE_EP_IN 1
#define CFG_TUD_AUDIO_ENABLE_EP_OUT 1

// Buffer size para requests de controle (ajuste conforme necessário)
#define CFG_TUD_AUDIO_FUNC_1_CTRL_BUF_SZ 64

// Número de interfaces AS (Audio Streaming)
#define CFG_TUD_AUDIO_FUNC_1_N_AS_INT 2

// Comprimento do descritor (ajustar conforme descritor)
#define CFG_TUD_AUDIO_FUNC_1_DESC_LEN  (TUD_AUDIO_DESC_LENGTH + TUD_AUDIO_STREAMING_DESC_LENGTH*CFG_TUD_AUDIO_FUNC_1_N_AS_INT)

// Endpoint máximo IN/OUT (pode ser o mesmo que CFG_TUD_AUDIO_EP_SZ_IN/OUT)
#define CFG_TUD_AUDIO_EP_IN_SZ 192
#define CFG_TUD_AUDIO_EP_OUT_SZ 192

#endif
