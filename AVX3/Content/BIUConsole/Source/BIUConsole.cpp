/// BIUConsole-specific HMI
///

// Includes
#include "BIUConsole.h"
#include "StatusLamp.h"
#include "BIUConsoleIndicatorMap.h"
#include "IlluminationManager.h"
#include "BackupAvailabilityLamp.h"
#include "GearboxLamp.h"
#include "PropulsionLineLamp.h"
#include "BackupJetAxesLamp.h"
#include "BIUConsoleButtonMonitor.h"
#include "FaultMonitor.h"
#include "BIUmainPowerMonitor.h"
#include "OperatingConditionManager.h"
#include "PWMFlusher.h"
#include "BIUConsoleParameters.h"
#include "CANTerminator.h"
#include "TerminatorSetupManager.h"

#include "Generated/HWMap.h"

#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "AVX3Calibration/BIUmainCalibration.h"
#include "AVX3Population/BIUmainPopulation.h"

#include "HJHAL/HAL.h"
#include "HJIdentity/NodeIdentity.h"

#include "HamRTime/Diagnostics/Trace.h"

#include "AVX3Types/Types.h"

#include "HJIdentity/NodeIdentity.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Types;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;


namespace AVX3
{
    // Local data

    // ADC Inputs
    ADCInput BIUConsole::_adcInputs[BIUConsoleInputMap::ADCInputCount];

    // Button Inputs
    HamJet::RTE::Collections::ReferenceVector<Button, BIUConsoleInputMap::ButtonCount> BIUConsole::_buttons;

