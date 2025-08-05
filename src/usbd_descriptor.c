#include "usbd_descriptor.h"
#include "usbd_core.h"
#include "usbd_conf.h"
#include "usbd_ctlreq.h"

// USB Standard Device Descriptor
__ALIGN_BEGIN static uint8_t USBD_DeviceDesc[USB_LEN_DEV_DESC] __ALIGN_END =
{
    0x12,                       // bLength
    USB_DESC_TYPE_DEVICE,      // bDescriptorType
    0x00, 0x02,                 // bcdUSB = 2.00
    0x00,                       // bDeviceClass (Defined in interface)
    0x00,                       // bDeviceSubClass
    0x00,                       // bDeviceProtocol
    USB_MAX_EP0_SIZE,          // bMaxPacketSize
    LOBYTE(USB_AUDIO_VID), HIBYTE(USB_AUDIO_VID),   // idVendor
    LOBYTE(USB_AUDIO_PID), HIBYTE(USB_AUDIO_PID),   // idProduct
    0x00, 0x01,                 // bcdDevice
    USBD_IDX_MFC_STR,          // iManufacturer
    USBD_IDX_PRODUCT_STR,      // iProduct
    USBD_IDX_SERIAL_STR,       // iSerialNumber
    0x01                        // bNumConfigurations
};

// USB LangID string
__ALIGN_BEGIN static uint8_t USBD_LangIDDesc[USB_LEN_LANGID_STR_DESC] __ALIGN_END =
{
    USB_LEN_LANGID_STR_DESC,
    USB_DESC_TYPE_STRING,
    LOBYTE(USB_AUDIO_LANGID_STRING),
    HIBYTE(USB_AUDIO_LANGID_STRING),
};

// Helper to convert ASCII to USB string descriptor
static void USBD_GetString(const char* desc, uint8_t* buf, uint16_t* len)
{
    uint8_t idx = 0;

    if (desc)
    {
        *len = (uint16_t)(USBD_GetLen((uint8_t*)desc) * 2 + 2);
        buf[0] = *len;
        buf[1] = USB_DESC_TYPE_STRING;

        desc++;
        while (*desc != '\0')
        {
            buf[2 + idx++] = *desc++;
            buf[2 + idx++] = 0;
        }
    }
}

uint8_t* USBD_AUDIO_DeviceDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    *length = sizeof(USBD_DeviceDesc);
    return USBD_DeviceDesc;
}

uint8_t* USBD_AUDIO_LangIDStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    *length = sizeof(USBD_LangIDDesc);
    return USBD_LangIDDesc;
}

uint8_t* USBD_AUDIO_ManufacturerStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    static uint8_t desc[64];
    USBD_GetString(USB_AUDIO_MANUFACTURER_STRING, desc, length);
    return desc;
}

uint8_t* USBD_AUDIO_ProductStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    static uint8_t desc[64];
    USBD_GetString(USB_AUDIO_PRODUCT_STRING, desc, length);
    return desc;
}

uint8_t* USBD_AUDIO_SerialStrDescriptor(USBD_SpeedTypeDef speed, uint16_t* length)
{
    static uint8_t desc[64];
    USBD_GetString(USB_AUDIO_SERIAL_STRING, desc, length);
    return desc;
}

// Exported descriptor callbacks
USBD_DescriptorsTypeDef AUDIO_Desc =
{
    USBD_AUDIO_DeviceDescriptor,
    USBD_AUDIO_LangIDStrDescriptor,
    USBD_AUDIO_ManufacturerStrDescriptor,
    USBD_AUDIO_ProductStrDescriptor,
    USBD_AUDIO_SerialStrDescriptor,
    NULL,
};
