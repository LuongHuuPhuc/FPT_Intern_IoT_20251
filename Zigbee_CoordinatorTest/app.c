/***************************************************************************//**
 * @file app.c
 * @brief Callbacks implementation and application specific code.
 *******************************************************************************
 * # License
 * <b>Copyright 2021 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * The licensor of this software is Silicon Laboratories Inc. Your use of this
 * software is governed by the terms of Silicon Labs Master Software License
 * Agreement (MSLA) available at
 * www.silabs.com/about-us/legal/master-software-license-agreement. This
 * software is distributed to you in Source Code format and is governed by the
 * sections of the MSLA applicable to Source Code.
 *
 ******************************************************************************/

/* BEGIN -------------------------------------------------------------- */
/* Luong Huu Phuc - 2025/12/11 */

// COORDINATOR CONFIGURATION - Thiet bi Client nhan du lieu tu nhieu Node/EndDevice (Server)

#include "stdio.h"
#include "stdint.h"
#include "stdbool.h"
#include "app.h"
#include "em_cmu.h"
#include "em_adc.h"
#include "em_emu.h"
#include "em_assert.h"

// Flag de kiem tra trang thai form in network cua Coordinator
static bool formInProgress = false;
static EmberNodeId targetNodeIdToConfig = EMBER_NULL_NODE_ID;
static EmberEUI64 targetEui64ToConfig;

// Khai báo sự kiện (Event)
sl_zigbee_event_t config_delay_event;

// ======== PROTOTYPE CALLBACK & STATIC FUNCTION ========

/**
 * @brief Init callback
 * Application Init function
 * @retval No return
 */
void emberAfMainInitCallback(void);

/**
 * @brief Ham callback de Coordinator nhan tu EndDevice
 * Sau khi Subcribe de nhan Report tu EndDevice
 * Callback này tự động chạy khi Coordinator nhận được bất kỳ báo cáo nào từ thiết bị con
 *
 * @details Report bao gom cac gia tri attribute thay doi cua Cluster
 * Khong co `attributeId` truyen rieng vi 1 Report co the chua N Attirbute
 *
 * Format thuc cua Report Attribute
 * | AttrID (2B) | DataType (1B) | Data (N bytes) |
 * | AttrID (2B) | DataType (1B) | Data (N bytes) |
 * | ... |
 *
 * @note
 * Ham nay chi duoc goi khi thoa man dong thoi:
 *  1. Frame vao dung EndPoint ma application framework quan ly
 *  2. EndPoint do co cluster tuong ung
 *  3. Message duoc coi la ZCL Report Attributes hop le va duoc Framework route toi Cluster Handler
 *
 * @retval Tra ve trang thai callback (true = thanh cong)
 */
bool emberAfReportAttributesCallback(EmberAfClusterId clusterId, uint8_t *buffer, uint16_t bufLen);

/**
 * @brief
 * @param newNodeId
 * @param newNodeEui64
 * @param parentOfNewNode
 * @param status
 * @param decision
 */
void emberAfTrustCenterJoinCallback(EmberNodeId newNodeId,
                                    EmberEUI64 newNodeEui64,
                                    EmberNodeId parentOfNewNode,
                                    EmberDeviceUpdate status,
                                    EmberJoinDecision decision);

/**
 * @brief Ham callback de kiem tra trang thai cua stack Zigbee
 * cu the la kiem tra trang thai form network cua Coordinator
 *
 * Khong nen form/join network trong main vi stack chua san sang
 * -> Reset loop vinh vien
 *
 * @param status Trang thai tra ve
 */
void emberAfStackStatusCallback(EmberStatus status);

/**
 * @note Ham bat goi tin thu cong (Manual Report Capture)
 * (Thay thế cho emberAfReportAttributesCallback() neu muon bat tung packet nhan duoc)
 */
bool emberAfPreCommandReceivedCallback(EmberAfClusterCommand* cmd);

/**
 * @brief Ham cau hinh Report cho Coordinator
 * @param nodeId
 *
 * @note Zigbee Reporting la co che subcription-based (giong publish-subcribe)
 * Voi Coordinator se subcribe den topic cua End Device cung cap
 * De End Device co the gui duoc Attribute chua data thi can Coordinator
 * phai co "form mau" de End device co the biet lam theo
 */
