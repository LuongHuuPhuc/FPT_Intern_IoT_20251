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

// END DEVICE CONFIGURATION - Thiet bi/Sensor Server de gui data den Coordinator (Client)

#include "stdio.h"
#include "stdint.h"
#include "app.h"
#include "app/framework/util/attribute-storage.h"
#include "sl_simple_button_instances.h"
#include "em_adc.h"
#include "em_cmu.h"
#include "em_emu.h"
#include "em_assert.h"
#include "zw111_app.h"

static bool joinInProgress = false;
static bool zw111_inited = false;

/* Bien handler trang thai callback cua event he thong */
sl_zigbee_event_t rejoin_event;
sl_zigbee_event_t battery_report_event;
sl_zigbee_event_t zw111_event;
sl_zigbee_event_t button_event;

// ======== PROTOTYPE CALLBACK & STATIC FUNCTION ========

/** @brief Init
 * Application init function
 */
void emberAfMainInitCallback(void);

/**
 * @brief Ham callback de kiem tra trang thai cua stack zigbee
 * cu the la kiem tra trang thai ket noi vao network chung
 *
 * @param staus Trang thai tra ve
 *
 * @note Neu trang thai ket noi thanh cong thi bat dau kiem tra
 * so Endpoint dang co
 * Khong join trong main callback vi qua som. Khi do stack chua san sang hoan toan
 * Radio chua scan hoac Coordinator chua form xong
 */
void emberAfStackStatusCallback(EmberStatus status);

/**
 * @brief Ham callback khoi tao Cluster Door Lock tu phia Server
 * @param endpoint EndPoint Number cua ben can khoi tao
 */
void emberAfDoorLockClusterServerInitCallback(uint8_t endpoint);

/**
 * @brief Ham doc dien ap nguon VDD (dien ap pin) bang ADC thuc te
 * @return Dien ap tinh bang milivolts(ms)
 */
static uint16_t read_vdd_volatge_milivolts(void);

/**
 * @note
 * Moi lan match thanh cong/that bai khi xu ly trong zw111_app_process() se goi ham wrapper cua ham nay
 * va sau do ham nay se thuc hien Send Notify doorlock toi Coordinator
 * */
static void send_doorlock_open_notify(bool opened, uint16_t page_id, uint16_t score);

/* ----------------------------------------------------------- */

void emberAfMainInitCallback(void){
  // Khoi tao Zigbee Application Framework
  sli_zigbee_af_call_inits();
  emberAfCorePrintln("[ENDEV] Zigbee Application Framework OK !");

  // Init Rejoin event
  sl_zigbee_event_init(&rejoin_event, rejoin_event_handler);

  // Init Battery event
  sl_zigbee_event_init(&battery_report_event, battery_report_event_handler);

#ifdef SL_CATALOG_SIMPLE_BUTTON_PRESENT
  // Init Button event
  sl_zigbee_event_init(&button_event, button_event_handler);
#endif // SL_CATALOG_SIMPLE_BUTTON_PRESENT

  // Init fingerprint event
  sl_zigbee_event_init(&zw111_event, zw111_event_handler);

  emberAfCorePrintln("[ENDEV] Zibgee Event Init OK !");
}

/* ----------------------------------------------------------- */

void rejoin_event_handler(sl_zigbee_event_t *event){
  sl_zigbee_event_set_inactive(event);
  emberAfCorePrintln("[ENDEV] Attempting secure rejoin...");

  EmberNetworkStatus state = emberNetworkState();
  emberAfCorePrintln("[ENDEV] Rejoin handler, state = 0x%X", state);
  if(state != EMBER_NO_NETWORK){
      emberAfCorePrintln("[ENDEV] Not in NO_NETWORK, skip rejoin");
      return;
  }

  EmberStatus ret = emberFindAndRejoinNetwork(HAVE_CURRENT_NWK_KEY, 15);
  emberAfCorePrintln("[ENDEV] Rejoin result: 0x%X", ret);
}

/* ----------------------------------------------------------- */

