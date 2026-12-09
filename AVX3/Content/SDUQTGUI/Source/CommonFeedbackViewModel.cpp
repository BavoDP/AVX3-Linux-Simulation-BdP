/// View model for common feedback items
///

#include "CommonFeedbackViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using namespace SDUGUITypes;
using HamJet::Protocols::GUIProtocol::IPCResult;

CommonFeedbackViewModel::CommonFeedbackViewModel()
    :
    _pLineCount( INT32_MAX ),
    _showRPM( false ),
    _showPowerMode( false)
{
    IPCServer::RegisterViewModel( "common", this );
    for ( uint32_t i = 0; i < MaximumDisplayedShaftSpeedRPM; i++ )
    {
        _shaftSpeedRPMs.append( (int)INT32_MAX );
        _pLinePowerMode.append( (int)HybridColourID::Count );
        _ztesIsActive.append( false );
        _powerLimitIsActive.append( false );
    }
}

IPCResult CommonFeedbackViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;
    uint32_t index;

    if ( strcmp( attrib, "show_RPM" ) == 0 )
    {
        result = PopulateBool( _showRPM, value, changed );
        if ( changed )
        {
            emit showRPMChanged();
        }
    }
    if ( strcmp( attrib, "show_PowerMode" ) == 0 )
    {
        result = PopulateBool( _showPowerMode, value, changed );
        if ( changed )
        {
            emit showPowerModeChanged();
        }
    }
    else if ( strcmp( attrib, "pLineCnt" ) == 0 )
    {
        result = PopulateInt( _pLineCount, value, changed );
        if ( changed )
        {
            emit pLineCountChanged();
        }
    }
    else if ((sscanf(attrib, "pLinePowerMode_%u", &index) == 1) &&
        (index < MaximumDisplayedShaftSpeedRPM))
    {
        result = PopulateInt(_pLinePowerMode[index], value, changed);
        if (changed)
        {
            emit pLinePowerModeChanged();
        }
    }
    else if ( ( sscanf( attrib, "rpm_%u", &index ) == 1 ) &&
              ( index < MaximumDisplayedShaftSpeedRPM) )
    {
        result = PopulateInt( _shaftSpeedRPMs[index], value, changed );
        if ( changed )
        {
            emit shaftSpeedRPMsChanged();
        }
    }
    else if ( ( sscanf( attrib, "ztes_%u", &index ) == 1 ) &&
              ( index < MaximumDisplayedShaftSpeedRPM) )
    {
        result = PopulateBool( _ztesIsActive[index], value, changed );
        if ( changed )
        {
            emit zeroThrustElectricStopIsActiveChanged();
        }
    }
    else if ( ( sscanf( attrib, "powerLimit_%u", &index ) == 1 ) &&
              ( index < MaximumDisplayedShaftSpeedRPM ) )
    {
        result = PopulateBool( _powerLimitIsActive[index], value, changed );
        if ( changed )
        {
            emit powerLimitIsActiveChanged();
        }
    }
    else
    {
    }
    return result;
}
