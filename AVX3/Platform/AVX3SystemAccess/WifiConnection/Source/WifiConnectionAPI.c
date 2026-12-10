//////////////////////////////////////////////////////////////////////////////////////////////
///
/// Wifi Connection - API
///
/// This file implements the routines that make up the Wifi Connection API.
/// They can be used to initiate a Wifi connection to an AVX3 system.
///
/// @file   WifiConnectionAPI.c
/// @date   12/09/2016
///

#ifndef UNICODE
#define UNICODE
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <wlanapi.h>
#include <tchar.h>
#include <objbase.h>
#include <wtypes.h>
#include <Strsafe.h>

#include <stdbool.h>
#include <stdlib.h>


//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include "WifiConnection/WifiConnectionAPI.h"
#include "WifiConnectionLog.h"


//////////////////////////////////////////////////////////////////////////////////////////////
//  Macro Definitions
//
#define SSID_ASCII_MAX_LENGTH DOT11_SSID_MAX_LENGTH+1
#define SSID_HEX_MAX_LENGTH (3*DOT11_SSID_MAX_LENGTH)+1


//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Routine Declarations
//
bool RegisterNotification(HANDLE wifiClientHandle);
bool GetHandle(HANDLE* phandle);
bool GetInterfaces(HANDLE wifiClientHandle, PWLAN_INTERFACE_INFO_LIST* ppinterfaceList);
bool Disconnect(HANDLE wifiClientHandle, PWLAN_INTERFACE_INFO pinterfaceInfo);
void WlanNotification(WLAN_NOTIFICATION_DATA *wlanNotifData, VOID *p);
void GetSSIDList(PWLAN_AVAILABLE_NETWORK_LIST* ppnetworkList, UINT8 *poutList, unsigned int outListCapacity );
void GetProfileName(PWCHAR profileName, unsigned int profileNameLength, char * ssid);
bool SetProfile(HANDLE wifiClientHandle, PWLAN_INTERFACE_INFO pinterfaceInfo, PWCHAR profileName, char* ssid, char* authKey);
void ConstructConnectionParameters(PWLAN_AVAILABLE_NETWORK pavailableNetwork, LPCWSTR profileName, PWLAN_CONNECTION_PARAMETERS pparams);
bool TryConnect(HANDLE wifiClientHandle, PWLAN_INTERFACE_INFO pinterfaceInfo, PWLAN_CONNECTION_PARAMETERS pparams);
long SearchNetworkList(PWLAN_AVAILABLE_NETWORK_LIST pnetworkList, const UCHAR* SSIDDesired);
void SSIDAsASCIIString(DOT11_SSID* pssid, char* pout, unsigned int outCapacity);
void SSIDAsHexString(DOT11_SSID* pssid, char* pout, unsigned int outCapacity);
bool SSIDZeroLengthOrContainsNull(char* pssid, unsigned int ssidLength);
void DeleteProfile( char * ssid );


//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Data
//
static void(*_wifiEventHandler)(WifiEvent wifiEvent, WifiConnectionHandle interfaceHandle, char * deviceName);
static HANDLE _wifiClientHandle = NULL;
static PWLAN_INTERFACE_INFO _pinterfaceInfo = NULL;
static PWLAN_AVAILABLE_NETWORK_LIST _pnetworkList = NULL;
static HANDLE _wifiConnectionCompleteEvent = NULL;
static bool _connected = false;
static bool _scanRunning = false;


//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// WifiStart
///
OperationResult WifiStart( void (* eventHandler)(WifiEvent, WifiConnectionHandle, char*), int* errorCode, int closeConnections, char* logFolderName, char* userId )
{

    OperationResult result = OperationFailed;

    _wifiEventHandler = eventHandler;
    _wifiConnectionCompleteEvent = CreateEvent( NULL, false, false, NULL );

    if ( ( logFolderName[0] != '\0' ) &&
         ( userId[0] != '\0') )
    {
        // logFolderName and userId specified so attempt to open log file
        (*errorCode) = WifiConnectionLogOpen( logFolderName, userId );
    }
    else
    {
        // logFolderName or userId NOT specified so consider log file already open
        (*errorCode) = 0;
    }

    if ((*errorCode) != 0)
    {
        // Failed to open log
        // Will return OperationFailed
    }
    else
    {
        // Get Handle and list of interfaces
        PWLAN_INTERFACE_INFO_LIST pinterfaceList = NULL;
        if (!GetHandle(&_wifiClientHandle))
        {
            // Failed to get handle
        }
        else
        {
            if (!GetInterfaces(_wifiClientHandle, &pinterfaceList))
            {
                // Failed to get interfaces
            }
            else
            {
                // Register our notification callback
                if (!RegisterNotification(_wifiClientHandle))
                {
                    // Failed to register notification
                }
                else
                {
                    if ( pinterfaceList->dwNumberOfItems == 0 )
                    {
                        LOG( ("WifiStart", "No wireless interfaces found!") );
                    }
                    else
                    {
                        LOG( ( "WifiStart", "Success" ) );
                        result = OperationSuccessful;
                    }
                }
            }
        }
    }

    return result;

} // WifiStart

