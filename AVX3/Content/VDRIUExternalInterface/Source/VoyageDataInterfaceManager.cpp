/// Manages the Voyage Data Interface
/// Reference document: " AVX3_R1_MISC_033_External Interfaces.xlsx "
///

// Includes
#include "VoyageDataInterfaceManager.h"
#include "VDRIUExternalInterface.h"

#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "Utilities.h"
#include "NotificationDataUtilities.h"

#include "NMEA0183Types/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HamRTime/Timing/TimeConverters.h"
#include "HJIdentity/NodeIdentity.h"
#include "SystemModelBase/PropulsionLineMap.h"

#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::NMEA0183Types;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Models;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Characteristics::Identity;


namespace
{
    // PENDING: AX: This is copied from HybridHeadsUpScreen.cpp
    //              This should be tidied up. My idea would be to overload MembershipManager::IsLastSeenLeader with SystemFunction parameter.
    //              Then we can move all usages finding the SystemFunction's bound unit to the new function.
    //              This is best to be done in a separate changeset, maybe in trunk and merge to devbranches.
    bool IsLastSeenLeader( const HamJet::Models::SystemModels::AVX3::RemoteController& remoteController )
    {
        const auto* pboundUnit = static_cast<const HamJet::Models::SystemModels::AVX3::SystemFunction&>( remoteController ).BoundUnit();
        return ( ( pboundUnit != nullptr ) &&
                 MembershipManager::IsLastSeenLeader( *pboundUnit ) );
    }
}

USARTDriver* VoyageDataInterfaceManager::_pser1 = nullptr;
USARTDriver* VoyageDataInterfaceManager::_pser2 = nullptr;
bool VoyageDataInterfaceManager::_isInitialised = false;

HamJet::RTE::Utilities::WrapCounter<uint_fast8_t> VoyageDataInterfaceManager::_fastestRateTickCounter( _FastestRate - 1 );
bool VoyageDataInterfaceManager::_allPeriodicReportersDoneReporting = true;

HamJet::RTE::Timing::ExpiryTimer VoyageDataInterfaceManager::_hourlyTimer;

// Data reporters
VoyageDataInterfaceManager::AlarmReporter VoyageDataInterfaceManager::_alarmChangeReporter;
VoyageDataInterfaceManager::ActiveFaultReporter VoyageDataInterfaceManager::_activeFaultChangeReporter;

const SystemFaultTracker::TimedFaultyNode* VoyageDataInterfaceManager::_plastPeriodicallyLoadedFaultyNode;
const RecorderNotificationTracker::TimeTrackedNotification* VoyageDataInterfaceManager::_plastPeriodicallyLoadedNotification;

VoyageDataInterfaceManager::AlarmReporter VoyageDataInterfaceManager::_alarmReporter;
VoyageDataInterfaceManager::PropulsionRemoteControlReporter VoyageDataInterfaceManager::_propulsionRemoteControlReporter;
VoyageDataInterfaceManager::RevolutionsPerMinuteReporter VoyageDataInterfaceManager::_revolutionsPerMinuteReporter;
VoyageDataInterfaceManager::RudderOrderAngleReporter VoyageDataInterfaceManager::_rudderOrderAngleReporter;
VoyageDataInterfaceManager::RudderSensorAngleReporter VoyageDataInterfaceManager::_rudderSensorAngleReporter;
VoyageDataInterfaceManager::TransducerJetBearingOilSwitchTempReporter VoyageDataInterfaceManager::_transducerJetBearingOilSwitchTempReporter;
VoyageDataInterfaceManager::TransducerJetBearingOilPT100TempReporter VoyageDataInterfaceManager::_transducerJetBearingOilPT100TempReporter;
VoyageDataInterfaceManager::TransducerJetHydraulicOilReporter VoyageDataInterfaceManager::_transducerJetHydraulicOilReporter;
VoyageDataInterfaceManager::TransducerFeedbackReporter VoyageDataInterfaceManager::_transducerFeedbackReporter;
VoyageDataInterfaceManager::TransducerDemandReporter VoyageDataInterfaceManager::_transducerDemandReporter;
VoyageDataInterfaceManager::TimeAndDateReporter VoyageDataInterfaceManager::_timeAndDateReporter;
VoyageDataInterfaceManager::ActiveFaultReporter VoyageDataInterfaceManager::_activeFaultReporter;
VoyageDataInterfaceManager::JetSensorDataReporter VoyageDataInterfaceManager::_jetSensorDataReporter;
VoyageDataInterfaceManager::JetSteeringDemandReporter VoyageDataInterfaceManager::_jetSteeringDemandReporter;
VoyageDataInterfaceManager::JetSteeringFeedbackReporter VoyageDataInterfaceManager::_jetSteeringFeedbackReporter;
VoyageDataInterfaceManager::FireFightingReporter VoyageDataInterfaceManager::_fireFightingReporter;
VoyageDataInterfaceManager::StationMappingReporter VoyageDataInterfaceManager::_stationMappingReporter;
VoyageDataInterfaceManager::SystemVersionReporter VoyageDataInterfaceManager::_systemVersionReporter;
IVoyageDataReporter* VoyageDataInterfaceManager::_preporters[] = { &_alarmReporter,
                                                                   &_propulsionRemoteControlReporter,
                                                                   &_revolutionsPerMinuteReporter,
                                                                   &_rudderOrderAngleReporter,
                                                                   &_rudderSensorAngleReporter,
                                                                   &_transducerJetBearingOilSwitchTempReporter,
                                                                   &_transducerJetBearingOilPT100TempReporter,
                                                                   &_transducerJetHydraulicOilReporter,
                                                                   &_transducerFeedbackReporter,
                                                                   &_transducerDemandReporter,
                                                                   &_timeAndDateReporter,
                                                                   &_activeFaultReporter,
                                                                   &_jetSensorDataReporter,
                                                                   &_jetSteeringDemandReporter,
                                                                   &_jetSteeringFeedbackReporter,
                                                                   &_fireFightingReporter,
                                                                   &_stationMappingReporter,
                                                                   &_systemVersionReporter
                                                                 };

// Alarm/Fault State Change Queue
VoyageDataInterfaceManager::VoyageDataAlarmQueue VoyageDataInterfaceManager::_alarmChangeQueue;
VoyageDataInterfaceManager::VoyageDataFaultQueue VoyageDataInterfaceManager::_faultChangeQueue;

// Class Implementation

void VoyageDataInterfaceManager::InitComms()
{
    // Turn on the comms power
    HAL::WriteMultiplePins(
        {
            { HWMap::OutputPWR_5VC_ON, true },
            // Turn off 48V to save power as it is not used
            { HWMap::OutputPWR_SHDN_A, false },
            { HWMap::OutputPWR_SHDN_B, false },
            // Set ports to RS485 Mode
            { HWMap::OutputSER_S_MODE, true },
            { HWMap::OutputSER_D_MODE, true },
            // Setup two 'uP to external' TXs
            { HWMap::OutputSER_D_TX_SRC, false },
            { HWMap::OutputSER_B_TX_EN, false },
            // Disable half-duplex SER_2's RX. Otherwise we'll receive everything we send.
            { HWMap::OutputSER_2_RX_SRC, false },
            // Enable serial comms
            { HWMap::OutputSER_D_SHDN, false },
            { HWMap::OutputSER_S_SHDN, false }
        },
        true );

    // Get serial ports
    _pser1 = HAL::USARTPort( HWMap::USARTPort::SER_1 );
    _pser2 = HAL::USARTPort( HWMap::USARTPort::SER_2 );
}

