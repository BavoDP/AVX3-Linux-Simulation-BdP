/// A Three Axis Control Set in the System Model
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
/// Owns Sources for 3-Axis Control; and is bound to a MBU/(S)MJU/HRIU/ etc. OR an XCIU.
///

// Includes
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    ThreeAxisButtonInputs::ThreeAxisButtonInputs( AVX3PotentialSourceData& groupedSourceData ) :
        HoldInput( AVX3Types::DiagnosticCode::HoldInput, groupedSourceData ),
        GainDecrementInput( AVX3Types::DiagnosticCode::GainDecrementInput, groupedSourceData ),
        GainIncrementInput( AVX3Types::DiagnosticCode::GainIncrementInput, groupedSourceData ),
        VirtualAnchorInput( AVX3Types::DiagnosticCode::VirtualAnchorInput, groupedSourceData ),
        StationKeepingInput( AVX3Types::DiagnosticCode::StationKeepingInput, groupedSourceData )
    { }


    ThreeAxisControlSet::ThreeAxisControlSet() :
        _controlInputGroupData(),
        _surgeInput( AVX3Types::DiagnosticCode::SurgeInput, _controlInputGroupData ),
        _swayInput( AVX3Types::DiagnosticCode::SwayInput, _controlInputGroupData ),
        _yawInput( AVX3Types::DiagnosticCode::YawInput, _controlInputGroupData ),
        _threeAxisGainOverride( AVX3Types::DiagnosticCode::ThreeAxisGainOverride ),
        _buttonInputGroupData(),
        _pthreeAxisButtonInputs( nullptr )
    { }


    Source<ButtonState>& ThreeAxisControlSet::HoldInput()
    {
        _TRACE_ASSERT_( _pthreeAxisButtonInputs != nullptr );
        return _pthreeAxisButtonInputs->HoldInput;
    }

    Source<ButtonState>& ThreeAxisControlSet::GainDecrementInput()
    {
        _TRACE_ASSERT_( _pthreeAxisButtonInputs != nullptr );
        return _pthreeAxisButtonInputs->GainDecrementInput;
    }

    Source<ButtonState>& ThreeAxisControlSet::GainIncrementInput()
    {
        _TRACE_ASSERT_( _pthreeAxisButtonInputs != nullptr );
        return _pthreeAxisButtonInputs->GainIncrementInput;
    }

    Source<ButtonState>& ThreeAxisControlSet::VirtualAnchorInput()
    {
        _TRACE_ASSERT_( _pthreeAxisButtonInputs != nullptr );
        return _pthreeAxisButtonInputs->VirtualAnchorInput;
    }

    Source<ButtonState>& ThreeAxisControlSet::StationKeepingInput()
    {
        _TRACE_ASSERT_( _pthreeAxisButtonInputs != nullptr );
        return _pthreeAxisButtonInputs->StationKeepingInput;
    }


    void ThreeAxisControlSet::AddThreeAxisButtonInputSources( Heap& sourceHeap )
    {
        _pthreeAxisButtonInputs = new(sourceHeap) ThreeAxisButtonInputs( _buttonInputGroupData );
    }

    void ThreeAxisControlSet::AddAllOptionalSources( Heap& sourceHeap )
    {
        AddThreeAxisButtonInputSources( sourceHeap );
    }


    void ThreeAxisControlSet::Tick()
    {
        // Tick base class RemoteControlSet sources
        // This will tick the 'TakeControlInput' source and call its own Trigger
        RemoteControlSet::Tick();

        // Tick ThreeAxisControlSet sources
        {
            SourceEvents eventFlags;
            _surgeInput.Tick( eventFlags );
            _swayInput.Tick( eventFlags );
            _yawInput.Tick( eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _controlInputGroupData.Tick();

            PullUpdatedTriggerIfRelevant<ThreeAxisControlSet>( ThreeAxisControlInputsUpdated, *this, eventFlags );
        }
        if ( _pthreeAxisButtonInputs != nullptr )
        {
            SourceEvents eventFlags;
            _pthreeAxisButtonInputs->HoldInput.Tick( eventFlags );
            _pthreeAxisButtonInputs->GainDecrementInput.Tick( eventFlags );
            _pthreeAxisButtonInputs->GainIncrementInput.Tick( eventFlags );
            _pthreeAxisButtonInputs->VirtualAnchorInput.Tick( eventFlags );
            _pthreeAxisButtonInputs->StationKeepingInput.Tick( eventFlags );
            // Always Tick the PotentialSourceData LAST!
            _buttonInputGroupData.Tick();

            PullUpdatedTriggerIfRelevant<ThreeAxisControlSet>( ThreeAxisButtonInputsUpdated, *this, eventFlags );
        }
        SourceEvents dummyFlags;
        _threeAxisGainOverride.Tick( dummyFlags );
        // NOTE that there is no Trigger for updates to this - no-one cares...
    }

    bool ThreeAxisControlSet::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit ThreeAxisControlSet and base RemoteControlSet sources
        bool keepHosting =
            RemoteControlSet::Host( visitor ) &&
            visitor.Visit( _surgeInput ) &&
            visitor.Visit( _swayInput ) &&
            visitor.Visit( _yawInput ) &&
            visitor.Visit( _threeAxisGainOverride ) &&
            ( _pthreeAxisButtonInputs == nullptr ||
                ( visitor.Visit( _pthreeAxisButtonInputs->HoldInput ) &&
                  visitor.Visit( _pthreeAxisButtonInputs->GainDecrementInput ) &&
                  visitor.Visit( _pthreeAxisButtonInputs->GainIncrementInput ) &&
                  visitor.Visit( _pthreeAxisButtonInputs->VirtualAnchorInput ) &&
                  visitor.Visit( _pthreeAxisButtonInputs->StationKeepingInput ) )
            );
        return keepHosting;
    }


    void ThreeAxisControlSet::UpdateSourceExpiryTimes( bool inControl )
    {
        uint16_t newOvertime;
        uint16_t newTimeout = CalculateSourceExpiryTimes( inControl, newOvertime );

        RemoteControlSet::SetSourceExpiryTimes( newTimeout, newOvertime );

        _controlInputGroupData.SetTimeout( newTimeout );
        _controlInputGroupData.Overtime = newOvertime;
    }

    void ThreeAxisControlSet::SetParentOperatingPosition( OperatingPosition& parent )
    {
        _pparent = &( parent );
        _index = parent.ThreeAxisControlSetCount();
        parent.AddThreeAxisControlSet( *this );
        // Make sure we're only adding it ONCE...
        if ( _globalIndex == UINT8_MAX )
        {
            _globalIndex = parent.ParentControlStation()->ParentArea()->ParentSystem()->ThreeAxisControlSets().Count();
            parent.ParentControlStation()->ParentArea()->ParentSystem()->ThreeAxisControlSets().Add( *this );
        }
    }

    // Source Updaters - Update Sources by processing incoming messages

    void ThreeAxisControlSet::UpdateThreeAxisButtonInputs( const RemoteButtonInput& message,
                                                           AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().ThreeAxisControlSet()
                                                        : nullptr;
        if ( (psourceOwner != nullptr) && (psourceOwner->_pthreeAxisButtonInputs != nullptr) )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;
            bool reachedTheEnd = false;

            // This button message binds functions to a dynamic location in an array rather than to a fixed field.
            // So go through and see what we've got...
            // PENDING: These sources are expected to be moved to AdvancedControlInterface.
            // PENDING: Implement Bound Button function notification (Advanced Controls)
            for ( uint_fast8_t i = 0; i < NUM_ELEMS( message.BoundFunction ) && !reachedTheEnd; i++ )
            {
                switch ( message.BoundFunction[i] )
                {
                case BoundButtonFunction::NoFunction:
                    // We're at the end of the list - there are no more bound buttons in this message
                    reachedTheEnd = true;
                    break;
                case BoundButtonFunction::VirtualAnchor:
                    psourceOwner->_pthreeAxisButtonInputs->VirtualAnchorInput.Update( message.BoundButton[i], sourceNetwork, eventFlags );
                    break;
                case BoundButtonFunction::StationKeeping:
                    psourceOwner->_pthreeAxisButtonInputs->StationKeepingInput.Update( message.BoundButton[i], sourceNetwork, eventFlags );
                    break;
                default:
                    // We don't support this button function from Three-Axis Controllers
                    break;
                }
            }
            // Now do the fixed buttons (IF applicable...)
            if ( psourceNode->Type() != AVX3Types::AppType::XCIUControlInterfaceNode )
            {
                psourceOwner->_pthreeAxisButtonInputs->HoldInput.Update(
                                message.FixedButton[static_cast<uint_fast8_t>(MBUConsoleButtonIndex::Hold)], sourceNetwork, eventFlags );
                psourceOwner->_pthreeAxisButtonInputs->GainDecrementInput.Update(
                                message.FixedButton[static_cast<uint_fast8_t>(MBUConsoleButtonIndex::GainDecrement)], sourceNetwork, eventFlags );
                psourceOwner->_pthreeAxisButtonInputs->GainIncrementInput.Update(
                                message.FixedButton[static_cast<uint_fast8_t>(MBUConsoleButtonIndex::GainIncrement)], sourceNetwork, eventFlags );
            }
            else
            {
                psourceOwner->_pthreeAxisButtonInputs->HoldInput.Update( HJTypes::ButtonState::IsNotFitted, sourceNetwork, eventFlags );
                psourceOwner->_pthreeAxisButtonInputs->GainDecrementInput.Update( HJTypes::ButtonState::IsNotFitted, sourceNetwork, eventFlags );
                psourceOwner->_pthreeAxisButtonInputs->GainIncrementInput.Update( HJTypes::ButtonState::IsNotFitted, sourceNetwork, eventFlags );
            }

            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<ThreeAxisControlSet>( ThreeAxisButtonInputsUpdated, *psourceOwner, eventFlags );
        }
    }

    void ThreeAxisControlSet::UpdateControlInputSources( const ControlInput& message,
                                                         AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().ThreeAxisControlSet()
                                                        : nullptr;
        // NOTE that anything that uses the Common AVX3::AxisMonitor sends 'ControlSetType::None' (as it is Common code)
        // For these, we rely on the BaseUnit binding above as our filter...
        if ( ( psourceOwner != nullptr ) &&
             ( ( message.ControlType == HJTypes::ControlSetType::ThreeAxis ) || ( message.ControlType == HJTypes::ControlSetType::None ) ) )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents inputEvents;
            SourceEvents takeControlEvents;

            psourceOwner->_surgeInput.Update( message.Position[Enum::Value( HJTypes::ThreeAxisInput::Surge )], sourceNetwork, inputEvents  );
            psourceOwner->_swayInput.Update( message.Position[Enum::Value( HJTypes::ThreeAxisInput::Sway )], sourceNetwork, inputEvents );
            psourceOwner->_yawInput.Update( message.Position[Enum::Value( HJTypes::ThreeAxisInput::Yaw )], sourceNetwork, inputEvents );
            psourceOwner->_takeControlInput.Update( message.TakeControl, sourceNetwork, takeControlEvents );

            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<RemoteControlSet>( TakeControlInputUpdated, *psourceOwner, takeControlEvents );
            PullUpdatedTriggerIfRelevant<ThreeAxisControlSet>( ThreeAxisControlInputsUpdated, *psourceOwner, inputEvents );
        }
    }

    void ThreeAxisControlSet::UpdateStationOverrides( const StationOverrides& message,
                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().ThreeAxisControlSet()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_threeAxisGainOverride.Update( message.ThreeAxisGainOverride, sourceNetwork, eventFlags );

            // NOTE that there is no Trigger for updates to this - no-one cares...
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