static void configureBatteryReporting(EmberNodeId nodeId, EmberEUI64 targetEui64);

/* ----------------------------------------------------------- */

void emberAfMainInitCallback(void){
  // Khoi tao Zigbee Application Framework
  sli_zigbee_af_call_inits();

  // Khoi tao event delay
  sl_zigbee_event_init(&config_delay_event, config_delay_event_handler);

  emberAfCorePrintln("[COORD] Zigbee Application Framework OK !");
}

/* ----------------------------------------------------------- */

void config_delay_event_handler(sl_zigbee_event_t *event) {
    sl_zigbee_event_set_inactive(event);

    if (targetNodeIdToConfig != EMBER_NULL_NODE_ID) {
        emberAfCorePrintln("[COORD] Timer expired. Executing Config now...");

        // NodeID cua EndDevice
        configureBatteryReporting(targetNodeIdToConfig, targetEui64ToConfig);
    }
}

/* ----------------------------------------------------------- */

EmberStatus sendManualBindRequest(EmberNodeId targetNodeId,
                                  EmberEUI64 srcEui,
                                  uint8_t srcEp,
                                  EmberAfClusterId clusterId,
                                  EmberEUI64 dstEui,
                                  uint8_t dstEp) {

    // Cấu trúc gói tin ZDO Bind Request (22 bytes)
    // [Sequence (1)] [SrcEUI (8)] [SrcEP (1)] [Cluster (2)] [AddrMode (1)] [DstEUI (8)] [DstEP (1)]
    uint8_t payload[22] = {0};
    uint8_t *p = payload;

    // 1. Transaction Sequence Number (Tự đặt số bất kỳ)
    *p++ = emberNextZigbeeSequenceNumber();

    // 2. Source EUI64 (Thiet bi se luu binding - End Device)
    MEMCOPY(p, srcEui, EUI64_SIZE);
    p += EUI64_SIZE;

    // 3. Source Endpoint
    *p++ = srcEp;

    // 4. Cluster ID (Little Endian)
    *p++ = (uint8_t)(clusterId & 0xFF);
    *p++ = (uint8_t)((clusterId >> 8) & 0xFF);

    // 5. Destination Address Mode (0x03 = 64-bit Extended Address)
    *p++ = 0x03;

    // 6. Destination EUI64 (Coordinator)
    MEMCOPY(p, dstEui, EUI64_SIZE);
    p += EUI64_SIZE;

    // 7. Destination Endpoint
    *p++ = dstEp;

    uint8_t payload_len = (uint8_t)(p - payload);

#ifdef LOW_LEVEL_STACK_API_USING

    // 1. Tao message buffer trong stack
    EmberMessageBuffer msg = emberFillLinkedBuffers(payload, payload_len);
    if(msg == EMBER_NULL_MESSAGE_BUFFER){
        return EMBER_NO_BUFFERS;
    }

    // 2. Cau hinh khung truyen APS gui den ZDO
    EmberApsFrame apsFrame;
    MEMSET(&apsFrame, 0, sizeof(apsFrame));

    apsFrame.profileId = ZDO_PROFILE_ID;
    apsFrame.clusterId = ZDO_BIND_REQ_CLUSTER_ID;
    apsFrame.sourceEndpoint = ZDO_ENDPOINT;
    apsFrame.destinationEndpoint = ZDO_ENDPOINT;
    apsFrame.options = EMBER_APS_OPTION_RETRY; // Bật tính năng gửi lại nếu lỗi

    // 3. Gui unicast
    EmberStatus ret = emberSendUnicast(EMBER_OUTGOING_DIRECT, targetNodeId, &apsFrame, msg);

    // 4. Giai phong buffer neu stack khong tu giu ownership
    emberReleaseMessageBuffer(msg);
    return ret;

#else

    // Gửi gói tin đi
    return emberSendZigDevRequest(targetNodeId,
                                  ZDO_BIND_REQ_CLUSTER_ID,
                                  EMBER_APS_OPTION_RETRY,
                                  payload,
                                  payload_len);

#endif // LOW_LEVEL_STACK_API_USING

}

/* ----------------------------------------------------------- */

