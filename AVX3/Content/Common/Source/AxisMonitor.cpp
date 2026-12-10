/// Monitors the axes of a CIU / MBU / xJU / HRIU. Sends Signal messages based on a periodic polling of the axes.
///

// Includes
#include "AxisMonitor.h"

#include "Utilities.h"
#include "OperatingConditionManager.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Data::Utilities;
using namespace AVX3;


// Defines

// Types

// External data

// Local data
Axis** AxisMonitor::_ppaxes = nullptr;
bool AxisMonitor::_axisIsInverted[MaximumNumberOfAxes] = { false, false, false };
uint8_t AxisMonitor::_naxes;
NetworkPortReference AxisMonitor::_sendPort = NetworkService::AllNetworks;

ControlInput AxisMonitor::_msg;
RateLimitedSender AxisMonitor::_controlInputSender;

uint8_t AxisMonitor::_faultMask;
uint8_t AxisMonitor::_oorMask;
uint8_t AxisMonitor::_overLimitMask;

const ExtendedControlSetContext* AxisMonitor::_plocalContext = nullptr;
AxisMonitor::AxesEnabledFunction* AxisMonitor::_paxesEnabled = nullptr;

Button* AxisMonitor::_ptakeControlButton = nullptr;


// Constant data

// Global data

// Macros

// External Functions

// Local Functions

// Class Implementation

/// Create and bind the axes according to the given mapping
///
void AxisMonitor::Init( Axis* paxes[], uint_fast8_t naxes, Button* ptakeControlButton, AxesEnabledFunction* paxesEnabled /*= nullptr*/ )
{
    _TRACE_ASSERT_INFO_( paxes != nullptr, "AxisMonitor must have Axes to Monitor!" );
    _TRACE_ASSERT_INFO_( naxes <= MaximumNumberOfAxes, "Too many Axes for AxisMonitor to Monitor!" );
    static_assert( MaximumNumberOfAxes <= sizeof( _faultMask ) * 8, "AxisMonitor needs more bits for _faultMask!" );
    static_assert( MaximumNumberOfAxes <= sizeof( _oorMask ) * 8, "AxisMonitor needs more bits for _oorMask!");
    static_assert( MaximumNumberOfAxes <= sizeof( _overLimitMask ) * 8, "AxisMonitor needs more bits for _overLimitMask!");

    _naxes = naxes;
    _ppaxes = paxes;
    _paxesEnabled = paxesEnabled;
    _ptakeControlButton = ptakeControlButton;

    // Set all message position fields to SignalBipolar::NotFitted
    for ( auto& position : _msg.Position )
    {
        position = HJTypes::SignalBipolar::NotFitted;
    }
    // Default ControlInput::TakeControl = HJTypes::ButtonState::IsNotFitted (this will be filled in before we send IF we have a Button)
    // Default ControlInput::ControlType = HJTypes::ControlSetType::None (which means 'Deduce from the type of Node this came from')
    // Default ControlInput::Target = HJTypes::PropulsionLineLocation::Unknown (which is only applicable to 'Targeted' Control Type)
    // Default ControlInput::InputControlMode = HJTypes::ControlModeInvalid (which means 'Deduce from the type of Node this came from')

    UpdateMessage();
}

void AxisMonitor::SetIsInverted( bool inverted, uint_fast8_t axisIndex )
{
    _DEBUG_ASSERT_( axisIndex < _naxes );
    if ( axisIndex < _naxes )
    {
        _axisIsInverted[axisIndex] = inverted;
    }
}

bool AxisMonitor::AxisIsOK( uint_fast8_t axisIndex )
{
    return ( ( ( _faultMask & ( 1U << axisIndex ) ) == 0 ) &&
             ( ( _oorMask & ( 1U << axisIndex ) ) == 0 ) &&
             ( ( _overLimitMask & ( 1U << axisIndex ) ) == 0 ) );
}

void AxisMonitor::ConfigureForBoundNode( const ExtendedControlSetContext* plocalContext )
{
    _plocalContext = plocalContext;
    _controlInputSender.UseFastRates( false );
}

void AxisMonitor::ConfigureForUnboundNode()
{
    _plocalContext = nullptr;
    _controlInputSender.UseFastRates( true );
}


/// Read the calibrated input value, and send it if appropriate.
/// Drives the whole thing.
///
/// Note that the following period must be a multiple of the schedule
/// rate else this will beat with the sent PGNs.
///
/// Poll every 10ms via the Command Tick loop
/// Cannot be on the MainTick (at least on MBUs) as the ADCDriver (also used by the Button Monitor) is not thread-safe!
/// http://hamctl/trac/ticket/7428
void AxisMonitor::Poll()
{
    if ( _naxes > 0 )
    {
        // Read all Axis to find the current position
        ReadAll();

        UpdateAll();
        UpdateMessage();

        // Send the ControlInput message at the configured Rate-Limited Sender rate
        bool sent = _controlInputSender.Send( &_msg, AnyChanges(), _sendPort );
        if ( sent )
        {
            AcknowledgeChanges();
        }
    }
}