void battery_report_event_handler(sl_zigbee_event_t *event){
  sl_zigbee_event_set_inactive(event);

  // 1. Doc dien ap thuc te Vdd (mV)
  uint16_t vdd_mv = read_vdd_volatge_milivolts();

  // 2. Chuyen doi Vdd (mv) sang % pin ZCL
  // Can dinh nghia khoang dien ap pin
  // Vd: Pin 3.0V (3000mV) = 100%, pin 2.5V (2500mv) = 0%

  // Gia dinh khoang Pin
  const uint16_t MAX_VOLTAGE_MV = 3000; // Pin day
  const uint16_t MIN_VOLTAGE_MV = 2500; // Pin can

  uint8_t current_vol;
  if(vdd_mv >= MAX_VOLTAGE_MV){
      current_vol = 100;
  }else if(vdd_mv <= MIN_VOLTAGE_MV){
      current_vol = 0;
  }else{
      // Tinh % tuyen tinh giua Min va Max
      uint16_t range = MAX_VOLTAGE_MV - MIN_VOLTAGE_MV;
      uint16_t measured = vdd_mv - MIN_VOLTAGE_MV;
      current_vol = (uint8_t)((measured * 100) / range);
  }

  // Chuyen doi dinh dang ZCL (0.5% increments, 100% = 200)
  uint8_t battery_percentage_zcl = current_vol * 2;

  // 3. Cap nhat gia tri cua Power Configuration Attribute ZCL tu Server (Trigger Report) cho Coordinator

  /* TODO: Write Attribute de Coordinator cau hinh Report nhung khong nhan duoc ? */
  /* Ghi data vao Attribute table noi bo cua End Device - no khong tu gui ZCL frame ra mang */
  EmberAfStatus status = emberAfWriteServerAttribute(ENDEV_ENDPOINT_NUMBER,
                                                     ZCL_POWER_CONFIG_CLUSTER_ID,
                                                     ZCL_BATTERY_PERCENTAGE_REMAINING_ATTRIBUTE_ID,
                                                     &battery_percentage_zcl,
                                                     ZCL_INT8U_ATTRIBUTE_TYPE);

  if(status == EMBER_ZCL_STATUS_SUCCESS){
      emberAfCorePrintln("[ENDEV] VDD: %d mV, Battery: %d%% (%d ZCL)", vdd_mv, current_vol, battery_percentage_zcl);
  }else{
      emberAfCorePrintln("Write Server Attribute failed: 0x%X", status);
      EFM_ASSERT(false);
  }

  /* TODO Manual Report: Tao Record (1 attribute) de End Device gui Report dinh ky di - Coord chi parse lai */
//  sli_zigbee_af_cluster_attribute_changed_callback(ENDEV_ENDPOINT_NUMBER, ZCL_POWER_CONFIG_CLUSTER_ID,
//                                                   ZCL_BATTERY_PERCENTAGE_REMAINING_ATTRIBUTE_ID,
//                                                   CLUSTER_MASK_SERVER, EMBER_AF_NULL_MANUFACTURER_CODE);

//  ReportAttributeRecord report[1];
//  report[0].attributeId = ZCL_BATTERY_PERCENTAGE_REMAINING_ATTRIBUTE_ID;
//  report[0].attributeType = ZCL_INT8U_ATTRIBUTE_TYPE;
//  report[0].attributeLocation = &battery_percentage_zcl; // Pointer to data trong RAM ben phia End Device
//
//  // End Device tu gui Report Attribute (Server -> Client)
//  emberAfSetCommandEndpoints(ENDEV_ENDPOINT_NUMBER, COORD_ENDPOINT_NUMBER);
//  emberAfFillCommandGlobalServerToClientReportAttributes(ZCL_POWER_CONFIG_CLUSTER_ID, report, 1);
//
//  // Transmit lenh Report Attribute truc tiep den Coordinator
//  EmberStatus ret = emberAfSendCommandUnicast(EMBER_OUTGOING_DIRECT, COORD_ENDPOINT_NODEID);
//  emberAfCorePrintln("[ENDEV] Send Manual ReportAttributes status = 0x%X", ret);
//  emberAfCorePrintln("[ENDEV] VDD: %d mV, Battery: %d%% (%d ZCL)", vdd_mv, current_vol, battery_percentage_zcl);

  // Schedule event dinh ky (check lai voi chu ky lau hon 100s)
  sl_zigbee_event_set_delay_ms(event, BATTERY_CHECK_INTERVAL_MS * 10);
}

