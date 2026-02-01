/*
 * app.h
 *
 *  Created on: 12 thg 12, 2025
 *      Author: ADMIN
 */

#ifndef APP_H_
#define APP_H_

#pragma once

#include "app/framework/include/af.h"

#ifndef AVDD_USING
#define AVDD_USING   1
#endif // AVDD_USING

#define ENDEV_ENDPOINT_NUMBER     UINT8_C(1)
#define COORD_ENDPOINT_NUMBER     UINT8_C(1)
#define COORD_ENDPOINT_NODEID     0x0000

#define BATTERY_CHECK_INTERVAL_MS     10000
#define BUTTON_CHECK_INTERVAL_MS      50
#define FINGERPRINT_CHECK_INTERVAL_MS 200
#define ADC_MAX_VAL                   4096
#define VREF_INTERNAL_MV              1250  // Internal VREF (Bandgap) dien hinh la 1.25v (1250mV)
#define HAVE_CURRENT_NWK_KEY          false

//#define LOW_LEVEL_STACK_API_USING 1

#define APP_ASSERT(func_call) \
  do { \
      if(func_call != EMBER_ZCL_STATUS_SUCCESS) { \
          sl_zigbee_zcl_debug_println("Function %s return Error !", #func_call); \
          EFM_ASSERT(false); \
      } \
}while(0)

// ======== PROTOTYPE GLOBAL FUNCTION ========

/**
 * @brief Ham debug xem so luong endpoint hien da co tren thiet bi (ZAP)
 * @retval Tra ve trang thai cua ham
 */
EmberAfStatus debugScanAllEndpoints(void);

/**
 * @brief Protoype xu ly event Rejoin cua End Device
 * @param event
 */
void rejoin_event_handler(sl_zigbee_event_t *event);

/**
 * @brief Power Configuration Callback function
 * @param event
 *
 * @note
 * Event duoc kick-start lan dau khi Network-Up voi delay la 5s
 * Cac chu ky sau se duoc trigger voi thoi gian lau hon de tiet kiem nang luong
 */
void battery_report_event_handler(sl_zigbee_event_t *event);

/**
 * @brief API callback event thuc thi flow cua module cam bien
 * @param event
 *
 * @note
 * Event nay chi duoc Trigger khi bam nut va khong duoc schedule
 * chay lien tuc theo chu ky de tranh bi loi
 */
void zw111_event_handler(sl_zigbee_event_t *event);

/**
 * @brief API callback event polling viec bam button tu nguoi dung
 * @param event
 */
void button_event_handler(sl_zigbee_event_t *event);

#endif /* APP_H_ */
