/// A static class to control the Illumination of Areas in the Vessel.
///

// Includes
#include "IlluminationController.h"

#include "VesselControlAdjustments.h"

#include "LeadershipManager.h"
#include "OperatingConditionManager.h"
#include "Node.h"
#include "Indicator.h"

#include "AVX3SystemModel/Layout/Area/Area.h"
#include "NMEA2000Protocol/Protocol.h"
#include "NMEA2000Types/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Protocols::AVX3Protocol;


// Local data

RateLimitedSender IlluminationController::_illuminationSender;
RateLimitedSender IlluminationController::_lampTestSender;

const IlluminationLevel IlluminationController::_Mapping[static_cast<uint8_t>(IlluminationStep::Count)] =
{
    // Off
    (IlluminationLevel::BaseT)(0),
    // Minimum: 0.1% (50 micro candelas, 20 for night vision vessels)
    (IlluminationLevel::BaseT)(1),
    // Dark: 7.8% (0.25 candelas)
    (IlluminationLevel::BaseT)(0.078 * (IlluminationLevel::BaseT)IlluminationLevel::Maximum),
    // Dim: 25% (0.8 candelas)
    (IlluminationLevel::BaseT)(0.25 * (IlluminationLevel::BaseT)IlluminationLevel::Maximum),
    // Normal: 50% (1.6 candelas)
    (IlluminationLevel::BaseT)(0.5 * (IlluminationLevel::BaseT)IlluminationLevel::Maximum),
    // Bright: 75% (2.4 candelas)
    (IlluminationLevel::BaseT)(0.75 * (IlluminationLevel::BaseT)IlluminationLevel::Maximum),
    // Maximum: 100% (3.2 candelas)
    (IlluminationLevel::BaseT)(IlluminationLevel::Maximum),
    // Unbalanced: 100% (inconsistent across Units)
    IlluminationLevel::Dazzling,
};

StationLampTest IlluminationController::_lampTests[MaximumConcurrentStationLampTests];


// Class Implementation

void IlluminationController::HandleNodeRecordLoaded()
{
    // ONLY use this to ENABLE Indication if we don't have a Node Record!
    // If we DO have one, we want to leave the "Didn't see a Trusted Leader" Timer running...
    if ( !Node::NodeRecordExists() )
    {
        Indicator::EnableIndication( true );
    }
}

void IlluminationController::Tick()
{
    SendIllumination( false );
    SendLampTestIndication( false );
}


void IlluminationController::HandleIlluminationInputUpdated( UserHMI& userHMI, const SourceEvents& eventFlags )
{
    if ( const auto illuminationInput = userHMI.IlluminationInput().Latched();
         illuminationInput.has_value() )
    {
        // If the source is functional (not expired or invalid), then the call to this function
        // should have come from the SourceManager, and we assume that will only update the sources
        // and pull the trigger when we are Operational.
        _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

        Area* parea = userHMI.ParentArea();

        if ( parea != nullptr )
        {
            uint_fast8_t areaIndex = parea->Index();
            bool changed = false;

            // This will automagically change the correct value WRT Night Vision Mode.
            // And it will also consider 'Illumination Off Is Allowed' (so this class doesn't need to know about Parameters)
            changed = VesselControlAdjustments::IncDecAreaIllumination( areaIndex, illuminationInput.value() );
            SendIllumination( changed );
        }
    }
}

