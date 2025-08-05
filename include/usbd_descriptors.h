#ifndef __USBD_DESCRIPTOR_H__
#define __USBD_DESCRIPTOR_H__

#include "usbd_def.h"

#define USB_AUDIO_VID            0x1234  // Pode ser substituído por VID real
#define USB_AUDIO_PID            0x5678  // Pode ser substituído por PID real
#define USB_AUDIO_LANGID_STRING  0x0409  // Inglês (EUA)
#define USB_AUDIO_MANUFACTURER_STRING "Digidesign"
#define USB_AUDIO_PRODUCT_STRING     "Mbox2mini"
#define USB_AUDIO_SERIAL_STRING      "00000001"

#define USB_AUDIO_CONFIG_DESC_SIZ    109
#define USB_AUDIO_INTERFACE_COUNT    2  // Audio Control + Audio Streaming

extern USBD_DescriptorsTypeDef AUDIO_Desc;

#endif /* __USBD_DESCRIPTOR_H__ */