void WifiSelectInterface( const char* guidData, int guidLength, int* errorCode )
{
    if ( guidLength != 16 )
    {
        // Bad data for a wifi guid
        ( *errorCode ) = -1;
        LOG( ( "WifiSelectInterface", "Unselectable Wifi Guid" ) );
    }
    else
    {
        // Convert the byte array to a GUID
        // Their idea was better than mine: https://stackoverflow.com/a/68919259
        GUID guid;
        // GUID is a long (4), short (2), short (2), char[8] (8x8)
        memcpy( &guid.Data1, guidData, sizeof( long ) );
        memcpy( &guid.Data2, guidData + 4, sizeof( short ) );
        memcpy( &guid.Data3, guidData + 6, sizeof( short ) );
        memcpy(  guid.Data4, guidData + 8, 8 );

        LOG( ( "WifiSelectInterface", "Selecting InterfaceGUID: {%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}", guid.Data1, guid.Data2, guid.Data3, guid.Data4[0], guid.Data4[1], guid.Data4[2], guid.Data4[3], guid.Data4[4], guid.Data4[5], guid.Data4[6], guid.Data4[7] ) );

        if ( ( _pinterfaceInfo != NULL ) && ( IsEqualGUID( &_pinterfaceInfo->InterfaceGuid, &guid ) ) )
        {
            // Already selected
            LOG( ( "WifiSelectInterface", "Adapter already selected" ) );
            ( *errorCode ) = 0;
        }
        else
        {
            PWLAN_INTERFACE_INFO_LIST pinterfaceList = NULL;
            // Check all of the interfaces for the matching GUID
            if ( GetInterfaces( _wifiClientHandle, &pinterfaceList ) && ( pinterfaceList != NULL ) )
            {
                for ( unsigned int i = 0; i < pinterfaceList->dwNumberOfItems; i++ )
                {
                    if ( IsEqualGUID( &pinterfaceList->InterfaceInfo[i].InterfaceGuid, &guid ) )
                    {
                        _pinterfaceInfo = (WLAN_INTERFACE_INFO*)&pinterfaceList->InterfaceInfo[i];
                        ( *errorCode ) = 0;
                        LOG( ( "WifiSelectInterface", "Selecting OK" ) );
                        break;
                    }
                }
            }
        }
    }
}


/// WifiStop
///
void WifiStop(void)
{
    DWORD result = WlanCloseHandle(_wifiClientHandle, NULL);
    _wifiEventHandler = NULL;
    _wifiClientHandle = NULL;
    if (result != ERROR_SUCCESS)
    {
        LOG_ERROR("WifiStop", result);
    }
    else
    {
        LOG( ("WifiStop", "Success")) ;
    }
    WifiConnectionLogClose();
} // WifiStop


/// WifiDeviceIsAvailable
///
int WifiDeviceIsAvailable(void)
{
    bool isAvailable = false;
    if (_pinterfaceInfo != NULL)
    {

        // The wifi WAS available at some point
        PWLAN_INTERFACE_INFO_LIST pinterfaceList = NULL;
        // Check whether or not the interface we're using still exists
        if (GetInterfaces(_wifiClientHandle, &pinterfaceList) && (pinterfaceList != NULL))
        {
            for (unsigned int i =0; i < pinterfaceList->dwNumberOfItems; i++)
            {
                if ( IsEqualGUID( &pinterfaceList->InterfaceInfo[i].InterfaceGuid, &_pinterfaceInfo->InterfaceGuid ) )
                {
                    isAvailable = (_pinterfaceInfo->isState!=wlan_interface_state_not_ready) ? TRUE : FALSE;
                    break;
                }
            }
            if ( !isAvailable )
            {
                // The interface we were using doesn't exist in the interface list anymore
                // There way be other devices available, but report false for now and set
                // _pinterfaceInfo = NULL. If there are other devices available then next time we will
                // report true; this will trigger the client to do a ResetWifi, and if there are other
                // available devices we will connect to them.
                _pinterfaceInfo = NULL;
            }
        }
    }
    else
    {
        // Don't currently have an interface selected. Are there any available?
        PWLAN_INTERFACE_INFO_LIST pinterfaceList = NULL;
        if (GetInterfaces(_wifiClientHandle, &pinterfaceList))
        {
            if (pinterfaceList != NULL)
            {
                isAvailable = (pinterfaceList->dwNumberOfItems > 0) ? TRUE : FALSE;
            }
        }
    }
    LOG( ("WifiConnectionIsAvailable", "isAvailable = %u", (unsigned int) isAvailable ) );
    return isAvailable;

} // WifiDeviceIsAvailable