void AxisMonitor::ReadAll()
{
    for ( uint_fast8_t i = 0; i < _naxes; i++ )
    {
        if ( _ppaxes[i] != nullptr )
        {
            _ppaxes[i]->Read();
        }
    }
}

void AxisMonitor::UpdateAll()
{
    // Clear Faults
    _faultMask = 0;
    _oorMask = 0;
    _overLimitMask = 0;

    for ( uint_fast8_t i = 0; i < _naxes; i++ )
    {
        if ( _ppaxes[i] == nullptr )
        {
            // Skip any 'Not-Fitted' Axes
            continue;
        }
        auto* paxis = _ppaxes[i];
        paxis->Update();

        // Check for new Faults
        if ( paxis->Fault )
        {
            _faultMask |= ( 1U << i );
        }

        if ( paxis->OOR )
        {
            _oorMask |= ( 1U << i );
        }

        if ( paxis->OverLimit )
        {
            _overLimitMask |= ( 1U << i );
        }
    }

    if ( _ptakeControlButton != nullptr )
    {
        if ( _ptakeControlButton->GetFunction() == Button::Function::TakeControl )
        {
            _ptakeControlButton->Tick();
        }
    }
}

bool AxisMonitor::AnyChanges()
{
    bool changes = false;
    for ( uint_fast8_t i = 0; i < _naxes; i++ )
    {
        if ( (_ppaxes[i] != nullptr) && _ppaxes[i]->Changed )
        {
            // If it changes more than basically noise then send at the
            // next chance
            changes = true;
            break;
        }
    }
    if ( _ptakeControlButton != nullptr )
    {
        if ( _ptakeControlButton->GetFunction() == Button::Function::TakeControl )
        {
            changes |= _ptakeControlButton->ButtonStateChanged();
        }
    }

    return changes;
}

void AxisMonitor::AcknowledgeChanges()
{
    for ( uint_fast8_t i = 0; i < _naxes; i++ )
    {
        if ( _ppaxes[i] != nullptr )
        {
            _ppaxes[i]->AcknowledgeChanged();
        }
    }
}

void AxisMonitor::UpdateMessage()
{
    for ( uint_fast8_t i = 0; i < _naxes; i++ )
    {
        if ( _ppaxes[i] != nullptr )
        {
            if ( (_paxesEnabled == nullptr) || _paxesEnabled() )
            {
                // If the axis is inverted, it's a simple matter of swapping the sign of
                // the Value (which is a SignalBipolar)
                if ( _axisIsInverted[i] )
                {
                    // AdditiveInverse will only invert in-range values and OOR High / Low for SignalBipolar
                    _msg.Position[i] = AdditiveInverse( _ppaxes[i]->Value );
                }
                else
                {
                    _msg.Position[i] = _ppaxes[i]->Value;
                }
            }
            else
            {
                constexpr auto zero = HamJet::Data::Utilities::Convert::ConstantTo<HJTypes::SignalBipolar>( 0 );
                _msg.Position[i] = zero;
            }
        }
        // Otherwise, leave message slot as 'NotFitted'
    }
    if ( _ptakeControlButton != nullptr )
    {
        if ( _ptakeControlButton->GetFunction() == Button::Function::TakeControl )
        {
            _msg.TakeControl = _ptakeControlButton->GetButtonState();
        }
        else
        {
            // The take control button isn't for taking control?
            // If there's a genuine use case for dynamically rebinding the take control
            // button to something else get rid of this assert
            _DEBUG_ASSERT_( false );
        }
    }
}


void AxisMonitor::HandleFeedbackSync( RemoteController& remoteController )
{
    // We assume that SourceManager checks the OperatingCondition is Operational before updating
    // Sources and triggering this Trigger, and it will also have filtered out any Triggers that
    // aren't from OUR Leader.
    _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

    if ( _plocalContext != nullptr )
    {
        bool inControl = false;

        // Note this should always be Functional after an update as we don't call this on expiry.
        // We don't call this on expiry because we don't have to!
        if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
             inControlSet.has_value() )
        {
            inControl = _plocalContext->Matches( inControlSet.value() );
        }
        else
        {
            inControl = false;
        }

        if ( inControl )
        {
            // Update and send
            UpdateMessage();
            bool sent = _controlInputSender.SendImmediately( &_msg, _sendPort );
            if ( sent )
            {
                AcknowledgeChanges();
            }
        }
    }
    else
    {
        // Don't update (or send) the message when not bound
    }
}

void AxisMonitor::HandleSystemNetworkEstablished( NetworkPortReference systemNetwork )
{
    // AxisMonitor only ever sends on the 'System' Network (of Single-Network Nodes)
    _sendPort = systemNetwork;
}
