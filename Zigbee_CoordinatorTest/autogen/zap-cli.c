/***************************************************************************//**
 * @file  zap-cli.c
 * @brief Generated file for zcl cli using ZAP. Do not update file manually.
 *******************************************************************************
 * # License
 * <b>Copyright 2020 Silicon Laboratories Inc. www.silabs.com</b>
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

#ifdef SL_COMPONENT_CATALOG_PRESENT
#include "sl_component_catalog.h"
#endif

#ifdef SL_CATALOG_ZIGBEE_ZCL_CLI_PRESENT

#include <stdlib.h>
#include "sl_cli_config.h"
#include "sl_cli_command.h"
#include "sl_cli.h"
#include "zcl-cli.h"
#ifdef SL_CATALOG_ZIGBEE_DEBUG_PRINT_PRESENT
#include "sl_zigbee_debug_print.h"
#endif // SL_CATALOG_ZIGBEE_DEBUG_PRINT_PRESENT
#include "zap-type.h"
#include "zap-id.h"
#include "af.h"
#include "zap-config.h"

extern void sli_zigbee_zcl_simple_command(uint8_t frameControl,
                        uint16_t clusterId,
                        uint8_t commandId,
                        sl_cli_command_arg_t *arguments,
                        uint8_t *argumentTypes);
extern sl_cli_command_info_t cli_cmd_zcl_global_group;
extern sl_cli_command_info_t cli_cmd_zcl_mfg_code_command;
extern sl_cli_command_info_t cli_cmd_zcl_time_command;
extern sl_cli_command_info_t cli_cmd_zcl_use_next_sequence_command;
extern sl_cli_command_info_t cli_cmd_zcl_x_default_resp_command;
extern sl_cli_command_info_t cli_cmd_zcl_test_response_on_command;
extern sl_cli_command_info_t cli_cmd_zcl_test_response_off_command;
#if defined(ZCL_USING_IDENTIFY_CLUSTER_SERVER) || defined(ZCL_USING_IDENTIFY_CLUSTER_CLIENT)
extern sl_cli_command_info_t cli_cmd_zcl_identify_on_command;
extern sl_cli_command_info_t cli_cmd_zcl_identify_off_command;
#endif
#if defined(ZCL_USING_BACNET_PROTOCOL_TUNNEL_CLUSTER_CLIENT) || defined(ZCL_USING_BACNET_PROTOCOL_TUNNEL_CLUSTER_SERVER)
extern sl_cli_command_info_t cli_cmd_zcl_bacnet_transfer_whois_command;
#endif
#if defined(ZCL_USING_TUNNELING_CLUSTER_CLIENT) || defined(ZCL_USING_TUNNELING_CLUSTER_SERVER)
extern sl_cli_command_info_t cli_cmd_zcl_tunneling_random_to_server_command;
extern sl_cli_command_info_t cli_cmd_zcl_tunneling_transfer_to_server_command;
extern sl_cli_command_info_t cli_cmd_zcl_tunneling_random_to_client_command;
extern sl_cli_command_info_t cli_cmd_zcl_tunneling_transfer_to_client_command;
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Provide function declarations
void sli_zigbee_cli_zcl_door_lock_clear_all_rfids_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_clear_holiday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_clear_pin_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_clear_rfid_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_clear_weekday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_clear_yearday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_get_holiday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_get_log_record_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_get_pin_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_get_rfid_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_get_user_type_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_get_weekday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_get_yearday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_lock_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_basic_rtfd_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_set_holiday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_set_pin_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_set_rfid_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_set_user_type_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_set_weekday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_set_yearday_schedule_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_toggle_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_unlock_command(sl_cli_command_arg_t *arguments);
void sli_zigbee_cli_zcl_door_lock_unlock_with_timeout_command(sl_cli_command_arg_t *arguments);

// Command structs. Names are command names prefixed by cli_cmd_zcl_[cluster name]_cluster
static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_clear_all_rfids = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_clear_all_rfids_command,
            "Clear all RFID ID codes on the lock for all users.",
            "",
            {
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_clear_holiday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_clear_holiday_schedule_command,
            "Clear a holiday schedule for a specific scheduleId",
            "schedule id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_clear_pin = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_clear_pin_command,
            "Clear the PIN for a user with a specific user ID",
            "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_clear_rfid = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_clear_rfid_command,
            "Clear the RFID ID for a user with a specific user ID",
            "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_clear_weekday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_clear_weekday_schedule_command,
            "Clear a weekday schedule for doorlock user activation for a specific schedule id and user id.",
            "schedule id" SL_CLI_UNIT_SEPARATOR "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_clear_yearday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_clear_yearday_schedule_command,
            "Clear a yearday schedule for a specific scheduleId and userId",
            "schedule id" SL_CLI_UNIT_SEPARATOR "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_get_holiday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_get_holiday_schedule_command,
            "Retrieve a holiday schedule for a specific scheduleId",
            "schedule id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_get_log_record = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_get_log_record_command,
            "Retrieve a log record at a specified index.",
            "log index" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_get_pin = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_get_pin_command,
            "Retrieve PIN information for a user with a specific user ID.",
            "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_get_rfid = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_get_rfid_command,
            "Retrieve RFID ID information for a user with a specific user ID.",
            "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_get_user_type = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_get_user_type_command,
            "Retrieve the type for a specific user based on the user ID.",
            "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_get_weekday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_get_weekday_schedule_command,
            "Retrieve a weekday schedule for doorlock user activation for a specific schedule id and user id.",
            "schedule id" SL_CLI_UNIT_SEPARATOR "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_get_yearday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_get_yearday_schedule_command,
            "Retrieve a yearday schedule for a specific scheduleId and userId",
            "schedule id" SL_CLI_UNIT_SEPARATOR "user id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_lock_door = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_lock_command,
            "Locks the door",
            "pin" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_STRING,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_basic_cluster_reset_to_factory_defaults = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_basic_rtfd_command,
            "Command that resets all attribute values to factory default.",
            "",
            {
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_set_holiday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_set_holiday_schedule_command,
            "Set the holiday schedule for a specific user",
            "schedule id" SL_CLI_UNIT_SEPARATOR "local start time" SL_CLI_UNIT_SEPARATOR "local end time" SL_CLI_UNIT_SEPARATOR "operating mode during holiday" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT32,
                SL_CLI_ARG_UINT32,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_set_pin = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_set_pin_command,
            "Set the PIN for a specified user id.",
            "user id" SL_CLI_UNIT_SEPARATOR "user status" SL_CLI_UNIT_SEPARATOR "user type" SL_CLI_UNIT_SEPARATOR "pin" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_STRING,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_set_rfid = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_set_rfid_command,
            "Set the PIN for a specified user id.",
            "user id" SL_CLI_UNIT_SEPARATOR "user status" SL_CLI_UNIT_SEPARATOR "user type" SL_CLI_UNIT_SEPARATOR "id" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_STRING,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_set_user_type = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_set_user_type_command,
            "Set the type value for a user based on user ID.",
            "user id" SL_CLI_UNIT_SEPARATOR "user type" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_set_weekday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_set_weekday_schedule_command,
            "Set the schedule of days during the week that the associated user based on the user ID will have access to the lock and will be able to operate it.",
            "schedule id" SL_CLI_UNIT_SEPARATOR "user id" SL_CLI_UNIT_SEPARATOR "days mask" SL_CLI_UNIT_SEPARATOR "start hour" SL_CLI_UNIT_SEPARATOR "start minute" SL_CLI_UNIT_SEPARATOR "end hour" SL_CLI_UNIT_SEPARATOR "end minute" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_set_yearday_schedule = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_set_yearday_schedule_command,
            "Set a door lock user id activation schedule according to a specific absolute local start and end time",
            "schedule id" SL_CLI_UNIT_SEPARATOR "user id" SL_CLI_UNIT_SEPARATOR "local start time" SL_CLI_UNIT_SEPARATOR "local end time" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT8,
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_UINT32,
                SL_CLI_ARG_UINT32,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_toggle = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_toggle_command,
            "Toggles the door lock from its current state to the opposite state locked or unlocked.",
            "pin" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_STRING,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_unlock_door = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_unlock_command,
            "Unlocks the door",
            "pin" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_STRING,
                SL_CLI_ARG_END,
            });

static const sl_cli_command_info_t cli_cmd_zcl_door_lock_cluster_unlock_with_timeout = \
SL_CLI_COMMAND(sli_zigbee_cli_zcl_door_lock_unlock_with_timeout_command,
            "Unlock the door with a timeout. When the timeout expires, the door will automatically re-lock.",
            "timeout in seconds" SL_CLI_UNIT_SEPARATOR "pin" SL_CLI_UNIT_SEPARATOR ,
            {
                SL_CLI_ARG_UINT16,
                SL_CLI_ARG_STRING,
                SL_CLI_ARG_END,
            });


// Create group command tables and structs if cli_groups given
// in template. Group name is suffixed with [cluster name]_[cluster_side]_cluster_group_table for tables
// and group commands are cli_cmd_( group name )_group
static const sl_cli_command_entry_t zcl_basic_cluster_command_table[] = {
    { "rtfd", &cli_cmd_zcl_basic_cluster_reset_to_factory_defaults, false },
    { NULL, NULL, false },
};
static const sl_cli_command_entry_t zcl_door_lock_cluster_command_table[] = {
    { "lock", &cli_cmd_zcl_door_lock_cluster_lock_door, false },
    { "unlock", &cli_cmd_zcl_door_lock_cluster_unlock_door, false },
    { "toggle", &cli_cmd_zcl_door_lock_cluster_toggle, false },
    { "unlock-with-timeout", &cli_cmd_zcl_door_lock_cluster_unlock_with_timeout, false },
    { "get-log-record", &cli_cmd_zcl_door_lock_cluster_get_log_record, false },
    { "set-pin", &cli_cmd_zcl_door_lock_cluster_set_pin, false },
    { "get-pin", &cli_cmd_zcl_door_lock_cluster_get_pin, false },
    { "clear-pin", &cli_cmd_zcl_door_lock_cluster_clear_pin, false },
    { "set-weekday-schedule", &cli_cmd_zcl_door_lock_cluster_set_weekday_schedule, false },
    { "get-weekday-schedule", &cli_cmd_zcl_door_lock_cluster_get_weekday_schedule, false },
    { "clear-weekday-schedule", &cli_cmd_zcl_door_lock_cluster_clear_weekday_schedule, false },
    { "set-yearday-schedule", &cli_cmd_zcl_door_lock_cluster_set_yearday_schedule, false },
    { "get-yearday-schedule", &cli_cmd_zcl_door_lock_cluster_get_yearday_schedule, false },
    { "clear-yearday-schedule", &cli_cmd_zcl_door_lock_cluster_clear_yearday_schedule, false },
    { "set-holiday-schedule", &cli_cmd_zcl_door_lock_cluster_set_holiday_schedule, false },
    { "get-holiday-schedule", &cli_cmd_zcl_door_lock_cluster_get_holiday_schedule, false },
    { "clear-holiday-schedule", &cli_cmd_zcl_door_lock_cluster_clear_holiday_schedule, false },
    { "set-user-type", &cli_cmd_zcl_door_lock_cluster_set_user_type, false },
    { "get-user-type", &cli_cmd_zcl_door_lock_cluster_get_user_type, false },
    { "set-rfid", &cli_cmd_zcl_door_lock_cluster_set_rfid, false },
    { "get-rfid", &cli_cmd_zcl_door_lock_cluster_get_rfid, false },
    { "clear-rfid", &cli_cmd_zcl_door_lock_cluster_clear_rfid, false },
    { "clear-all-rfids", &cli_cmd_zcl_door_lock_cluster_clear_all_rfids, false },
    { NULL, NULL, false },
};

// ZCL cluster commands
static const sl_cli_command_info_t cli_cmd_basic_group = \
  SL_CLI_COMMAND_GROUP(zcl_basic_cluster_command_table, "ZCL basic cluster commands");
static const sl_cli_command_info_t cli_cmd_door_lock_group = \
  SL_CLI_COMMAND_GROUP(zcl_door_lock_cluster_command_table, "ZCL door_lock cluster commands");

static const sl_cli_command_entry_t zcl_group_table[] = {
  { "basic", &cli_cmd_basic_group, false },
  { "door-lock", &cli_cmd_door_lock_group, false },
  { "global", &cli_cmd_zcl_global_group, false },
  { "mfg-code", &cli_cmd_zcl_mfg_code_command, false},
  { "time", &cli_cmd_zcl_time_command, false},
  { "use-next-sequence", &cli_cmd_zcl_use_next_sequence_command, false},
  { "x-default-resp", &cli_cmd_zcl_x_default_resp_command, false},
  { "test-response-on", &cli_cmd_zcl_test_response_on_command, false},
  { "test-response-off", &cli_cmd_zcl_test_response_off_command, false},
  { NULL, NULL, false },
};

sl_cli_command_info_t cli_cmd_zcl_group = \
  SL_CLI_COMMAND_GROUP(zcl_group_table, "ZCL commands");

// Create root command table
const sl_cli_command_entry_t sl_cli_zcl_command_table[] = {
  { "zcl", &cli_cmd_zcl_group, false },
  { NULL, NULL, false },
};

sl_cli_command_group_t sl_cli_zcl_command_group =
{
  { NULL },
  false,
  sl_cli_zcl_command_table
};


WEAK(void sli_zigbee_cli_zcl_door_lock_clear_all_rfids_command(sl_cli_command_arg_t *arguments)) {
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    25, \
    arguments, \
    NULL);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_clear_holiday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_UINT8
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    19, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_clear_pin_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    7, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_clear_rfid_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    24, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_clear_weekday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[2] =  { 
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    13, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_clear_yearday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[2] =  { 
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    16, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_get_holiday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_UINT8
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    18, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_get_log_record_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    4, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_get_pin_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    6, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_get_rfid_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    23, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_get_user_type_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    21, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_get_weekday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[2] =  { 
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    12, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_get_yearday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[2] =  { 
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT16
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    15, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_lock_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_STRING
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    0, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_basic_rtfd_command(sl_cli_command_arg_t *arguments)) {
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_BASIC_CLUSTER_ID,                                                       \
    0, \
    arguments, \
    NULL);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_set_holiday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[4] =  { 
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT32,
    SL_ZCL_CLI_ARG_UINT32,
    SL_ZCL_CLI_ARG_UINT8
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    17, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_set_pin_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[4] =  { 
    SL_ZCL_CLI_ARG_UINT16,
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_STRING
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    5, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_set_rfid_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[4] =  { 
    SL_ZCL_CLI_ARG_UINT16,
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_STRING
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    22, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_set_user_type_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[2] =  { 
    SL_ZCL_CLI_ARG_UINT16,
    SL_ZCL_CLI_ARG_UINT8
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    20, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_set_weekday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[7] =  { 
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT16,
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT8
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    11, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_set_yearday_schedule_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[4] =  { 
    SL_ZCL_CLI_ARG_UINT8,
    SL_ZCL_CLI_ARG_UINT16,
    SL_ZCL_CLI_ARG_UINT32,
    SL_ZCL_CLI_ARG_UINT32
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    14, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_toggle_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_STRING
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    2, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_unlock_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[1] =  { 
    SL_ZCL_CLI_ARG_STRING
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    1, \
    arguments, \
    argumentTypes);
}

WEAK(void sli_zigbee_cli_zcl_door_lock_unlock_with_timeout_command(sl_cli_command_arg_t *arguments)) {
  uint8_t argumentTypes[2] =  { 
    SL_ZCL_CLI_ARG_UINT16,
    SL_ZCL_CLI_ARG_STRING
  }; 
  sli_zigbee_zcl_simple_command(
    ZCL_CLUSTER_SPECIFIC_COMMAND | ZCL_FRAME_CONTROL_CLIENT_TO_SERVER,  \
    ZCL_DOOR_LOCK_CLUSTER_ID,                                                       \
    3, \
    arguments, \
    argumentTypes);
}

#ifdef __cplusplus
}
#endif
#endif