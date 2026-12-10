/// Class that models a PropulsionLine for display on the GUI
///

// Includes
#include "PropulsionLineViewModel.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using HamJet::Types::AVX3Types::PropulsionLineMode;
using HamJet::Types::HJTypes::PropulsionLineLocation;
using HamJet::Types::HJTypes::JetRole;
using HamJet::Types::IsValid;

// Class Implementation

PropulsionLineViewModel::PropulsionLineViewModel() :
    _plines( "pline", "pline_", static_cast<uint32_t>( PropulsionLineMode::NotFitted ) ),
    _engineLocal( "pline", "engineLocal_", 0 ),
    _electricMachineInLocal( "pline", "electricMachineLocal_", 0 ),
    _hybridFault( "pline", "hybridFault_", 0 ),
    _fifiStatus( "pline", "fifi_", static_cast<uint32_t>( SDUDisplayTypes::JETfighterStatus::NotFitted ) ),
    _role( "pline", "role_", static_cast<uint32_t>( JetRole::Normal ) ),
    _nextMode( "pline", "nextMode_", static_cast<uint32_t>(PropulsionLineMode::NotFitted) ),
    _message("pline", "message", "")
{}

void PropulsionLineViewModel::Refresh()
{
    _plines.NotifyChanged();
    _engineLocal.NotifyChanged();
    _electricMachineInLocal.NotifyChanged();
    _hybridFault.NotifyChanged();
    _fifiStatus.NotifyChanged();
    _role.NotifyChanged();
    _nextMode.NotifyChanged();
    _message.NotifyChanged();
}

bool PropulsionLineViewModel::SetMode( PropulsionLineMode value, uint32_t screenLocation )
{
    if ( screenLocation < MaximumDisplayedPropulsionLines )
    {
        return _plines.SetValue( screenLocation, static_cast<uint32_t>( value ) );
    }
    else
    {
        return false;
    }
}

bool PropulsionLineViewModel::SetEngineInLocal( bool local, uint32_t screenLocation )
{
    if ( screenLocation < MaximumDisplayedPropulsionLines )
    {
        return _engineLocal.SetValue( screenLocation, local );
    }
    else
    {
        return false;
    }
}

bool PropulsionLineViewModel::SetElectricMachineInLocal( bool local, uint32_t screenLocation )
{
    if ( screenLocation < MaximumDisplayedPropulsionLines )
    {
        return _electricMachineInLocal.SetValue( screenLocation, local );
    }
    else
    {
        return false;
    }
}

bool PropulsionLineViewModel::SetHybridFault( bool fault, uint32_t screenLocation )
{
    if ( screenLocation < MaximumDisplayedPropulsionLines )
    {
        return _hybridFault.SetValue( screenLocation, fault );
    }
    else
    {
        return false;
    }
}

bool PropulsionLineViewModel::HybridFaultIsSet( uint32_t screenLocation )
{
    if ( screenLocation < MaximumDisplayedPropulsionLines )
    {
        return _hybridFault.Value( screenLocation );
    }
    else
    {
        return false;
    }
}

bool PropulsionLineViewModel::SetFiFiStatus( SDUDisplayTypes::JETfighterStatus status, uint32_t screenLocation )
{
    return ( ( screenLocation < MaximumDisplayedPropulsionLines ) && _fifiStatus.SetValue( screenLocation, static_cast<uint32_t>( status ) ) );
}

bool PropulsionLineViewModel::SetRole( JetRole value, uint32_t screenLocation )
{
    if ( screenLocation < MaximumDisplayedPropulsionLines )
    {
        return _role.SetValue( screenLocation, static_cast<uint32_t>( value ) );
    }
    else
    {
        return false;
    }
}

bool PropulsionLineViewModel::SetMessage( const char* pmessage )
{
    return _message.SetValue( pmessage );
}

bool PropulsionLineViewModel::SetNextMode( PropulsionLineMode value, uint32_t screenLocation )
{
    if ( screenLocation < MaximumDisplayedPropulsionLines )
    {
        return _nextMode.SetValue( screenLocation, static_cast<uint32_t>(value) );
    }
    else
    {
        return false;
    }
}