/// WifiStartAccessPointScan
///
OperationResult WifiStartAccessPointScan()
{
    OperationResult result = OperationFailed;
    if (_wifiClientHandle == NULL)
    {
        LOG( ("WifiStartAccessPointScan", "Wifi Client Handle is NULL") );
    }
    else if (_pinterfaceInfo==NULL)
    {
        LOG( ("WifiStartAccessPointScan", "Wireless interface information is NULL") );
    }
    else
    {
        DWORD scanResult = WlanScan(_wifiClientHandle, &_pinterfaceInfo->InterfaceGuid, NULL, NULL, NULL);
        if (scanResult != ERROR_SUCCESS)
        {
            LOG_ERROR("WifiStartAccessPointScan", scanResult);
        }
        else
        {
            LOG( ("WifiStartAccessPointScan", "Starting access point scan") );
            result = OperationSuccessful;
            _scanRunning = true;
        }
    }
    return result;

} // WifiStartAccessPointScan


/// WifiGetAccessPointIdentifierList
///
OperationResult WifiGetAccessPointIdentifierList( UINT8*         accessPointIdentifierList,
                                                  unsigned int  accessPointIdentifierListCapacity )
{
    LOG( ("WifiGetAccessPointIdentifierList", "Getting identifier list") );
    OperationResult result = OperationFailed;
    if (_wifiClientHandle == NULL)
    {
        LOG( ("WifiGetAccessPointIdentifierList", "Wifi Client Handle is NULL") );
    }
    else if (_pinterfaceInfo==NULL)
    {
        LOG( ("WifiGetAccessPointIdentifierList", "Wireless interface information is NULL") );
    }
    else
    {
        DWORD getResult = 0;
        getResult = WlanGetAvailableNetworkList(_wifiClientHandle, &(_pinterfaceInfo->InterfaceGuid), 0, NULL, &_pnetworkList);
        if (getResult != ERROR_SUCCESS)
        {
            LOG_ERROR("WifiGetAccessPointIdentifierList", getResult);
        }
        else
        {
            LOG( ( "WifiGetAccessPointIdentifierList", "Got available network list" ) );
            GetSSIDList(&_pnetworkList, accessPointIdentifierList, accessPointIdentifierListCapacity);
            result = OperationSuccessful;
        }
    }
    return result;
} // WifiGetAccessPointIdentifierList


/// WifiConnect
///
WifiConnectionHandle WifiConnect(char* ssid, char* authKey )
{
    WifiConnectionHandle wifiConnectionHandle = NULL;

    if ( ( ssid == NULL ) ||
         ( authKey == NULL ) )
    {
        LOG( ( "WifiConnect", "Unable to connect - ssid or authKey is NULL" ) );
    }
    else if (_wifiClientHandle == NULL)
    {
        LOG( ("WifiConnect", "Wifi Client Handle is NULL") );
    }
    else if (_pinterfaceInfo==NULL)
    {
        LOG( ("WifiConnect", "Wireless interface information is NULL") );
    }
    else if (_pnetworkList == NULL)
    {
        LOG( ("WifiConnect", "NetworkList is null. Please call WifiGetAccessPointIdentifierList") );
    }
    else
    {
        long ssidDesiredIndex = SearchNetworkList(_pnetworkList, ssid);
        if (ssidDesiredIndex < 0)
        {
            LOG( ("WifiConnect", "Target ESSID %s not found", ssid) );
        }
        else
        {
            WCHAR profileName[DOT11_SSID_MAX_LENGTH + 4];
            GetProfileName(profileName, DOT11_SSID_MAX_LENGTH + 4, ssid);

            if (!SetProfile(_wifiClientHandle, _pinterfaceInfo, profileName, ssid, authKey))
            {
                // Setting profile failed - abort
                // Error message recorded by SetProfile function
                LOG( ("WifiConnect", "Failed to set profile") );
            }
            else
            {

                WLAN_CONNECTION_PARAMETERS connectionParams;
                ConstructConnectionParameters(&(_pnetworkList->Network[ssidDesiredIndex]), profileName, &connectionParams);

                if (!TryConnect(_wifiClientHandle, _pinterfaceInfo, &connectionParams))
                {
                    // Failed - error logged in function
                    LOG( ("WifiConnect", "TryConnect failed") );
                }
                else
                {
                    // Reset the event in-case it has been set by a previous attempt where this method timed out and didn't
                    // ever reset the event
                    ResetEvent(_wifiConnectionCompleteEvent);
                    // Need a fairly long timeout here as the connection can take ~10 s to complete
                    // if there are problems, and we don't want to return until we are sure the connection
                    // isn't going to succeed.
                    DWORD waitResult = WaitForSingleObject(_wifiConnectionCompleteEvent, 20000);

                    if (waitResult == WAIT_TIMEOUT)
                    {
                        LOG( ("WifiConnect", "Time out while trying to connect") );
                    }
                    else if (waitResult != WAIT_OBJECT_0)
                    {
                        LOG( ("WifiConnect", "Wait for connection did not complete or timeout!") );
                    }
                    else if (!_connected)
                    {
                        // Failed for some reason
                        LOG( ( "WifiConnect", "Failed to complete connect. Result = %lu ", waitResult ) );
                    }
                    else
                    {
                        // Success!
                        LOG( ( "WifiConnect", "Successfully connected - handle is 0x%X", _wifiClientHandle ) );
                        wifiConnectionHandle = _pinterfaceInfo;
                    }
                }
            }
        }
    }

    return wifiConnectionHandle;

} // WifiConnect