void VoyageDataInterfaceManager::HandleNewParametersLoaded()
{
    if ( !VDRIUExternalInterface::NodeRecordExists() )
    {
        return;
    }

    uint32_t baudRate = Convert::ToInteger<uint32_t>( VDRIUExternalInterfaceParameters::SerialPortBaudRate() );
    _pser1->SetBaudRate( baudRate );
    _pser2->SetBaudRate( baudRate );

    uint8_t boundPropulsionLineCount = VDRIUExternalInterface::Binding().PropulsionLineCount;

    // Reporters
    _alarmChangeReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                 VDRIUExternalInterfaceParameters::AlarmRate() );
    _activeFaultChangeReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                       VDRIUExternalInterfaceParameters::ActiveFaultRate() );

    _alarmReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                           VDRIUExternalInterfaceParameters::AlarmRate() );
    _propulsionRemoteControlReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                             VDRIUExternalInterfaceParameters::PropulsionRemoteControlRate() );
    _revolutionsPerMinuteReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                          VDRIUExternalInterfaceParameters::RevolutionsPerMinuteRate() );
    _rudderOrderAngleReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                      VDRIUExternalInterfaceParameters::RudderOrderAngleRate() );
    _rudderSensorAngleReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                       VDRIUExternalInterfaceParameters::RudderSensorAngleRate() );
    _transducerJetBearingOilSwitchTempReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                                       VDRIUExternalInterfaceParameters::TransducerJetBearingOilSwitchTempRate() );
    _transducerJetBearingOilPT100TempReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                                      VDRIUExternalInterfaceParameters::TransducerJetBearingOilPT100TempRate() );
    _transducerJetHydraulicOilReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                               VDRIUExternalInterfaceParameters::TransducerJetHydraulicOilRate() );
    _transducerFeedbackReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                        VDRIUExternalInterfaceParameters::TransducerFeedbackRate() );
    _transducerDemandReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                      VDRIUExternalInterfaceParameters::TransducerDemandRate() );
    _timeAndDateReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                 VDRIUExternalInterfaceParameters::TimeAndDateRate() );
    _activeFaultReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                 VDRIUExternalInterfaceParameters::ActiveFaultRate() );
    _jetSensorDataReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                   VDRIUExternalInterfaceParameters::JetSensorDataRate() );
    _jetSteeringDemandReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                       VDRIUExternalInterfaceParameters::JetSteeringDemandRate() );
    _jetSteeringFeedbackReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                         VDRIUExternalInterfaceParameters::JetSteeringFeedbackRate() );
    _fireFightingReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                  VDRIUExternalInterfaceParameters::FireFightingRate() );
    _stationMappingReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                    VDRIUExternalInterfaceParameters::StationMappingRate() );
    _systemVersionReporter.Config( _pser1, _pser2, boundPropulsionLineCount,
                                   VDRIUExternalInterfaceParameters::SystemVersionRate() );

    VoyageDataReporterHelper::InitNMEA0183JetIDs( _propulsionRemoteControlReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _revolutionsPerMinuteReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _transducerJetBearingOilSwitchTempReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _transducerJetBearingOilPT100TempReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _transducerJetHydraulicOilReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _transducerFeedbackReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _transducerDemandReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _jetSensorDataReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _jetSteeringDemandReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _jetSteeringFeedbackReporter, boundPropulsionLineCount );
    VoyageDataReporterHelper::InitNMEA0183JetIDs( _fireFightingReporter, boundPropulsionLineCount, VDRIUExternalInterfaceParameters::FFSIsFitted );

    _isInitialised = ( ( _pser1 != nullptr ) &&
                       ( _pser2 != nullptr ) );

    PopulateFromNodeRecord();

    // Start!
    _fastestRateTickCounter.Reset();

    // Start this with 0 expiry time to kick off the initial reporting!
    _hourlyTimer.Start(0);
}

void VoyageDataInterfaceManager::ProduceJobs()
{
    if ( !_isInitialised )
    {
        return;
    }

    // Only increase tick count when all reporters are free. This makes sure we do not miss any data.
    if ( _allPeriodicReportersDoneReporting )
    {
        _fastestRateTickCounter.Increment();

        // Check any periodic reporters need to report on this tick
        for ( int i = 0; i < _MaxNumberOfPeriodicReporters; i++ )
        {
            CheckTimeToReport( _preporters[i] );
        }

        // Need to actively populate the data which isn't trigged by source update.
        PopulateNextActiveNotification();
        PopulateNextActiveFault();
        PopulateTime();

        // All reports have been checked, it is now safe to re-start timer if it has expired.
        if ( _hourlyTimer.IsExpired() )
        {
            _hourlyTimer.Start( _MilliSecondsPerHour );
        }
    }
}

void VoyageDataInterfaceManager::DispatchData()
{
    bool mailBoxIsFull = false;

    // Report alarm state change first.
    while ( !_alarmChangeQueue.IsEmpty() && !mailBoxIsFull )
    {
        _alarmChangeQueue.Remove( &( _alarmChangeReporter.VoyageData[0] ), 1 );
        _alarmChangeReporter.AssignJobs();
        mailBoxIsFull = !_alarmChangeReporter.Report();
    }

    // Then report fault changes.
    while ( !_faultChangeQueue.IsEmpty() && !mailBoxIsFull )
    {
        _faultChangeQueue.Remove( &( _activeFaultChangeReporter.VoyageData[0] ), 1 );
        _activeFaultChangeReporter.AssignJobs();
        mailBoxIsFull = !_activeFaultChangeReporter.Report();
    }

    // Finally report all periodic voyage data
    bool doneReporting = true;
    for ( int i = 0; ( i < _MaxNumberOfPeriodicReporters ) && !mailBoxIsFull; i++ )
    {
        mailBoxIsFull = !_preporters[i]->Report();
        doneReporting &= !_preporters[i]->HasPendingJobs();
    }

    _allPeriodicReportersDoneReporting = doneReporting;
}

void VoyageDataInterfaceManager::CheckTimeToReport( IVoyageDataReporter* preporter )
{
    // Allocations:
    // |---------tick #0----------|---------tick #1----------|---------tick #2----------|---------tick #3----------|
    // |- Sentences at 4Hz + 2Hz -|- Sentences at 4Hz + 1Hz -|- Sentences at 4Hz + 2Hz -|- Sentences at 4Hz       -|
    //
    bool isTimeToReport = false;
    VoyageDataSentenceRate rate = preporter->Rate();
    switch ( rate )
    {
    case VoyageDataSentenceRate::OneHertz:
        // On tick #1
        isTimeToReport = ( _fastestRateTickCounter.Value() == 1 );
        break;
    case VoyageDataSentenceRate::TwoHertz:
        // On tick #0 and #2
        isTimeToReport = ( ( _fastestRateTickCounter.Value() == 0 ) || ( _fastestRateTickCounter.Value() == 2 ) );
        break;
    case VoyageDataSentenceRate::FourHertz:
        // On every tick
        isTimeToReport = true;
        break;
    case VoyageDataSentenceRate::Hourly:
        isTimeToReport = _hourlyTimer.IsExpired();
        break;
    case VoyageDataSentenceRate::Off:
    default:
        break;
    }

    if ( isTimeToReport )
    {
        preporter->AssignJobs();
    }
}

