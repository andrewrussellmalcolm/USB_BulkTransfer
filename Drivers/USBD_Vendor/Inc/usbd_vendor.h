/*
 * usbd_vendor.h
 *
 *  Created on: Aug 16, 2025
 *      Author: andrew
 */

#ifndef USBD_VENDOR_INC_USBD_VENDOR_H_
#define USBD_VENDOR_INC_USBD_VENDOR_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "usbd_ioreq.h"

/* Endpoint Addresses */
#define VENDOR_IN_EP      0x81   // EP1 IN (device -> host)
#define VENDOR_OUT_EP     0x01   // EP1 OUT (host -> device)

/* Endpoint Packet Size */
#if (USB_MAX_EP0_SIZE == 64)
#define VENDOR_EP_SIZE    64     // Full-speed: 64 bytes
#else
#define VENDOR_EP_SIZE    512    // High-speed: up to 512
#endif

/* Vendor-specific USB Class Codes */
#define VENDOR_CLASS_CODE       0xFF
#define VENDOR_SUBCLASS_CODE    0x00
#define VENDOR_PROTOCOL_CODE    0x00

/* External reference to the class driver */
extern USBD_ClassTypeDef USBD_Vendor;

/* User API */
uint8_t USBD_Vendor_Send(uint8_t *buf, uint16_t len);

#ifdef __cplusplus
}
#endif


#endif /* USBD_VENDOR_INC_USBD_VENDOR_H_ */