/// WifiDisconnect
///
void WifiDisconnect(char * ssid)
{
    if (Disconnect(_wifiClientHandle, _pinterfaceInfo))
    {
        LOG( ("WifiDisconnect", "Wifi disconnected") );
    }
    else
    {
        LOG( ("WifiDisconnect", "Wifi disconnected failed") );
    }
    DeleteProfile( ssid );


} // WifiDisconnect


/// WifiGetConnectedSSID
///
WifiConnectionHandle WifiGetConnectedSSID(char * ssid, unsigned int ssidLength)
{
    if (ssidLength < 1)
    {
        LOG( ("WifiGetConnectedSSID", "Passed ssid buffer is too short") );
        return NULL;
    }
    if (_pinterfaceInfo == NULL)
    {
        LOG( ("WifiGetConnectedSSID", "_pinterfaceInfo is NULL") );
        return NULL;
    }

    ssid[0] = '\0';

    PWLAN_CONNECTION_ATTRIBUTES pconnectInfo = NULL;
    DWORD connectInfoSize;
    DWORD result = WlanQueryInterface( _wifiClientHandle, &(_pinterfaceInfo->InterfaceGuid), wlan_intf_opcode_current_connection, NULL, &connectInfoSize, (VOID*) & pconnectInfo, NULL );

    if ( ( result == ERROR_SUCCESS ) && ( pconnectInfo != NULL ) &&
         ( pconnectInfo->isState == wlan_interface_state_connected ) )
    {
        ULONG connectedSSIDLength = pconnectInfo->wlanAssociationAttributes.dot11Ssid.uSSIDLength;
        memcpy_s( ssid, DOT11_SSID_MAX_LENGTH, pconnectInfo->wlanAssociationAttributes.dot11Ssid.ucSSID, min(connectedSSIDLength, ssidLength));
        if (connectedSSIDLength < ssidLength)
        {
            ssid[connectedSSIDLength] = '\0';
        }
        else
        {
            // Should never happen, but the returned SSID is longer
            // than the passed in character buffer. Ensure it is null
            // terminated anyway.
            ssid[ssidLength-1] = '\0';
        }
        LOG( ("WifiGetConnectedSSID", "Got ssid %s", ssid) );
    }
    else
    {
        LOG( ("WifiGetConnectedSSID", "Unable to get ssid") );
    }

    if ( pconnectInfo != NULL )
    {
        WlanFreeMemory( pconnectInfo );
    }

    return _pinterfaceInfo;

} // WifiGetConnectedSSID


//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Routines

bool TryConnect(HANDLE wifiClientHandle, PWLAN_INTERFACE_INFO pinterfaceInfo, PWLAN_CONNECTION_PARAMETERS pparams)
{
    bool success = false;
    DWORD result = 0;
    LOG( ("TryConnect", "Attempting to connect") );
    result = WlanConnect(wifiClientHandle, &pinterfaceInfo->InterfaceGuid, pparams, NULL);
    if (result != ERROR_SUCCESS)
    {
        LOG_ERROR("TryConnect", result);
    }
    else
    {
        success = true;
        LOG( ( "TryConnect", "Success" ) );
    }
    return success;
}


long SearchNetworkList(PWLAN_AVAILABLE_NETWORK_LIST pnetworkList, const UCHAR* ssidDesired)
{
    UCHAR ssidString[DOT11_SSID_MAX_LENGTH+1] = { 0 };
    ULONG ssidLen = 0;
    long ssidDesiredIndex = -1;
    bool savedProfile = false;
    for (DWORD i = 0; i < pnetworkList->dwNumberOfItems; i++)
    {
        // profile is saved if strProfileName is not Empty
        savedProfile = (wcscmp(pnetworkList->Network[i].strProfileName, (WCHAR*)"") != 0);
        ssidLen = pnetworkList->Network[i].dot11Ssid.uSSIDLength;
        // Don't try and match if this is a profile or a zero-length SSID (memcmp will always return 0 in that case)
        if ( (ssidLen != 0) && (!savedProfile) )
        {
            memcpy_s(ssidString, DOT11_SSID_MAX_LENGTH, pnetworkList->Network[i].dot11Ssid.ucSSID, ssidLen);
            ssidString[ssidLen] = '\0';
            if ( memcmp(ssidDesired, ssidString, ssidLen) == 0 )
            {
                ssidDesiredIndex = i;
            }
        }
    }
    LOG( ( "SearchNetworkList", "Found index %u", ssidDesiredIndex ) );
    return ssidDesiredIndex;
}


void ConstructConnectionParameters(PWLAN_AVAILABLE_NETWORK pavailableNetwork, LPCWSTR profileName, PWLAN_CONNECTION_PARAMETERS pparams)
{
    pparams->wlanConnectionMode = wlan_connection_mode_profile;
    pparams->strProfile = profileName;
    pparams->pDot11Ssid = &pavailableNetwork->dot11Ssid;
    pparams->pDesiredBssidList = NULL;//&desiredBSSIDList;
    pparams->dot11BssType = pavailableNetwork->dot11BssType;
    pparams->dwFlags = 0;
}