void VoyageDataInterfaceManager::PopulateFromNodeRecord()
{
    _systemVersionReporter.VoyageData[0].SystemType = SystemType::AVX;
    _systemVersionReporter.VoyageData[0].Version = 3;
    NodeIdentity::PackageVersion().ToString( _systemVersionReporter.VoyageData[0].SoftwarePackageVersion );
    _systemVersionReporter.VoyageData[0].SystemKey = Convert::TypeTo<NMEA0183Types::Key32>( MembershipManager::SystemKey() );
    _systemVersionReporter.VoyageData[0].NumberOfJets = VDRIUExternalInterface::Binding().PropulsionLineCount;
    _systemVersionReporter.VoyageData[0].NumberOfStations = VDRIUExternalInterface::Binding().ControlStationCount;
}

void VoyageDataInterfaceManager::PopulateNextActiveNotification()
{
    if ( _alarmReporter.HasPendingJobs() )
    {
        if ( RecorderNotificationTracker::NotificationCount() == 0 )
        {
            // Stop
            _alarmReporter.ClearJobs();
        }
        else
        {
            if ( _plastPeriodicallyLoadedNotification = RecorderNotificationTracker::NextActiveNotification( _plastPeriodicallyLoadedNotification );
                 _plastPeriodicallyLoadedNotification != nullptr )
            {
                DateTime dateTime;
                TimeConverters::UnixTimeToUTC( _plastPeriodicallyLoadedNotification->LastChangedUnixTime, dateTime );
                auto centiSeconds = Convert::TypeTo<NMEA0183Types::CentiSeconds>( _plastPeriodicallyLoadedNotification->LastChangedCentiSecond );
                _alarmReporter.VoyageData[0].UTCTime = { dateTime.Hour, dateTime.Minute, dateTime.Second, centiSeconds };
                _alarmReporter.VoyageData[0].Code = ( NMEA0183Types::NotificationID ) (uint16_t) _plastPeriodicallyLoadedNotification->ID;
                _alarmReporter.VoyageData[0].Active = _plastPeriodicallyLoadedNotification->Active ? ValidState::True : ValidState::False;
                _alarmReporter.VoyageData[0].Acknowledged = _plastPeriodicallyLoadedNotification->Acknowledged ? ValidState::True : ValidState::False;

                // HLDM #977. Increasing AVX3Types::NotifiationID to 12-bit
                // PENDING: Verify that 3rd party NMEA parsers can deal with 4-digit notification code. VDRI manual states that
                // notification code will be 3-digits from 000 - 999.
                // With the uncertainty about 3rd party NMEA parser able to handle 4-digit notification code, the VDRI will limit the notification code
                // to a maximum 3-digit value. This static_assert will remind our future self. 100 notifications before
                // its limit should be ample time reminder.
                //
                static_assert( AVX3Types::NotificationID::NotificationIDCount <= (AVX3Types::NotificationID)( NMEA0183Types::NotificationID::Maximum - 100 ),
                               "NotificationID. Check if NMEA parser can handle 4-digit notification code. ");

                static_assert( NMEA0183Protocol::Alarm::MaxDescriptionLength >= SummaryNotificationData::MaximumSummaryTextLength,
                               "Notifications Summaries may be too large to fit in the protocol buffer." );
                const char* pnotificationSummary = RecorderNotificationTracker::GetNotificationSummary( _plastPeriodicallyLoadedNotification->ID, _plastPeriodicallyLoadedNotification->SubCode );
                StringHelper::Copy( _alarmReporter.VoyageData[0].Description, NMEA0183Protocol::Alarm::MaxDescriptionLength, pnotificationSummary );
            }
            else
            {
                // Stop. No active notification
                _alarmReporter.ClearJobs();
            }
        }
    }

}

void VoyageDataInterfaceManager::PopulateNextActiveFault()
{
    if ( _activeFaultReporter.HasPendingJobs() )
    {
        if ( SystemFaultTracker::FaultCount() == 0 )
        {
            // Stop
            _activeFaultReporter.ClearJobs();
        }
        else
        {
            // Cycle through the faulty node list...
            if ( _plastPeriodicallyLoadedFaultyNode = SystemFaultTracker::NextTimedFaultyNode( _plastPeriodicallyLoadedFaultyNode );
                 _plastPeriodicallyLoadedFaultyNode != nullptr )
            {
                DateTime dateTime;
                TimeConverters::UnixTimeToUTC( _plastPeriodicallyLoadedFaultyNode->LastChangedUnixTime, dateTime );
                auto centiSeconds = Convert::TypeTo<NMEA0183Types::CentiSeconds>( _plastPeriodicallyLoadedFaultyNode->LastChangedCentiSecond );
                _activeFaultReporter.VoyageData[0].UTCTime = { dateTime.Hour, dateTime.Minute, dateTime.Second, centiSeconds };
                _activeFaultReporter.VoyageData[0].UnitType = ( NMEA0183Types::UnitType ) (uint16_t)( _plastPeriodicallyLoadedFaultyNode->UnitType );
                _activeFaultReporter.VoyageData[0].UnitGUID = Convert::TypeTo<NMEA0183Types::GUID28>( _plastPeriodicallyLoadedFaultyNode->UnitGUID);
                _activeFaultReporter.VoyageData[0].NodeID = Convert::TypeTo<NMEA0183Types::NodeNumber>( _plastPeriodicallyLoadedFaultyNode->NodeNumber);
                // The FaultFlags are already represented internally as 4 uint32_t, so we just have to copy rather than reinterpret
                const auto& faults = _plastPeriodicallyLoadedFaultyNode->FaultFlags;
                _activeFaultReporter.VoyageData[0].Fault =
                {
                    faults.BaseValue<0>(),
                    faults.BaseValue<1>(),
                    faults.BaseValue<2>(),
                    faults.BaseValue<3>()
                };

            }
            else
            {
                _DEBUG_ASSERT_INFO_( false, "There has to be one faulty node!" );
            }
        }
    }
}