/* ----------------------------------------------------------- */

void zw111_event_handler(sl_zigbee_event_t *event){
  sl_zigbee_event_set_inactive(event); /* Event mac dinh bi deactive sau khi handler chay */

  zw111_app_state_t ret = zw111_app_process();

  if(ret == ZW111_APP_ERROR) sl_zigbee_event_set_inactive(event);
  else if(ret == ZW111_APP_READY || ret == ZW111_APP_IDLE){ /*...*/ }
  else if(ret == ZW111_APP_DONE) sl_zigbee_event_set_delay_ms(event, 0); // Schedule lai ngay de chuyen DONE ve READY
  else sl_zigbee_event_set_delay_ms(event, FINGERPRINT_CHECK_INTERVAL_MS); // Khong thi Poll theo interval

  /* Note: Mac dinh khi ret = DONE thi se duoc scheduler chay lai va trong zw111_app_process() se lai set no ve READY */
}

/* ----------------------------------------------------------- */

void button_event_handler(sl_zigbee_event_t *event){
  sl_zigbee_event_set_inactive(event);

  // Khi nhan/giu co the xay ra nay phim (debounce) nen can doc theo rising edge
  static uint8_t prev0 = SL_SIMPLE_BUTTON_RELEASED;
  static uint8_t prev1 = SL_SIMPLE_BUTTON_RELEASED;

  // Luu trang thai sau khi bam nut
  uint8_t cur0 = sl_simple_button_get_state(&sl_button_btn0);
  uint8_t cur1 = sl_simple_button_get_state(&sl_button_btn1);

  /* ======== BUTTON 1 (PB0) mapping den PF6 trong Board -> MATCH BUTTON */
  if(cur0 == SL_SIMPLE_BUTTON_PRESSED && prev0 == SL_SIMPLE_BUTTON_RELEASED){
      emberAfCorePrintln("[ENDEV] BTN0 pressed ! Start MATCH fingerprint with ZW111");

      if(zw111_app_get_state() == ZW111_APP_READY){

          zw111_app_request_match();
          sl_zigbee_event_set_active(&zw111_event); /* Trigger zw111 event */

      }else{
          emberAfCorePrintln("[ENDEV] ZW111 is Busy, ignore BTN0");
      }
  }

  /* ======== BUTTON 2 (PB1) mapping den PF7 trong Board -> ENROLL BUTTON */
  if(cur1 == SL_SIMPLE_BUTTON_PRESSED && prev1 == SL_SIMPLE_BUTTON_RELEASED){

       emberAfCorePrintln("[ENDEV] BTN1 pressed ! Start ENROLL fingerprint with ZW111");

       /* Khong cho phep state o trang thai IDLE enroll khi chua di qua PROBE */
       if(zw111_app_get_state() == ZW111_APP_READY){

           zw111_app_request_enroll();
           sl_zigbee_event_set_active(&zw111_event);  /* Trigger zw111 event */

       }else{
           emberAfCorePrintln("[ENDEV] ZW111 not ready for ENROLL (state=0x%02X)", zw111_app_get_state());
       }
   }

  // Cap nhat trang thai moi cho prev
  prev0 = cur0;
  prev1 = cur1;

  // Schedule event cho lan tiep theo
  sl_zigbee_event_set_delay_ms(event, BUTTON_CHECK_INTERVAL_MS);
}

/* ----------------------------------------------------------- */

EmberAfStatus debugScanAllEndpoints(void){
  uint8_t endpoints_count = emberAfEndpointCount();

  // Kiem tra so luong Endpoint hien co, neu tra ve 0 thi return luon
  if(endpoints_count == 0){
      emberAfCorePrintln("[ENDEV] Error ! Can not find any EndPoint...");
      return EMBER_ZCL_STATUS_FAILURE;
  }

  emberAfCorePrintln("[ENDEV] Total EndPoint have been activated: %d", endpoints_count);

  for(uint8_t i = 0; i < endpoints_count; i++){
      uint8_t endpoint = emberAfEndpointFromIndex(i);

      // Neu Endpoint dang dung duoc kich hoat
      if(endpoint == ENDEV_ENDPOINT_NUMBER){
          emberAfCorePrintln("[ENDEV] Found EndPoint %d !", endpoint);
          return EMBER_ZCL_STATUS_SUCCESS;
      }
  }

  emberAfCorePrintln("[ENDEV] Can not find desired Endpoint %d !", ENDEV_ENDPOINT_NUMBER);
  return EMBER_ZCL_STATUS_FAILURE;
}

