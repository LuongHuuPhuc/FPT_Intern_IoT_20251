/*
 * app.h
 *
 *  Created on: 12 thg 12, 2025
 *      Author: ADMIN
 */

#ifndef APP_H_
#define APP_H_

#ifndef THIS_MACRO
#define THIS_MACRO
#endif // THIS_MACRO

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus

#include "app/framework/include/af.h"
#include "app/framework/util/attribute-storage.h"
#include "app/framework/plugin/reporting/reporting.h"
#include "app/framework/plugin/network-creator/network-creator.h"
#include "app/util/zigbee-framework/zigbee-device-library.h"

#ifndef NETWORK_CREATOR_API_USING
//#define NETWORK_CREATOR_API_USING  1
#endif // NETWORK_CREATOR_API

#ifndef LOW_LEVEL_STACK_API_USING
#define LOW_LEVEL_STACK_API_USING 1
#endif // LOW_LEVEL_STACK_API_USING

#define ENDDEVICE_ENDPOINT_NUM    1U
#define COORD_ENDPOINT_NUM        1U
#define COORD_ENDPOINT_NODEID     0x0000

#define PAN_ID                    0x1234
#define RADIO_CHANNEL             15
#define TX_POWER_DBM              3

#define ZDO_BIND_REQ_CLUSTER_ID   ZCL_POWER_CONFIG_CLUSTER_ID
#define ZDO_PROFILE_ID            0x0000
#define ZDO_ENDPOINT              0

#define APP_ASSERT(func_call) \
  do { \
      if(func_call != EMBER_ZCL_STATUS_SUCCESS) { \
          sl_zigbee_zcl_debug_println("Function %s return Error !", #func_call); \
          EFM_ASSERT(false); \
      } \
}while(0)

// ======== PROTOTYPE GLOBAL FUNCTION ========

extern EmberStatus emberSendZigDevRequest(EmberNodeId destination,
                                          uint16_t clusterId,
                                          EmberApsOption options,
                                          uint8_t *contents,
                                          uint8_t length);

/**
 * @brief Hàm thủ công gửi ZDO (Zigbee Device Object) Bind Request (Thay thế cho emberAfFillCommandZdoBindRequest)
 * Dung de tao va gui mot packet ZDO Bind Request toi node dich
 *
 * @details
 * Ham nay tu dong goi va gui 1 ban tin ZDO Bind Request de yeu cau thiet bi dich (thuong la EndDevice/Router)
 * them 1 entry vao bang Binding cua no
 *
 * Binding entry se lien ket:
 *  - (SrcEUI64 + SrcEndpoint + ClusterId)  -->  (DstEUI64 + DstEndpoint)
 *
 * @param targetNodeId NodeId cua thiet bi nhan yeu cau bind (thiet bi se luu binding)
 * @param srcEui EUI64 cua thiet bi nguon (IEEE address cua thiet bi se "bind")
 * @param srcEp EndPoint nguon trne thiet bi nguon
 * @param clusterId ClusterID can bind
 * @param dstEui EUI64 cua thiet bi dich (thuong la Coordinator)
 * @param dstEp EndPoint tren thiet bi dich
 *
 *
 * @note Binding la mot co che "lien ket dich gui" o tang Zigbee, cho phep mot thiet bi tu biet
 * phai gui ban tin cua mot cluster toi dau ma ung dung khong can mot lan gui lai phai chi dinh dia chi dich
 * - Binding la 1 entry duoc luu trong `Binding Table` duoc tao bang `ZDO Bind Request`
 * - No tra loi cho cau hoi "Gui toi dau ?"
 */
EmberStatus sendManualBindRequest(EmberNodeId targetNodeId,
                                  EmberEUI64 srcEui,
                                  uint8_t srcEp,
                                  EmberAfClusterId clusterId,
                                  EmberEUI64 dstEui,
                                  uint8_t dstEp);

/**
 * @brief Ham dam nhiem delay su kien truoc khi tien hanh thuc thi
 * @param event
 */
void config_delay_event_handler(sl_zigbee_event_t *event);

#ifdef __cplusplus
}
#endif // __cplusplus

#endif /* APP_H_ */