void VoyageDataInterfaceManager::PopulateTime()
{
    if ( _timeAndDateReporter.HasPendingJobs() )
    {
        NMEA0183Types::TimeInDay timeInDay{ NMEA0183Types::ValidatedUInt8::Error, NMEA0183Types::ValidatedUInt8::Error,
                                            NMEA0183Types::ValidatedUInt8::Error, NMEA0183Types::ValidatedUInt8::Error };
        NMEA0183Types::ValidatedUInt8 day( NMEA0183Types::ValidatedUInt8::Error );
        NMEA0183Types::ValidatedUInt8 month( NMEA0183Types::ValidatedUInt8::Error);
        NMEA0183Types::ValidatedUInt16 year( NMEA0183Types::ValidatedUInt16::Error );

        UnixTime unixTime( UnixTime::Error );
        HJTypes::CentiSeconds centiSeconds( HJTypes::CentiSeconds::Error );
        if ( HAL::Time( unixTime, centiSeconds ) )
        {
            DateTime dateTime;
            TimeConverters::UnixTimeToUTC( unixTime, dateTime );
            if ( dateTime.IsValid() )
            {
                timeInDay = NMEA0183Types::TimeInDay{ dateTime.Hour, dateTime.Minute, dateTime.Second,
                                                      Convert::TypeTo<NMEA0183Types::CentiSeconds>( centiSeconds ) };
                day = Convert::IntegerTo<NMEA0183Types::ValidatedUInt8>( dateTime.Day );
                month = Convert::IntegerTo<NMEA0183Types::ValidatedUInt8>( dateTime.Month );
                year = Convert::IntegerTo<NMEA0183Types::ValidatedUInt16>( dateTime.Year );
            }
        }

        _timeAndDateReporter.VoyageData[0].UTCTime = timeInDay;
        _timeAndDateReporter.VoyageData[0].Day = day;
        _timeAndDateReporter.VoyageData[0].Month = month;
        _timeAndDateReporter.VoyageData[0].Year = year;

        // Local time is not supported yet
        _timeAndDateReporter.VoyageData[0].LocalHours = NMEA0183Types::ValidatedInt8::NotFitted;
        _timeAndDateReporter.VoyageData[0].LocalMinutes = NMEA0183Types::ValidatedUInt8::NotFitted;
    }
}

void VoyageDataInterfaceManager::HandleSystemModelUpdated()
{
    NMEA0183Protocol::StationMapping* pstationMappingData = &( _stationMappingReporter.VoyageData[0] );
    NMEA0183Types::ControlStationID* pindexes[] = { &pstationMappingData->Identifier1,
                                                    &pstationMappingData->Identifier2,
                                                    &pstationMappingData->Identifier3,
                                                    &pstationMappingData->Identifier4,
                                                    &pstationMappingData->Identifier5,
                                                    &pstationMappingData->Identifier6 };

    HJTypes::ControlStationName* pnames[] = { &pstationMappingData->Name1,
                                              &pstationMappingData->Name2,
                                              &pstationMappingData->Name3,
                                              &pstationMappingData->Name4,
                                              &pstationMappingData->Name5,
                                              &pstationMappingData->Name6 };

    auto& systemModel = VDRIUExternalInterfaceModelManager::Instance().SystemModel();
    for ( uint32_t i = 0; i < SystemConstraints::MaximumControlStations; i++ )
    {
        SystemModels::AVX3::ControlStation* pcontrolStation = systemModel.FindControlStation(i);
        if ( pcontrolStation != nullptr )
        {
            *pnames[i] = pcontrolStation->Name();
            *pindexes[i] = pcontrolStation->GlobalIndex();
        }
        else
        {
            *pnames[i] = HJTypes::ControlStationName::Unknown;
            *pindexes[i] = NMEA0183Types::ControlStationID::None;
        }
    }
}

void VoyageDataInterfaceManager::HandleRemotePropulsionDemandUpdated( RemoteDemandController& remoteDemandController,
                                                                      const SourceEvents& eventFlags )
{
    // Only gets this update from the leader.
    auto& systemModel = VDRIUExternalInterfaceModelManager::Instance().SystemModel();
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        PropulsionLine& propulsionLine = iterator.Item();
        // Throttle Demand
        bool remoteThrottleDemandIsValid = false;
        auto remoteThrottleDemand = SourceTo<NMEA0183Types::PercentageUnipolar>(
                remoteDemandController.RemoteThrottleDemand( propulsionLine.BoundLocation() ),
                NMEA0183Types::PercentageUnipolar::Error,
                                    &remoteThrottleDemandIsValid );

        // Reverse Demand
        bool remoteReverseDemandIsValid = false;
        auto remoteReverseDemand = SourceTo<NMEA0183Types::PercentageBipolar>(
            remoteDemandController.RemoteReverseDemand( propulsionLine.BoundLocation() ),
            NMEA0183Types::PercentageBipolar::Error,
                                    &remoteReverseDemandIsValid );

        // RPM
        bool rpmIsValid = false;
        NMEA0183Types::RPMBipolar directionalRPM = NMEA0183Types::RPMBipolar::Error;
        directionalRPM = ToRPMBipolar( propulsionLine.IndicationJetShaftSpeedFeedback().Latched(),
                                       propulsionLine.ControlShaftEngagementFeedback().Latched(),
                                       &rpmIsValid );

        // Control Station
        ControlStation* pcontrolStation = remoteDemandController.Parent()->ControlStationInControl();
        NMEA0183Types::ControlStationID inControlStationIndex = NMEA0183Types::ControlStationID::None;
        if ( pcontrolStation != nullptr )
        {
            inControlStationIndex = ( pcontrolStation->GlobalIndex() );
        }

        // PRC
        int32_t propulsionLineIndex = PropulsionLineMap::Index( propulsionLine.BoundLocation() );
        _propulsionRemoteControlReporter.VoyageData[propulsionLineIndex].ThrottleDemand = remoteThrottleDemand;
        _propulsionRemoteControlReporter.VoyageData[propulsionLineIndex].ThrottleDemandIsValid = remoteThrottleDemandIsValid ? ValidState::True
                                                                                                                             : ValidState::False;
        _propulsionRemoteControlReporter.VoyageData[propulsionLineIndex].RPMFeedback = directionalRPM;
        _propulsionRemoteControlReporter.VoyageData[propulsionLineIndex].RPMFeedbackIsValid = rpmIsValid ? RPMValidState::True
                                                                                                         : RPMValidState::False;
        _propulsionRemoteControlReporter.VoyageData[propulsionLineIndex].ReverseDemand = remoteReverseDemand;
        _propulsionRemoteControlReporter.VoyageData[propulsionLineIndex].ReverseDemandIsValid = remoteReverseDemandIsValid ?
                                                                                                                    PercentageValidState::True
                                                                                                                    : PercentageValidState::False;
        _propulsionRemoteControlReporter.VoyageData[propulsionLineIndex].InControlStation = inControlStationIndex;
    }
}