/* ----------------------------------------------------------- */

void emberAfStackStatusCallback(EmberStatus status){
  emberAfCorePrintln("[ENDEV] Stack Status: 0x%X", status);

#ifdef LOW_LEVEL_STACK_API_USING

  EmberStatus ret;

  // Neu chua Join hoac vua moi Reset
  if(status == EMBER_NETWORK_DOWN && !joinInProgress){
      joinInProgress = true;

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
          emberAfCorePrintln("[ENDEV] Security Parameters set successfully !");
      }
      else if(ret == EMBER_SECURITY_CONFIGURATION_INVALID){
          emberAfCorePrintln("[ENDEV] Security Parameters config invalid !");
          EFM_ASSERT(false);
      }else if(ret == EMBER_KEY_INVALID){
          emberAfCorePrintln("[ENDEV] Key value is invalid or reversed !");
          EFM_ASSERT(false);
      }else{
          emberAfCorePrintln("[ENDEV] Security Parameters Error: %d", ret);
          EFM_ASSERT(false);
      }

      // End Device Network Joining (Zigbee Layer)
      EmberNetworkParameters params = {0};
      params.panId = 0x1234;
      params.radioChannel = 15;
      params.radioTxPower = 3;
      params.joinMethod = EMBER_USE_MAC_ASSOCIATION;

      // Bat dau join mang tu Coordinator
      ret = emberJoinNetwork(EMBER_END_DEVICE,&params);
      if(ret != EMBER_SUCCESS){
          emberAfCorePrintln("[ENDEV] Join request FAILED: 0x%X !", ret);
          joinInProgress = false;
          EFM_ASSERT(false);
      }

      // Log Request Join neu thanh cong
      emberAfCorePrintln("[ENDEV] Joint request sent ! Join attemp: 0x%X (PAN=0x%04X CH=%d)",
                                  ret, params.panId, params.radioChannel);
  }

#else

  if(status == EMBER_NETWORK_DOWN && !joinInProgress){
      joinInProgress = true;
      emberAfCorePrintln("[ENDEV] Network DOWN, scheduling rejoin...");

      if(zw111_inited){
          emberAfCorePrintln("[ENDEV] UART deinitializing... ");
          zw111_app_uart_deinit();
          zw111_inited = false;
      }
      sl_zigbee_event_set_delay_ms(&rejoin_event, 10000); /* Trigger lai rejoin event */
  }