    // Class Implementation
    BIUConsole::BIUConsole() :
        FollowerNode( Group::Backup,
                      BIUConsoleNodeRecord::Version, false )
    {
        // -----------------------------------------------------------------------------
        // Initialise the Terminator
        CANTerminator::Init( HWMap::OutputPin::OutputTERM_EN );

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        BIUmainCalibration::Init();
        BIUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ BIUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        BIUmainPowerMonitor::Init();

        // Initialise Input Map
        BIUConsoleInputMap::Init();

        // -----------------------------------------------------------------------------
        // Initialise Indicators
        BIUConsoleIndicatorMap::Init();

        // Status Lamp Indicators
        StatusLamp::Init( HWMap::OutputLED_GREEN, HWMap::OutputLED_RED );

        // Backup Availability Lamp Indicators
        static PWMIndicator onOffAvailableIndicator = PWMIndicator(BIUConsoleIndicatorMap::OnOffAvailableMap().pPWMChannels,
                                                                   BIUConsoleIndicatorMap::OnOffAvailableMap().PWMChannelCount,
                                                                   BIUConsoleIndicatorMap::OnOffAvailableMap().pCalibratedLevelsMax,
                                                                   BIUConsoleIndicatorMap::OnOffAvailableMap().pCalibratedLevelsMin);
        static PWMIndicator rpmPlusAvailableIndicator = PWMIndicator(BIUConsoleIndicatorMap::RPMPlusAvailableMap().pPWMChannels,
                                                                     BIUConsoleIndicatorMap::RPMPlusAvailableMap().PWMChannelCount,
                                                                     BIUConsoleIndicatorMap::RPMPlusAvailableMap().pCalibratedLevelsMax,
                                                                     BIUConsoleIndicatorMap::RPMPlusAvailableMap().pCalibratedLevelsMin);
        static PWMIndicator rpmMinusAvailableIndicator = PWMIndicator(BIUConsoleIndicatorMap::RPMMinusAvailableMap().pPWMChannels,
                                                                      BIUConsoleIndicatorMap::RPMMinusAvailableMap().PWMChannelCount,
                                                                      BIUConsoleIndicatorMap::RPMMinusAvailableMap().pCalibratedLevelsMax,
                                                                      BIUConsoleIndicatorMap::RPMMinusAvailableMap().pCalibratedLevelsMin);
        static PWMIndicator steeringLeftAvailableIndicator = PWMIndicator(BIUConsoleIndicatorMap::SteeringLeftAvailableMap().pPWMChannels,
                                                                          BIUConsoleIndicatorMap::SteeringLeftAvailableMap().PWMChannelCount,
                                                                          BIUConsoleIndicatorMap::SteeringLeftAvailableMap().pCalibratedLevelsMax,
                                                                          BIUConsoleIndicatorMap::SteeringLeftAvailableMap().pCalibratedLevelsMin);
        static PWMIndicator steeringRightAvailableIndicator = PWMIndicator(BIUConsoleIndicatorMap::SteeringRightAvailableMap().pPWMChannels,
                                                                           BIUConsoleIndicatorMap::SteeringRightAvailableMap().PWMChannelCount,
                                                                           BIUConsoleIndicatorMap::SteeringRightAvailableMap().pCalibratedLevelsMax,
                                                                           BIUConsoleIndicatorMap::SteeringRightAvailableMap().pCalibratedLevelsMin);
        static PWMIndicator bucketTopAvailableIndicator = PWMIndicator(BIUConsoleIndicatorMap::BucketTopAvailableMap().pPWMChannels,
                                                                       BIUConsoleIndicatorMap::BucketTopAvailableMap().PWMChannelCount,
                                                                       BIUConsoleIndicatorMap::BucketTopAvailableMap().pCalibratedLevelsMax,
                                                                       BIUConsoleIndicatorMap::BucketTopAvailableMap().pCalibratedLevelsMin);
        static PWMIndicator bucketBottomAvailableIndicator = PWMIndicator(BIUConsoleIndicatorMap::BucketBottomAvailableMap().pPWMChannels,
                                                                          BIUConsoleIndicatorMap::BucketBottomAvailableMap().PWMChannelCount,
                                                                          BIUConsoleIndicatorMap::BucketBottomAvailableMap().pCalibratedLevelsMax,
                                                                          BIUConsoleIndicatorMap::BucketBottomAvailableMap().pCalibratedLevelsMin);

        BackupAvailabilityLamp::Init( onOffAvailableIndicator,
                                      rpmPlusAvailableIndicator,
                                      rpmMinusAvailableIndicator,
                                      steeringLeftAvailableIndicator,
                                      steeringRightAvailableIndicator,
                                      bucketTopAvailableIndicator,
                                      bucketBottomAvailableIndicator);

        // Gearbox Lamp Indicators
        static PWMIndicator gearboxDriveIndicator = PWMIndicator(BIUConsoleIndicatorMap::GearboxDriveMap().pPWMChannels,
                                                                 BIUConsoleIndicatorMap::GearboxDriveMap().PWMChannelCount,
                                                                 BIUConsoleIndicatorMap::GearboxDriveMap().CalibratedLevelMax,
                                                                 BIUConsoleIndicatorMap::GearboxDriveMap().CalibratedLevelMin);
        static PWMIndicator gearboxNeutralIndicator = PWMIndicator(BIUConsoleIndicatorMap::GearboxNeutralMap().pPWMChannels,
                                                                   BIUConsoleIndicatorMap::GearboxNeutralMap().PWMChannelCount,
                                                                   BIUConsoleIndicatorMap::GearboxNeutralMap().CalibratedLevelMax,
                                                                   BIUConsoleIndicatorMap::GearboxNeutralMap().CalibratedLevelMin);
        static PWMIndicator gearboxBackflushIndicator = PWMIndicator(BIUConsoleIndicatorMap::GearboxBackflushMap().pPWMChannels,
                                                                     BIUConsoleIndicatorMap::GearboxBackflushMap().PWMChannelCount,
                                                                     BIUConsoleIndicatorMap::GearboxBackflushMap().CalibratedLevelMax,
                                                                     BIUConsoleIndicatorMap::GearboxBackflushMap().CalibratedLevelMin);
        static PWMIndicator gearboxInputAvailableIndicator = PWMIndicator(BIUConsoleIndicatorMap::GearboxInputAvailableMap().pPWMChannels,
                                                                          BIUConsoleIndicatorMap::GearboxInputAvailableMap().PWMChannelCount,
                                                                          BIUConsoleIndicatorMap::GearboxInputAvailableMap().pCalibratedLevelsMax,
                                                                          BIUConsoleIndicatorMap::GearboxInputAvailableMap().pCalibratedLevelsMin);

        GearboxLamp::Init( gearboxDriveIndicator,
                           gearboxNeutralIndicator,
                           gearboxBackflushIndicator,
                           &gearboxInputAvailableIndicator );

        // Jet Axes Lamp Indicators
        static TrackbarIndicator steeringLeftTrackbar = TrackbarIndicator(BIUConsoleIndicatorMap::SteeringLeftTrackbarMap().pPWMChannels,
                                                                          BIUConsoleIndicatorMap::SteeringLeftTrackbarMap().PWMChannelCount,
                                                                          BIUConsoleIndicatorMap::SteeringLeftTrackbarMap().CalibratedLevelMax,
                                                                          BIUConsoleIndicatorMap::SteeringLeftTrackbarMap().CalibratedLevelMin);
        static TrackbarIndicator steeringRightTrackbar = TrackbarIndicator(BIUConsoleIndicatorMap::SteeringRightTrackbarMap().pPWMChannels,
                                                                           BIUConsoleIndicatorMap::SteeringRightTrackbarMap().PWMChannelCount,
                                                                           BIUConsoleIndicatorMap::SteeringRightTrackbarMap().CalibratedLevelMax,
                                                                           BIUConsoleIndicatorMap::SteeringRightTrackbarMap().CalibratedLevelMin);
        static TrackbarIndicator bucketTopTrackbar = TrackbarIndicator(BIUConsoleIndicatorMap::BucketTopTrackbarMap().pPWMChannels,
                                                                       BIUConsoleIndicatorMap::BucketTopTrackbarMap().PWMChannelCount,
                                                                       BIUConsoleIndicatorMap::BucketTopTrackbarMap().CalibratedLevelMax,
                                                                       BIUConsoleIndicatorMap::BucketTopTrackbarMap().CalibratedLevelMin);
        static TrackbarIndicator bucketBottomTrackbar = TrackbarIndicator(BIUConsoleIndicatorMap::BucketBottomTrackbarMap().pPWMChannels,
                                                                          BIUConsoleIndicatorMap::BucketBottomTrackbarMap().PWMChannelCount,
                                                                          BIUConsoleIndicatorMap::BucketBottomTrackbarMap().CalibratedLevelMax,
                                                                          BIUConsoleIndicatorMap::BucketBottomTrackbarMap().CalibratedLevelMin);
        static PWMIndicator trackbarCenter = PWMIndicator(BIUConsoleIndicatorMap::TrackbarCenterMap().pPWMChannels,
                                                          BIUConsoleIndicatorMap::TrackbarCenterMap().PWMChannelCount,
                                                          BIUConsoleIndicatorMap::TrackbarCenterMap().CalibratedLevelMax,
                                                          BIUConsoleIndicatorMap::TrackbarCenterMap().CalibratedLevelMin);

        BackupJetAxesLamp::Init( steeringLeftTrackbar,
                                 steeringRightTrackbar,
                                 bucketTopTrackbar,
                                 bucketBottomTrackbar,
                                 trackbarCenter );

        // PropulsionLine Lamp Indicators
        static PWMIndicator requestingBackupIndicator = PWMIndicator(BIUConsoleIndicatorMap::RequestingBackupMap().pPWMChannels,
                                                                     BIUConsoleIndicatorMap::RequestingBackupMap().PWMChannelCount,
                                                                     BIUConsoleIndicatorMap::RequestingBackupMap().pCalibratedLevelsMax,
                                                                     BIUConsoleIndicatorMap::RequestingBackupMap().pCalibratedLevelsMin);
        static PWMIndicator faultIndicator = PWMIndicator(BIUConsoleIndicatorMap::FaultMap().pPWMChannels,
                                                          BIUConsoleIndicatorMap::FaultMap().PWMChannelCount,
                                                          BIUConsoleIndicatorMap::FaultMap().pCalibratedLevelsMax,
                                                          BIUConsoleIndicatorMap::FaultMap().pCalibratedLevelsMin);
        static PWMIndicator inLocalIndicator = PWMIndicator(BIUConsoleIndicatorMap::InLocalMap().pPWMChannels,
                                                            BIUConsoleIndicatorMap::InLocalMap().PWMChannelCount,
                                                            BIUConsoleIndicatorMap::InLocalMap().pCalibratedLevelsMax,
                                                            BIUConsoleIndicatorMap::InLocalMap().pCalibratedLevelsMin);

        PropulsionLineLamp::Init( requestingBackupIndicator,
                                  faultIndicator,
                                  inLocalIndicator );

        IlluminationManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise Buttons
        static HamJet::RTE::Patterns::Function<HamJet::Types::HJTypes::Discrete> buttonPowerIsOK( BIUmainPowerMonitor::PowerButtonsOK );

        for (uint8_t i = 0; i < BIUConsoleInputMap::ButtonCount; i++)
        {
            ADCButtonMapping &map = BIUConsoleInputMap::ButtonMap[i];
            if ( map.Channel != HamJet::Drivers::HWMap::ChannelNone )
            {
                _adcInputs[i] = ADCInput( map.Channel, (HJTypes::Voltage)BIUmainCalibration::InternalADCVREF,
                                          map.PressedThreshold, map.NotPressedThreshold);
                _buttons.Add( *( new InputButton( map.Function, _adcInputs[i], &buttonPowerIsOK ) ) );
            }
        }

        BIUConsoleButtonMonitor::Init( _buttons );

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise PWMFlusher
        // The BIUConsole has no Mux'ed PWM outputs so it should ALWAYS flush them
        PWMFlusher::Init( nullptr );

        TerminatorSetupManager::Init();
    }

