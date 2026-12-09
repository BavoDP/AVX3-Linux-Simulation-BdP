//////////////////////////////////////////////////////////////////////////////////////////////
///
/// CAN Tunneler Admin Service API
///
/// This class implements the routines that make up the CAN Tunneler Admin Service API.
///
/// @file   CANTunnelerAdminServiceAPI.cpp
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include "SystemAccess/CANTunnelServiceAPI.h"
#include "CANTunneler.h"
#include "CANTunneler/CANTunnelerAdminServiceAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Macro Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
//  Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Routine Declarations
//

//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Data
//
static HamJet::SystemAccess::AVX3::CANTunneler * _tunnelers[2];

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

extern "C" void StartCANTunneler( char* logFolderName, char* userId )
{
    _tunnelers[0] = new HamJet::SystemAccess::AVX3::CANTunneler( 0, logFolderName, userId );
    _tunnelers[1] = new HamJet::SystemAccess::AVX3::CANTunneler( 1, logFolderName, userId);

    _tunnelers[0]->Start();
    _tunnelers[1]->Start();

} // StartCANTunneler


extern "C" void StopCANTunneler()
{
    if ( _tunnelers[0] != NULL )
    {
        _tunnelers[0]->Stop();
        _tunnelers[0] = NULL;
    }

    if ( _tunnelers[1] != NULL )
    {
        _tunnelers[1]->Stop();
        _tunnelers[1] = NULL;
    }

} // StopCANTunneler


extern "C" void GetCANTunnelerCounters( int   instance,
                                        char* serialisedDataBuffer,
                                        int   bufferCapacity )
{
    if ( _tunnelers[instance] != NULL )
    {
        _tunnelers[instance]->GetCounters( serialisedDataBuffer, bufferCapacity );
    }

} // GetCANTunnelerCounters


extern "C" void EnableCANTunnelerLogging( int instance )
{
    if ( _tunnelers[instance] != NULL )
    {
        _tunnelers[instance]->EnableLogging();
    }

} // EnableCANTunnelerLogging


extern "C" void DisableCANTunnelerLogging( int instance )
{
    if ( _tunnelers[instance] != NULL )
    {
        _tunnelers[instance]->DisableLogging();
    }

} // DisableCANTunnelerLogging
