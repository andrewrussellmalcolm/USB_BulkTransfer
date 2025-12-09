/*
 * usbd_vendor.c
 *
 *  Created on: Aug 16, 2025
 *      Author: andrew
 */

#include "usbd_ctlreq.h"
#include "usbd_vendor.h"
#include "usbd_def.h"      // for USBD_HandleTypeDef and USBD_LL_* prototypes

#define VENDOR_IN_EP     0x81  // EP1 IN (device -> host)
#define VENDOR_OUT_EP    0x01  // EP1 OUT (host -> device)
#define VENDOR_EP_SIZE   64    // Full-speed packet size

extern USBD_HandleTypeDef hUsbDeviceFS;

static uint8_t USBD_Vendor_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_Vendor_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx);
static uint8_t USBD_Vendor_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum);
static uint8_t USBD_Vendor_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum);
static uint8_t *USBD_Vendor_GetCfgDesc(uint16_t *length);
/* Rx and Tx buffers for the Vendor class */
__ALIGN_BEGIN static uint8_t VendorRxBuffer[VENDOR_EP_SIZE] __ALIGN_END;
__ALIGN_BEGIN static uint8_t VendorTxBuffer[VENDOR_EP_SIZE] __ALIGN_END;

/* Class callbacks structure */
USBD_ClassTypeDef USBD_Vendor =
{
  USBD_Vendor_Init,
  USBD_Vendor_DeInit,
  NULL, // Setup
  NULL, // EP0_TxSent
  NULL, // EP0_RxReady
  USBD_Vendor_DataIn,
  USBD_Vendor_DataOut,
  NULL, // SOF
  NULL, // IsoINIncomplete
  NULL, // IsoOUTIncomplete
  NULL, // GetHSConfigDescriptor
  USBD_Vendor_GetCfgDesc,
  NULL,
  NULL
};

__ALIGN_BEGIN static uint8_t USBD_Vendor_CfgDesc[32] __ALIGN_END =
{
  /* Configuration Descriptor */
  0x09,                          // bLength
  USB_DESC_TYPE_CONFIGURATION,   // bDescriptorType
  32, 0x00,                      // wTotalLength (9+9+7+7 = 32 bytes)
  0x01,                          // bNumInterfaces
  0x01,                          // bConfigurationValue
  0x00,                          // iConfiguration
  0xC0,                          // bmAttributes: self powered
  0x32,                          // bMaxPower (100 mA)

  /* Interface Descriptor */
  0x09,                          // bLength
  USB_DESC_TYPE_INTERFACE,       // bDescriptorType
  0x00,                          // bInterfaceNumber
  0x00,                          // bAlternateSetting
  0x02,                          // bNumEndpoints
  0xFF,                          // bInterfaceClass (Vendor Specific)
  0x00,                          // bInterfaceSubClass
  0x00,                          // bInterfaceProtocol
  0x00,                          // iInterface

  /* Endpoint Descriptor (OUT) */
  0x07,                          // bLength
  USB_DESC_TYPE_ENDPOINT,        // bDescriptorType
  VENDOR_OUT_EP,                 // bEndpointAddress (0x01 = EP1 OUT)
  0x02,                          // bmAttributes (Bulk)
  LOBYTE(VENDOR_EP_SIZE),        // wMaxPacketSize
  HIBYTE(VENDOR_EP_SIZE),
  0x00,                          // bInterval (ignored for bulk)

  /* Endpoint Descriptor (IN) */
  0x07,                          // bLength
  USB_DESC_TYPE_ENDPOINT,        // bDescriptorType
  VENDOR_IN_EP,                  // bEndpointAddress (0x81 = EP1 IN)
  0x02,                          // bmAttributes (Bulk)
  LOBYTE(VENDOR_EP_SIZE),        // wMaxPacketSize
  HIBYTE(VENDOR_EP_SIZE),
  0x00                           // bInterval
};

static uint8_t *USBD_Vendor_GetCfgDesc(uint16_t *length)
{
  *length = sizeof(USBD_Vendor_CfgDesc);
  return USBD_Vendor_CfgDesc;
}

/* Init */
static uint8_t USBD_Vendor_Init(USBD_HandleTypeDef *pdev, uint8_t cfgidx)
{
  USBD_LL_OpenEP(pdev, VENDOR_IN_EP,  USBD_EP_TYPE_BULK, VENDOR_EP_SIZE);
  USBD_LL_OpenEP(pdev, VENDOR_OUT_EP, USBD_EP_TYPE_BULK, VENDOR_EP_SIZE);

  /* Prepare OUT endpoint to receive first packet */
  USBD_LL_PrepareReceive(pdev, VENDOR_OUT_EP, VendorRxBuffer, VENDOR_EP_SIZE);

  return USBD_OK;
}

static uint8_t USBD_Vendor_DeInit(USBD_HandleTypeDef *pdev, uint8_t cfgidx)
{
  USBD_LL_CloseEP(pdev, VENDOR_IN_EP);
  USBD_LL_CloseEP(pdev, VENDOR_OUT_EP);
  return USBD_OK;
}

/* Called when host sends data */
static uint8_t USBD_Vendor_DataOut(USBD_HandleTypeDef *pdev, uint8_t epnum)
{
  // process received data in VendorRxBuffer
  uint32_t len = USBD_LL_GetRxDataSize(pdev, epnum);

  // re-arm OUT endpoint for next packet
  USBD_LL_PrepareReceive(pdev, VENDOR_OUT_EP, VendorRxBuffer, VENDOR_EP_SIZE);
  return USBD_OK;
}

/* Called when IN transfer completes */
static uint8_t USBD_Vendor_DataIn(USBD_HandleTypeDef *pdev, uint8_t epnum)
{
  // transmission done
  return USBD_OK;
}

/* Application API to send data */
uint8_t USBD_Vendor_Send(uint8_t *buf, uint16_t len)
{
  return USBD_LL_Transmit(&hUsbDeviceFS, VENDOR_IN_EP, buf, len);
}