bool SetProfile(HANDLE wifiClientHandle, PWLAN_INTERFACE_INFO pinterfaceInfo, PWCHAR profileName, char* ssid, char* authKey)
{
    bool success = false;
    WCHAR profile[2000] = { 0 };
    DWORD result = 0;
    DWORD reason = 0;
    if ( ( authKey != NULL ) && ( authKey[0] != '\0' ) )
    {
        // authKey provided - use WPA2
        // Note: Using <![CDATA[%s]]> ensures that special characters in input are not processed as XML.
        wsprintf(profile,
            L"<?xml version=\"1.0\"?>\
             <WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\">\
             <name><![CDATA[%s]]></name>\
             <SSIDConfig>\
             <SSID>\
             <name><![CDATA[%S]]></name>\
             </SSID>\
             </SSIDConfig>\
             <connectionType>ESS</connectionType>\
             <connectionMode>manual</connectionMode>\
             <MSM>\
             <security>\
             <authEncryption>\
             <authentication>WPA2PSK</authentication>\
             <encryption>AES</encryption>\
             <useOneX>false</useOneX>\
             </authEncryption>\
             <sharedKey>\
             <keyType>passPhrase</keyType>\
             <protected>false</protected>\
             <keyMaterial><![CDATA[%S]]></keyMaterial>\
             </sharedKey>\
             </security>\
             </MSM>\
             </WLANProfile>",
             profileName, ssid, authKey);

        LOG( ("SetProfile", "Creating WPA2 profile with authKey %s", authKey) );
    }
    else
    {
        // Open network
        // Note: Using <![CDATA[%s]]> ensures that special characters in input are not processed as XML.
        wsprintf( profile,
            L"<?xml version=\"1.0\"?>\
             <WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\">\
             <name><![CDATA[%s]]></name>\
             <SSIDConfig>\
             <SSID>\
             <name><![CDATA[%S]]></name>\
             </SSID>\
             </SSIDConfig>\
             <connectionType>ESS</connectionType>\
             <connectionMode>manual</connectionMode>\
             <MSM>\
             <security>\
             <authEncryption>\
             <authentication>open</authentication>\
             <encryption>none</encryption>\
             <useOneX>false</useOneX>\
             </authEncryption>\
             </security>\
             </MSM>\
             </WLANProfile>",
             profileName, ssid );
        LOG( ("SetProfile", "Creating open profile" ) );
    }

    // Delete any existing profile first in case the existing profile is a single-user or group profile
    // Don't care about the return code
    ( void ) WlanDeleteProfile( wifiClientHandle, &pinterfaceInfo->InterfaceGuid, profileName, NULL );

    // We want to create an "All Users" profile, bu there is no #define for that - it's just 0.
    // Other options are:
    //    WLAN_PROFILE_GROUP_POLICY: 0x00000001;
    //    WLAN_PROFILE_USER: 0x00000002;
    static const wlanProfileAllUsers = 0;

    result = WlanSetProfile(wifiClientHandle, &pinterfaceInfo->InterfaceGuid, wlanProfileAllUsers, profile, NULL, true, NULL, &reason);

    if (result != ERROR_SUCCESS)
    {
        LOG_ERROR("SetProfile", result);
        LOG_WLAN_ERROR("SetProfile", reason);
    }
    else
    {
        success = true;
        LOG( ("SetProfile", "Success" ) );
    }
    return success;
}


void DeleteProfile( char * ssid )
{
    // Delete the profile
    if ( _pinterfaceInfo == NULL )
    {
        LOG( ("WlanDeleteProfile", "_pinterfaceInfo is NULL!") );
        return;
    }

    WCHAR profileName[DOT11_SSID_MAX_LENGTH + 4];
    GetProfileName(profileName, DOT11_SSID_MAX_LENGTH + 4, ssid);
    DWORD result = WlanDeleteProfile( _wifiClientHandle, &( _pinterfaceInfo->InterfaceGuid ), profileName, NULL );
    if (result != ERROR_SUCCESS)
    {
        LOG_ERROR("WlanDeleteProfile", result);
    }
    else
    {
        LOG( ("WlanDeleteProfile", "Success") );
    }
}


bool RegisterNotification(HANDLE wifiClientHandle)
{
    DWORD result = WlanRegisterNotification(wifiClientHandle, WLAN_NOTIFICATION_SOURCE_ACM, TRUE,
        (WLAN_NOTIFICATION_CALLBACK)WlanNotification, NULL, NULL, NULL);
    if (result != ERROR_SUCCESS)
    {
        LOG_ERROR("RegisterNotification", result);
    }
    else
    {
        LOG( ("RegisterNotification", "Success") );
    }

    return (result == ERROR_SUCCESS);
}


