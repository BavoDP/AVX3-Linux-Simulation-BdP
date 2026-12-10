/// A "Targeted" Control Set in the System Model.
/// Implements a specific type of Remote Control Set - and is therefore linked to an Operating Position.
/// Owns individual Sources for Steering / Reverse / Throttle inputs for each individual Propulsion-Line; and is bound to a XCIU.
///
/// NOTE that only the first added ( '0'th ) Item controls the Take Control Button.
/// This is to avoid any synchronisation problems when handling button states in multiple messages.
///

// Includes
#include "AVX3SystemModel/Layout/Area/TargetedControlSet.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    TargetedControlSetInputs::TargetedControlSetInputs( AVX3PotentialSourceData& commonData, HJTypes::PropulsionLineLocation target ) :
        Target( target ),
        Steering( AVX3Types::DiagnosticCode::SteeringInput, commonData ),
        Reverse( AVX3Types::DiagnosticCode::ReverseInput, commonData ),
        Throttle( AVX3Types::DiagnosticCode::ThrottleInput, commonData )
    { }


    TargetedControlSet::TargetedControlSet() :
        _inputGroupData{},
        _inputs()
    { }

    void TargetedControlSet::Tick()
    {
        // Tick base class RemoteControlSet sources
        // This will tick the 'TakeControlInput' source and call its own Trigger
        RemoteControlSet::Tick();

        SourceEvents eventFlags;
        // Tick TargetedControlSet sources
        for ( auto& inputIterator : _inputs )
        {
            inputIterator.Item().Steering.Tick( eventFlags );
            inputIterator.Item().Reverse.Tick( eventFlags );
            inputIterator.Item().Throttle.Tick( eventFlags );

            // Always Tick the PotentialSourceData LAST!
            _inputGroupData[inputIterator.Index()].Tick();
        }
        PullUpdatedTriggerIfRelevant<TargetedControlSet>( TargetedControlInputsUpdated, *this, eventFlags );
    }

    bool TargetedControlSet::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit TargetedControlSet and base RemoteControlSet sources
        bool keepHosting = RemoteControlSet::Host( visitor );
        if ( keepHosting )
        {
            for ( auto& inputIterator : _inputs )
            {
                keepHosting = keepHosting && visitor.Visit( inputIterator.Item().Steering );
                keepHosting = keepHosting && visitor.Visit( inputIterator.Item().Reverse );
                keepHosting = keepHosting && visitor.Visit( inputIterator.Item().Throttle );
                if ( !keepHosting )
                {
                    break;
                }
            }
        }
        return keepHosting;
    }

    Source<HJTypes::SignalBipolar>* TargetedControlSet::SteeringInput( HJTypes::PropulsionLineLocation location )
    {
        if ( auto* pinput = Input( location );
             pinput != nullptr )
        {
            return &(pinput->Steering);
        }
        return nullptr;
    }

    Source<HJTypes::SignalBipolar>* TargetedControlSet::SteeringInput( uint_fast8_t instance )
    {
        auto* pinput = _inputs.ItemIfExists( instance );
        if ( pinput != nullptr )
        {
            return &(pinput->Steering);
        }
        return nullptr;
    }

    Source<HJTypes::SignalBipolar>* TargetedControlSet::ReverseInput( HJTypes::PropulsionLineLocation location )
    {
        if ( auto* pinput = Input( location );
             pinput != nullptr )
        {
            return &(pinput->Reverse);
        }
        return nullptr;
    }

    Source<HJTypes::SignalBipolar>* TargetedControlSet::ThrottleInput( HJTypes::PropulsionLineLocation location )
    {
        if ( auto* pinput = Input( location );
             pinput != nullptr )
        {
            return &(pinput->Throttle);
        }
        return nullptr;
    }

    TargetedControlSetInputs* TargetedControlSet::Input( HJTypes::PropulsionLineLocation location )
    {
        if ( !IsValid( location ) )
        {
            return nullptr;
        }
        for ( auto& inputIterator : _inputs )
        {
            if ( inputIterator.Item().Target == location )
            {
                return &inputIterator.Item();
            }
        }
        return nullptr;
    }

    void TargetedControlSet::AddTargetedControlInputs( HamJet::RTE::Memory::Heap& sourceHeap,
                                                       HJTypes::PropulsionLineLocation target )
    {
        auto* psetOfInputs = new( sourceHeap ) TargetedControlSetInputs( _inputGroupData[_inputs.Count()], target );
        if ( psetOfInputs != nullptr )
        {
            _inputs.Add( *psetOfInputs );
        }
    }


    void TargetedControlSet::UpdateSourceExpiryTimes( bool inControl )
    {
        uint16_t newOvertime;
        uint16_t newTimeout = CalculateSourceExpiryTimes( inControl, newOvertime );

        RemoteControlSet::SetSourceExpiryTimes( newTimeout, newOvertime );

        for ( auto& inputIterator : _inputs )
        {
            auto& thisOne = inputIterator.Item();
            thisOne.Steering.SetTimeout( newTimeout );
            thisOne.Steering.SetOvertime( newOvertime );
            thisOne.Reverse.SetTimeout( newTimeout );
            thisOne.Reverse.SetOvertime( newOvertime );
            thisOne.Throttle.SetTimeout( newTimeout );
            thisOne.Throttle.SetOvertime( newOvertime );
        }
    }

    void TargetedControlSet::SetParentOperatingPosition( OperatingPosition& parent )
    {
        _pparent = &( parent );
        _index = parent.TargetedControlSetCount();
        parent.AddTargetedControlSet( *this );
        // Make sure we're only adding it ONCE...
        if ( _globalIndex == UINT8_MAX )
        {
            _globalIndex = parent.ParentControlStation()->ParentArea()->ParentSystem()->TargetedControlSets().Count();
            parent.ParentControlStation()->ParentArea()->ParentSystem()->TargetedControlSets().Add( *this );
        }
    }


    // Source Updaters - Update Sources by processing incoming messages

    void TargetedControlSet::UpdateControlInputSources( const ControlInput& message, AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().TargetedControlSet()
                                                        : nullptr;
        if ( ( psourceOwner != nullptr ) && ( message.ControlType == HJTypes::ControlSetType::Targeted ) )
        {
            for ( auto& inputIterator : psourceOwner->_inputs )
            {
                if ( inputIterator.Item().Target == message.Target )
                {
                    // This is the droid we're looking for...
                    SourceEvents inputEvents;

                    inputIterator.Item().Steering.Update( message.Position[0], sourceNetwork, inputEvents );
                    inputIterator.Item().Reverse.Update( message.Position[1], sourceNetwork, inputEvents );
                    inputIterator.Item().Throttle.Update( message.Position[2], sourceNetwork, inputEvents );

                    // NOTE that only the first added ( '0'th ) Item controls the Take Control Button.
                    // This is to avoid any synchronisation problems when handling button states in multiple messages.
                    if ( inputIterator.Index() == 0 )
                    {
                        SourceEvents takeControlEvents;
                        psourceOwner->_takeControlInput.Update( message.TakeControl, sourceNetwork, takeControlEvents );
                        PullUpdatedTriggerIfRelevant<RemoteControlSet>( TakeControlInputUpdated, *psourceOwner, takeControlEvents );
                    }

                    PullUpdatedTriggerIfRelevant<TargetedControlSet>( TargetedControlInputsUpdated, *psourceOwner, inputEvents );
                    break;
                }
            }
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