void emberAfStackStatusCallback(EmberStatus status){
  emberAfCorePrintln("[COORD] Stack staus: 0x%X", status);
  EmberStatus ret;

  /* Coordinator Network forming (Zigbee Layer) */

  // NETWORK DOWN status
  if(status == EMBER_NETWORK_DOWN && !formInProgress){
      emberAfCorePrintln("[COORD] Starting network creator...");

      formInProgress = true;

      // FORM Network
#ifdef NETWORK_CREATOR_API_USING

      /* Dung cai nay thi moi lan Form mang no lai tao ra PanID va CH moi */
      emberAfPluginNetworkCreatorStart(false);
      emberAfCorePrintln("[COORD] Forming network...");

#elif defined(LOW_LEVEL_STACK_API_USING) // Not defined

      EmberInitialSecurityState securityState = {0};
      EmberKeyData preconfiguredKey = {
          .contents = {
              0x01,0x03,0x05,0x07,
              0x09,0x0B,0x0D,0x0F,
              0x00,0x02,0x04,0x06,
              0x08,0x0A,0x0C,0x0E
          }
      };
      securityState.bitmask =
          EMBER_HAVE_PRECONFIGURED_KEY |
          EMBER_REQUIRE_ENCRYPTED_KEY;

      memcpy(securityState.preconfiguredKey.contents, emberKeyContents(&preconfiguredKey), EMBER_ENCRYPTION_KEY_SIZE);

      // Neu form/join mang dung security thi phai goi ham nay truoc
      ret = emberSetInitialSecurityState(&securityState);
      if(ret == EMBER_SUCCESS){
          emberAfCorePrintln("[COORD] Security Parameters set successfully !");
      }
      else if(ret == EMBER_SECURITY_CONFIGURATION_INVALID){
          emberAfCorePrintln("[COORD] Security Parameters config invalid !");
          EFM_ASSERT(false);
      }else if(ret == EMBER_KEY_INVALID){
          emberAfCorePrintln("[COORD] Key value is invalid or reversed !");
          EFM_ASSERT(false);
      }else{
          emberAfCorePrintln("[COORD] Security Parameters Error: %d", ret);
          EFM_ASSERT(false);
      }

      EmberNetworkParameters params = {0};
      params.panId = PAN_ID;
      params.radioChannel = RADIO_CHANNEL;
      params.radioTxPower = TX_POWER_DBM;
      params.joinMethod = EMBER_USE_MAC_ASSOCIATION;
      uint8_t extPanId[8] = { 0xAA,0xBB,0xCC,0xDD,0x11,0x22,0x33,0x44 };
      memcpy(params.extendedPanId, extPanId, 8);

      // Coordinator tu dong form network khi boot
      ret = emberFormNetwork(&params);
      if(ret != EMBER_SUCCESS){
          emberAfCorePrintln("[COORD] Form network FAILED: 0x%X", ret);
          EFM_ASSERT(false);
      }

      emberAfCorePrintln("[COORD] Forming network...Form result: 0x%X", ret);

#endif // NETWORK_CREATOR_API_USING
  }

  // NETWORK UP status
  else if(status == EMBER_NETWORK_UP){
      formInProgress = false;
      emberAfCorePrintln("[COORD] Network UP !");
      emberAfCorePrintln("[COORD] Formed network | PAN: 0x%04X | CH: %d",
                         emberGetPanId(),
                         emberGetRadioChannel());
  }

  // NETWORK OPEN status
  else if(status == EMBER_NETWORK_OPENED){
      emberAfCorePrintln("[COORD] Network Opened !");
  }

  // NETWORK CLOSED status
  else if(status == EMBER_NETWORK_CLOSED){
      emberAfCorePrintln("[COORD] Network Closed !");
  }

  else{
      emberAfDebugPrintln("[COORD] Cannot be in Network...");
  }
}

/* ----------------------------------------------------------- */