bool GetHandle(HANDLE* pwifiClientHandle)
{
    DWORD dwMaxClient = 2;
    DWORD dwCurVersion = 0;
    DWORD result = 0;
    result = WlanOpenHandle(dwMaxClient, NULL, &dwCurVersion, pwifiClientHandle);
    if (result != ERROR_SUCCESS)
    {
        LOG_ERROR("GetHandle", result);
    }
    else
    {
        LOG( ("GetHandle", "Success") );
    }

    return (result == ERROR_SUCCESS);
}

bool GetInterfaces(HANDLE wifiClientHandle, PWLAN_INTERFACE_INFO_LIST* ppInterfaceList)
{
    DWORD result = 0;
    result = WlanEnumInterfaces(wifiClientHandle, NULL, ppInterfaceList);
    if (result != ERROR_SUCCESS)
    {
        LOG_ERROR("GetInterfaces", result);
    }
    else
    {
        LOG( ("GetInterfaces", "Success") );
    }

    return (result == ERROR_SUCCESS);
}


void WlanNotification(WLAN_NOTIFICATION_DATA* pwlanNotificationData, VOID* p)
{
    if (pwlanNotificationData == NULL)
    {
        return;
    }

    GUID guid = pwlanNotificationData->InterfaceGuid;
    LOG( ( "WlanNotification", "NotificationCode: %u NotificationSource: %u InterfaceGUID: {%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}", pwlanNotificationData->NotificationCode, pwlanNotificationData->NotificationSource, guid.Data1, guid.Data2, guid.Data3, guid.Data4[0], guid.Data4[1], guid.Data4[2], guid.Data4[3], guid.Data4[4], guid.Data4[5], guid.Data4[6], guid.Data4[7] ) );

    switch ( pwlanNotificationData->NotificationCode )
    {
        case wlan_notification_acm_scan_complete:
        {
            LOG( ("WlanNotification", "Wifi scan completed succesfully (scan running=%u)", (unsigned int) _scanRunning) );

            // Once we have registered our callback we get this notification whenever *anyone* does a scan
            // The system does a scan when connecting, or if the user clicks on the wifi tray icon.
            // Only call the registered event handler  if we actually requested a scan recently.
            if (_scanRunning)
            {
                _scanRunning = false;
                LOG( ("WiFiEventHandler", "WifiAccessPointScanComplete") );
                _wifiEventHandler(WifiAccessPointScanComplete, NULL, NULL);
            }
            break;
        }

        case wlan_notification_acm_scan_fail:
        {
            LOG( ("WlanNotification", "Wifi scan failed (scan running=%u)", (unsigned int) _scanRunning ) );

            // Once we have registered our callback we get this notification whenever *anyone* does a scan
            // The system does a scan when connecting, or if the user clicks on the wifi tray icon.
            // Only call the registered event handler if we actually requested a scan recently.
            if (_scanRunning)
            {
                _scanRunning = false;

                if ( pwlanNotificationData->pData != NULL )
                {
                    LOG_WLAN_ERROR( "WlanNotification", *( (DWORD*)pwlanNotificationData->pData ) );
                }

                LOG( ("WiFiEventHandler", "WifiAccessPointScanFail") );
                _wifiEventHandler(WifiAccessPointScanFail, NULL, NULL);
            }
            break;
        }

        case wlan_notification_acm_connection_start:
        {
            LOG( ( "WlanNotification", "Connection attempt started" ) );

            break;
        }

        case wlan_notification_acm_connection_attempt_fail:
        {

            // This code is duplicated multiple times below, but we can't put it outside
            // the switch as it's only valid to cast pData to WLAN_CONNECTION_NOTIFICATION_DATA for certain cases
            WLAN_CONNECTION_NOTIFICATION_DATA* pnotificationData = (WLAN_CONNECTION_NOTIFICATION_DATA*)pwlanNotificationData->pData;
            if ( pnotificationData != NULL )
            {
                char ssidASCII[SSID_ASCII_MAX_LENGTH];
                char ssidHex[SSID_HEX_MAX_LENGTH];
                SSIDAsASCIIString( &pnotificationData->dot11Ssid, ssidASCII, SSID_ASCII_MAX_LENGTH );
                SSIDAsHexString( &pnotificationData->dot11Ssid, ssidHex, SSID_HEX_MAX_LENGTH );
                LOG( ( "WlanNotification", "Connection to %s ([%s])failed (may still retry)", ssidASCII, ssidHex ) );
                LOG_WLAN_ERROR( "WlanNotification", pnotificationData->wlanReasonCode );
            }
            else
            {
                LOG( ("WlanNotification", "Connection to failed and WLAN_CONNECTION_NOTIFICATION_DATA is NULL") );
            }

            // Don't call event handler here. The service will try a few times
            // before finally sending a wlan_notification_acm_connection_complete
            // notification with wlanReasoncode !=  WLAN_REASON_CODE_SUCCESS

            break;
        }

        case wlan_notification_acm_connection_complete:
        {
            if ( pwlanNotificationData->pData == NULL )
            {
                LOG( ( "WlanNotification", "Connection completed but unable to determine success or failure. NotificationData is NULL" ) );
            }
            else
            {
                WLAN_CONNECTION_NOTIFICATION_DATA* pnotificationData = (WLAN_CONNECTION_NOTIFICATION_DATA*)pwlanNotificationData->pData;
                if ( pnotificationData != NULL )
                {
                    char ssidASCII[SSID_ASCII_MAX_LENGTH];
                    char ssidHex[SSID_HEX_MAX_LENGTH];
                    SSIDAsASCIIString( &pnotificationData->dot11Ssid, ssidASCII, SSID_ASCII_MAX_LENGTH );
                    SSIDAsHexString( &pnotificationData->dot11Ssid, ssidHex, SSID_HEX_MAX_LENGTH );

                    if ( pnotificationData->wlanReasonCode == WLAN_REASON_CODE_SUCCESS )
                    {
                        LOG( ( "WlanNotification", "Connection to %s [%s] completed and succeeded", ssidASCII, ssidHex ) );

                        _connected = true;

                        if ( ! SSIDZeroLengthOrContainsNull( ssidASCII, pnotificationData->dot11Ssid.uSSIDLength ) )
                        {
                            _wifiEventHandler( WifiConnected, NULL, ssidASCII );
                        }
                        else
                        {
                            // Don't pass this up - the SSID is zero length or contains null characters
                        }
                    }
                    else
                    {
                        LOG( ( "WlanNotification", "Connection to %s [%s] complete and failed. Reason code = % lu", ssidASCII, ssidHex, pnotificationData->wlanReasonCode ) );
                        WifiConnectionLogRecordWlanError("WlanNotification", pnotificationData->wlanReasonCode );

                        _connected = false;


                        if ( ! SSIDZeroLengthOrContainsNull( ssidASCII, pnotificationData->dot11Ssid.uSSIDLength ) )
                        {
                            // Delete the profile that we created - because no-one else will
                            // and if we are told to re-try the connection we'll make a new one.
                            DeleteProfile( ssidASCII );

                            _wifiEventHandler( WifiFailed, NULL, ssidASCII );
                        }
                        else
                        {
                            // Don't pass this up - the SSID is zero length or contains null characters
                        }
                    }
                }
                else
                {
                    LOG( ( "WlanNotification", "Connection to complete and failed AND WLAN_CONNECTION_NOTIFICATION_DATA is NULL" ) );
                }
            }

            SetEvent( _wifiConnectionCompleteEvent );

            break;
        }

        case wlan_notification_acm_disconnecting:
        {
            LOG( ( "WlanNotification", "Wifi disconnecting" ) );
            //The wireless service is disconnecting from a connectable network.
            break;
        }

        case wlan_notification_acm_disconnected:
        {
            WLAN_CONNECTION_NOTIFICATION_DATA* pnotificationData = (WLAN_CONNECTION_NOTIFICATION_DATA*)pwlanNotificationData->pData;
            if ( pnotificationData != NULL )
            {
                char ssidASCII[SSID_ASCII_MAX_LENGTH];
                char ssidHex[SSID_HEX_MAX_LENGTH];
                SSIDAsASCIIString( &pnotificationData->dot11Ssid, ssidASCII, SSID_ASCII_MAX_LENGTH );
                SSIDAsHexString( &pnotificationData->dot11Ssid, ssidHex, SSID_HEX_MAX_LENGTH );
                if ( pnotificationData->wlanReasonCode == WLAN_REASON_CODE_SUCCESS )
                {
                    LOG( ( "WlanNotification", "Disconnected from %s [%s]", ssidASCII, ssidHex ) );

                    _connected = false;
                    if ( !SSIDZeroLengthOrContainsNull( ssidASCII, pnotificationData->dot11Ssid.uSSIDLength ) )
                    {
                        _wifiEventHandler( WifiDisconnected, _pinterfaceInfo, ssidASCII );
                    }

                }
                else
                {
                    LOG( ( "WlanNotification", "Failed to disconnected from %s [%s]", ssidASCII, ssidHex ) );
                    LOG_WLAN_ERROR( "WlanNotification", pnotificationData->wlanReasonCode );
                }
            }
            else
            {
                LOG( ( "WlanNotification", "Wifi disconnected AND WLAN_CONNECTION_NOTIFICATION_DATA is NULL" ) );
            }
            break;
        }

        default:
        {
            break;
        }
    }

}