void VoyageDataInterfaceManager::HandlePropulsionControlResponseUpdated( PropulsionOutputController& propulsionOutputController,
                                                                         const SourceEvents& eventFlags )
{
    if ( propulsionOutputController.Parent() != nullptr )
    {
        int32_t index = PropulsionLineMap::Index( propulsionOutputController.Parent()->BoundLocation() );
        if ( index >= 0 )
        {
            ControlStation* pcontrolStation = nullptr;
            NMEA0183Types::ControlStationID controlStationIndex = NMEA0183Types::ControlStationID::None;
            HJTypes::GearboxState gearboxDemand = HJTypes::GearboxState::Unknown;
            if ( const auto pleaderRemoteController = SystemModelManager::Instance().SystemModel().RemoteControllers().Find( IsLastSeenLeader );
                 pleaderRemoteController != nullptr )
            {
                pcontrolStation = pleaderRemoteController->ControlStationInControl();
                if ( pcontrolStation != nullptr )
                {
                    controlStationIndex = ( pcontrolStation->GlobalIndex() );
                }

                if ( auto* premoteDemandController = pleaderRemoteController->RemoteDemandController();
                     premoteDemandController != nullptr )
                {
                    gearboxDemand = premoteDemandController->RemoteGearboxDemand( propulsionOutputController.Parent()->BoundLocation() ).Value( HJTypes::GearboxState::Unknown );
                }
            }

            bool steeringIsValid = false;
            auto steering = SourceTo<NMEA0183Types::PercentageBipolar>( propulsionOutputController.ControlResponseSteeringOutput(),
                                                                        NMEA0183Types::PercentageBipolar::Error,
                                                                        &steeringIsValid );
            auto reverse = SourceTo<NMEA0183Types::PercentageBipolar>( propulsionOutputController.ControlResponseReverseOutput(),
                                                                       NMEA0183Types::PercentageBipolar::Error );
            auto throttle = SourceTo<NMEA0183Types::PercentageUnipolar>( propulsionOutputController.ThrottleOutput(),
                                                                         NMEA0183Types::PercentageUnipolar::Error );

            // XDR
            _transducerDemandReporter.VoyageData[index].Steering = steering;
            _transducerDemandReporter.VoyageData[index].Reverse = reverse;
            _transducerDemandReporter.VoyageData[index].Throttle = throttle;
            _transducerDemandReporter.VoyageData[index].InControlStation = controlStationIndex;
            _transducerDemandReporter.VoyageData[index].Gearbox = ToNMEA0183GearboxState( gearboxDemand, false );

            // RRC
            _jetSteeringDemandReporter.VoyageData[index].SteeringDemandIsValid = steeringIsValid ? PercentageValidState::True : PercentageValidState::False;
            _jetSteeringDemandReporter.VoyageData[index].SteeringDemand = steering;
            _jetSteeringDemandReporter.VoyageData[index].InControlStation = controlStationIndex;

            // Calculate average port and stbd steering
            FloatAverage<_MaximumPropulsionLinesOnOneSide> averagePortSteering;
            FloatAverage<_MaximumPropulsionLinesOnOneSide> averageStbdSteering;
            bool averagePortSteeringIsValid = true;
            bool averageStbdSteeringIsValid = true;
            auto& systemModel = VDRIUExternalInterfaceModelManager::Instance().SystemModel();
            for ( uint32_t i = 0;
                  ( i < systemModel.PropulsionLines().Count() ) &&
                  ( averagePortSteeringIsValid || averageStbdSteeringIsValid );
                  i++ )
            {
                PropulsionLine& propulsionLine = systemModel.PropulsionLines().Item( i );
                PropulsionOutputController* ppropulsionOutputController = propulsionLine.PropulsionOutputController();
                if ( ppropulsionOutputController != nullptr )
                {
                    auto steeringOutput = SourceTo<NMEA0183Types::PercentageBipolar>( ppropulsionOutputController->ControlResponseSteeringOutput(),
                                                                                      NMEA0183Types::PercentageBipolar::Error );

                    AddSteering( propulsionLine.BoundLocation(), Convert::ToFloat( steeringOutput ),
                                 averagePortSteering, averageStbdSteering,
                                 averagePortSteeringIsValid, averageStbdSteeringIsValid );
                }
            }

            // ROR
            {
               auto& ror = _rudderOrderAngleReporter.VoyageData[0];
               ror.PortSteeringDemand = averagePortSteeringIsValid ?
                   Convert::FloatTo<NMEA0183Types::PercentageBipolar>( averagePortSteering.Value() ) : NMEA0183Types::PercentageBipolar::Error;
               ror.PortSteeringDemandIsValid = averagePortSteeringIsValid ?
                                               ValidState::True :
                                               ValidState::False;
               ror.StarboardSteeringDemand = averageStbdSteeringIsValid ?
                    Convert::FloatTo<NMEA0183Types::PercentageBipolar>( averageStbdSteering.Value() ) : NMEA0183Types::PercentageBipolar::Error;
               ror.StarboardSteeringDemandIsValid = averageStbdSteeringIsValid ?
                                                    ValidState::True :
                                                    ValidState::False;
               ror.InControlStation = controlStationIndex;
            }
        }
    }
}

void VoyageDataInterfaceManager::HandleJetBearingOilSensorsUpdated( JetSteering & owner, const SourceEvents& eventFlags )
{
    if ( owner.Parent() != nullptr )
    {
        int32_t index = PropulsionLineMap::Index( owner.Parent()->BoundLocation() );
        if ( index >= 0 )
        {
            // OK and OutOfLimit are for switched signal type sensor only! Ticket #6799
            bool sensorIsSwitchedType = ( owner.BearingOilTemperature().Equals( HJTypes::TemperatureBipolarShortish::OK ) ||
                                          owner.BearingOilTemperature().Equals( HJTypes::TemperatureBipolarShortish::OutOfLimit ) );

            TransducerSwitchState bearingOilPressureOK = ToTransducerSwitchState( owner.BearingOilPressureOK() );
            TransducerSwitchState bearingOilLevelOK = ToTransducerSwitchState( owner.BearingOilLevelOK() );
            TransducerSwitchState bearingOilTemperatureOK = sensorIsSwitchedType ?
                                                            ToTransducerSwitchState( owner.BearingOilTemperatureOK() ) :
                                                            TransducerSwitchState::Unknown;
            NMEA0183Types::TemperatureBipolarShortish bearingOilTemperature =
                sensorIsSwitchedType ? NMEA0183Types::TemperatureBipolarShortish::Error
                                     : SourceTo<NMEA0183Types::TemperatureBipolarShortish>( owner.BearingOilTemperature(),
                                                                                            NMEA0183Types::TemperatureBipolarShortish::Error );

            // JSN
            _jetSensorDataReporter.VoyageData[index].BearingOilPressureOK = bearingOilPressureOK;
            _jetSensorDataReporter.VoyageData[index].BearingOilTemperatureOK = bearingOilTemperatureOK;
            _jetSensorDataReporter.VoyageData[index].BearingOilTemperature = bearingOilTemperature;
            _jetSensorDataReporter.VoyageData[index].BearingOilLevelOK = bearingOilLevelOK;

            // XDR Switch
            _transducerJetBearingOilSwitchTempReporter.VoyageData[index].PressureOK = bearingOilPressureOK;
            _transducerJetBearingOilSwitchTempReporter.VoyageData[index].TemperatureOK = bearingOilTemperatureOK;
            _transducerJetBearingOilSwitchTempReporter.VoyageData[index].LevelOK = bearingOilLevelOK;

            // XDR PT100
            _transducerJetBearingOilPT100TempReporter.VoyageData[index].PressureOK = bearingOilPressureOK;
            _transducerJetBearingOilPT100TempReporter.VoyageData[index].Temperature = bearingOilTemperature;
            _transducerJetBearingOilPT100TempReporter.VoyageData[index].LevelOK = bearingOilLevelOK;
        }
    }
}

