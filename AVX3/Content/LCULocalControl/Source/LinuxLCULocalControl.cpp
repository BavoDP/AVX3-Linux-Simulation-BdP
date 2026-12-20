/// LCULocalControl-specific HMI
///

// Includes
#include "StatusLamp.h"
#include "Sounder.h"
#include "FaultMonitor.h"
#include "LinuxLCULocalControl.h"
#include "LCUmainPowerMonitor.h"
#include "LCULocalControlButtonMonitor.h"
#include "AVX3Calibration/LCUmainCalibration.h"
#include "AVX3Population/LCUmainPopulation.h"
#include "LCULocalControlParameters.h"
#include "LCULocalControlAdjustmentsBackup.h"
#include "HJIdentity/NodeIdentity.h"
#include "JetAxesLamp.h"
#include "IlluminationManager.h"
#include "PWMFlusher.h"
#include "LocalGearboxLamp.h"
#include "LocalPropulsionLineLamp.h"
#include "LocalNotificationManager.h"
#include "LocalNotificationController.h"
#include "GUI/LocalSystemFaultTrackerConfiguration.h"
#include "SystemFaultTracker.h"
//#include "LocalDisplayManager.h"
#include "ErrorController.h"
#include "Generated/HWMap.h"
// It is at this level that we need to configure the specific Driver for use by the Local Display Manager
//#include "HJHAL/FT810GraphicsDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Types;

namespace AVX3
{

    // Local data

    // ADC Inputs
    ADCInput LCULocalControl::_adcInputs[LCULocalControlInputMap::ADCInputCount];

    // Button Inputs
    HamJet::RTE::Collections::ReferenceVector<Button, LCULocalControlInputMap::ButtonCount> LCULocalControl::_buttons;