void GetProfileName(PWCHAR profileName, unsigned int profileNameLength, char * ssid)
{
    if (profileNameLength >= DOT11_SSID_MAX_LENGTH + 4)
    {
        // Build profile name
        // HJ- is prefixed onto the SSID name to avoid conflicts with system set profiles
        StringCbPrintf(profileName, DOT11_SSID_MAX_LENGTH + 4 * sizeof(WCHAR), L"HJ-%S", ssid);
    }
}


bool Disconnect(HANDLE wifiClientHandle, PWLAN_INTERFACE_INFO pinterfaceInfo)
{
    DWORD result = 0;
    result = WlanDisconnect(wifiClientHandle, &pinterfaceInfo->InterfaceGuid, NULL);
    if (result != ERROR_SUCCESS)
    {
        LOG_ERROR("Disconnect", result);
    }
    else
    {
        LOG( ( "Disconnect", "Success" ) );
    }
    return (result == ERROR_SUCCESS);
}


/// Get the SSID list
/// According to the 802.11 spec, SSIDs can be 0-32 octets (bytes), with no restriction on allowed characters.
/// This means that "\x00\x00\x00" is a valid SSID, and so is "confuse,you", so sending SSIDs as a comma separated
/// string isn't going to work. Instead we ignore any SSID that contains a null character or is zero length, and return
/// a byte array of strings separated by null-terminators, along with the count of identifiers in the list.
///
void GetSSIDList(PWLAN_AVAILABLE_NETWORK_LIST* ppnetworkList, UINT8 *poutList, unsigned int outListCapacity )
{
    char ssidASCII[SSID_ASCII_MAX_LENGTH] = { '\0' };
    char ssidHex[SSID_HEX_MAX_LENGTH] = { '\0' };
    char null[1] = { '\0' };
    long ssidLen;
    unsigned int strPos=0;
    unsigned int count = 0;
    LOG( ("WifiGetSSIDList", "Found %u networks", (*ppnetworkList)->dwNumberOfItems ) );
    for (DWORD i = 0; i < (*ppnetworkList)->dwNumberOfItems; i++)
    {
        SSIDAsASCIIString(&(*ppnetworkList)->Network[i].dot11Ssid, ssidASCII, SSID_ASCII_MAX_LENGTH);
        SSIDAsHexString(&(*ppnetworkList)->Network[i].dot11Ssid, ssidHex, SSID_HEX_MAX_LENGTH);
        ssidLen = (*ppnetworkList)->Network[i].dot11Ssid.uSSIDLength;

        // Is this entry a saved-profile?
        bool savedProfile = (wcscmp((*ppnetworkList)->Network[i].strProfileName, (WCHAR*)"") != 0);
        bool zeroLengthOrContainsNull = SSIDZeroLengthOrContainsNull( ssidASCII, ssidLen );

        // Convert profile name to char (just for logging)
        char profileName[WLAN_MAX_NAME_LENGTH];
        size_t charsConverted;
        wcstombs_s( &charsConverted, profileName, WLAN_MAX_NAME_LENGTH, (*ppnetworkList)->Network[i].strProfileName, WLAN_MAX_NAME_LENGTH-1);

        LOG( ("WifiGetSSIDList", "   * %s [%s] (ssidLen=%u, savedProfile=%u %s, zeroLengthOrContainsNull=%u)", ssidASCII, ssidHex,
              ssidLen, (unsigned int) savedProfile, profileName, zeroLengthOrContainsNull ) );

        if (!savedProfile && !zeroLengthOrContainsNull)
        {
            // Add to output string
            if (memcpy_s(poutList + strPos, outListCapacity - strPos-1, ssidASCII, ssidLen)!=0)
            {
                // failed
                LOG( ("WifiGetSSIDList", "Insufficient space in output list") );
            }
            else
            {
                strPos += ssidLen;
                count++;
                if (memcpy_s(poutList + strPos, outListCapacity - strPos, null, 1)!=0)
                {
                    // failed
                    LOG( ("WifiGetSSIDList", "Insufficient space in output list") );
                }
                else
                {
                    strPos += 1;
                }
            }
        }
    }
    LOG( ("WifiGetSSIDList", "Returning count=%u", count ) );
}