    void BIUConsole::HandleNewParametersLoaded()
    {
        // -----------------------------------------------------------------------------
        // Set up CAN Termination
        CANTerminator::Set( BIUConsoleParameters::CANTermination() );

        // -----------------------------------------------------------------------------
        // Set up inversion
        JetAxesLamp::SetReverseIsInverted( BIUConsoleParameters::ReverseInputAndFeedbackAreInverted() );
        BIUConsoleButtonMonitor::SetReverseIsInverted( BIUConsoleParameters::ReverseInputAndFeedbackAreInverted() );
    }

    bool BIUConsole::CheckNodeRecordContent()
    {
        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // No further checks!
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 BIUConsole::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void BIUConsole::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        BIUConsoleParameters::Init();

        // ONLY use this to ENABLE Indication if we don't have a Node Record!
        // If we DO have one, we want to leave the "Didn't see a Trusted Leader" Timer running...
        if ( !NodeRecordExists() )
        {
            Indicator::EnableIndication( true );
        }
    }

    BIUConsoleNodeRecord::BindingSection& BIUConsole::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<BIUConsoleNodeRecord, BIUConsoleNodeRecord::BindingSection>();
    }

    BIUConsoleNodeRecord::ConfigurationSection& BIUConsole::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<BIUConsoleNodeRecord, BIUConsoleNodeRecord::ConfigurationSection>();
    }

    BIUConsoleNodeRecord::ContextSection& BIUConsole::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<BIUConsoleNodeRecord, BIUConsoleNodeRecord::ContextSection>();
    }


    void BIUConsole::HandleBackupAvailabilityIndicationMessage( HamJet::Protocols::AVX3Protocol::BackupAvailabilityIndication& message,
                                                                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                HamJet::Protocols::ISO11783Protocol::Address sourceAddress )
    {
        SystemModels::AVX3::Node* pnode = NodeTracker::FindTrusted( sourceAddress, sourceNetwork );
        auto* pbackupNode = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::PropulsionControlUnit::PCUBackupControlNode>( pnode );

        if ( pbackupNode != nullptr )
        {
            // Only enable/disable Indication if we trust the PCUBackup Node
            // Do this BEFORE the Illumination Level so that it gets actioned immediately...
            Indicator::EnableIndication( message.BackupIndicationIsEnabled );

            // Ignore Operating Condition - Area Illumination may be updated at any time.
            // We can only get this far if we got updated by a Trusted Leader of the Backup System - and that's plenty good enough!
            // All we care about is that we trust the Backup Node that sent us this (checked above); and that we have a valid Node
            // Record (and therefore an Area and ControlStation).
            if ( NodeRecordExists() )
            {
                if ( ( message.Area == BIUConsole::Context().Local.AreaIndex ) &&
                     ( message.ControlStation == BIUConsole::Context().Local.ControlStationIndex ) )
                {
                    // Set the Illumination Level for all Indicators from this message.
                    // This illumination is actually for the whole Area, but we condition it on the ControlStation too
                    // as we expect our own personal message anyway.
                    IlluminationManager::SetLevel( message.IlluminationLevel );
                }
            }
        }
    }

}

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return (static_cast<HamJet::Types::HJTypes::NodeNumber>(bNotA ? 1 : 0));
    }
    return HamJet::Types::HJTypes::NodeNumber::Invalid;
}
