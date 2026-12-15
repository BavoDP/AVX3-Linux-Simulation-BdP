/// A Standard Control Set in the System Model.
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating
/// Position.
/// Owns a Source for Steering input; and is bound to a HWU/HJU/HTU/SJU/etc.
/// Also owns 2 Dual-Inputs for Reverse and Throttle input (which may come from a "Combined"
/// Dual-Input) and provides access to these Sources as if they were part of this class.
///

//Includes
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    StandardControlSet::StandardControlSet() :
        _steeringInput( DiagnosticCode::SteeringInput )
    { }

    void StandardControlSet::Tick()
    {
        // Tick base class RemoteControlSet sources
        // This will tick the 'TakeControlInput' source and call its own Trigger
        RemoteControlSet::Tick();

        // Tick StandardControlSet sources
        {
            SourceEvents eventFlags;
            _steeringInput.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<StandardControlSet>( StandardControlSteeringInputUpdated, *this, eventFlags );
        }
        // Tick the DualInput sources, and call the Triggers for them too
        {
            for ( uint_fast8_t i = 0; i < _MaxDualLeversInControlSet; i++ )
            {
                // Be careful to not double tick shared Levers!
                DualInput* pdlu = GetDualInput( i );
                if ( pdlu != nullptr &&
                     &pdlu->PrimaryParent() == this )
                {
                    SourceEvents eventFlags;
                    pdlu->Tick( eventFlags );
                    PullUpdatedTriggerIfRelevant<DualInput>( StandardControlDualInputUpdated, *pdlu, eventFlags );
                }
            }
        }
    }

    bool StandardControlSet::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit StandardControlSet and base RemoteControlSet sources
        bool keepHosting =
            RemoteControlSet::Host( visitor ) &&
            visitor.Visit( _steeringInput );

        if ( keepHosting )
        {
            for ( uint_fast8_t i = 0; ( i < _MaxDualLeversInControlSet && keepHosting ); i++ )
            {
                DualInput* pdlu = GetDualInput( i );
                keepHosting = keepHosting && ( pdlu == nullptr || pdlu->Host( visitor ) );
            }
        }

        return keepHosting;
    }

    InputTargetedSignalBipolarSource* StandardControlSet::Input( HamJet::Types::HJTypes::InputTarget target,
                                                                 HamJet::Types::HJTypes::ControlSurface surface )
    {
        // iterate to each DualInput to determine which of the DualInput has the ControlSurface.
        for ( auto* pdualInput : _pdualInput )
        {
            if ( pdualInput != nullptr )
            {
                // iterate over number of targeted inputs
                for ( uint_fast8_t i = 0; i < DualInput::MaxInputs; i++ )
                {
                    InputTargetedSignalBipolarSource* psource = pdualInput->Input( i );
                    if ( psource != nullptr && ( pdualInput->InputSurface( i ) == surface ) )
                    {
                        if ( ( psource->Target() == HamJet::Types::HJTypes::InputTarget::All ) ||
                             ( psource->Target() == target ) )
                        {
                            return psource;
                        }
                    }
                }
            }
        }
        return nullptr;
    }

    bool StandardControlSet::HasDualInputs() const
    {
        // if the first element is valid, then it should have dual inputs
        return _pdualInput[0] != nullptr;
    }

    bool StandardControlSet::ReverseAndThrottleInputsAreCombined() const
    {
        return ( GetDualInput( DualInput::UnitConfiguration::Combined ) != nullptr );
    }

    DualInput* StandardControlSet::GetDualInput( DualInput::UnitConfiguration type ) const
    {
        for ( auto* pdualInput : _pdualInput )
        {
            if ( pdualInput != nullptr && pdualInput->Configuration() == type )
            {
                return pdualInput;
            }
        }
        return nullptr;
    }

    DualInput* StandardControlSet::GetDualInput( DualInput::UnitConfiguration type, HamJet::Types::AVX3Types::DesignReference reference ) const
    {
        for ( auto* pdualInput : _pdualInput )
        {
            if ( pdualInput != nullptr && pdualInput->Configuration() == type && pdualInput->ProviderReference() == reference )
            {
                return pdualInput;
            }
        }
        return nullptr;
    }

    DualInput* StandardControlSet::GetDualInput( uint32_t instance ) const
    {
        return ( instance < _MaxDualLeversInControlSet ? _pdualInput[instance] : nullptr );
    }

    void StandardControlSet::AddDualInput( HamJet::RTE::Memory::Heap& sourceOwnerHeap,
                                           HamJet::Types::AVX3Types::DesignReference dualInputReference,
                                           HamJet::Types::HJTypes::ControlSurface( &controlSurfaces )[DualInput::MaxInputs],
                                           HamJet::Types::HJTypes::InputTarget( &targets )[DualInput::MaxInputs] )
    {
        // 1. The first step is setting the appropriate UnitConfiguration. This is needed by the
        //      DualInput class constructor.
        auto UnitConfiguration = [ &controlSurfaces ]()
        {
            if ( controlSurfaces[0] != controlSurfaces[1] )
            {
                return DualInput::UnitConfiguration::Mixed;
            }

            switch ( controlSurfaces[0] )
            {
            case HJTypes::ControlSurface::Throttle:
                return DualInput::UnitConfiguration::Throttle;
            case HJTypes::ControlSurface::Reverse:
                return DualInput::UnitConfiguration::Reverse;
            case HJTypes::ControlSurface::Combined:
                return DualInput::UnitConfiguration::Combined;
            default:
                return DualInput::UnitConfiguration::Invalid;
            }
        };

        if ( UnitConfiguration() == DualInput::UnitConfiguration::Invalid )
        {
            return;
        }

        // 2. Create an instance of DualInput
        for ( uint_fast8_t i = 0; i < _MaxDualLeversInControlSet; i++ )
        {
            if ( _pdualInput[i] == nullptr )
            {
                _pdualInput[i] = new( sourceOwnerHeap ) SystemModels::AVX3::DualInput( *this, UnitConfiguration() );

                // 3. set the design reference, targets and surface of the DLU
                if ( _pdualInput[i] != nullptr )
                {
                    _pdualInput[i]->SetProviderReference( dualInputReference );
                    for ( uint_fast8_t j = 0; j < DualInput::MaxInputs; j++ )
                    {
                        _pdualInput[i]->AssignInput( j, targets[j], controlSurfaces[j] );
                    }
                }
                break;
            }
        }
    }

    HJTypes::MixedLeverOrientation StandardControlSet::MixedLeverOrientation() const
    {
        HJTypes::MixedLeverOrientation mixedLeverOrientation = HJTypes::MixedLeverOrientation::NotFitted;

        // Lever orientation is only needed for Mixed DLU (same DLU for throttle and reverse).
        // In most cases, this is determined based on position of control surfaces of one DLU. However for vessel with 2-DLU's it will need the InputTarget information
        // to determine a ThrottleInner/ThrottleOuter lever orientation
        // Valid orientations are defined in MixedLeverOrientation enums.
        if ( _pdualInput[0] != nullptr && _pdualInput[0]->Configuration() == DualInput::UnitConfiguration::Mixed )
        {
            // Will use the _pdualInput[0] to determine the mixed lever orientation. This should work when _pdualInput[1] is used.
            // set the `mixedLeverOrientation` based on its first control Surface. ( left lever )
            mixedLeverOrientation = ( _pdualInput[0]->InputSurface( 0 ) == HJTypes::ControlSurface::Throttle ) ?
                                                                  HJTypes::MixedLeverOrientation::ThrottleLeft :
                                                                  HJTypes::MixedLeverOrientation::ThrottleRight;

            if ( ( _pdualInput[1] != nullptr ) &&
                 ( _pdualInput[0]->InputSurface( 0 ) != _pdualInput[1]->InputSurface( 0 ) ) )
            {
                //Input(0) is always valid. Will only return nullptr when index passed exceeds MaxInputs ( which is 2, zero based )
                _DEBUG_ASSERT_( _pdualInput[0]->Input(0) != nullptr );

                // The vessel have a 2nd DLU with different InputSurface( 0 ). This is either ThrottleOuter or ThrottleInner orientation.
                // Update the `mixedLeverOrientation` based on is existing value and InputTarget. The _pdualInput can have either Stbd or Port in its first index.
                if ( mixedLeverOrientation == HJTypes::MixedLeverOrientation::ThrottleLeft )
                {
                    mixedLeverOrientation = ( _pdualInput[0]->Input(0)->Target() == HJTypes::InputTarget::Port ) ?
                                                                   HJTypes::MixedLeverOrientation::ThrottleOuter :
                                                                   HJTypes::MixedLeverOrientation::ThrottleInner;
                }
                else if ( mixedLeverOrientation == HJTypes::MixedLeverOrientation::ThrottleRight )
                {
                    mixedLeverOrientation = ( _pdualInput[0]->Input(0)->Target() == HJTypes::InputTarget::Port ) ?
                                                                   HJTypes::MixedLeverOrientation::ThrottleInner :
                                                                   HJTypes::MixedLeverOrientation::ThrottleOuter;
                }
                else
                {
                    // should never happen.
                    _DEBUG_ASSERT_( false );
                }
            }
            else
            {
                // This could be a vessel with single mixed lever DLU or
                // This is a case of having both DLUs have the same orientation (i.e both DLU has throttle left/right) or single mixed Lever.
                // Keep the naming the same and let the HMI figure out its display based on number of DLU and orientation.
            }
        }

        return mixedLeverOrientation;
    }

    void StandardControlSet::AddSharedDualInput( DualInput& dualInput )
    {
        for ( uint_fast8_t i = 0; i < _MaxDualLeversInControlSet; i++ )
        {
            if ( _pdualInput[i] == nullptr )
            {
                _pdualInput[i] = &dualInput;
                dualInput.AddSecondaryParent( *this );
                break;
            }
        }
    }

    void StandardControlSet::UpdateSourceExpiryTimes( bool inControl )
    {
        uint16_t newOvertime;
        uint16_t newTimeout = CalculateSourceExpiryTimes( inControl, newOvertime );

        RemoteControlSet::SetSourceExpiryTimes( newTimeout, newOvertime );

        for ( auto* pdualInput : _pdualInput )
        {
            if ( pdualInput != nullptr )
            {
                pdualInput->SetSourceExpiryTimes( newTimeout, newOvertime );
            }
        }

        _steeringInput.SetTimeout( newTimeout );
        _steeringInput.SetOvertime( newOvertime );
    }

    void StandardControlSet::SetParentOperatingPosition( OperatingPosition& parent )
    {
        _pparent = &( parent );
        _index = parent.StandardControlSetCount();
        parent.AddStandardControlSet( *this );
        // Make sure we're only adding it ONCE...
        if ( _globalIndex == UINT8_MAX )
        {
            _globalIndex = parent.ParentControlStation()->ParentArea()->ParentSystem()->StandardControlSets().Count();
            parent.ParentControlStation()->ParentArea()->ParentSystem()->StandardControlSets().Add( *this );
        }
    }

    // Source Updaters - Update Sources by processing incoming messages

    void StandardControlSet::UpdateControlInputSources( const ControlInput& message,
                                                        AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        // NOTE that anything that uses the Common AVX3::AxisMonitor sends 'ControlSetType::None' (as it is Common code)
        // For these, we rely on the BaseUnit binding as our filter...

        if ( ( message.ControlType == HJTypes::ControlSetType::Standard ) || ( message.ControlType == HJTypes::ControlSetType::None ) )
        {
            // Standard Control Set
            if ( auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().StandardControlSet()
                                                                 : nullptr;
                 psourceOwner != nullptr )
            {
                uint_fast8_t steeringInputIndex = 0;
                if ( (psourceNode->BaseUnit().Type() == UnitType::SJU) ||
                     (psourceNode->BaseUnit().Type() == UnitType::XCIU) )
                {
                    // We use Yaw axis from SJU OR XCIU as Steering input.
                    // For the XCIU, it must match a DLU for Reverse and Throttle (which uses the first two Positions)
                    steeringInputIndex = Enum::Value( HJTypes::ThreeAxisInput::Yaw );
                }

                SourceEvents takeControlEvents;
                SourceEvents steeringInputEvents;
                psourceOwner->_steeringInput.Update( message.Position[steeringInputIndex], sourceNetwork, steeringInputEvents );
                psourceOwner->_takeControlInput.Update( message.TakeControl, sourceNetwork, takeControlEvents );

                PullUpdatedTriggerIfRelevant<RemoteControlSet>( TakeControlInputUpdated, *psourceOwner, takeControlEvents );
                PullUpdatedTriggerIfRelevant<StandardControlSet>( StandardControlSteeringInputUpdated, *psourceOwner, steeringInputEvents );
            }
            // Dual Input
            if ( auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().DualInput()
                                                                 : nullptr;
                 psourceOwner != nullptr )
            {
                SourceEvents eventFlags;

                psourceOwner->UpdateControlInputSources( message, sourceNetwork, eventFlags );

                // Unit is DLU OR XCIU and the Throttle, Reverse or Combined input has been updated
                PullUpdatedTriggerIfRelevant<DualInput>( StandardControlDualInputUpdated, *psourceOwner, eventFlags );
            }
        }
        if ( message.ControlType == HJTypes::ControlSetType::Throttle )
        {
            // Throttle Dual Input ONLY
            if ( auto* psystemFunction = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().StandardControlSet()
                                                                    : nullptr;
                 psystemFunction != nullptr )
            {
                if ( auto* pthrottleSourceOwner = psystemFunction->GetDualInput( AVX3::DualInput::UnitConfiguration::Throttle );
                     pthrottleSourceOwner != nullptr )
                {
                    SourceEvents eventFlags;

                    pthrottleSourceOwner->UpdateControlInputSources( message, sourceNetwork, eventFlags );

                    // Unit is XCIU and the Throttle has been updated
                    PullUpdatedTriggerIfRelevant<DualInput>( StandardControlDualInputUpdated, *pthrottleSourceOwner, eventFlags );
                }
            }
        }
    }

    bool StandardControlSet::HasFunctionalThrottleInput( HamJet::Types::HJTypes::InputTarget target )
    {
        auto ThrottleInputInstance = [this]( HamJet::Types::HJTypes::InputTarget t ) -> InputTargetedSignalBipolarSource*
        {
            for ( auto* pdualInput : _pdualInput )
            {
                if ( pdualInput != nullptr )
                {
                    // iterate over number of targeted inputs
                    for ( uint_fast8_t i = 0; i < DualInput::MaxInputs; i++ )
                    {
                        InputTargetedSignalBipolarSource* psource = pdualInput->Input( i );
                        if ( psource != nullptr &&
                             psource->Target() == t &&
                             ( pdualInput->InputSurface( i ) == HamJet::Types::HJTypes::ControlSurface::Combined ||
                               pdualInput->InputSurface( i ) == HamJet::Types::HJTypes::ControlSurface::Throttle ) )
                        {
                            return psource;
                        }
                    }
                }
            }

            return nullptr;
        };

        // looking for a functional Throttle Input in either port or starboard.
        InputTargetedSignalBipolarSource* pthrottleInput = ThrottleInputInstance( target );
        if ( pthrottleInput != nullptr )
        {
            return pthrottleInput->Latched().has_value();
        }
        else if ( target == HJTypes::InputTarget::All )
        {
            // All will be handled correctly above where there is a single lever that targets All PropulsionLines.
            // However when "All" really means "Both" we need to Notify if any are functional:
            InputTargetedSignalBipolarSource* pportThrottleInput = ThrottleInputInstance( HJTypes::InputTarget::Port );
            InputTargetedSignalBipolarSource* pstbdThrottleInput = ThrottleInputInstance( HJTypes::InputTarget::Starboard );
            InputTargetedSignalBipolarSource* pcentreThrottleInput = ThrottleInputInstance( HJTypes::InputTarget::Centre );
            return ( ( ( pportThrottleInput != nullptr ) && ( pportThrottleInput->Latched().has_value() ) ) ||
                     ( ( pstbdThrottleInput != nullptr ) && ( pstbdThrottleInput->Latched().has_value() ) ) ||
                     ( ( pcentreThrottleInput != nullptr ) && ( pcentreThrottleInput->Latched().has_value() ) ) );
        }
        else
        {
            // No Throttle Input for this target
        }

        return false;
    }
}
// namespace HamJet::Models::SystemModels::AVX3