void VoyageDataInterfaceManager::HandleJetHydraulicOilSensorsUpdated( JetReverse & owner, const SourceEvents& eventFlags )
{
    if ( owner.Parent() != nullptr )
    {
        int32_t index = PropulsionLineMap::Index( owner.Parent()->BoundLocation() );
        if ( index >= 0 )
        {
            TransducerSwitchState hydraulicOilLevelOK = ToTransducerSwitchState( owner.HydraulicOilLevelOK() );

            auto hydraulicOilPressure = SourceTo<NMEA0183Types::PressureShort>( owner.HydraulicOilPressure(),
                                                                                NMEA0183Types::PressureShort::Error );
            auto hydraulicOilTemperature = SourceTo<NMEA0183Types::TemperatureBipolarShortish>( owner.HydraulicOilTemperature(),
                                                                                                NMEA0183Types::TemperatureBipolarShortish::Error );

            // JSN
            _jetSensorDataReporter.VoyageData[index].HydraulicOilPressure = hydraulicOilPressure;
            _jetSensorDataReporter.VoyageData[index].HydraulicOilTemperature = hydraulicOilTemperature;
            _jetSensorDataReporter.VoyageData[index].HydraulicOilLevelOK = hydraulicOilLevelOK;

            // XDR
            _transducerJetHydraulicOilReporter.VoyageData[index].Pressure = hydraulicOilPressure;
            _transducerJetHydraulicOilReporter.VoyageData[index].Temperature = hydraulicOilTemperature;
            _transducerJetHydraulicOilReporter.VoyageData[index].LevelOK = hydraulicOilLevelOK;
        }
    }
}

void VoyageDataInterfaceManager::HandleIndicationFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    if ( propulsionLine.BoundLocation() != PropulsionLineLocation::Unknown )
    {
        bool steeringFeedbackIsValid = false;
        auto steeringFeedback = SourceTo<NMEA0183Types::PercentageBipolar>( propulsionLine.IndicationSteeringFeedback(),
                                                                            NMEA0183Types::PercentageBipolar::Error,
                                                                            &steeringFeedbackIsValid );
        bool reverseFeedbackIsValid = false;
        auto reverseFeedback = SourceTo<NMEA0183Types::PercentageBipolar>( propulsionLine.IndicationReverseFeedback(),
                                                                           NMEA0183Types::PercentageBipolar::Error,
                                                                           &reverseFeedbackIsValid );
        bool directionalRPMIsValid = false;
        NMEA0183Types::RPMBipolar directionalRPM = NMEA0183Types::RPMBipolar::Error;
        directionalRPM = ToRPMBipolar( propulsionLine.IndicationJetShaftSpeedFeedback().Latched(),
                                       propulsionLine.ControlShaftEngagementFeedback().Latched(),
                                       &directionalRPMIsValid );

        int32_t index = PropulsionLineMap::Index( propulsionLine.BoundLocation() );

        // XDR
        _transducerFeedbackReporter.VoyageData[index].Steering = steeringFeedback;
        _transducerFeedbackReporter.VoyageData[index].Reverse = reverseFeedback;
        _transducerFeedbackReporter.VoyageData[index].Gearbox = ToNMEA0183GearboxState(
                                                                    propulsionLine.ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown ), true );

        // RSX
        _jetSteeringFeedbackReporter.VoyageData[index].SteeringFeedback = steeringFeedback;
        _jetSteeringFeedbackReporter.VoyageData[index].SteeringFeedbackIsValid = steeringFeedbackIsValid ? ValidState::True
                                                                                                         : ValidState::False;

        // RPM
        // NOTE: only support Jet Shaft Speed Sensor
        _revolutionsPerMinuteReporter.VoyageData[index].RPMSource = ShaftSpeedSource::JetShaft;
        _revolutionsPerMinuteReporter.VoyageData[index].RPM = directionalRPM;
        _revolutionsPerMinuteReporter.VoyageData[index].ReverseFeedback = reverseFeedback;
        _revolutionsPerMinuteReporter.VoyageData[index].DataIsValid = ( reverseFeedbackIsValid && directionalRPMIsValid ) ? ValidState::True
                                                                                                                          : ValidState::False;
    }

    RecalculateAverageSteering();
}

void VoyageDataInterfaceManager::HandleControlShaftEngagementFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    // Update all fields in FFI reporters - if it is enabled.
    // This trigger is chosen because the updating message is always on fast rate. It is best to update all
    // fields on one tick so we can set the data valid field base on all the data on this tick.

    if ( int32_t index = PropulsionLineMap::Index( propulsionLine.BoundLocation() );
         index >= 0 )
    {
        if ( auto& ffi = _fireFightingReporter.VoyageData[index];
             ffi.JetID != NMEA0183Types::JetID::Invalid )
        {
            // Gearbox / Shaft Engagement
            bool gearboxStateIsValid = false;
            ffi.Gearbox = ToNMEA0183GearboxState( propulsionLine.ControlShaftEngagementFeedback().Value( HJTypes::GearboxState::Unknown ),
                                                  true, &gearboxStateIsValid );

            // Ratio
            bool fifiRatioIsValid = false;
            ffi.FiFiRatio = BoolSourceTo( propulsionLine.GearboxHighRatioIsEngaged(),
                                          GearboxRatio::HighRatio,
                                          GearboxRatio::LowRatio,
                                          GearboxRatio::Unknown,
                                          &fifiRatioIsValid );

            // Fault Input
            bool faultInputIsValid = false;
            if ( auto* perrorController = propulsionLine.PropulsionErrorController();
                 perrorController != nullptr )
            {
                NMEA0183Types::SwitchState fifiFault = NMEA0183Types::SwitchState::Unknown;
                if ( !perrorController->PropulsionLineErrorList().IsDysfunctional() )
                {
                    PropulsionLineErrorID FiFiFaultInputError[] = { PropulsionLineErrorID::JETFighterExternalFaultInput };
                    fifiFault = NotificationDataUtilities::CheckForPropulsionLineErrors( propulsionLine, FiFiFaultInputError )
                                ? NMEA0183Types::SwitchState::On
                                : NMEA0183Types::SwitchState::Off;
                    faultInputIsValid = true;
                }

                ffi.FiFiFault = fifiFault;
            }


            bool fifiStateIsValid = true;
            bool pumpStationDemandIsValid = false;
            bool fifiClutchIsValid = false;
            if ( const auto& pffsController = propulsionLine.FFSController();
                 pffsController != nullptr )
            {
                // FiFi State
                switch ( pffsController->State().Value( HJTypes::JETfighterState::Unknown ) )
                {
                    case HJTypes::JETfighterState::PumpStationMode:
                        ffi.FiFiState = NMEA0183Types::JETfighterState::PumpStationMode;
                        break;
                    case HJTypes::JETfighterState::Active:
                        ffi.FiFiState = NMEA0183Types::JETfighterState::Active;
                        break;
                    case HJTypes::JETfighterState::Priming:
                        ffi.FiFiState = NMEA0183Types::JETfighterState::Priming;
                        break;
                    case HJTypes::JETfighterState::Unavailable:
                    case HJTypes::JETfighterState::Available:
                    case HJTypes::JETfighterState::ThrottleShutdown:
                        ffi.FiFiState = NMEA0183Types::JETfighterState::Inactive;
                        break;
                    case HJTypes::JETfighterState::Unknown:
                    default:
                        ffi.FiFiState = NMEA0183Types::JETfighterState::Unknown;
                        fifiStateIsValid = false;
                        break;
                }

                // Pump Station demand
                // NOTE: NotFitted will set this to blank, but it is valid.
                ffi.PumpStationThrottleDemand = Convert::TypeToWithSpecialValues<NMEA0183Types::Signal>( pffsController->PumpStationThrottleDemand().Value( HJTypes::Signal::Error ) );
                pumpStationDemandIsValid = IsValid( ffi.PumpStationThrottleDemand );

                // FiFi Clutch
                ffi.FiFiClutch = BoolSourceTo( pffsController->FFSClutchEngaged(),
                                               NMEA0183Types::SwitchState::On,
                                               NMEA0183Types::SwitchState::Off,
                                               NMEA0183Types::SwitchState::Unknown,
                                               &fifiClutchIsValid );
            }

            // FiFi Control Set Throttle Demand
            bool fifiThrottleDemandIsValid = false;
            if ( const auto* pleaderRemoteController = SystemModelManager::Instance().SystemModel().RemoteControllers().Find( IsLastSeenLeader );
                 pleaderRemoteController != nullptr )
            {
                if ( auto* premoteDemandController = pleaderRemoteController->RemoteDemandController();
                     premoteDemandController != nullptr )
                {
                    auto demand = SourceTo<NMEA0183Types::PercentageShorter>( premoteDemandController->FiFiControlSetThrottleDemand( propulsionLine.BoundLocation() ),
                                                                               NMEA0183Types::PercentageShorter::Error,
                                                                               &fifiThrottleDemandIsValid );

                    ffi.FiFiThrottleDemand = demand;
                }
            }

            ffi.DataIsValid = ( gearboxStateIsValid && fifiRatioIsValid && faultInputIsValid && fifiStateIsValid &&
                                pumpStationDemandIsValid && fifiClutchIsValid && fifiThrottleDemandIsValid )
                                ? ValidState::True
                                : ValidState::False;
        }
    }
}