// Convert a DOT11_SSID to a null-terminated string assuming it is ASCII formatted
// Any null characters in the DOT11_SSID will be blindly added to the string, effectively
// terminating it early.
void SSIDAsASCIIString(DOT11_SSID* pssid, char* pout, unsigned int outCapacity)
{
    if ((pssid != NULL) && (pout!= NULL))
    {
        ULONG ssidLen = pssid->uSSIDLength;
        UINT count = min(outCapacity-1, ssidLen);
        memcpy_s( pout, outCapacity-1, pssid->ucSSID, count );
        pout[count] = '\0';
    }
}

// Convert a DOT11_SSID to a null-terminated string with the hex values of the SSID separated by spaces
// (e.g. "57 41 4c 4f 53")
void SSIDAsHexString(DOT11_SSID* pssid, char* pout, unsigned int outCapacity)
{
    if ((pssid != NULL) && (pout!= NULL))
    {
        UINT outCount = 0;
        UINT ssidCount = 0;
        while ( ( (outCount+3) <= outCapacity ) && ( ssidCount < pssid->uSSIDLength ) )
        {
            sprintf_s(pout+outCount, outCapacity-outCount, "%2x ", pssid->ucSSID[ssidCount]);
            outCount +=3;
            ssidCount++;
        }
        pout[outCount] = '\0';
    }
}

bool SSIDZeroLengthOrContainsNull(char* pssid, unsigned int ssidLength)
{
    if (pssid == NULL)
    {
        return false;
    }
    return ( ( ssidLength == 0 ) || (strlen(pssid) < ssidLength ) );
}
