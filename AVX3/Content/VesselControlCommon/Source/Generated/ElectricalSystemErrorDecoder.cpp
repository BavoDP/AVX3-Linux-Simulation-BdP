///
/// Provides a function which decodes Electrical System Errors to AVX Notification ID and SubCode.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t Templates/ElectricalSystemErrorDecoder.cpp.tmpl -o Source/Generated/ElectricalSystemErrorDecoder.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml ../../Platform/AVX3NotificationDefinitions/NotificationDatabase.xml
///



// Includes
#include "Notification.h"
#include "ElectricalSystemSubCode.h"
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "Cyclers.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::SystemModels::AVX3;

using HamJet::Types::HJTypes::ElectricalSystemComponent;

namespace AVX3
{

std::optional<Notification> DecodeElectricalSystemNotification( ExtendedErrorListItem error )
{
    Notification notification;

    switch( static_cast<ElectricalSystemErrorID>( error.ID ) )
    {
    case ElectricalSystemErrorID::ACIsolatorsOpen:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmACIsolatorsOpen;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellTemperatureCriticallyHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellTemperatureCriticallyHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellTemperatureCriticallyHighString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellTemperatureCriticallyHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellTemperatureHighString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellTemperatureLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellTemperatureLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellVoltageHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellVoltageHighString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellVoltageHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryCellVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryCellVoltageHighWarningString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryCellVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryCellVoltageLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellVoltageLowString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCellVoltageLowWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryCellVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryCellVoltageLowWarningString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryCellVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryChargeCurrentDeviation:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryContactorFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryContactorFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryContactorFaultString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryContactorFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryControlModuleTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryControlSystem:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryControlSystemCommsRedundancy:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ElectricalControlSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryControllerCommsRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalControlSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryControllerRedundancyLost:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryControllerCommsRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverter24VSupplyRedundancy:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalControlSystemCycler::Component ) == ElectricalSystemComponent::ElectricalControlSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverter24VSupplyRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalControlSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterBaseplateTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryConverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryConverterComms:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterCooling:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterCooling;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterCurrentHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterDCLinkVoltageLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterEmergencyStop:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterEmergencyStop;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterFuse:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFuse;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterHardware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterIGBT:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterJunctionTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryConverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryConverterLocalControl:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterLocalControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterShortCircuit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterSoftware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryConverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryConverterTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterUWindingTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFilterCoilPackTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterUWindingTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryFilterCoilPackTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryConverterUWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFilterCoilPackTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterUnexpectedStop:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterVWindingTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFilterCoilPackTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterVWindingTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryFilterCoilPackTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryConverterVWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFilterCoilPackTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterVoltageHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterVoltageSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterWWindingTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFilterCoilPackTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryConverterWWindingTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryFilterCoilPackTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryConverterWWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFilterCoilPackTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCoolantInletTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStackCycler::Component ) == ElectricalSystemComponent::BatteryStack,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCoolantTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStackCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCoolantLeak:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStackCycler::Component ) == ElectricalSystemComponent::BatteryStack,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCoolantLeak;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStackCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCoolantOutletTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStackCycler::Component ) == ElectricalSystemComponent::BatteryStack,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCoolantTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStackCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCoolantTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStackCycler::Component ) == ElectricalSystemComponent::BatteryStack,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCoolantTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStackCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCooling:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCooling;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCurrentDeviation:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCurrentHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryCurrentHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryCurrentHighWarningString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryEmergencyStopActivated:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryEmergencyStop;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryEmergencyStopActivatedString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryEmergencyStop;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryExtractorFanFailure:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryFailedToConnect:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConnectionFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryFailedToFullyConnect:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryConnectionFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryFilterCoilPackTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFilterCoilPackTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryFilterCoilPackTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryFilterCoilPackTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryGroundFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryGroundFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryGroundFaultString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryGroundFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryHVCabinetDoorOpen:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryHVILHVMainCabinet:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryHVILFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryHVILOpenString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryHVILFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryHVILStringConnector:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryHVILFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryIOUnitModbusCommsLost:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryInternalComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryInitialisation:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryInterlocked:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryInterlocked;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryInternalCommsLost:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryInternalComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryInternalCommsLostString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryInternalComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryLocalControlActivated:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryLocalControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryLowStateOfCharge:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryLowStateOfCharge;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryLowStateOfChargeAndGeneratorStarted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryLowStateOfChargeAndGeneratorStarted;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryLowStateOfChargeWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryLowStateOfCharge;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryLowTemperatureChargeCurrentHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryLowTemperatureChargeCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryLowTemperatureChargeCurrentHighString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryLowTemperatureChargeCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryMaintenanceChargeWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryMaintenanceChargeNeeded;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryMissingStringCurrentSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryNoDriveReadyFeedback:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryPreChargeFailedOverEnergyLimit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryPreChargeFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryPreChargeFailedOverTemperatureLimit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryPreChargeFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryPreChargeTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryPreChargeFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryProtectionChargeOvercurrent:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryProtectionDischargeOvercurrent:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryProtectionHVIL:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryHVILFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryProtectionNoComms:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryInternalComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryProtectionOverheat:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryProtectionOvervoltage:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryProtectionUndervoltage:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySafetyShutdown:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySafetyShutdownString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryServiceRequired:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryServiceRequired;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryServiceSwitchActivated:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryInterlocked;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySpaceAmbientTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySpaceAmbientTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySpaceCO2High:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySpaceGasDetected;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySpaceDoorOpen:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySpaceDoorOpen;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySpaceFireDetected:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySpaceFireDetected;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySpaceFireDetection:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySpaceFireDetection;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySpaceGasDetectedECS:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ElectricalControlSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySpaceGasDetected;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalControlSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySpaceGasDetectedStringGroup:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySpaceGasDetected;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatterySpaceGasDetection:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatterySpaceGasDetection;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryStatusLost:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryStatusLost;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryStringCellsOutOfBalance:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryCellsOutOfBalance;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryStringRedundancyLost:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryInternalCommsRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryTemperatureHighString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryTemperatureHighWarningString:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroupResult( BatteryStringCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::BatteryTemperatureLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryTemperatureLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryUnexpectedStop:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryVoltageHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryVoltageLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmBatteryVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::BatteryVoltageLowWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnBatteryVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::CoolerFuse:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::BatteryStringGroup,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmCoolerFuse;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLink24VSupplyRedundancy:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLink24VSupplyRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkCapacitorOverpressure:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkFailedToGoOffline:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkInsulation:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkInsulation;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkInsulationMonitorDisabledUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkInsulationMonitorDisabledUnexpectedly;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingSystemCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ShoreChargingSystemCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnShoreChargingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingSystemCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::DCLinkShoreChargingDiodeTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingSystemCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnDCLinkTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::DCLinkVoltageHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkVoltageHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnDCLinkVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::DCLinkVoltageLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkVoltageLowWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnDCLinkVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::DCLinkVoltageMeasurement:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmDCLinkVoltageMeasurement;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::DCLinkVoltageSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnElectricalControlSystemHardwareFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::ElectricMachineDBearingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineDEndTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineBearingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineDEndTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnElectricMachineBearingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::ElectricMachineEnteredOffUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineEnteredPowerUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineEnteredRPMUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineEnteredTorqueUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineFailedToEnterOff:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineFailedToEnterPower:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineFailedToEnterRPM:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineFailedToEnterTorque:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineInitialisation:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineModeUnknown:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineNBearingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineNEndTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineBearingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineNEndTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnElectricMachineBearingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::ElectricMachinePowerChangedUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachinePowerNotFollowingUp:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachinePowerUnknown:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineRPMChangedUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineRPMNotFollowingUp:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineRPMUnknown:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnElectricMachineTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::ElectricMachineTorqueChangedUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineTorqueNotFollowingUp:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineTorqueUnknown:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineUWindingTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineWindingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineUWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineUWindingTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnElectricMachineWindingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::ElectricMachineVWindingTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineWindingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineVWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineVWindingTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnElectricMachineWindingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::ElectricMachineWWindingTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineWindingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineWWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineWWindingTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnElectricMachineWindingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::ElectricMachineWindingTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineWindingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricMachineWindingTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnElectricMachineWindingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::ElectricPropulsionCooling:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricPropulsionCooling;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricalControlSystem24VSupply:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalControlSystemCycler::Component ) == ElectricalSystemComponent::ElectricalControlSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalControlSystemHardwareFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalControlSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricalControlSystem24VSupplyRedundancy:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalControlSystemCycler::Component ) == ElectricalSystemComponent::ElectricalControlSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystem24VSupplyRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalControlSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricalControlSystemBatteryComms:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ElectricalControlSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalControlSystemToBatteryStringControllerComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalControlSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricalControlSystemFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalControlSystemCycler::Component ) == ElectricalSystemComponent::ElectricalControlSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalControlSystemFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalControlSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricalControlSystemIOTerminal:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalControlSystemCycler::Component ) == ElectricalSystemComponent::ElectricalControlSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalControlSystemHardwareFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalControlSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::ElectricalControlSystemToBatteryControlSystemComms:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( BatteryStringGroupCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalControlSystemToBatteryStringControllerComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, BatteryStringGroupCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorControlModuleTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorDCCurrentSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorElectricMachineTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorElectricMachineTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineUWindingTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnGeneratorElectricMachineTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorElectricMachineTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorElectricMachineTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineVWindingTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnGeneratorElectricMachineTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperature:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorElectricMachineTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorElectricMachineTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorElectricMachineWWindingTemperatureWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnGeneratorElectricMachineTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::GeneratorEngineControllerTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorEngineFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorEngineEmergencyStop:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorEngineEmergencyStopActivated;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorEngineNoLongerReady:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorEngineNoLongerReady;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorEngineNoLongerReadyWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnGeneratorEngineNoLongerReady;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::GeneratorEngineNotFollowingReference:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorEngineFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorEngineNotFollowingReferenceWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnGeneratorEngineFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::GeneratorEngineRPMFeedbackSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorEngineFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorEngineStartFailed:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorEngineStartFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverter24VSupplyRedundancy:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverter24VSupplyRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterBaseplateTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnGeneratorInverterTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::GeneratorInverterCommunicationTimeout:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterCommsFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterCurrentHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterDCVoltageLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterEarth:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterEarthFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterEmergencyStop:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterEmergencyStopActivated;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterFuse:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterHardware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterHighTemperaturePowerLimit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterPowerLimit;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterInLocalControl:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterLocalControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterJunctionTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnGeneratorInverterTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::GeneratorInverterLocalControlCommunicationTimeout:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterLocalControlComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterOverFrequency:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterOverSpeed:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterPhaseLoss:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterPowerLimit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterPowerLimit;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterResolver:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterResolverFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterShortCircuit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterSoftware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterStartTimeout:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterTemperatureTooHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorInverterVoltageHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( GensetInverterCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, GensetInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorStartFailed:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( GensetCycler::Component ) == ElectricalSystemComponent::Genset,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, GensetCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorStartedDueToBatteryFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorEmergencyStart;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorStartedUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorStartedUnexpectedly;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::GeneratorStoppedUnexpectedly:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmGeneratorStoppedUnexpectedly;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadControlModuleTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadFilterTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadFilterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadFilterTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnHouseLoadFilterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::HouseLoadFilterTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverter24VSupplyRedundancy:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverter24VSupplyRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterBaseplateTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnHouseLoadInverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::HouseLoadInverterBreakerOpen:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterBreakerOpen;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterComms:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterCurrentHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterDCLinkVoltageLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterDCLinkVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterEmergencyStop:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterEmergencyStop;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterFailedToEstablishLocalGrid:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterFrequencyHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterFrequencyLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterFuse:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterHardware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterIGBT:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterInLocalControl:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterLocalControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterInitialisation:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterJunctionTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnHouseLoadInverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::HouseLoadInverterLocalControlComms:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterLocalControlComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterPowerLimit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterPowerLimit;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterShortCircuitFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterSoftware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadInverterVoltageHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstanceResult( HouseLoadInverterCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadTransformerTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnHouseLoadTransformerTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerUWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadTransformerTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnHouseLoadTransformerTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerVWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadTransformerTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnHouseLoadTransformerTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::HouseLoadTransformerWWindingTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( HouseLoadCycler::Component ) == ElectricalSystemComponent::ACHouseLoad,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmHouseLoadTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, HouseLoadCycler::Component );
        break;
    case ElectricalSystemErrorID::LostElectricMachineOutput:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionControlModuleTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricMachineControl;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverter24VSupplyRedundancy:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricPropulsion24VSupplyRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterBaseplateTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnPropulsionInverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::PropulsionInverterComms:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterCurrentHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterCurrentHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterDCLinkVoltageLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterDCLinkVoltageLow;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterEarth:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterEarthFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterEmergencyStop:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterEmergencyStop;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterEmergencyStopInput:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricPropulsionLineCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterEmergencyStopInput;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricPropulsionLineCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterFrequency:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterFuse:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFuse;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterHardware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterHighTemperaturePowerLimit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterPowerLimit;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterIGBT:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterInitialisation:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterJunctionTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnPropulsionInverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::PropulsionInverterLocalControlCommunicationTimeout:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterLocalControlComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterPhaseLoss:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterPowerLimit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterPowerLimit;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterResolver:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterResolverFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterShortCircuit:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterSoftware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterSpeed:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterTemperatureHighWarning:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::WarnPropulsionInverterTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        notification.AcknowledgeRequired = false;
        notification.Level = NotificationLevel::Warning;
        break;
    case ElectricalSystemErrorID::PropulsionInverterTripped:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::PropulsionInverterVoltageHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( PropulsionInverterCycler::Component ) == ElectricalSystemComponent::ElectricPropulsionLine,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmPropulsionInverterVoltageHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, PropulsionInverterCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargeController24VSupplyRedundancy:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ShoreChargingSystemCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargeController24VSupplyRedundancy;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargeControllerSoftware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargeControllerToVehicleCommunicationsLost:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerComms;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerCommunicationFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerDeniedRestartRequest:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerIncompatible:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerIncompatible;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerIncompatibleMaximumVoltage:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerIncompatible;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerIncompatibleMinimumCurrent:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerIncompatible;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerIncompatibleMinimumVoltage:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerIncompatible;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerInitiatedShutdown:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerIsolationTimeout:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerReportsFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargerReportsIsolationFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingACTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingCurrentSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingDCLinkVoltageSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingDCTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingTemperatureSensor;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingEmergencyStopActivated:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingFailedToEstablishDCOnlyHighLevelCommunication:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerIncompatible;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingHighLevelCommunicationFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingHighLevelCommunicationIncompatible:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerIncompatible;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingHighVoltageContactorFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingHighVoltageContactorFeedback:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingHighVoltageContactorNotOpen:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingHighVoltageContactorOpenedWhileCharging:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingHighVoltageContactorsUnderconnected:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingSystemCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingHighVoltageSystemNotReady:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSequenceFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingInappropriateACUnlockPermisson:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSequenceFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingInletVoltageSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingLockFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingLockFeedbackMeasurement:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingLockOpenedWhileLocked:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingLowLevelCommunicationFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingMissingLockPermission:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSequenceFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingMissingShoreChargerLimits:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingChargerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingMissingVehicleParameters:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSequenceFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingNormalShutdownTimeout:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSequenceFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingPermissionRevokedWhileClosingHighVoltageContactors:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSequenceFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingPlugFault:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingPlugRemovedWhileCharging:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSequenceFailed;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingPlugTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingTemperatureHigh;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingProximityPilotInvalid:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingReverseCurrent:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownChargePilot:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerCurrentDraw:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerPowerSupplyVoltageHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerPowerSupplyVoltageLow:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerSetup:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerSoftware:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownControllerTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownDCTemperatureSensor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownEmergencyStopActivated:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownHardwareInterlock:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownHighVoltageContactor:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownLock:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownPlugRemoved:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownPotentiallyUnlockedPlugWithHighVoltageContactorsClosed:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownReverseCurrent:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownTemperatureHigh:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownUnspecified:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingSafetyShutdown;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingSafetyShutdownVesselControllerComms:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingUnexpectedError:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingControllerFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::ShoreChargingWeldingDetectionSequenceFailed:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeScopeOnlyResult( ShoreChargingInletCycler::Component ) == ElectricalSystemComponent::ShoreChargingSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmShoreChargingFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( ElectricalSystemSubCodeKey{ error.SubCode }, ShoreChargingInletCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToDieselElectricNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToDieselElectricTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToElectricNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToElectricTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToHybridNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToHybridTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToOffNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToOffTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToShoreChargingNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeCommandToShoreChargingTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToDieselElectricNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToDieselElectricTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToElectricNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToElectricTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToHybridNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToHybridTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToOffNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToOffTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToShoreChargingNotAccepted:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeResetToShoreChargingTimedOut:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToDieselElectric:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToElectric:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToHybrid:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToOff:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    case ElectricalSystemErrorID::VesselModeUnexpectedlyChangedToShoreCharging:
        static_assert( ElectricalSystemSubCode::ToNotificationSubCodeResult( ElectricalSystemCycler::Component ) == ElectricalSystemComponent::ElectricalSystem,
                       "The Result of the subcodeDecoder function, given the cycler component, does not match the required component" );
        notification.ID = NotificationID::AlarmElectricalSystemModeControlFault;
        notification.SubCodeKey = ElectricalSystemSubCode::ToNotificationSubCode( ElectricalSystemSubCodeKey{ error.SubCode }, ElectricalSystemCycler::Component );
        break;
    default:
        notification.ID = NotificationID::None;
        break;
    }

    if ( notification.ID != NotificationID::None )
    {
        return notification;
    }
    return std::nullopt;
}

}