bool IlluminationController::HandleLampTestCommand( const LampTestParameterPairs& fields,
                                                    NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    Trace::WriteLineIf( _Trace, "Lamp Test Command Received" );

    if ( fields.Number() < fields.MaxNumber() )
    {
        Trace::WriteLineIf( _Trace, "Lamp Test denied with IncompleteParameters" );

        // Haven't got everything we need...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        Trace::WriteLineIf( _Trace, "Lamp Test denied with AccessDenied (this VCU is not leading)" );

        // Someone has requested a lamp test, but we're not Leading!
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( fields.Area.GetValue() >= SystemConstraints::MaximumAreas ||
              fields.ControlStation.GetValue() >= SystemConstraints::MaximumControlStations ||
              !IsInRange( fields.Duration.GetValue() ) )
    {
        Trace::WriteLineIf( _Trace, "Lamp Test denied with InvalidParameter" );

        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
    }
    else
    {
        // All good! Do that thang...
        if ( fields.Duration.GetValue() > 0 )
        {
            StationLampTest* plampTest = FindLampTest( fields.Area.GetValue(), fields.ControlStation.GetValue() );

            if ( plampTest == nullptr )
            {
                // No lamp test is currently in progress on this station

                // Find a free slot
                plampTest = FindLampTest( AreaIndex::Values::None, ControlStationIndex::Values::None );
                if ( plampTest == nullptr )
                {
                    // No Lamp test slots available
                    Trace::WriteLineIf( _Trace, "Lamp Test denied with CurrentlyUnavailable" );
                    ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
                }
                else
                {
                    Trace::WriteLineIf( _Trace, "Lamp Test success!" );

                    // Start a lamp test
                    plampTest->AreaIndex = fields.Area.GetValue();
                    plampTest->StationIndex = fields.ControlStation.GetValue();
                    plampTest->TestTimer.Start( Convert::ToInteger<uint32_t>( fields.Duration.GetValue(), 1000uL ) );
                    SendLampTestIndication( true );

                    ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
                }
            }
            else
            {
                // Test is currently running on this station - extend it
                plampTest->TestTimer.Start( Convert::ToInteger<uint32_t>( fields.Duration.GetValue(), 1000uL ) );

                ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
            }
        }
        else
        {
            Trace::WriteLineIf( _Trace, "Lamp Test cancelled!" );

            // Cancel any lamp test currently running on the specified station
            StationLampTest* plampTest = FindLampTest( fields.Area.GetValue(), fields.ControlStation.GetValue() );

            if ( plampTest != nullptr )
            {
                plampTest->Reset();
                SendLampTestIndication( true );
            }
            // else, we must have already expired it ... nothing to do

            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
        }
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

StationLampTest* IlluminationController::FindLampTest( AreaIndex areaIndex, ControlStationIndex stationIndex )
{
    StationLampTest* plampTest = nullptr;

    for ( uint_fast8_t index = 0; index < MaximumConcurrentStationLampTests; ++index )
    {
        if ( _lampTests[index].AreaIndex == areaIndex &&
             _lampTests[index].StationIndex == stationIndex )
        {
            plampTest = &_lampTests[index];
            break;
        }
    }

    return plampTest;
}


void IlluminationController::SendIllumination( bool changed )
{
    // Only send if Actively Leading - ignore Operating Condition - Area Illumination is updated at any time.
    // Receivers will only use this if we are their Trusted Active Leader anyway -and if nobody's listening - who cares???
    if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        AreaIllumination message;
        const bool nightVisionIsOn = VesselControlAdjustments::NightVisionMode() == Discrete::On;

        static_assert( AreaIllumination::LevelsCapacity >= SystemConstraints::MaximumAreas,
                       "Mismatch between AreaIllumination message LevelsCapacity and SystemConstraints::MaximumAreas" );
        for ( uint_fast8_t i = 0; i < SystemConstraints::MaximumAreas; i++ )
        {
            // This will automagically return the correct value WRT Night Vision Mode
            message.Levels[i] = _Mapping[static_cast<uint8_t>( VesselControlAdjustments::AreaIlluminationLevel( i ) )];
        }
        message.VesselIndicationIsEnabled = !nightVisionIsOn;

        if ( _illuminationSender.Send( &message, changed ) )
        {
            // Loopback to ourselves to drink our own Kool-Aid...
            static_assert( HamJet::Comms::Network::NetworkService::LoopbackIsSupported( PGNAreaIllumination,
                                                                                        AreaIllumination::MaxEncodedSize ),
                           "Loopback not supported for Area Illumination!" );
            HamJet::Comms::Network::NetworkService::Loopback( message );
        }
    }
}

void IlluminationController::SendLampTestIndication( bool changed )
{
    // Only send if Active and Operational
    if ( OperatingConditionManager::IsOperational() && LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        LampTestIndication message;

        static_assert( MaximumConcurrentStationLampTests <= LampTestIndication::AreaCapacity,
                       "Mismatch between MaximumConcurrentStationLampTests and LampTestIndication::AreaCapacity" );
        static_assert( MaximumConcurrentStationLampTests <= LampTestIndication::ControlStationCapacity,
                       "Mismatch between MaximumConcurrentStationLampTests and LampTestIndication::ControlStationCapacity" );

        // Fill the PG with the currently running Lamp Tests
        uint_fast8_t pgIndex = 0;
        for ( uint_fast8_t lampTestsIndex = 0; lampTestsIndex < MaximumConcurrentStationLampTests; ++lampTestsIndex )
        {
            if ( _lampTests[lampTestsIndex].TestTimer.IsRunning() )
            {
                if ( _lampTests[lampTestsIndex].TestTimer.IsExpired() )
                {
                    // The test has just expired ...
                    _lampTests[lampTestsIndex].Reset();
                    changed = true;
                }
                else
                {
                    message.Area[pgIndex] = _lampTests[lampTestsIndex].AreaIndex;
                    message.ControlStation[pgIndex] = _lampTests[lampTestsIndex].StationIndex;
                    ++pgIndex;
                }
            }
        }

        bool lampTestsRunning = ( pgIndex != 0 );

        // Pad out the remaining PG fields
        for ( ; pgIndex < LampTestIndication::AreaCapacity; ++pgIndex )
        {
            message.Area[pgIndex] = HamJet::Types::HJTypes::AreaIndex::Values::None;
            message.ControlStation[pgIndex] = HamJet::Types::HJTypes::ControlStationIndex::Values::None;
        }

        // We only send the only send the LampTestIndication PG when Lamp tests are running.
        // When we transition from 1 to 0 tests in progress, we will send a PG with all 'None' values (because
        // changed==true) ... and that's the behaviour we want in order to cease the lamp test on the units in a timely fashion.
        // When no tests are running, any further LampTestIndication messages are not sent.
        if ( changed || lampTestsRunning )
        {
            _lampTestSender.Send( &message, changed );
        }
    }
}