void emberAfTrustCenterJoinCallback(EmberNodeId newNodeId,
                                    EmberEUI64 newNodeEui64,
                                    EmberNodeId parentOfNewNode,
                                    EmberDeviceUpdate status,
                                    EmberJoinDecision decision){

  emberAfCorePrintln("[COORD] TC join: node=0x%04X, status=0x%02X decision=0x%02X",
                     newNodeId, status, decision);

  if (status == EMBER_STANDARD_SECURITY_UNSECURED_JOIN || status == EMBER_STANDARD_SECURITY_SECURED_REJOIN) {
      emberAfCorePrintln("[COORD] Device JOIN OK: 0x%04X", newNodeId);

      // Set Endpoint dung truoc khi gui (Cau hinh tu Client de gui command den Server)
      emberAfSetCommandEndpoints(COORD_ENDPOINT_NUM, ENDDEVICE_ENDPOINT_NUM);

      targetNodeIdToConfig = newNodeId;
      MEMCOPY(targetEui64ToConfig, newNodeEui64, EUI64_SIZE);

      // Kich hoat Schedule Event voi chu ky 3s sau khi co End Device Join thanh cong
      sl_zigbee_event_set_delay_ms(&config_delay_event, 3000);
  }
}

/* ----------------------------------------------------------- */

bool emberAfReportAttributesCallback(EmberAfClusterId clusterId, uint8_t *buffer, uint16_t bufLen){
  emberAfCorePrintln("[COORD] Report cb: cluster = 0x%04X, Payload Legnth = %d", clusterId, bufLen);

  if(clusterId != ZCL_POWER_CONFIG_CLUSTER_ID) return false;

  // Buffer thuc chat la mang data Payload
  // Ben EndDevice gui Report theo kieu ReportAttributedRecord voi attributeLocation la Pointer tro den Payload
  /* Format nhan duoc: | AttrId (2B, little-endian) | DataType (1B) | Data (N bytes) | ... | */

  uint16_t index = 0;
  while(index + 3 <= bufLen){ // Toi thieu 2B attrId + 1B Type
      /* Parse data tu Payload */
      uint16_t attrId = emberAfGetInt16u(buffer, index, bufLen); // Attribute ID
      index += 2; // 2 bytes

      uint8_t type = buffer[index++]; // Data type
      uint8_t size = emberAfGetDataSize(type); // Data Size

      // Neu gia tri thuc te nhan duoc lon hon chieu dai mong doi
      if(index + size > bufLen){
          emberAfCorePrintln("[COORD] Report payload truncated (attr=0x%04X type=0x%02X size=%u)", attrId, type, size);
          break;
      }

      if (attrId == ZCL_BATTERY_PERCENTAGE_REMAINING_ATTRIBUTE_ID && type == ZCL_INT8U_ATTRIBUTE_TYPE){
          uint8_t batteryVal = buffer[index]; // Giá trị Pin (0-200)
          uint8_t percent = batteryVal / 2;   // Chia đôi ra % thực tế

          emberAfCorePrintln("\n>>> [COORD] Battery: %d%% (ZCL=%d) <<<\n", percent, batteryVal);
      }

      index += size;
  }
  return true;
}

/* ----------------------------------------------------------- */