#endif // LOW_LEVEL_STACK_API_USING

  // Neu Join thanh cong
  else if(status == EMBER_NETWORK_UP){
      joinInProgress = false;
      emberAfCorePrintln("[ENDEV] Network UP ! Join Network success ! NodeID=0x%4X PAN=0x%4X CH=%d",
                          emberGetNodeId(),
                          emberGetPanId(),
                          emberGetRadioChannel());
      APP_ASSERT(debugScanAllEndpoints());

      // Khoi tao Schedule cho event chay lan dau voi thoi gian co dinh (Kick-Start lan dau)
      sl_zigbee_event_set_delay_ms(&battery_report_event, BATTERY_CHECK_INTERVAL_MS / 2); /* Ban dau de 5s sau khi Network UP */

#ifdef SL_CATALOG_SIMPLE_BUTTON_PRESENT
      sl_zigbee_event_set_delay_ms(&button_event, BUTTON_CHECK_INTERVAL_MS);
#endif // SL_CATALOG_SIMPLE_BUTTON_PRESENT

      // Huy event rejoin neu da len mang
      sl_zigbee_event_set_inactive(&rejoin_event);

      // Tạo một entry Bind từ Cluster tới Coordinator (NodeID 0x0000)
      emberAfCorePrintln("[ENDEV] Creating Bind to Coordinator...");

      EmberEUI64 coordinatorEui64;
      emberLookupEui64ByNodeId(COORD_ENDPOINT_NODEID, coordinatorEui64);

      // Power Config (0x0001)
      EmberBindingTableEntry entry1;
      entry1.type = EMBER_UNICAST_BINDING;
      entry1.local = ENDEV_ENDPOINT_NUMBER; // Endpoint của End Device
      entry1.clusterId = ZCL_POWER_CONFIG_CLUSTER_ID;
      entry1.remote = COORD_ENDPOINT_NUMBER; // Endpoint của Coordinator (thường là 1)
      MEMCOPY(entry1.identifier, coordinatorEui64, EUI64_SIZE);
      emberSetBinding(0, &entry1); // Ghi vào slot 0 của bảng Binding

      // Door lock (0x0101)
      EmberBindingTableEntry entry2;
      entry2.type = EMBER_UNICAST_BINDING;
      entry2.local = ENDEV_ENDPOINT_NUMBER; // Endpoint của End Device
      entry2.clusterId = ZCL_DOOR_LOCK_CLUSTER_ID;
      entry2.remote = COORD_ENDPOINT_NUMBER; // Endpoint của Coordinator (thường là 1)
      MEMCOPY(entry1.identifier, coordinatorEui64, EUI64_SIZE);
      emberSetBinding(1, &entry2); // Ghi vào slot 1 của bảng Binding

      emberAfCorePrintln("[ENDEV] Bind Set OK!");

      // Khoi tao phan cung cho giao thuc UART `su dung cac thong so da generated cua project`
      if(!zw111_inited){
          if(zw111_app_uart_init(115200, 0, ZW111_DEFAULT_PASSWORD) != ZW111_APP_ERROR){
              zw111_inited = true;
              emberAfCorePrintln("[ENDEV] UART init for ZW111 was done...Ready for probing sensor");

              zw111_app_start_probe(); /* Chuyen state tu IDLE sang PROBE trong day */
              sl_zigbee_event_set_active(&zw111_event); /* Tiep theo trigger zw111 event de Probe Sensor */
          }else{
              zw111_inited = false;
          }
      }
  }

  else if(status == EMBER_JOIN_FAILED){
      joinInProgress = false;
      emberAfCorePrintln("[ENDEV] Join Network failed !");

      if(zw111_inited){
          emberAfCorePrintln("[ENDEV] UART deinitializing... ");
          zw111_app_uart_deinit();
          zw111_inited = false;
      }
  }
  else{
      joinInProgress = false;
      emberAfCorePrintln("[ENDEV] End Device got Error in network: 0x%X", status);

      if(zw111_inited){
          emberAfCorePrintln("[ENDEV] UART deinitializing... ");
          zw111_app_uart_deinit();
          zw111_inited = false;
      }
  }
}


/* ----------------------------------------------------------- */

void zw111_app_match_state_on_zibgee(bool match_state, uint16_t page_id, uint16_t score){
  if(match_state){
      // Chi Match moi hien thi log
      emberAfCorePrintln("[ENDEV] Finger Match ! Score=%d at PageID=%d", score, page_id);
  }
  send_doorlock_open_notify(match_state, page_id, score);
}

/* ----------------------------------------------------------- */

