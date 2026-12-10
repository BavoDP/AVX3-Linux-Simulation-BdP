/// The Standard Control Set Screen is made up of several overlapping ViewModels
/// This is not a ViewModel as it is not populated from the IPCServer, but a QObject
/// that groups a set of ViewModels for a screen.
///

#include "StandardControlSetScreenViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

StandardControlSetScreenViewModel::StandardControlSetScreenViewModel()
    :
    _inControl( "incontrol" ),
    _input( "input" ),
    _target( "target" ),
    _leverType( SDUGUITypes::LeverType::Unknown ),
    _mixedLeverOrientation( SDUGUITypes::MixedLeverOrientation::Unknown ),
    _swapReverseThrottle( 0 )
{
    // Re-evaluate leverType whenever any of the properties that determine it signal a change:
    connect( &_inControl, &StandardControlSetViewModel::leverTypeChanged, this, &StandardControlSetScreenViewModel::reevaluateLeverType );
    connect( &_inControl, &StandardControlSetViewModel::leverOrientationChanged, this, &StandardControlSetScreenViewModel::reevaluateLeverType );
    connect( &_input, &StandardControlSetViewModel::leverTypeChanged, this, &StandardControlSetScreenViewModel::reevaluateLeverType );
    connect( &_input, &StandardControlSetViewModel::leverOrientationChanged, this, &StandardControlSetScreenViewModel::reevaluateLeverType );
    connect( &_alignment, &StandardControlSetAlignmentViewModel::modeChanged, this, &StandardControlSetScreenViewModel::reevaluateLeverType );

    IPCServer::RegisterViewModel( "standardcontrolsetscreen", this );
}

void StandardControlSetScreenViewModel::reevaluateLeverType()
{
    // In normal operation, this screen will show the in-control Control Set.
    // Therefore it must be combined or not depending on that.
    // However, when transferring we need to show the input control set
    // to allow for zero-speed/idle transfers to or away from non-combined (or non-standard) Control Sets.
    if ( ( _alignment.mode() == SDUGUITypes::AlignmentMode::ControlSetAlign ) ||
         ( _alignment.mode() == SDUGUITypes::AlignmentMode::ThrottleIdle ) )
    {
        _leverType = _input.leverType();
        _mixedLeverOrientation = _input.mixedLeverOrientation();
    }
    else
    {
        _leverType = _inControl.leverType();
        _mixedLeverOrientation = _inControl.mixedLeverOrientation();
    }

    emit leverTypeChanged();
    emit mixedLeverOrientationChanged();
}

IPCResult StandardControlSetScreenViewModel::Populate( int32_t argc, char *argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "swapReverseThrottle" ) == 0 )
    {
        result = PopulateInt( _swapReverseThrottle, value, changed );
        if ( changed )
        {
            emit swapReverseThrottleChanged();
        }
    }
    else
    {
        // Unknown attribute - not handled
    }

    return result;
}
