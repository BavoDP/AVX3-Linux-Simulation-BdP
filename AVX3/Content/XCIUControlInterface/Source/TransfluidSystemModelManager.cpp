/// XCIU Control Interface Transfluid System Model Manager
///
/// Manages the model of the Transfluid Lever-controlled Hybrid System that an XCIUControlInterface has
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"

#include "SystemModelBase/LostFunctionalityVisitor.h"

#include "OperatingConditionManager.h"
#include "XCIUControlInterface.h"
#include "XCIUControlInterfaceParameters.h"

#include "TransfluidSystemModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::Models::System::Transfluid;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;
using namespace HamJet::Protocols::TransfluidProtocol;

using namespace AVX3;


void TransfluidSystemModelManager::Tick()
{
    static_assert( 100 == ModelTickPeriod, "Tick is not at the required Transfluid ModelTickPeriod." );
    if ( Exists() )
    {
        TransfluidSystemModelManager::Instance()._theModel.Tick();
    }
}

void TransfluidSystemModelManager::HandleNewParametersLoaded()
{
    if ( Exists() )
    {
        TransfluidSystemModelManager::Instance().UpdateSystemModel();
    }
}


void TransfluidSystemModelManager::UpdateSystemModel()
{
    if ( ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped ) &&
         ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation ) )
    {
        // We're being asked to update the SystemModel, but we're not Stopped or in Functional-Initialisation.... BAD!
        _DEBUG_ASSERT_( false );
        return;
    }

    // Clear ourselves out
    ClearModel();

    // Build the new Model...
    // PENDING: We always assume that an ExternalHybrid is a Transfluid vessel, and that
    // the XCIU Standard control set represents the Transfluid system. This will need to
    // change for future ExternalHybrid implementations.
    if ( XCIUControlInterface::NodeRecordExists() &&
         XCIUControlInterfaceParameters::PropulsionType() == HJTypes::VesselPropulsionType::ExternalHybrid )
    {
        // Build a new Transfluid System Model
        BuildSystemModel();
    }

    TransfluidSystemModelUpdated();
}

void TransfluidSystemModelManager::ClearModel()
{
    // Clear all of the System Model's Lists
    _theModel.Clear();

    // Reset heap
    _modelItemHeap.Clear();
}

void TransfluidSystemModelManager::BuildSystemModel()
{
    // Build all of the Hybrid Propulsion-Lines (ALWAYS 2 - Port & Starboard) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        for ( HybridPropulsionLine* pitem = BuildHybridPropulsionLine( index );
              pitem != nullptr;
              pitem = BuildHybridPropulsionLine( ++index ) )
        {
            // We got one! Link the Hybrid Propulsion-Line to the System...
            pitem->SetParentSystem( _theModel );
            Trace::WriteLineIf( _Trace, "%s: Add Hybrid PropulsionLine( Index=%u )", __FUNCTION__, index );
        }
    }

    // Build all of the Command Stations (ALWAYS 2 - 1 for Us and 1 for Them)
    {
        uint32_t index = 0;
        for ( CommandStation* pitem = BuildCommandStation( index );
              pitem != nullptr;
              pitem = BuildCommandStation( ++index ) )
        {
            // We got one! Link the Command Station to the System...
            pitem->SetParentSystem( _theModel );
            Trace::WriteLineIf( _Trace, "%s: Add Command Station( Index=%u )", __FUNCTION__, index );
        }
    }
}


HybridPropulsionLine* TransfluidSystemModelManager::BuildHybridPropulsionLine( uint32_t index )
{
    HybridPropulsionLine* pitem = nullptr;
    // We always build 2 - Port & Starboard
    static constexpr HJTypes::PropulsionLineLocation Locations[SystemConstraints::MaximumHybridPropulsionLines] = { HJTypes::PropulsionLineLocation::PortOuter,
                                                                                                                    HJTypes::PropulsionLineLocation::StarboardOuter };
    if ( index < SystemConstraints::MaximumHybridPropulsionLines )
    {
        // Create the thing...
        pitem = new( _modelItemHeap ) HybridPropulsionLine( Locations[index] );
    }
    return pitem;
}

CommandStation* TransfluidSystemModelManager::BuildCommandStation( uint32_t index )
{
    CommandStation* pitem = nullptr;
    // We always build 2 - 1 for Us and 1 for Them
    if ( index < SystemConstraints::MaximumCommandStations )
    {
        // Create the thing...
        TransfluidTypes::NodeID id = ( index == 0 ) ? TransfluidTypes::NodeID::TransfluidStation
                                                    : TransfluidTypes::NodeID::HJStation;
        pitem = new( _modelItemHeap ) CommandStation( id );
    }
    return pitem;
}


bool TransfluidSystemModelManager::LostFunctionality()
{
    if ( OperatingConditionManager::IsOperational() )
    {
        // Using the Visitor pattern as implemented in the System Model
        LostFunctionalityVisitor visitor;

        _theModel.Host( visitor );
        _dysfunctionalSourceID = visitor.LostSourceID();

        return visitor.LostFunctionality();
    }
    return false;
}


void TransfluidSystemModelManager::HandleMessage( const DrivetrainControl& message )
{
    CommandStation::Update( message );
}

void TransfluidSystemModelManager::HandleMessage( const DrivetrainControlRequestTF& message )
{
    CommandStation::Update( message );
}

void TransfluidSystemModelManager::HandleMessage( const DrivetrainControlRequestHJ& message )
{
    CommandStation::Update( message );
}

void TransfluidSystemModelManager::HandleMessage( const ControlFeedbackPort& message )
{
    HybridPropulsionLine::Update( message );
}

void TransfluidSystemModelManager::HandleMessage( const ControlFeedbackStarboard& message )
{
    HybridPropulsionLine::Update( message );
}

void TransfluidSystemModelManager::HandleMessage( const ThrottleAttenuationPort& message )
{
    HybridPropulsionLine::Update( message );
}

void TransfluidSystemModelManager::HandleMessage( const ThrottleAttenuationStarboard& message )
{
    HybridPropulsionLine::Update( message );
}
