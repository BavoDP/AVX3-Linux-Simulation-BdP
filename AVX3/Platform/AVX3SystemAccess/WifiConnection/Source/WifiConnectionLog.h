//////////////////////////////////////////////////////////////////////////////////////////////
///
/// Wifi Connection Log
///
/// This file contains the types and routines that make up the Wifi Connection Log.
/// They can be used to open and close the log and to record entries in the log.
///
/// @file   WifiConnectionLog.h
/// @date 15/09/2016
///

#ifndef __WIFICONNECTIONLOG_H__
#define __WIFICONNECTIONLOG_H__

#include <wtypes.h>

//////////////////////////////////////////////////////////////////////////////////////////////
//  Wifi Driver Log Macro Definitions
//////////////////////////////////////////////////////////////////////////////////////////////
#define LOG(parameters) WifiConnectionLogRecordEntry parameters
#define LOG_ERROR(source, errorCode ) WifiConnectionLogRecordError(source, errorCode )
#define LOG_WLAN_ERROR(source, errorCode ) WifiConnectionLogRecordWlanError(source, errorCode )

//////////////////////////////////////////////////////////////////////////////////////////////
//  Wifi Driver Log Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// WifiConnectionLogOpen
///
int WifiConnectionLogOpen(char* logFolderName, char* userId);

/// WifiConnectionLogClose
///
void WifiConnectionLogClose();

/// WifiConnectionLogRecordEntry
///
void WifiConnectionLogRecordEntry(const char * source, const char * format, ...);

/// WifiConnectionLogRecordError
///
void WifiConnectionLogRecordError(const char * source, DWORD errorCode);

/// WifiConnectionLogRecordWlanError
///
void WifiConnectionLogRecordWlanError(const char * source, DWORD errorCode);

#endif /*__WIFICONNECTIONLOG_H__*/