    // Class Implementation
    LCULocalControl::LCULocalControl() :
        FollowerNode( AVX3Types::Group::PropulsionLine,
                      LCULocalControlNodeRecord::Version, false )
    {

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        LCUmainCalibration::Init();
        LCUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ LCUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        LCUmainPowerMonitor::Init();

        // -----------------------------------------------------------------------------
       // Initialise Adjustments
        LCULocalControlAdjustmentsBackup::Init();

        // Initialise Input Map
        LCULocalControlInputMap::Init();

        // -----------------------------------------------------------------------------
        // Initialise Indicators
        LCULocalControlIndicatorMap::Init();

        // Status Lamp Indicators
        StatusLamp::Init( HWMap::OutputLED_GREEN, HWMap::OutputLED_RED );

        // Jet Axes Lamp Indicators
        static TrackbarIndicator steeringLeftTrackbar( LCULocalControlIndicatorMap::SteeringLeftTrackbarMap().pPWMChannels,
                                                       LCULocalControlIndicatorMap::SteeringLeftTrackbarMap().PWMChannelCount,
                                                       LCULocalControlIndicatorMap::SteeringLeftTrackbarMap().CalibratedLevelMax,
                                                       LCULocalControlIndicatorMap::SteeringLeftTrackbarMap().CalibratedLevelMin );

        static TrackbarIndicator steeringRightTrackbar( LCULocalControlIndicatorMap::SteeringRightTrackbarMap().pPWMChannels,
                                                        LCULocalControlIndicatorMap::SteeringRightTrackbarMap().PWMChannelCount,
                                                        LCULocalControlIndicatorMap::SteeringRightTrackbarMap().CalibratedLevelMax,
                                                        LCULocalControlIndicatorMap::SteeringRightTrackbarMap().CalibratedLevelMin );

        static TrackbarIndicator bucketTopTrackbar( LCULocalControlIndicatorMap::BucketTopTrackbarMap().pPWMChannels,
                                                    LCULocalControlIndicatorMap::BucketTopTrackbarMap().PWMChannelCount,
                                                    LCULocalControlIndicatorMap::BucketTopTrackbarMap().CalibratedLevelMax,
                                                    LCULocalControlIndicatorMap::BucketTopTrackbarMap().CalibratedLevelMin );

        static TrackbarIndicator bucketBottomTrackbar( LCULocalControlIndicatorMap::BucketBottomTrackbarMap().pPWMChannels,
                                                       LCULocalControlIndicatorMap::BucketBottomTrackbarMap().PWMChannelCount,
                                                       LCULocalControlIndicatorMap::BucketBottomTrackbarMap().CalibratedLevelMax,
                                                       LCULocalControlIndicatorMap::BucketBottomTrackbarMap().CalibratedLevelMin );

        static PWMIndicator trackbarCenter( LCULocalControlIndicatorMap::TrackbarCentreMap().pPWMChannels,
                                            LCULocalControlIndicatorMap::TrackbarCentreMap().PWMChannelCount,
                                            LCULocalControlIndicatorMap::TrackbarCentreMap().CalibratedLevelMax,
                                            LCULocalControlIndicatorMap::TrackbarCentreMap().CalibratedLevelMin );

        // Gearbox Lamp Indicators
        static PWMIndicator gearboxDriveIndicator( LCULocalControlIndicatorMap::GearboxDriveMap().pPWMChannels,
                                                   LCULocalControlIndicatorMap::GearboxDriveMap().PWMChannelCount,
                                                   LCULocalControlIndicatorMap::GearboxDriveMap().CalibratedLevelMax,
                                                   LCULocalControlIndicatorMap::GearboxDriveMap().CalibratedLevelMin );

        static PWMIndicator gearboxNeutralIndicator( LCULocalControlIndicatorMap::GearboxNeutralMap().pPWMChannels,
                                                     LCULocalControlIndicatorMap::GearboxNeutralMap().PWMChannelCount,
                                                     LCULocalControlIndicatorMap::GearboxNeutralMap().CalibratedLevelMax,
                                                     LCULocalControlIndicatorMap::GearboxNeutralMap().CalibratedLevelMin );

        static PWMIndicator gearboxBackflushIndicator( LCULocalControlIndicatorMap::GearboxBackflushMap().pPWMChannels,
                                                       LCULocalControlIndicatorMap::GearboxBackflushMap().PWMChannelCount,
                                                       LCULocalControlIndicatorMap::GearboxBackflushMap().CalibratedLevelMax,
                                                       LCULocalControlIndicatorMap::GearboxBackflushMap().CalibratedLevelMin );

        // Fault map
        static PWMIndicator alarmIndicator( LCULocalControlIndicatorMap::AlarmMap().pPWMChannels,
                                            LCULocalControlIndicatorMap::AlarmMap().PWMChannelCount,
                                            LCULocalControlIndicatorMap::AlarmMap().CalibratedLevelMax,
                                            LCULocalControlIndicatorMap::AlarmMap().CalibratedLevelMin );

        // Local active map
        static PWMIndicator requestingLocalIndicator( LCULocalControlIndicatorMap::LocalActiveMap().pPWMChannels,
                                                      LCULocalControlIndicatorMap::LocalActiveMap().PWMChannelCount,
                                                      LCULocalControlIndicatorMap::LocalActiveMap().CalibratedLevelMax,
                                                      LCULocalControlIndicatorMap::LocalActiveMap().CalibratedLevelMin );

        // Backlight Indicator
        // Backlight is super-always on ( Checked with Systems )
        static PWMIndicator lcdBacklight( LCULocalControlIndicatorMap::LCDBacklightMap().pPWMChannels,
                                          LCULocalControlIndicatorMap::LCDBacklightMap().PWMChannelCount,
                                          LCULocalControlIndicatorMap::LCDBacklightMap().pCalibratedLevelsMax,
                                          LCULocalControlIndicatorMap::LCDBacklightMap().pCalibratedLevelsMin, true );

        JetAxesLamp::Init( steeringLeftTrackbar,
                           steeringRightTrackbar,
                           bucketTopTrackbar,
                           bucketBottomTrackbar,
                           trackbarCenter );

        LocalGearboxLamp::Init( gearboxDriveIndicator,
                                gearboxNeutralIndicator,
                                gearboxBackflushIndicator );

        LocalPropulsionLineLamp::Init( alarmIndicator, requestingLocalIndicator );

        // LCD Initialisation
        // Turn on the Power Supply and the Backlight Enable PERMANENTLY! We never turn these off...
        HAL::WritePin( HWMap::OutputPin::OutputLCD_PWR_E, true, true );
        HAL::WritePin( HWMap::OutputPin::OutputBKLIGHT_E, true, true );
        // Add to IlluminationManager but NOT LampTester (Backlight is always on)
        IlluminationManager::AddIndicator( lcdBacklight );

        IlluminationManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise Sounder Indicator
        // NOTE - No Volume Control for LCU...
        static Sounder sounder( HWMap::OutputPin::OutputBEEP_EN );

        // -----------------------------------------------------------------------------
        // Initialise Buttons
        // PENDING: Is it just the 5V Power Supply for the buttons on the LCU?
        static HamJet::RTE::Patterns::Function<HamJet::Types::HJTypes::Discrete> buttonPowerIsOK( LCUmainPowerMonitor::Power5VOK );

        for ( uint8_t i = 0; i < LCULocalControlInputMap::ButtonCount; i++ )
        {
            ADCButtonMapping &map = LCULocalControlInputMap::ButtonMap[i];
            _adcInputs[i] = ADCInput( map.Channel, (HJTypes::Voltage)LCUmainCalibration::InternalADCVREF,
                                      map.PressedThreshold, map.NotPressedThreshold );

            if ( map.Channel != HWMap::ChannelNone )
            {
                _buttons.Add( *( new InputButton( map.Function, _adcInputs[i], &buttonPowerIsOK ) ) );
            }
        }

        LCULocalControlButtonMonitor::Init( _buttons );

        // -----------------------------------------------------------------------------
        // Initialise Fault Monitor
        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise Notification Controller & Manager
        // Really, for the LCU these could be merged into one controlling-manager, but
        // they have been kept separate to follow the pattern used in the Remote and Backup
        // systems.
        static LocalNotificationController localNotificationController;
        LocalNotificationManager::Init();

        // -----------------------------------------------------------------------------
        // Initialise SystemFaultTracker ( before Display )
        // LatchFaults = ON
        SystemFaultTracker::Init( LocalSystemFaultTrackerConfiguration::FaultyNodeHeap(),
                                  LocalSystemFaultTrackerConfiguration::FaultCountTrackingIsRequired );

        // -----------------------------------------------------------------------------
        // Initialise Local Display Manager
        // Need to configure the FT810 first...
        //FT810GraphicsDriver::FT810ScreenConfiguration config =
        //{
        //    LCUmainPopulation::LCDWidth, LCUmainPopulation::LCDHeight,
        //    LCUmainPopulation::LCDHCycle, LCUmainPopulation::LCDHOffset, LCUmainPopulation::LCDHSync0, LCUmainPopulation::LCDHSync1,
        //    LCUmainPopulation::LCDVCycle, LCUmainPopulation::LCDVOffset, LCUmainPopulation::LCDVSync0, LCUmainPopulation::LCDVSync1,
        //    LCUmainPopulation::LCDRGBSwizzle,
        //    LCUmainPopulation::LCDPixelClockDivider, LCUmainPopulation::LCDPixelClockPolarity,
        //    LCUmainPopulation::LCDBacklightOnDelay
        //};
        //auto* pft810Driver = static_cast<FT810GraphicsDriver*>( HAL::GraphicPort( HWMap::GraphicPort::FT810 ) );
        //pft810Driver->Configure( config );
        //LocalDisplayManager::Init( *pft810Driver, lcdBacklight );

        // -----------------------------------------------------------------------------
        // Initialise PWMFlusher
        // The LCUConsole has no Mux'ed PWM outputs so it should ALWAYS flush them
        PWMFlusher::Init( nullptr );
    }