void VoyageDataInterfaceManager::HandleTimedFaultyNodeUpdated( const SystemFaultTracker::TimedFaultyNode& node )
{
    DateTime dateTime;
    TimeConverters::UnixTimeToUTC( node.LastChangedUnixTime, dateTime );
    auto centiSeconds = Convert::TypeTo<NMEA0183Types::CentiSeconds>( node.LastChangedCentiSecond );

    NMEA0183Protocol::ActiveFault activeFault;
    activeFault.UTCTime = { dateTime.Hour, dateTime.Minute, dateTime.Second, centiSeconds };
    activeFault.UnitType = ( NMEA0183Types::UnitType ) (uint16_t) node.UnitType;
    activeFault.UnitGUID = Convert::TypeTo<NMEA0183Types::GUID28>(node.UnitGUID);
    activeFault.NodeID = Convert::TypeTo<NMEA0183Types::NodeNumber>(node.NodeNumber);

    // The FaultFlags are already represented internally as 4 uint32_t, so we just have to copy rather than reinterpret
    const auto& faults = node.FaultFlags;
    activeFault.Fault =
    {
        faults.BaseValue<0>(),
        faults.BaseValue<1>(),
        faults.BaseValue<2>(),
        faults.BaseValue<3>()
    };

    if ( _faultChangeQueue.Add( &activeFault, 1 ) == 1 )
    {
        if ( _activeFaultReporter.HasPendingJobs() &&
             ( _activeFaultReporter.VoyageData[0].UnitGUID == activeFault.UnitGUID ) &&
             ( _activeFaultReporter.VoyageData[0].NodeID == activeFault.NodeID ) )
        {
            // The fault loaded in the periodic reporter is the same as this updated one.
            // Move on to the next one!
            PopulateNextActiveFault();
        }
    }
}

void VoyageDataInterfaceManager::HandleTimedFaultyNodeBeingRemoved( const SystemFaultTracker::TimedFaultyNode& node )
{
    if ( _plastPeriodicallyLoadedFaultyNode == &node )
    {
        if ( !_activeFaultReporter.HasPendingJobs() )
        {
            // If the reporter is not waiting to dispatch the loaded fault, move to the previous one because the node this pointing to will be removed!
            // On the next periodic load, it will get the correct next node.
            _plastPeriodicallyLoadedFaultyNode = SystemFaultTracker::PreviousTimedFaultyNode( _plastPeriodicallyLoadedFaultyNode );
        }
        // else, do nothing. New data on the next node should have been loaded in the update handler.
    }
}

void VoyageDataInterfaceManager::HandleTrackedNotificationUpdated( const RecorderNotificationTracker::TimeTrackedNotification& notification )
{
    DateTime dateTime;
    TimeConverters::UnixTimeToUTC( notification.LastChangedUnixTime, dateTime );
    auto centiSeconds = Convert::TypeTo<NMEA0183Types::CentiSeconds>( notification.LastChangedCentiSecond );

    NMEA0183Protocol::Alarm alarmSentence;
    alarmSentence.UTCTime = { dateTime.Hour, dateTime.Minute, dateTime.Second, centiSeconds };
    alarmSentence.Code = ( NMEA0183Types::NotificationID ) ( (uint16_t) notification.ID );
    alarmSentence.Active = notification.Active ?
                           ValidState::True :
                           ValidState::False;
    alarmSentence.Acknowledged = notification.Acknowledged ?
                                 ValidState::True :
                                 ValidState::False;

    static_assert( NMEA0183Protocol::Alarm::MaxDescriptionLength >= SummaryNotificationData::MaximumSummaryTextLength,
                   "Notifications Summaries may be too large to fit in the protocol buffer." );
    const char* psummary = RecorderNotificationTracker::GetNotificationSummary( notification.ID, notification.SubCode );
    StringHelper::Copy( alarmSentence.Description, NMEA0183Protocol::Alarm::MaxDescriptionLength, psummary );

    if ( _alarmChangeQueue.Add( &alarmSentence, 1 ) == 1 )
    {
        // notification reporter is loaded, check the notifications are the same. Update? or skip to next?
        if ( _alarmReporter.HasPendingJobs() &&
             ( _plastPeriodicallyLoadedNotification->ID == notification.ID ) &&
             ( _plastPeriodicallyLoadedNotification->SubCode == notification.SubCode ) )
        {
            // The notification loaded in the periodic reporter is the same as this updated one.
            // Move on to the next one!
            PopulateNextActiveNotification();
        }
    }
}

void VoyageDataInterfaceManager::HandleTrackedNotificationBeingRemoved( const RecorderNotificationTracker::TimeTrackedNotification& notification )
{
    if ( _plastPeriodicallyLoadedNotification == &notification )
    {
        if ( !_alarmReporter.HasPendingJobs() )
        {
            // If the reporter is not waiting to dispatch the loaded notification, move to the previous one because the notification this pointing to will be removed!
            // On the next periodic load, it will get the correct next notification.
            _plastPeriodicallyLoadedNotification = RecorderNotificationTracker::PreviousActiveNotification( _plastPeriodicallyLoadedNotification );
        }
        // else, do nothing. New data on the next notification should have been loaded in the update handler.
    }
}