bool emberAfPreCommandReceivedCallback(EmberAfClusterCommand* cmd){
    // 1. Bat goi tin thuoc cluster (Power Config - 0x0001)
    if (cmd->apsFrame->clusterId == ZCL_POWER_CONFIG_CLUSTER_ID){

        // Format Payload ZCL Report: [AttrID_L] [AttrID_H] [Type] [Data...]
        // Battery % Attribute ID la 0x0021.
        // Du lieu bat dau tu cmd->payloadStartIndex
        uint16_t index = cmd->payloadStartIndex;
        uint16_t bufLen = cmd->bufLen;
        uint8_t *buffer = cmd->buffer;

        // 2. Chi bat command "Report Attributes" (Mã lệnh 0x0A)
        if (cmd->commandId == ZCL_REPORT_ATTRIBUTES_COMMAND_ID){
            emberAfCorePrintln("[COORD] Got REPORT ATTR, payloadLen=%u", bufLen - index);

            // Quét qua buffer để tìm Attribute ID
            while (index + 3 <= bufLen){ // +3 vi toi thieu can 2 byte ID + 1 byte Type
                // Lấy Attribute ID
                uint16_t attrId = emberAfGetInt16u(buffer, index, bufLen); // Attribute ID
                index += 2;

                // Lấy Data Type
                uint8_t type = buffer[index++];
                uint8_t size = emberAfGetDataSize(type);
                if(index + size > bufLen) break;

                // Nếu đúng là Attribute ID
                if (attrId == ZCL_BATTERY_PERCENTAGE_REMAINING_ATTRIBUTE_ID && type == ZCL_INT8U_ATTRIBUTE_TYPE){
                    uint8_t batteryVal = buffer[index]; // Giá trị Pin (0-200)
                    uint8_t percent = batteryVal / 2;   // Chia đôi ra % thực tế

                    emberAfCorePrintln("\n>>> [COORD] Battery (raw): %d%% (ZCL=%d)<<<\n", percent, batteryVal);
                }

                // Nhảy đến attribute tiếp theo (nếu có)
                // (Hack: Giả sử data pin là 1 byte uint8, nên + 1. Code chuẩn cần hàm check type size)
                index += size;
            }
        }else if(cmd->commandId == ZCL_DEFAULT_RESPONSE_COMMAND_ID){
            if(bufLen - index >= 2){
                uint8_t rspToCmd = buffer[index + 0];
                uint8_t status = buffer[index + 1];
                emberAfCorePrintln("[COORD] Got DEFAULT RESPONSE COMMAND, toCmd=0x%02X, status=0x%02X", rspToCmd, status);
            }
        }else{
            emberAfCorePrintln("[COORD] CommandID is invalid");
            return false;
        }

    /* Bat goi tin tu Door Lock (0x0101) */
    } else if(cmd->apsFrame->clusterId == ZCL_DOOR_LOCK_CLUSTER_ID){
        emberAfCorePrintln("[COORD] RX ZCL: cluster=0x%04X cmdId=0x%02X dir=%d srcEp=%d dstEp=%d len=%u start=%u",
                           cmd->apsFrame->clusterId,
                           cmd->commandId,
                           cmd->direction,
                           cmd->apsFrame->sourceEndpoint,
                           cmd->apsFrame->destinationEndpoint,
                           cmd->bufLen,
                           cmd->payloadStartIndex);

        if (cmd->commandId == ZCL_OPERATION_EVENT_NOTIFICATION_COMMAND_ID
            && cmd->direction == ZCL_DIRECTION_SERVER_TO_CLIENT) {

            uint16_t i = cmd->payloadStartIndex;
            uint8_t *b = cmd->buffer;
            uint16_t end = cmd->bufLen;

            if (i + 1 + 1 + 2 > end) { // source + code + userId
                emberAfCorePrintln("[COORD] DoorLock notify payload too short");
                return false;
            }

            uint8_t eventSource = b[i++];
            uint8_t eventCode = b[i++];

            uint16_t userId = emberAfGetInt16u(b, i, end);
            i += 2;

            // pinOrRfidCode (octet string)
            if (i >= end) return false;
            uint8_t pinLen = b[i++];
            if (i + pinLen > end) return false;
            i += pinLen;

            // timestamp (uint32)
            if (i + 4 > end) return false;
            uint32_t ts = emberAfGetInt32u(b, i, end);
            i += 4;

            // data (octet string)
            if (i >= end) return false;
            uint8_t dataLen = b[i++];
            if (i + dataLen > end) return false;
            // Neu can doc Data thi Parse o day
            // i += dataLen;

            /* May bien nay chi de parse du lieu thoi, khong dung nen lam the nay de complier khong bao loi */
            (void)eventSource;
            (void)userId;
            (void)ts;

            if (eventCode == EMBER_ZCL_DOOR_LOCK_OPERATION_EVENT_CODE_FINGERPINT_UNLOCK) {
                emberAfCorePrintln(">>> [COORD] DOOR UNLOCKED");
            } else if (eventCode == EMBER_ZCL_DOOR_LOCK_OPERATION_EVENT_CODE_UNLOCK_INVALID_PIN_OR_ID) {
                emberAfCorePrintln(">>> [COORD] WRONG FINGERPRINT");
            }
        }
    }else{
        emberAfCorePrintln("[COORD] ClusterID got from apsFrame is invalid");
        return false;
    }
    // return false để Stack tiếp tục xử lý (ví dụ: gửi ACK lại cho End Device)
    return false;
}

/* ----------------------------------------------------------- */