    bool LCULocalControl::CheckNodeRecordContent()
    {
        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Nothing extra to check
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 LCULocalControl::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }


    void LCULocalControl::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        LCULocalControlParameters::Init();

        // -----------------------------------------------------------------------------
        // Load Adjustments
        LCULocalControlAdjustmentsBackup::Load();
    }

    LCULocalControlNodeRecord::BindingSection& LCULocalControl::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<LCULocalControlNodeRecord, LCULocalControlNodeRecord::BindingSection>();
    }

    LCULocalControlNodeRecord::ContextSection& LCULocalControl::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<LCULocalControlNodeRecord, LCULocalControlNodeRecord::ContextSection>();
    }

    LCULocalControlNodeRecord::ConfigurationSection& LCULocalControl::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<LCULocalControlNodeRecord, LCULocalControlNodeRecord::ConfigurationSection>();
    }

    LCULocalControlNodeRecord::ParametersSection& LCULocalControl::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<LCULocalControlNodeRecord, LCULocalControlNodeRecord::ParametersSection>();
    }


    void LCULocalControl::HandleNewParametersLoaded()
    {
        Sounder::HandleParametersUpdated( !LCULocalControlParameters::SounderIsDisabled() );
    }
}
// namespace AVX3


// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    return HamJet::Types::HJTypes::NodeNumber( 0 );
}