NMEA0183Types::RPMBipolar VoyageDataInterfaceManager::ToRPMBipolar( std::optional<RPM> rpm,
                                                                    std::optional<HJTypes::GearboxState> gearboxState,
                                                                    bool* pisValid/*=nullptr*/ )
{
    auto directionalRPM = Convert::TypeTo<NMEA0183Types::RPMBipolar>( rpm.value_or( HJTypes::RPM::Error ) );
    if ( IsInRange( directionalRPM ) && gearboxState.has_value() && ( gearboxState.value() == HJTypes::GearboxState::Backflush ) )
    {
        directionalRPM = NMEA0183Types::RPMBipolar( directionalRPM * -1 );
    }

    if ( pisValid != nullptr )
    {
        *pisValid = ( rpm.has_value() && gearboxState.has_value() && IsInRange( directionalRPM ) );
    }

    return directionalRPM;
}

TransducerSwitchState VoyageDataInterfaceManager::ToTransducerSwitchState( const Source<bool>& okSource,
                                                                           bool* pisValid/*=nullptr*/ )
{
    return BoolSourceTo( okSource,
                         TransducerSwitchState::Normal,
                         TransducerSwitchState::NotNormal,
                         TransducerSwitchState::Unknown,
                         pisValid );
}

NMEA0183Types::GearboxState VoyageDataInterfaceManager::ToNMEA0183GearboxState( HJTypes::GearboxState state,
                                                                                bool isFeedback, bool* pisValid/*=nullptr*/ )
{
    NMEA0183Types::GearboxState result;
    switch ( state )
    {
        case HJTypes::GearboxState::NotFitted:
        case HJTypes::GearboxState::Drive:
            result = NMEA0183Types::GearboxState::Drive;
            break;
        case HJTypes::GearboxState::AutoDrive:
            result = isFeedback ? NMEA0183Types::GearboxState::Drive : NMEA0183Types::GearboxState::DriveAuto;
            break;
        case HJTypes::GearboxState::Neutral:
            result = NMEA0183Types::GearboxState::Neutral;
            break;
        case HJTypes::GearboxState::AutoNeutral:
            result = isFeedback? NMEA0183Types::GearboxState::Neutral : NMEA0183Types::GearboxState::NeutralAuto;
            break;
        case HJTypes::GearboxState::Backflush:
            result = NMEA0183Types::GearboxState::Backflush;
            break;
        case HJTypes::GearboxState::Unknown:
            result = NMEA0183Types::GearboxState::Unknown;
            break;
    }

    if ( pisValid != nullptr )
    {
        *pisValid = IsValid( result );
    }

    return result;
}

void VoyageDataInterfaceManager::RecalculateAverageSteering()
{
    // Calculate average port and stbd steering
    FloatAverage<_MaximumPropulsionLinesOnOneSide> averagePortSteering;
    FloatAverage<_MaximumPropulsionLinesOnOneSide> averageStbdSteering;
    bool averagePortSteeringIsValid = true;
    bool averageStbdSteeringIsValid = true;

    auto& systemModel = VDRIUExternalInterfaceModelManager::Instance().SystemModel();
    for ( uint32_t i = 0;
          ( i < systemModel.PropulsionLines().Count() ) && ( averagePortSteeringIsValid || averageStbdSteeringIsValid );
          i++ )
    {
        auto& propulsionLine = systemModel.PropulsionLines().Item( i );
        auto steeringFeedback = SourceTo<NMEA0183Types::PercentageBipolar>( propulsionLine.IndicationSteeringFeedback(),
                                                                            NMEA0183Types::PercentageBipolar::Error );
        AddSteering( propulsionLine.BoundLocation(), Convert::ToFloat( steeringFeedback ),
                     averagePortSteering, averageStbdSteering,
                     averagePortSteeringIsValid, averageStbdSteeringIsValid );
    }

    // RSA
    _rudderSensorAngleReporter.VoyageData[0].PortSteeringFeedback =
        averagePortSteeringIsValid ? Convert::FloatTo<NMEA0183Types::PercentageBipolar>( averagePortSteering.Value() )
                                   : NMEA0183Types::PercentageBipolar::Error;
    _rudderSensorAngleReporter.VoyageData[0].PortSteeringFeedbackIsValid = averagePortSteeringIsValid ? ValidState::True
                                                                                                      : ValidState::False;
    _rudderSensorAngleReporter.VoyageData[0].StarboardSteeringFeedback =
        averageStbdSteeringIsValid ? Convert::FloatTo<NMEA0183Types::PercentageBipolar>( averageStbdSteering.Value() )
                                   : NMEA0183Types::PercentageBipolar::Error;
    _rudderSensorAngleReporter.VoyageData[0].StarboardSteeringFeedbackIsValid = averageStbdSteeringIsValid ? ValidState::True
                                                                                                           : ValidState::False;
}

void VoyageDataInterfaceManager::AddSteering( PropulsionLineLocation location, float steering,
                                              FloatAverage<_MaximumPropulsionLinesOnOneSide>& averagePortSteering,
                                              FloatAverage<_MaximumPropulsionLinesOnOneSide>& averageStbdSteering,
                                              bool& averagePortSteeringIsValid,
                                              bool& averageStbdSteeringIsValid )
{
    switch ( location )
    {
    case HJTypes::PropulsionLineLocation::PortOuter:
    case HJTypes::PropulsionLineLocation::PortInner:
    case HJTypes::PropulsionLineLocation::CentrePort:
        averagePortSteeringIsValid &= ( steering != NAN );
        if ( averagePortSteeringIsValid )
        {
            averagePortSteering.Add( steering );
        }
        break;
    case HJTypes::PropulsionLineLocation::StarboardOuter:
    case HJTypes::PropulsionLineLocation::StarboardInner:
    case HJTypes::PropulsionLineLocation::CentreStarboard:
        averageStbdSteeringIsValid &= ( steering != NAN );
        if ( averageStbdSteeringIsValid )
        {
            averageStbdSteering.Add( steering );
        }
        break;
    case HJTypes::PropulsionLineLocation::Centre:
    case HJTypes::PropulsionLineLocation::Unknown:
        // Ignored
    default:
        break;
    }
}

template<typename T>
T VoyageDataInterfaceManager::BoolSourceTo( const Source<bool>& source, T trueValue, T falseValue, T fallback, bool* pisValid /*= nullptr*/ )
{
    T value = fallback;
    const auto latched = source.Latched();
    if ( latched.has_value() )
    {
        value = latched.value() ? trueValue : falseValue;
    }

    if ( pisValid != nullptr )
    {
        *pisValid = IsValid( value );
    }
    return value;
}

template<typename NMEA0183T, typename SourceT>
NMEA0183T VoyageDataInterfaceManager::SourceTo( const SourceT& source, NMEA0183T fallback, bool* pisValid /*= nullptr*/ )
{
    NMEA0183T value = fallback;
    const auto latched = source.Latched();
    if ( latched.has_value() )
    {
        // NOTE: This doesn't handle NotFitted
        value = HamJet::Data::Utilities::Convert::TypeTo<NMEA0183T>( latched.value() );
    }
    if ( pisValid != nullptr )
    {
        *pisValid = IsValid( value );
    }
    return value;
}