static void configureBatteryReporting(EmberNodeId nodeId, EmberEUI64 targetEui64) {
  EmberStatus status = EMBER_SUCCESS;

  /* 1. TAO BINDING */
  // Bind tu Endpoint cua EndDevice -> Endpoint cua Coordinator
  // Source: EUI64 cua EndDevice (Node moi join)
  // Dest: EUI64 cua Coordinator (Dung ham emberAfGetEui64())

  EmberEUI64 localEui64;
  emberAfGetEui64(localEui64);
  emberAfCorePrintln("[COORD] Sending Bind Request...");
  status = sendManualBindRequest(nodeId,                  // Gửi đến Node ID nào ?
                                 targetEui64,             // Src EUI64 (End Device)
                                 ENDDEVICE_ENDPOINT_NUM,  // Src Endpoint
                                 ZCL_POWER_CONFIG_CLUSTER_ID,
                                 localEui64,              // Dest EUI64 (Coordinator)
                                 COORD_ENDPOINT_NUM);     // Dest Endpoint

  if (status == EMBER_SUCCESS) {
      emberAfCorePrintln("[COORD] Bind Request sent to 0x%04X", nodeId);
  } else {
      emberAfCorePrintln("[COORD] Bind Request failed: 0x%X", status);
  }

  /* 2. CAU HINH REPORTING */
  // Cat dat Endpoint nguon va dich cho lenh ZCL
  emberAfSetCommandEndpoints(COORD_ENDPOINT_NUM, ENDDEVICE_ENDPOINT_NUM);

  // Cau hinh Report de End Device (Server) biet duong gui report cua no toi Coordinator (Client) theo rule
  EmberAfPluginReportingEntry entry1 = {0};
  entry1.endpoint = ENDDEVICE_ENDPOINT_NUM;
  entry1.attributeId = ZCL_BATTERY_PERCENTAGE_REMAINING_ATTRIBUTE_ID;
  entry1.direction = EMBER_ZCL_REPORTING_DIRECTION_REPORTED;  // 0
  entry1.clusterId = ZCL_POWER_CONFIG_CLUSTER_ID;
  entry1.mask = CLUSTER_MASK_SERVER;
  entry1.manufacturerCode = EMBER_AF_NULL_MANUFACTURER_CODE;

  entry1.data.reported.maxInterval = 10;     // Lon hon 60s bat buoc phai gui
  entry1.data.reported.minInterval = 1;      // Be hon 5s thi se khong gui
  entry1.data.reported.reportableChange = 0; // Nhan moi report gui den

  // Dong goi lenh Configure Reporting vao bo dem
  emberAfFillCommandGlobalClientToServerConfigureReporting(ZCL_POWER_CONFIG_CLUSTER_ID, &entry1, sizeof(entry1));

  // Ham de dong goi ZCL command voi cac macro co tien to emberAfFill... tu client voi Unicast (one-to-one)
  // Transmit lenh Configure Reporting tu Coord sang End Device (nodeID cua End Device thay doi)
  status = emberAfSendCommandUnicast(EMBER_OUTGOING_DIRECT, nodeId);
  if(status != EMBER_SUCCESS){
      emberAfCorePrintln("[COORD] Send Command Unicast failed: 0x%X", status);
  }
  emberAfCorePrintln("[COORD] Configure Battery Reporting for End Device...");
}

/* END -------------------------------------------------------------- */


/** @brief Complete network steering.
 *
 * This callback is fired when the Network Steering plugin is complete.
 *
 * @param status On success this will be set to EMBER_SUCCESS to indicate a
 * network was joined successfully. On failure this will be the status code of
 * the last join or scan attempt. Ver.: always
 *
 * @param totalBeacons The total number of 802.15.4 beacons that were heard,
 * including beacons from different devices with the same PAN ID. Ver.: always
 * @param joinAttempts The number of join attempts that were made to get onto
 * an open Zigbee network. Ver.: always
 *
 * @param finalState The finishing state of the network steering process. From
 * this, one is able to tell on which channel mask and with which key the
 * process was complete. Ver.: always
 */
void emberAfPluginNetworkSteeringCompleteCallback(EmberStatus status,
                                                  uint8_t totalBeacons,
                                                  uint8_t joinAttempts,
                                                  uint8_t finalState)
{
  sl_zigbee_app_debug_println("%s network %s: 0x%02X", "Join", "complete", status);
}

/** @brief
 *
 * Application framework equivalent of ::emberRadioNeedsCalibratingHandler
 */
void emberAfRadioNeedsCalibratingCallback(void)
{
  sl_mac_calibrate_current_channel();
}
