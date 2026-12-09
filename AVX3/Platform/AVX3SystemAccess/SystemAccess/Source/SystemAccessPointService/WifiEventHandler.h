//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - WifiEventHandler
///
/// This file defines the routine for handling a Wifi event.
///
/// @file   WifiEventHandler.h
///

#ifndef __WIFIEVENTHANDLER_H__
#define __WIFIEVENTHANDLER_H__

//////////////////////////////////////////////////////////////////////////////////////////////
// Wifi Event Handler Routine
//////////////////////////////////////////////////////////////////////////////////////////////

/// HandleWifiEvent
///
void HandleWifiEvent( WifiEvent            wifiEvent,
                      WifiConnectionHandle wifiConnection,
                      char *               deviceName );

#endif /* __WIFIEVENTHANDLER_H__ */