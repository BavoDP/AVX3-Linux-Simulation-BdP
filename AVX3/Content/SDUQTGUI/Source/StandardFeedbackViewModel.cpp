/// The class of View Models for the StandardFeedback Screen
///

#include "StandardFeedbackViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

StandardFeedbackViewModel::StandardFeedbackViewModel()
    :
    _steering( INT8_MAX ),
    _reverseLeft( INT8_MAX ),
    _reverseLeftInner( INT8_MAX ),
    _reverseCentre( INT8_MAX ),
    _reverseRightInner( INT8_MAX ),
    _reverseRight( INT8_MAX ),
    _throttleLeft( INT8_MAX ),
    _throttleLeftInner( INT8_MAX ),
    _throttleCentre( INT8_MAX ),
    _throttleRightInner( INT8_MAX ),
    _throttleRight( INT8_MAX ),
    _fifiActivatedLeft( false ),
    _fifiActivatedLeftInner( false ),
    _fifiActivatedCentre( false ),
    _fifiActivatedRightInner( false ),
    _fifiActivatedRight( false ),
    _showLeft( 0 ),
    _showRight( 0 ),
    _showInners( 0 ),
    _showCentre( 0 ),
    _highlightCentreReverse( 0 ),
    _swapReverseThrottleFeedback( 0 ),
    _invertVessel( 0 ),
    _electricThrottleContibutionLeft( 0 ),
    _electricThrottleContibutionRight( 0 )
{
    IPCServer::RegisterViewModel( "feedback", this );
}

IPCResult StandardFeedbackViewModel::Populate( int32_t argc, char* argv[] )
{
    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    IPCResult result = IPCResult::Unknown;
    bool changed = false;

    if ( strcmp( attrib, "steering" ) == 0 )
    {
        result = PopulateInt( _steering, value, changed );
        if ( changed )
        {
            emit steeringChanged();
        }
    }
    else if ( strcmp( attrib, "reverse_L" ) == 0 )
    {
        result = PopulateInt( _reverseLeft, value, changed );
        if ( changed )
        {
            emit reverseLeftChanged();
        }
    }
    else if ( strcmp( attrib, "reverse_LI" ) == 0 )
    {
        result = PopulateInt( _reverseLeftInner, value, changed );
        if ( changed )
        {
            emit reverseLeftInnerChanged();
        }
    }
    else if ( strcmp( attrib, "reverse_C" ) == 0 )
    {
        result = PopulateInt( _reverseCentre, value, changed );
        if ( changed )
        {
            emit reverseCentreChanged();
        }
    }
    else if ( strcmp( attrib, "reverse_RI" ) == 0 )
    {
        result = PopulateInt( _reverseRightInner, value, changed );
        if ( changed )
        {
            emit reverseRightInnerChanged();
        }
    }
    else if ( strcmp( attrib, "reverse_R" ) == 0 )
    {
        result = PopulateInt( _reverseRight, value, changed );
        if ( changed )
        {
            emit reverseRightChanged();
        }
    }
    else if ( strcmp( attrib, "throttle_L" ) == 0 )
    {
        result = PopulateInt( _throttleLeft, value, changed );
        if ( changed )
        {
            emit throttleLeftChanged();
        }
    }
    else if ( strcmp( attrib, "throttle_LI" ) == 0 )
    {
        result = PopulateInt( _throttleLeftInner, value, changed );
        if ( changed )
        {
            emit throttleLeftInnerChanged();
        }
    }
    else if ( strcmp( attrib, "throttle_C" ) == 0 )
    {
        result = PopulateInt( _throttleCentre, value, changed );
        if ( changed )
        {
            emit throttleCentreChanged();
        }
    }
    else if ( strcmp( attrib, "throttle_RI" ) == 0 )
    {
        result = PopulateInt( _throttleRightInner, value, changed );
        if ( changed )
        {
            emit throttleRightInnerChanged();
        }
    }
    else if ( strcmp( attrib, "throttle_R" ) == 0 )
    {
        result = PopulateInt( _throttleRight, value, changed );
        if ( changed )
        {
            emit throttleRightChanged();
        }
    }
    else if ( strcmp( attrib, "show_L" ) == 0 )
    {
        result = PopulateInt( _showLeft, value, changed );
        if ( changed )
        {
            emit showLeftChanged();
        }
    }
    else if ( strcmp( attrib, "fifi_L" ) == 0 )
    {
        result = PopulateBool( _fifiActivatedLeft, value, changed );
        if ( changed )
        {
            emit fifiActivatedLeftChanged();
        }
    }
    else if ( strcmp( attrib, "fifi_LI" ) == 0 )
    {
        result = PopulateBool( _fifiActivatedLeftInner, value, changed );
        if ( changed )
        {
            emit fifiActivatedLeftInnerChanged();
        }
    }
    else if ( strcmp( attrib, "fifi_C" ) == 0 )
    {
        result = PopulateBool( _fifiActivatedCentre, value, changed );
        if ( changed )
        {
            emit fifiActivatedCentreChanged();
        }
    }
    else if ( strcmp( attrib, "fifi_RI" ) == 0 )
    {
        result = PopulateBool( _fifiActivatedRightInner, value, changed );
        if ( changed )
        {
            emit fifiActivatedRightInnerChanged();
        }
    }
    else if ( strcmp( attrib, "fifi_R" ) == 0 )
    {
        result = PopulateBool( _fifiActivatedRight, value, changed );
        if ( changed )
        {
            emit fifiActivatedRightChanged();
        }
    }
    else if ( strcmp( attrib, "show_R" ) == 0 )
    {
        result = PopulateInt( _showRight, value, changed );
        if ( changed )
        {
            emit showRightChanged();
        }
    }
    else if ( strcmp( attrib, "show_LIRI" ) == 0 )
    {
        result = PopulateInt( _showInners, value, changed );
        if ( changed )
        {
            emit showInnersChanged();
        }
    }
    else if ( strcmp( attrib, "show_C" ) == 0 )
    {
        result = PopulateInt( _showCentre, value, changed );
        if ( changed )
        {
            emit showCentreChanged();
        }
    }
    else if ( strcmp( attrib, "highlight_CR" ) == 0 )
    {
        result = PopulateInt( _highlightCentreReverse, value, changed );
        if ( changed )
        {
            emit highlightCentreReverseChanged();
        }
    }
    else if ( strcmp( attrib, "swapReverseThrottleFeedback" ) == 0 )
    {
        result = PopulateInt( _swapReverseThrottleFeedback, value, changed );
        if ( changed )
        {
            emit swapReverseThrottleFeedbackChanged();
        }
    }
    else if ( strcmp( attrib, "invertVessel" ) == 0 )
    {
        result = PopulateInt( _invertVessel, value, changed );
        if ( changed )
        {
            emit invertVesselChanged();
        }
    }
    else if ( strcmp( attrib, "electric_throttle_contribution_L" ) == 0 )
    {
        result = PopulateInt( _electricThrottleContibutionLeft, value, changed );
        if ( changed )
        {
            emit electricThrottleContibutionLeftChanged();
        }
    }
    else if ( strcmp( attrib, "electric_throttle_contribution_R" ) == 0 )
    {
        result = PopulateInt( _electricThrottleContibutionRight, value, changed );
        if ( changed )
        {
            emit electricThrottleContibutionRightChanged();
        }
    }
    else
    {
    }
    return result;
}
