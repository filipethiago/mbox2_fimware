#ifndef __USBD_DEF_H__
#define __USBD_DEF_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Tipos de descritor USB
 */
#define USB_DESC_TYPE_DEVICE                    0x01
#define USB_DESC_TYPE_CONFIGURATION             0x02
#define USB_DESC_TYPE_STRING                    0x03
#define USB_DESC_TYPE_INTERFACE                 0x04
#define USB_DESC_TYPE_ENDPOINT                  0x05
#define USB_DESC_TYPE_DEVICE_QUALIFIER          0x06
#define USB_DESC_TYPE_OTHER_SPEED_CONFIGURATION 0x07
#define USB_DESC_TYPE_INTERFACE_POWER           0x08
#define USB_DESC_TYPE_CS_INTERFACE              0x24
#define USB_DESC_TYPE_CS_ENDPOINT               0x25

/**
 * @brief Tipos de transferência USB
 */
#define USB_EP_TYPE_CONTROL     0x00
#define USB_EP_TYPE_ISOCHRONOUS 0x01
#define USB_EP_TYPE_BULK        0x02
#define USB_EP_TYPE_INTERRUPT   0x03

/**
 * @brief Direções de endpoint
 */
#define USB_EP_DIR_OUT          0x00
#define USB_EP_DIR_IN           0x80

/**
 * @brief Conversor de valores 16 bits para little endian
 */
#define WBVAL(x)    ((x) & 0xFF), (((x) >> 8) & 0xFF)

/**
 * @brief Macros úteis
 */
#define USB_MAX_EP_NUM          4     // Máximo de endpoints suportados (ajuste conforme necessário)
#define USB_MAX_PACKET_SIZE     192   // 48 samples * 2ch * 2 bytes
#define USB_AUDIO_INTERFACE_NUM 1     // Interface principal de áudio

#ifdef __cplusplus
}
#endif

#endif /* __USBD_DEF_H__ */