static void send_doorlock_open_notify(bool opened, uint16_t page_id, uint16_t score){
  // Dung Manual Report
  (void)(page_id);
  (void)(score);

  // Octet string rong cho pin/data
  uint8_t emptyStr[] = {0x00};
  const uint16_t userID = 0xFFFF;

  /**
   * API de thong bao toi 1 ZCL client ve su kien trang thai khoa mo cua
   * (Chi thong bao cho Coord, khong xu ly payload)
   *
   * @note Cac tham so dau vao:
   * - source (operation Event Source): nguon gay ra su kien (ai/dau da lam): MANUAL (bam nut/khoa co), RFID (the/RFID),...
   * - eventcode (Operation Event Code): loai su kien xay ra (lock/unlock,...)
   * - userID: ID user lien quan den su kien
   * - pin (pinOrRfidCode):ma PIN/RFID di kem (neu muon gui)
   * - timeStamp (local timestamp): thoi diem xa ra event
   * - data: Payload bo sung (khong dung thi de trong)
   * */
  if(opened){
      emberAfFillCommandDoorLockClusterOperationEventNotification(EMBER_ZCL_DOOR_LOCK_EVENT_SOURCE_BIOMETRIC_CRED,
                                                                    EMBER_ZCL_DOOR_LOCK_OPERATION_EVENT_CODE_FINGERPINT_UNLOCK,
                                                                    userID, emptyStr, 0, emptyStr);
  }else{
      emberAfFillCommandDoorLockClusterOperationEventNotification(EMBER_ZCL_DOOR_LOCK_EVENT_SOURCE_BIOMETRIC_CRED,
                                                                    EMBER_ZCL_DOOR_LOCK_OPERATION_EVENT_CODE_UNLOCK_INVALID_PIN_OR_ID,
                                                                    userID, emptyStr, 0, emptyStr);
  }

  // Gui notify den cho Coordinator
  emberAfSetCommandEndpoints(ENDEV_ENDPOINT_NUMBER, COORD_ENDPOINT_NUMBER);
  EmberStatus ret = emberAfSendCommandUnicast(EMBER_OUTGOING_DIRECT, COORD_ENDPOINT_NODEID);
  emberAfCorePrintln("[ENDEV] Notifying to Coordinator (nodeID=0x%04X), status=0x%02X", COORD_ENDPOINT_NODEID, ret);
}

/* ----------------------------------------------------------- */

static uint16_t read_vdd_volatge_milivolts(void){
  //Cau hinh ban dau cho ADC
  ADC_Init_TypeDef init = ADC_INIT_DEFAULT;
  ADC_InitSingle_TypeDef singleInit = ADC_INITSINGLE_DEFAULT;

  // Bat block cho ADC0
  CMU_ClockEnable(cmuClock_ADC0, true);

  // Cau hinh ADC tong quat
  init.timebase = ADC_TimebaseCalc(0);
  init.prescale = ADC_PrescaleCalc(400000, 0); // Dat toc do ADC clock ~ 400kHz
  ADC_Init(ADC0, &init);

  // Cau hinh single conversion
  // Lua chon dien ap tham chieu VDD (Cong vao VREF+)
  singleInit.reference = adcRefVDD;

  // Lua chon tin hieu dau vao: Tin hieu tham chieu noi 1.25V (Bandgap)
  singleInit.posSel = adcPosSelAVDD; // ADC Positive Selection Analog Port -> Su dung chan do noi bo AVDD / 3
  singleInit.acqTime = adcAcqTime32; // Thoi gian lay mau (giam nhieu)


  ADC_InitSingle(ADC0, &singleInit);

  // Thuc hien chuyen doi va lay gia tri raw
  ADC_Start(ADC0, adcStartSingle);
  while(ADC0->STATUS & ADC_STATUS_SINGLEACT);
  uint32_t raw_value = ADC_DataSingleGet(ADC0);

#if AVDD_USING
  // Cong thuc cho AVDD
  uint32_t vdd_mv = (raw_value * 3 * VREF_INTERNAL_MV) / 4096;
#else
  // Tinh toan dien ap Vdd
  // Cong thuc: Vdd = Vref_internal / (Raw_val / ADC_MAX_VAL)
  // Vdd (mv) = (Vref_internal_mv * ADC_MAX_VAL) / Raw_val
  uint16_t vdd_mv = (uint16_t)((VREF_INTERNAL_MV * ADC_MAX_VAL) / raw_value);
#endif

  // Tat clock de tiet kiem nang luong (rat quan trong)
  CMU_ClockEnable(cmuClock_ADC0, false);

  return (uint16_t)vdd_mv;
}

/* ----------------------------------------------------------- */

void emberAfDoorLockClusterServerInitCallback(uint8_t endpoint){
  if(endpoint != ENDEV_ENDPOINT_NUMBER){
      emberAfCorePrintln("[ENDEV] Endpoint found is not ENDPOINT %d", ENDEV_ENDPOINT_NUMBER);
      return;
  }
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
