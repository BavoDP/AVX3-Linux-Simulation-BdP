/// Manages tracking relevant diagnostics and their string-ified values for displaying in the various diagnostic screens on the LCU
/// Provides separate Updates as they relate to separate screens so they can be updated sparsely
///

#include "DiagnosticsMonitor.h"
#include "LocalDiagnosticsMonitor.h"
#include "LCULocalControl.h"
#include "LocalDemandController.h"
#include "LCULocalControlParameters.h"
#include "Context.h"

#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3SystemModel/Caster.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Convert.h"
#include "Utilities.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


namespace
{
    // Super-PENDING - BK: None of these labels have been formally defined or approved
    // Super-PENDING - BK: None of these labels have been formally defined or approved
    // Super-PENDING - BK: None of these labels have been formally defined or approved

    // Initialise all the screen item lists
    DiagnosticsMonitor::DiagnosticItems PCUPowerScreenItems;
    DiagnosticsMonitor::DiagnosticItems PCUEngineINCDECScreenItems;
    DiagnosticsMonitor::DiagnosticItems PCUEngineThrottleScreenItems;
    DiagnosticsMonitor::DiagnosticItems PCURelayScreenItems;
    DiagnosticsMonitor::DiagnosticItems PCUGearboxScreenItems;
    DiagnosticsMonitor::DiagnosticItems PCUJetShaftScreenItems;
    DiagnosticsMonitor::DiagnosticItems JetPowerScreenItems;
    DiagnosticsMonitor::DiagnosticItems JetHydraulicOilScreenItems;
    DiagnosticsMonitor::DiagnosticItems JetBearingOilScreenItems;
    DiagnosticsMonitor::DiagnosticItems JetShaftSpeedScreenItems;
    DiagnosticsMonitor::DiagnosticItems JetSteeringScreenItems;
    DiagnosticsMonitor::DiagnosticItems JetReverseScreenItems;
    DiagnosticsMonitor::DiagnosticItems PCUUnitHealthScreenItems;
    DiagnosticsMonitor::DiagnosticItems JCUUnitHealthScreenItems;
    DiagnosticsMonitor::DiagnosticItems LCUUnitHealthScreenItems;
    DiagnosticsMonitor::DiagnosticItems ESIUUnitHealthScreenItems;

    /// PCU SupplyAB sources
    DiagnosticTextItem supplyAVoltage( "SupplyA", 1 );
    DiagnosticTextItem supplyAStatus( "SupplyAStatus" );
    DiagnosticTextItem supplyBVoltage( "SupplyB", 1 );
    DiagnosticTextItem supplyBStatus( "SupplyBStatus" );
    DiagnosticValueItem<Voltage> powerOutputPropulsionLineBusA24V( "Output PLine Bus A 24V",
                                                                    DiagnosticProvider::PropulsionLine,
                                                                    DiagnosticType::Level,
                                                                    AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusA24V,
                                                                    1 );
    DiagnosticValueItem<Voltage> powerOutputPropulsionLineBusB24V( "Output PLine Bus B 24V",
                                                                    DiagnosticProvider::PropulsionLine,
                                                                    DiagnosticType::Level,
                                                                    AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusB24V,
                                                                    1 );
    DiagnosticValueItem<Voltage> powerOutputPropulsionLineBusA48V( "Output PLine Bus A 48V",
                                                                    DiagnosticProvider::PropulsionLine,
                                                                    DiagnosticType::Level,
                                                                    AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusA48V,
                                                                    1 );
    DiagnosticValueItem<Voltage> powerOutputPropulsionLineBusB48V( "Output PLine Bus B 48V",
                                                                    DiagnosticProvider::PropulsionLine,
                                                                    DiagnosticType::Level,
                                                                    AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusB48V,
                                                                    1 );
    DiagnosticValueItem<Voltage> powerOutputSystemRingBus24V( "Output Ring Bus 24V",
                                                               DiagnosticProvider::PropulsionLine,
                                                               DiagnosticType::Level,
                                                               AVX3Types::DiagnosticCode::PowerOutputSystemRingBus24V,
                                                               1 );
    DiagnosticValueItem<Voltage> powerOutputSystemRingBus48V( "Output Ring Bus 48V",
                                                               DiagnosticProvider::PropulsionLine,
                                                               DiagnosticType::Level,
                                                               AVX3Types::DiagnosticCode::PowerOutputSystemRingBus48V,
                                                               1 );
    DiagnosticValueItem<Voltage> powerOutputGearboxExternal24V( "Output Gearbox 24V",
                                                                DiagnosticProvider::PropulsionLine,
                                                                DiagnosticType::Level,
                                                                AVX3Types::DiagnosticCode::PowerOutputGearboxExternal24V,
                                                                1 );

    /// Hydraulic Oil Sources
    DiagnosticTextItem hydraulicOilLevel( "H.Oil Level" );
    DiagnosticTextItem hydraulicOilPressure( "H.Oil Press" );
    DiagnosticTextItem hydraulicOilTemperature( "H.Oil Temp" );
    DiagnosticTextItem hydraulicOilLevelOK( "H.Oil Level OK" );
    DiagnosticTextItem hydraulicOilPressureOK( "H.Oil Press OK" );
    DiagnosticTextItem hydraulicOilTemperatureOK( "H.Oil Temp OK" );

    /// Bearing Oil Sources
    DiagnosticTextItem bearingOilLevel( "B.Oil Level" );
    DiagnosticTextItem bearingOilPressure( "B.Oil Press" );
    DiagnosticTextItem bearingOilTemperature( "B.Oil Temp" );
    DiagnosticTextItem bearingOilLevelOK( "B.Oil Level OK" );
    DiagnosticTextItem bearingOilPressureOK( "B.Oil Press OK" );
    DiagnosticTextItem bearingOilTemperatureOK( "B.Oil Temp OK" );

    /// Indication Feedback Sources
    DiagnosticTextItem jetShaftSpeed( "Shaft Speed" );
    DiagnosticValueItem<RPM> engineRPM( "Engine RPM",
                                        DiagnosticProvider::PropulsionLine,
                                        DiagnosticType::Numeric,
                                        AVX3Types::DiagnosticCode::PropulsionLineRPM );
    DiagnosticTextItem shaftBrakeStatus( "Shaft Brake" );

    /// Propulsion Output Sources
    // Physical Gearbox:
    DiagnosticTextItem gearboxState( "Gearbox" );
    // Shaft Engagement:
    DiagnosticTextItem shaftEngagementOutput( "Shaft Engagement" );
    DiagnosticValueItem<CurrentBipolar> gearboxDriveOutputCurrent( "Drive Output Current",
                                                                    DiagnosticProvider::PropulsionLine,
                                                                    DiagnosticType::Level,
                                                                    AVX3Types::DiagnosticCode::GearboxDriveOutputCurrent,
                                                                    3 );
    DiagnosticValueItem<CurrentBipolar> gearboxNeutralOutputCurrent( "Neutral Output Current",
                                                                      DiagnosticProvider::PropulsionLine,
                                                                      DiagnosticType::Level,
                                                                      AVX3Types::DiagnosticCode::GearboxNeutralOutputCurrent,
                                                                      3 );
    DiagnosticValueItem<CurrentBipolar> gearboxBackflushOutputCurrent( "Backflush Output Current",
                                                                        DiagnosticProvider::PropulsionLine,
                                                                        DiagnosticType::Level,
                                                                        AVX3Types::DiagnosticCode::GearboxBackflushOutputCurrent,
                                                                        3 );

    /// JCU Power
    DiagnosticValueItem<Voltage> jcuSinglePowerInput48V( "Power Input 48V",
                                                          DiagnosticProvider::JetSteering,
                                                          DiagnosticType::Level,
                                                          AVX3Types::DiagnosticCode::PowerInput48V,
                                                          1 );
    DiagnosticValueItem<Voltage> jcuSinglePowerOutputPosition5V( "Power Output Position 5V",
                                                                  DiagnosticProvider::JetSteering,
                                                                  DiagnosticType::Level,
                                                                  AVX3Types::DiagnosticCode::PowerOutputPosition5V,
                                                                  1 );
    DiagnosticValueItem<Voltage> jcuSinglePowerOutputSensor5V( "Power Output Sensor 5V",
                                                                DiagnosticProvider::JetSteering,
                                                                DiagnosticType::Level,
                                                                AVX3Types::DiagnosticCode::PowerOutputSensor5V,
                                                                1 );
    DiagnosticValueItem<Voltage> jcuSinglePowerOutputJHPU5V( "Power Output JHPU 5V",
                                                              DiagnosticProvider::JetSteering,
                                                              DiagnosticType::Level,
                                                              AVX3Types::DiagnosticCode::PowerOutputJHPU5V,
                                                              1 );
    DiagnosticValueItem<Voltage> jcuSinglePowerOutputFlex12V( "Power Output Sensor 12V",
                                                              DiagnosticProvider::JetSteering,
                                                              DiagnosticType::Level,
                                                              AVX3Types::DiagnosticCode::PowerOutputFlex12V,
                                                              1 );
    DiagnosticValueItem<Voltage> jcuSinglePowerOutputRPM12V( "Power Output RPM 12V",
                                                              DiagnosticProvider::JetSteering,
                                                              DiagnosticType::Level,
                                                              AVX3Types::DiagnosticCode::PowerOutputRPM12V,
                                                              1 );
    DiagnosticValueItem<Voltage> jcuSinglePowerInternal13V6( "Power Internal 13V6",
                                                              DiagnosticProvider::JetSteering,
                                                              DiagnosticType::Level,
                                                              AVX3Types::DiagnosticCode::PowerInternal13V6,
                                                              1 );

    DiagnosticValueItem<Voltage> jcuDual1PowerInput48V( "Power Input 48V",
                                                        DiagnosticProvider::JetSteering,
                                                        DiagnosticType::Level,
                                                        AVX3Types::DiagnosticCode::PowerInput48V,
                                                        1 );
    DiagnosticValueItem<Voltage> jcuDual1PowerOutputPosition5V( "Power Output Position 5V",
                                                                DiagnosticProvider::JetSteering,
                                                                DiagnosticType::Level,
                                                                AVX3Types::DiagnosticCode::PowerOutputPosition5V,
                                                                1 );
    DiagnosticValueItem<Voltage> jcuDual1PowerOutputSensor5V( "Power Output Sensor 5V",
                                                              DiagnosticProvider::JetSteering,
                                                              DiagnosticType::Level,
                                                              AVX3Types::DiagnosticCode::PowerOutputSensor5V,
                                                              1 );
    DiagnosticValueItem<Voltage> jcuDual1PowerOutputJHPU5V( "Power Output JHPU 5V",
                                                            DiagnosticProvider::JetSteering,
                                                            DiagnosticType::Level,
                                                            AVX3Types::DiagnosticCode::PowerOutputJHPU5V,
                                                            1 );
    DiagnosticValueItem<Voltage> jcuDual1PowerOutputFlex12V( "Power Output Sensor 12V",
                                                             DiagnosticProvider::JetSteering,
                                                             DiagnosticType::Level,
                                                             AVX3Types::DiagnosticCode::PowerOutputFlex12V,
                                                             1 );
    DiagnosticValueItem<Voltage> jcuDual1PowerOutputRPM12V( "Power Output RPM 12V",
                                                            DiagnosticProvider::JetSteering,
                                                            DiagnosticType::Level,
                                                            AVX3Types::DiagnosticCode::PowerOutputRPM12V,
                                                            1 );
    DiagnosticValueItem<Voltage> jcuDual1PowerInternal13V6( "Power Internal 13V6",
                                                            DiagnosticProvider::JetSteering,
                                                            DiagnosticType::Level,
                                                            AVX3Types::DiagnosticCode::PowerInternal13V6,
                                                            1 );
    DiagnosticValueItem<Voltage> jcuDual2PowerInput48V( "Power Input 48V",
                                                        DiagnosticProvider::JetReverse,
                                                        DiagnosticType::Level,
                                                        AVX3Types::DiagnosticCode::PowerInput48V,
                                                        1 );
    DiagnosticValueItem<Voltage> jcuDual2PowerOutputPosition5V( "Power Output Position 5V",
                                                                DiagnosticProvider::JetReverse,
                                                                DiagnosticType::Level,
                                                                AVX3Types::DiagnosticCode::PowerOutputPosition5V,
                                                                1 );
    DiagnosticValueItem<Voltage> jcuDual2PowerOutputSensor5V( "Power Output Sensor 5V",
                                                               DiagnosticProvider::JetReverse,
                                                               DiagnosticType::Level,
                                                               AVX3Types::DiagnosticCode::PowerOutputSensor5V,
                                                               1 );
    DiagnosticValueItem<Voltage> jcuDual2PowerOutputJHPU5V( "Power Output JHPU 5V",
                                                            DiagnosticProvider::JetReverse,
                                                            DiagnosticType::Level,
                                                            AVX3Types::DiagnosticCode::PowerOutputJHPU5V,
                                                            1 );
    DiagnosticValueItem<Voltage> jcuDual2PowerOutputFlex12V( "Power Output Sensor 12V",
                                                             DiagnosticProvider::JetReverse,
                                                             DiagnosticType::Level,
                                                             AVX3Types::DiagnosticCode::PowerOutputFlex12V,
                                                             1 );
    DiagnosticValueItem<Voltage> jcuDual2PowerOutputRPM12V( "Power Output RPM 12V",
                                                            DiagnosticProvider::JetReverse,
                                                            DiagnosticType::Level,
                                                            AVX3Types::DiagnosticCode::PowerOutputRPM12V,
                                                            1 );
    DiagnosticValueItem<Voltage> jcuDual2PowerInternal13V6( "Power Internal 13V6",
                                                            DiagnosticProvider::JetReverse,
                                                            DiagnosticType::Level,
                                                            AVX3Types::DiagnosticCode::PowerInternal13V6,
                                                            1 );

    /// Steering
    DiagnosticTextItem backupSteeringIncDec( "Backup Steering IncDec" );
    DiagnosticTextItem localSteeringIncDec( "Local Steering IncDec" );
    DiagnosticTextItem jetSteeringOutput( "Steering Output" );
    DiagnosticTextItem jetSteeringFeedback( "Steering Feedback" );
    DiagnosticEnumItem<AVX3Types::AxisSupervisorFailedFlagID> jetSteeringFailedFlags( "Failed Flags",
                                                                                       DiagnosticProvider::JetSteering,
                                                                                       DiagnosticType::Flags,
                                                                                       AVX3Types::DiagnosticCode::SteeringFailedFlags );
    DiagnosticEnumItem<AVX3Types::AxisSupervisorDegradedFlagID> jetSteeringDegradedFlags( "Degraded Flags",
                                                                                          DiagnosticProvider::JetSteering,
                                                                                          DiagnosticType::Flags,
                                                                                          AVX3Types::DiagnosticCode::SteeringDegradedFlags );
    DiagnosticValueItem<Ratio> jetSteeringSensor( "Sensor",
                                                  DiagnosticProvider::JetSteering,
                                                  DiagnosticType::Numeric,
                                                  AVX3Types::DiagnosticCode::SteeringSensor, 2 );
    DiagnosticValueItem<PercentageBipolar> jetSteeringControllerOutput( "Controller Output",
                                                                        DiagnosticProvider::JetSteering,
                                                                        DiagnosticType::Numeric,
                                                                        AVX3Types::DiagnosticCode::LinearSteeringControllerOutput );

    /// Reverse
    DiagnosticTextItem backupReverseIncDec( "Backup Reverse IncDec" );
    DiagnosticTextItem localReverseIncDec( "Local Reverse IncDec" );
    DiagnosticTextItem jetReverseOutput( "Reverse Output" );
    DiagnosticTextItem jetReverseFeedback( "Reverse Feedback" );
    DiagnosticEnumItem<AVX3Types::AxisSupervisorFailedFlagID> jetReverseFailedFlags( "Failed Flags",
                                                                                     DiagnosticProvider::JetReverse,
                                                                                     DiagnosticType::Flags,
                                                                                     AVX3Types::DiagnosticCode::ReverseFailedFlags );
    DiagnosticEnumItem<AVX3Types::AxisSupervisorDegradedFlagID> jetReverseDegradedFlags( "Degraded Flags",
                                                                                         DiagnosticProvider::JetReverse,
                                                                                         DiagnosticType::Flags,
                                                                                         AVX3Types::DiagnosticCode::ReverseDegradedFlags );
    DiagnosticValueItem<Ratio> jetReverseSensor( "Sensor",
                                                 DiagnosticProvider::JetReverse,
                                                 DiagnosticType::Numeric,
                                                 AVX3Types::DiagnosticCode::ReverseSensor,
                                                 2 );
    DiagnosticValueItem<PercentageBipolar> jetReverseControllerOutput( "Controller Output",
                                                                       DiagnosticProvider::JetReverse,
                                                                       DiagnosticType::Numeric,
                                                                       AVX3Types::DiagnosticCode::LinearReverseControllerOutput );

    /// Throttle
    DiagnosticTextItem backupThrottleIncDec( "Backup Throttle IncDec" );
    DiagnosticTextItem backupThrottleInc( "Backup Throttle Inc Demand" );
    DiagnosticTextItem backupThrottleDec( "Backup Throttle Dec Demand" );
    DiagnosticTextItem localThrottleIncDec( "Local Throttle IncDec" );
    DiagnosticTextItem localThrottleInc( "Local Throttle Inc Demand" );
    DiagnosticTextItem localThrottleDec( "Local Throttle Dec Demand" );
    DiagnosticTextItem throttleFeedback( "Throttle Feedback" );
    DiagnosticEnumItem<Discrete> auxiliaryRelay1( "Auxiliary Relay 1",
                                                  DiagnosticProvider::PropulsionLine,
                                                  DiagnosticType::Enum,
                                                  AVX3Types::DiagnosticCode::AuxiliaryRelay1 );
    DiagnosticEnumItem<Discrete> auxiliaryRelay2( "Auxiliary Relay 2",
                                                  DiagnosticProvider::PropulsionLine,
                                                  DiagnosticType::Enum,
                                                  AVX3Types::DiagnosticCode::AuxiliaryRelay2 );
    DiagnosticEnumItem<Discrete> idleSwitch1( "Idle Switch 1",
                                              DiagnosticProvider::PropulsionLine,
                                              DiagnosticType::Enum,
                                              AVX3Types::DiagnosticCode::IdleSwitch1 );
    DiagnosticEnumItem<Discrete> idleSwitch2( "Idle Switch 2",
                                              DiagnosticProvider::PropulsionLine,
                                              DiagnosticType::Enum,
                                              AVX3Types::DiagnosticCode::IdleSwitch2 );
    DiagnosticEnumItem<ThrottleSurface> selectedThrottleSurface( "Surface",
                                                                 DiagnosticProvider::PropulsionLine,
                                                                 DiagnosticType::Enum,
                                                                 AVX3Types::DiagnosticCode::SelectedThrottleSurface );

    constexpr auto ThrottleFeedbackTolerance = PercentageUnipolar::FromConstant( 10 );

    PercentageDeviantDiagnosticValueItem<Voltage> primaryThrottleVoltage( "Primary Voltage Internal",
                                                                          ThrottleFeedbackTolerance,
                                                                          DiagnosticProvider::PropulsionLine,
                                                                          DiagnosticType::Numeric,
                                                                          AVX3Types::DiagnosticCode::PrimaryThrottleVoltageInternal,
                                                                          1 );
    PercentageDeviantDiagnosticValueItem<Voltage> secondaryThrottleVoltage( "Secondary Voltage Internal",
                                                                            ThrottleFeedbackTolerance,
                                                                            DiagnosticProvider::PropulsionLine,
                                                                            DiagnosticType::Numeric,
                                                                            AVX3Types::DiagnosticCode::SecondaryThrottleVoltageInternal,
                                                                            1);
    PercentageDeviantDiagnosticValueItem<CurrentUltraLow> primaryThrottleCurrent( "Primary Current Internal",
                                                                                  ThrottleFeedbackTolerance,
                                                                                  DiagnosticProvider::PropulsionLine,
                                                                                  DiagnosticType::Numeric,
                                                                                  AVX3Types::DiagnosticCode::PrimaryThrottleCurrentInternal,
                                                                                  3 );
    PercentageDeviantDiagnosticValueItem<CurrentUltraLow> secondaryThrottleCurrent( "Secondary Current Internal",
                                                                                    ThrottleFeedbackTolerance,
                                                                                    DiagnosticProvider::PropulsionLine,
                                                                                    DiagnosticType::Numeric,
                                                                                    AVX3Types::DiagnosticCode::SecondaryThrottleCurrentInternal,
                                                                                    3 );
    DiagnosticValueItem<Frequency> primaryThrottleFrequency( "Primary Frequency Feedback",
                                                             DiagnosticProvider::PropulsionLine,
                                                             DiagnosticType::Numeric,
                                                             AVX3Types::DiagnosticCode::PrimaryThrottleFrequencyFeedback );
    DiagnosticValueItem<Frequency> secondaryThrottleFrequency( "Secondary Frequency Feedback",
                                                               DiagnosticProvider::PropulsionLine,
                                                               DiagnosticType::Numeric,
                                                               AVX3Types::DiagnosticCode::SecondaryThrottleFrequencyFeedback );
    DiagnosticValueItem<PercentageUnipolar> primaryThrottleDutyCycle( "Primary Duty Cycle Feedback",
                                                                      DiagnosticProvider::PropulsionLine,
                                                                      DiagnosticType::Numeric,
                                                                      AVX3Types::DiagnosticCode::PrimaryThrottleDutyCycleFeedback,
                                                                      1 );
    DiagnosticValueItem<PercentageUnipolar> secondaryThrottleDutyCycle( "Secondary Duty Cycle Feedback",
                                                                        DiagnosticProvider::PropulsionLine,
                                                                        DiagnosticType::Numeric,
                                                                        AVX3Types::DiagnosticCode::SecondaryThrottleDutyCycleFeedback,
                                                                        1 );

    /// PCU Unit Health
    DiagnosticTextItem propulsionLineControlProviderUnitGUID( "GUID" );
    DiagnosticTextItem propulsionLineControlProviderUnitOperatingCondition( "P-Line Operating Condition" );
    DiagnosticTextItem propulsionLineBackupProviderOperatingCondition( "Backup Operating Condition" );
    DiagnosticTextItem pcuPartNumber( "Part Number",
                                      DiagnosticProvider::PropulsionLine,
                                      LabelType::IdentityUnitPartNumber );
    DiagnosticTextItem pcuSerialNumber( "Serial Number",
                                        DiagnosticProvider::PropulsionLine,
                                        LabelType::IdentityUnitSerialNumber );
    DiagnosticTextItem pcuRevision( "Revision",
                                    DiagnosticProvider::PropulsionLine,
                                    LabelType::IdentityUnitRevision );
    DiagnosticTextItem pcuSubassemblyPartNumber( "Subassembly Part Number",
                                                  DiagnosticProvider::PropulsionLine,
                                                  LabelType::IdentitySubAssemblyPartNumber );
    DiagnosticTextItem pcuSubassemblySerialNumber( "Subassembly Serial Number",
                                                    DiagnosticProvider::PropulsionLine,
                                                    LabelType::IdentitySubAssemblySerialNumber );
    DiagnosticTextItem pcuSubassemblyRevision( "Subassembly Revision",
                                                DiagnosticProvider::PropulsionLine,
                                                LabelType::IdentitySubAssemblyRevision );
    DiagnosticTextItem pcuBootloaderVersion( "Bootloader Version",
                                             DiagnosticProvider::PropulsionLine,
                                             HJProtocol::PGNumber::PGNBootloaderVersion );
    DiagnosticTextItem pcuSoftwareVersion( "Software Version",
                                            DiagnosticProvider::PropulsionLine,
                                            AVX3Protocol::PGNumber::PGNSoftwareVersion );
    DiagnosticTextItem pcuPackageVersion( "Package Version",
                                           DiagnosticProvider::PropulsionLine,
                                           HJProtocol::PGNumber::PGNPackageVersion );

    /// Single JCU Unit Health
    /// JCU Unit Health
    DiagnosticTextItem jetControlProviderSignalUnitGUID( "GUID" );
    DiagnosticTextItem jetControlProviderSignalUnitOperatingCondition( "Operating Condition" );
    DiagnosticTextItem jcuSinglePartNumber( "Part Number",
                                            DiagnosticProvider::JetSteering,
                                            LabelType::IdentityUnitPartNumber );
    DiagnosticTextItem jcuSingleSerialNumber( "Serial Number",
                                              DiagnosticProvider::JetSteering,
                                              LabelType::IdentityUnitSerialNumber );
    DiagnosticTextItem jcuSingleRevision( "Revision",
                                          DiagnosticProvider::JetSteering,
                                          LabelType::IdentityUnitRevision );
    DiagnosticTextItem jcuSingleSubassemblyPartNumber( "Subassembly Part Number",
                                                       DiagnosticProvider::JetSteering,
                                                       LabelType::IdentitySubAssemblyPartNumber );
    DiagnosticTextItem jcuSingleSubassemblySerialNumber( "Subassembly Serial Number",
                                                         DiagnosticProvider::JetSteering,
                                                         LabelType::IdentitySubAssemblySerialNumber );
    DiagnosticTextItem jcuSingleSubassemblyRevision( "Subassembly Revision",
                                                      DiagnosticProvider::JetSteering,
                                                      LabelType::IdentitySubAssemblyRevision );
    DiagnosticTextItem jcuSingleBootloaderVersion( "Bootloader Version",
                                                    DiagnosticProvider::JetSteering,
                                                    HJProtocol::PGNumber::PGNBootloaderVersion );
    DiagnosticTextItem jcuSingleSoftwareVersion( "Software Version",
                                                 DiagnosticProvider::JetSteering,
                                                 AVX3Protocol::PGNumber::PGNSoftwareVersion );
    DiagnosticTextItem jcuSinglePackageVersion( "Package Version",
                                                DiagnosticProvider::JetSteering,
                                                HJProtocol::PGNumber::PGNPackageVersion );

    /// Dual JCU Unit Health
    /// JCU1 Unit Health
    DiagnosticTextItem jetControlProviderDualUnit1GUID( "JCU1 GUID" );
    DiagnosticTextItem jetControlProviderDualUnit1OperatingCondition( "JCU1 Operating Condition" );
    DiagnosticTextItem jcuDual1PartNumber( "Part Number",
                                            DiagnosticProvider::JetSteering,
                                            LabelType::IdentityUnitPartNumber );
    DiagnosticTextItem jcuDual1SerialNumber( "Serial Number",
                                             DiagnosticProvider::JetSteering,
                                             LabelType::IdentityUnitSerialNumber );
    DiagnosticTextItem jcuDual1Revision( "Revision",
                                         DiagnosticProvider::JetSteering,
                                         LabelType::IdentityUnitRevision );
    DiagnosticTextItem jcuDual1SubassemblyPartNumber( "Subassembly Part Number",
                                                        DiagnosticProvider::JetSteering,
                                                        LabelType::IdentitySubAssemblyPartNumber );
    DiagnosticTextItem jcuDual1SubassemblySerialNumber( "Subassembly Serial Number",
                                                        DiagnosticProvider::JetSteering,
                                                        LabelType::IdentitySubAssemblySerialNumber );
    DiagnosticTextItem jcuDual1SubassemblyRevision( "Subassembly Revision",
                                                    DiagnosticProvider::JetSteering,
                                                    LabelType::IdentitySubAssemblyRevision );
    DiagnosticTextItem jcuDual1BootloaderVersion( "Bootloader Version",
                                                   DiagnosticProvider::JetSteering,
                                                   HJProtocol::PGNumber::PGNBootloaderVersion );
    DiagnosticTextItem jcuDual1SoftwareVersion( "Software Version",
                                                DiagnosticProvider::JetSteering,
                                                AVX3Protocol::PGNumber::PGNSoftwareVersion );
    DiagnosticTextItem jcuDual1PackageVersion( "Package Version",
                                                DiagnosticProvider::JetSteering,
                                                HJProtocol::PGNumber::PGNPackageVersion );

    /// Dual JCU Unit Health
    /// JCU2 Unit Health
    DiagnosticTextItem jetControlProviderDualUnit2GUID( "JCU2 GUID" );
    DiagnosticTextItem jetControlProviderDualUnit2OperatingCondition( "JCU2 Operating Condition" );
    DiagnosticTextItem jcuDual2PartNumber( "Part Number",
                                            DiagnosticProvider::JetReverse,
                                            LabelType::IdentityUnitPartNumber );
    DiagnosticTextItem jcuDual2SerialNumber( "Serial Number",
                                             DiagnosticProvider::JetReverse,
                                             LabelType::IdentityUnitSerialNumber );
    DiagnosticTextItem jcuDual2Revision( "Revision",
                                         DiagnosticProvider::JetReverse,
                                         LabelType::IdentityUnitRevision );
    DiagnosticTextItem jcuDual2SubassemblyPartNumber( "Subassembly Part Number",
                                                      DiagnosticProvider::JetReverse,
                                                      LabelType::IdentitySubAssemblyPartNumber );
    DiagnosticTextItem jcuDual2SubassemblySerialNumber( "Subassembly Serial Number",
                                                        DiagnosticProvider::JetReverse,
                                                        LabelType::IdentitySubAssemblySerialNumber );
    DiagnosticTextItem jcuDual2SubassemblyRevision( "Subassembly Revision",
                                                    DiagnosticProvider::JetReverse,
                                                    LabelType::IdentitySubAssemblyRevision );
    DiagnosticTextItem jcuDual2BootloaderVersion( "Bootloader Version",
                                                  DiagnosticProvider::JetReverse,
                                                  HJProtocol::PGNumber::PGNBootloaderVersion );
    DiagnosticTextItem jcuDual2SoftwareVersion( "Software Version",
                                                DiagnosticProvider::JetReverse,
                                                AVX3Protocol::PGNumber::PGNSoftwareVersion );
    DiagnosticTextItem jcuDual2PackageVersion( "Package Version",
                                                DiagnosticProvider::JetReverse,
                                                HJProtocol::PGNumber::PGNPackageVersion );


    /// LCU Unit Health
    DiagnosticTextItem localControlProviderUnitGUID( "GUID" );
    DiagnosticTextItem localControlProviderUnitOperatingCondition( "Operating Condition" );
    DiagnosticTextItem lcuPartNumber( "Part Number", "" );
    DiagnosticTextItem lcuSerialNumber( "Serial Number", "" );
    DiagnosticTextItem lcuRevision( "Revision", "" );
    DiagnosticTextItem lcuSubassemblyPartNumber( "Subassembly Part Number", "" );
    DiagnosticTextItem lcuSubassemblySerialNumber( "Subassembly Serial Number", "" );
    DiagnosticTextItem lcuSubassemblyRevision( "Subassembly Revision", "" );
    DiagnosticTextItem lcuBootloaderVersion( "Bootloader Version", "" );
    DiagnosticTextItem lcuSoftwareVersion( "Software Version", "" );
    DiagnosticTextItem lcuPackageVersion( "Package Version", "" );

    /// ESIU Unit Health
    DiagnosticTextItem esiuUnitGUID( "GUID" );
    DiagnosticTextItem esiuOperatingCondition( "ESIU Operating Condition" );
    DiagnosticTextItem esiuPartNumber( "Part Number",
                                        DiagnosticProvider::ElectricalSystemInterface,
                                        LabelType::IdentityUnitPartNumber );
    DiagnosticTextItem esiuSerialNumber( "Serial Number",
                                         DiagnosticProvider::ElectricalSystemInterface,
                                         LabelType::IdentityUnitSerialNumber );
    DiagnosticTextItem esiuRevision( "Revision",
                                     DiagnosticProvider::ElectricalSystemInterface,
                                     LabelType::IdentityUnitRevision );
    DiagnosticTextItem esiuSubassemblyPartNumber( "Subassembly Part Number",
                                                  DiagnosticProvider::ElectricalSystemInterface,
                                                  LabelType::IdentitySubAssemblyPartNumber );
    DiagnosticTextItem esiuSubassemblySerialNumber( "Subassembly Serial Number",
                                                    DiagnosticProvider::ElectricalSystemInterface,
                                                    LabelType::IdentitySubAssemblySerialNumber );
    DiagnosticTextItem esiuSubassemblyRevision( "Subassembly Revision",
                                                DiagnosticProvider::ElectricalSystemInterface,
                                                LabelType::IdentitySubAssemblyRevision );
    DiagnosticTextItem esiuBootloaderVersion( "Bootloader Version",
                                             DiagnosticProvider::ElectricalSystemInterface,
                                             HJProtocol::PGNumber::PGNBootloaderVersion );
    DiagnosticTextItem esiuSoftwareVersion( "Software Version",
                                            DiagnosticProvider::ElectricalSystemInterface,
                                            AVX3Protocol::PGNumber::PGNSoftwareVersion );
    DiagnosticTextItem esiuPackageVersion( "Package Version",
                                           DiagnosticProvider::ElectricalSystemInterface,
                                           HJProtocol::PGNumber::PGNPackageVersion );
}
// Anonymous namespace

void UpdateLocalPropulsionDemand( bool initialisedOK )
{
    if ( !initialisedOK )
    {
        // Not initialised, so don't update yet
        return;
    }

    // We're updating these values directly from our local controller
    const auto& localControlPanel = LocalDemandController::LocalControlPanel();

    localSteeringIncDec.SetValueFromEnumType( localControlPanel.SteeringDemand(), false );
    localReverseIncDec.SetValueFromEnumType( localControlPanel.ReverseDemand(), false );
    localThrottleIncDec.SetValueFromEnumType( localControlPanel.ThrottleDemand(), false );
    localThrottleInc.SetValueFromEnumType( localControlPanel.ThrottleIncrement(), false );
    localThrottleDec.SetValueFromEnumType( localControlPanel.ThrottleDecrement(), false );
}

void UpdatePropulsionLineControlProviderNodeStatus( bool initialisedOK )
{
    if ( !initialisedOK )
    {
        // Not initialised, so don't update yet
        return;
    }

    // Update Propulsion Line Provider status from muxed node
    auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
    auto* pnode = DiagnosticsMonitor::GetMuxOwningNodeFromFunctionProvider( ppropulsionLine );
    if ( pnode != nullptr )
    {
        DiagnosticsMonitor::UpdateSingleNodeStatus( propulsionLineControlProviderUnitGUID, propulsionLineControlProviderUnitOperatingCondition,
            pnode->BaseUnit().UnitGUID(), pnode->OperatingCondition(),
            pnode->NetworkInfo( 0 ), pnode->NetworkInfo( 1 ) );

        // Update the third node if there is one
        // PENDING: a better way to do this? this needs to work for both PCU and CCU. -> find leader???
        auto* ppropulsionLineBackupProviderNode = pnode->BaseUnit().NodeByNumber( 2 );
        if ( ppropulsionLineBackupProviderNode != nullptr )
        {
            DiagnosticsMonitor::UpdateSingleNodeOperatingCondition( propulsionLineBackupProviderOperatingCondition,
                ppropulsionLineBackupProviderNode->OperatingCondition(),
                ppropulsionLineBackupProviderNode->NetworkInfo( 0 ),
                ppropulsionLineBackupProviderNode->NetworkInfo( 1 ) );
        }

    }
}

void UpdateJetControlProviderNodeStatus( bool initialisedOK )
{
    if ( !initialisedOK )
    {
        // Not initialised, so don't update yet
        return;
    }

    auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
    // From here down please read 'steering' as "Steering + Bearing + RPM"; and 'reverse' as "Reverse + JHPU".
    //
    // Normal Jets will have:           Steering + (maybe) Bearing + RPM and Reverse + JHPU;        and they may have 1 or 2 JCUs
    // Steerable Boost Jets will have:  Steering + (maybe) Bearing + RPM and JHPU (*NO* Reverse);   and they may have 1 or 2 JCUs
    // Pure Boost Jets will have:       Bearing + RPM ONLY;                                         and ALWAYS *1* JCU ONLY (the 'Steering' one)
    //
    const auto steeringRef = LCULocalControl::Binding().JetController.SteeringBearingUnitDesignReference;
    const auto reverseRef = LCULocalControl::Binding().JetController.ReverseHydraulicUnitDesignReference;
    const auto* pjetSteeringMuxOwner = DiagnosticsMonitor::GetMuxOwningNodeFromFunctionProvider( ppropulsionLine->JetSteering() );
    const auto* pjetReverseMuxOwner = DiagnosticsMonitor::GetMuxOwningNodeFromFunctionProvider( ppropulsionLine->JetReverse() );

    // Update Jet Control Provider statuses from muxed node(s)
    // We should ALWAYS have a Steering + Bearing + RPM provider - even if we have no actual steering - in that case it will be
    // providing Bearing + RPM ONLY...
    if ( IsInRange( steeringRef ) && ( pjetSteeringMuxOwner != nullptr ) )
    {
        GUID28 steeringNodeGuid = pjetSteeringMuxOwner->BaseUnit().UnitGUID();

        if ( ( steeringRef == reverseRef ) || !IsInRange( reverseRef ) )
        {
            // Single Jet Control Provider unit handles Steering + Bearing + RPM AND Reverse + JHPU; *OR* we have no Reverse + JHPU (and therefore
            // no actual Steering either - just Bearing + RPM)
            DiagnosticsMonitor::UpdateSingleNodeStatus( jetControlProviderSignalUnitGUID, jetControlProviderSignalUnitOperatingCondition, steeringNodeGuid,
                                                        pjetSteeringMuxOwner->OperatingCondition(),
                                                        pjetSteeringMuxOwner->NetworkInfo( 0 ), pjetSteeringMuxOwner->NetworkInfo( 1 ) );
        }
        else
        {
            // We MUST have two Jet Control Provider units to handle
            if ( steeringRef == pjetSteeringMuxOwner->BaseUnit().DesignReference() )
            {
                // It's the Jet Steering + Bearing + RPM Provider unit - update it
                DiagnosticsMonitor::UpdateSingleNodeStatus( jetControlProviderDualUnit1GUID, jetControlProviderDualUnit1OperatingCondition, steeringNodeGuid,
                                                            pjetSteeringMuxOwner->OperatingCondition(),
                                                            pjetSteeringMuxOwner->NetworkInfo( 0 ), pjetSteeringMuxOwner->NetworkInfo( 1 ) );
            }

            if ( ( pjetReverseMuxOwner != nullptr ) &&
                 ( reverseRef == pjetReverseMuxOwner->BaseUnit().DesignReference() ) )
            {
                GUID28 reverseNodeGuid = pjetReverseMuxOwner->BaseUnit().UnitGUID();

                // It's the Jet Reverse + JHPU Provider unit - update it
                DiagnosticsMonitor::UpdateSingleNodeStatus( jetControlProviderDualUnit2GUID, jetControlProviderDualUnit2OperatingCondition, reverseNodeGuid,
                                                            pjetReverseMuxOwner->OperatingCondition(),
                                                            pjetReverseMuxOwner->NetworkInfo( 0 ), pjetReverseMuxOwner->NetworkInfo( 1 ) );

            }
        }
    }
}

void UpdateLocalDemandControlProviderUnitStatus( bool initialisedOK )
{
    if ( !initialisedOK )
    {
        // Not initialised, so don't update yet
        return;
    }

    auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
    // Update the Local Demand Control Provider unit
    if ( ( ppropulsionLine != nullptr ) &&
        ( ppropulsionLine->LocalDemandController() != nullptr ) &&
        ( ppropulsionLine->LocalDemandController()->BoundUnit() != nullptr ) )
    {
        const auto* pnode = ppropulsionLine->LocalDemandController()->BoundUnit()->NodeByNumber( 0 );
        if ( pnode != nullptr )
        {
            DiagnosticsMonitor::UpdateSingleNodeStatus( localControlProviderUnitGUID, localControlProviderUnitOperatingCondition,
                                                        pnode->BaseUnit().UnitGUID(), pnode->OperatingCondition(), pnode->NetworkInfo( 0 ), nullptr );
        }
    }
}

void UpdateElectricMachineInterfaceProviderUnitStatus( bool initialisedOK )
{
    if ( !initialisedOK )
    {
        // Not initialised, so don't update yet
        return;
    }

    if ( auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
         ppropulsionLine != nullptr )
    {
        if ( auto* emInterface = ppropulsionLine->ElectricMachineInterfaces().ItemIfExists( 0 );
             emInterface != nullptr )
        {
            const auto* unit = emInterface->BoundUnit();

            if ( const auto* esiuUnit = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::ElectricalSystemInterfaceUnit>( unit );
                 esiuUnit != nullptr )
            {
                const auto& node = esiuUnit->ControlInterfaceNode();
                DiagnosticsMonitor::UpdateSingleNodeStatus( esiuUnitGUID,
                                                            esiuOperatingCondition,
                                                            node.BaseUnit().UnitGUID(), node.OperatingCondition(),
                                                            node.NetworkInfo( 0 ), node.NetworkInfo( 1 ) );
            }
        }
    }
}

///////////////////////////

// Class Implementation
void DiagnosticsMonitor::Init()
{
    //PENDING: Ticket #9364. In SDU it hides jet sensors that are "NotFitted". It would be good to have the same logic in LCU.

    // We're running on an LCU, so filter the Extended ASCII characters out of the unit strings
    DiagnosticItemBase::SetUnitsInclusion(HamJet::Data::Utilities::Convert::UnitsInclusion::IncludeASCII);

    ClearScreenItems();

    // Init is called on every Node Record Load. Assuming this Parameter is actually Configuration, and remains in the Node Record,
    // we can depend on this to catch any changes at runtime.
    const bool shaftBrakeIsFitted = ( LCULocalControlParameters::ShaftBrakeConfiguration() != HJTypes::ShaftBrakeConfiguration::NotFitted );
    const auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
    const bool gearboxIsFitted = ( ( ppropulsionLine != nullptr ) && ( ppropulsionLine->Gearbox() != nullptr ) );
    const bool isElectricOrSeries = Utilities::PropulsionIsElectricOnly( LCULocalControlParameters::PropulsionType() );
    // Add items to screen lists in the desired order of display

    // Add PCU Power Screen Items
    PCUPowerScreenItems.Add( supplyAStatus );
    PCUPowerScreenItems.Add( supplyAVoltage );
    PCUPowerScreenItems.Add( supplyBStatus );
    PCUPowerScreenItems.Add( supplyBVoltage );
    PCUPowerScreenItems.Add( powerOutputPropulsionLineBusA24V );
    PCUPowerScreenItems.Add( powerOutputPropulsionLineBusB24V );
    PCUPowerScreenItems.Add( powerOutputPropulsionLineBusA48V );
    PCUPowerScreenItems.Add( powerOutputPropulsionLineBusB48V );
    PCUPowerScreenItems.Add( powerOutputSystemRingBus24V );
    PCUPowerScreenItems.Add( powerOutputSystemRingBus48V );
    PCUPowerScreenItems.Add( powerOutputGearboxExternal24V );
    SlowDownUpdateRateIfNeeded( PCUPowerScreenItems );

    // Add Hydraulic Oil Screen Items
    JetHydraulicOilScreenItems.Add( hydraulicOilLevel );
    JetHydraulicOilScreenItems.Add( hydraulicOilLevelOK );
    JetHydraulicOilScreenItems.Add( hydraulicOilPressure );
    JetHydraulicOilScreenItems.Add( hydraulicOilPressureOK );
    JetHydraulicOilScreenItems.Add( hydraulicOilTemperature );
    JetHydraulicOilScreenItems.Add( hydraulicOilTemperatureOK );
    SlowDownUpdateRateIfNeeded( JetHydraulicOilScreenItems );

    // Add Jet Bearing Oil Items
    JetBearingOilScreenItems.Add( bearingOilLevel );
    JetBearingOilScreenItems.Add( bearingOilLevelOK );
    JetBearingOilScreenItems.Add( bearingOilPressure );
    JetBearingOilScreenItems.Add( bearingOilPressureOK );
    JetBearingOilScreenItems.Add( bearingOilTemperature );
    JetBearingOilScreenItems.Add( bearingOilTemperatureOK );
    SlowDownUpdateRateIfNeeded( JetBearingOilScreenItems );

    // Add Jet Shaft Speed Items
    // Note: ordering is consistent between this, the PCUJetShaftScreenItems, and the
    // PropulsionLineStatusViewModel's Jet Shaft Feedback. If you re-order one, think about re-ordering all.
    if ( gearboxIsFitted )
    {
        JetShaftSpeedScreenItems.Add( gearboxState );
    }
    else if ( isElectricOrSeries )
    {
        JetShaftSpeedScreenItems.Add( shaftEngagementOutput );
    }
    // else: No Shaft Engagement control
    JetShaftSpeedScreenItems.Add( jetShaftSpeed );
    if ( shaftBrakeIsFitted )
    {
        JetShaftSpeedScreenItems.Add( shaftBrakeStatus );
    }
    JetShaftSpeedScreenItems.Add( hydraulicOilPressure );
    SlowDownUpdateRateIfNeeded( JetShaftSpeedScreenItems );

    // Add Jet Steering Screen Items (Note: screen will never be visited if Steering isn't Fitted, so no need for conditional population)
    JetSteeringScreenItems.Add( backupSteeringIncDec );
    JetSteeringScreenItems.Add( localSteeringIncDec );
    JetSteeringScreenItems.Add( jetSteeringOutput );
    JetSteeringScreenItems.Add( jetSteeringFeedback );
    JetSteeringScreenItems.Add( jetSteeringFailedFlags );
    JetSteeringScreenItems.Add( jetSteeringDegradedFlags );
    JetSteeringScreenItems.Add( jetSteeringSensor );
    JetSteeringScreenItems.Add( jetSteeringControllerOutput );
    SlowDownUpdateRateIfNeeded( JetSteeringScreenItems );

    // Add Jet Reverse Screen Items (Note: screen will never be visited if Reverse isn't Fitted, so no need for conditional population)
    JetReverseScreenItems.Add( backupReverseIncDec );
    JetReverseScreenItems.Add( localReverseIncDec );
    JetReverseScreenItems.Add( jetReverseOutput );
    JetReverseScreenItems.Add( jetReverseFeedback );
    JetReverseScreenItems.Add( jetReverseFailedFlags );
    JetReverseScreenItems.Add( jetReverseDegradedFlags );
    JetReverseScreenItems.Add( jetReverseSensor );
    JetReverseScreenItems.Add( jetReverseControllerOutput );
    SlowDownUpdateRateIfNeeded( JetReverseScreenItems );

    // Add PCU Engine Inc/Dec Screen Items (Note: screen will never be visited if Engine isn't Fitted, so no need for conditional population)
    PCUEngineINCDECScreenItems.Add( backupThrottleIncDec );
    PCUEngineINCDECScreenItems.Add( backupThrottleInc );
    PCUEngineINCDECScreenItems.Add( backupThrottleDec );
    PCUEngineINCDECScreenItems.Add( localThrottleIncDec );
    PCUEngineINCDECScreenItems.Add( localThrottleInc );
    PCUEngineINCDECScreenItems.Add( localThrottleDec );
    SlowDownUpdateRateIfNeeded( PCUEngineINCDECScreenItems );

    // Add PCU Engine Throttle Screen Items (Note: screen will never be visited if Engine isn't Fitted, so no need for conditional population)
    PCUEngineThrottleScreenItems.Add( throttleFeedback );
    PCUEngineThrottleScreenItems.Add( engineRPM );
    PCUEngineThrottleScreenItems.Add( selectedThrottleSurface );
    PCUEngineThrottleScreenItems.Add( primaryThrottleVoltage );
    PCUEngineThrottleScreenItems.Add( secondaryThrottleVoltage );
    PCUEngineThrottleScreenItems.Add( primaryThrottleCurrent );
    PCUEngineThrottleScreenItems.Add( secondaryThrottleCurrent );
    PCUEngineThrottleScreenItems.Add( primaryThrottleFrequency);
    PCUEngineThrottleScreenItems.Add( secondaryThrottleFrequency );
    PCUEngineThrottleScreenItems.Add( primaryThrottleDutyCycle );
    PCUEngineThrottleScreenItems.Add( secondaryThrottleDutyCycle );
    SlowDownUpdateRateIfNeeded( PCUEngineThrottleScreenItems );

    PCURelayScreenItems.Add( auxiliaryRelay1 );
    PCURelayScreenItems.Add( auxiliaryRelay2 );
    PCURelayScreenItems.Add( idleSwitch1 );
    PCURelayScreenItems.Add( idleSwitch2 );
    SlowDownUpdateRateIfNeeded( PCURelayScreenItems );

    // Add PCU Gearbox Screen Items (Note: screen will never be visited if Gearbox isn't Fitted, so no need for conditional population)
    PCUGearboxScreenItems.Add( engineRPM );
    PCUGearboxScreenItems.Add( gearboxState );
    PCUGearboxScreenItems.Add( jetShaftSpeed );
    PCUGearboxScreenItems.Add( gearboxDriveOutputCurrent );
    PCUGearboxScreenItems.Add( gearboxNeutralOutputCurrent );
    PCUGearboxScreenItems.Add( gearboxBackflushOutputCurrent );
    SlowDownUpdateRateIfNeeded( PCUGearboxScreenItems );

    // Add PCU Shaft Brake Screen Items
    // Note: ordering is consistent between this, the JetShaftSpeedScreenItems, and the
    // PropulsionLineStatusViewModel's Jet Shaft Feedback. If you re-order one, think about re-ordering all.
    if ( gearboxIsFitted )
    {
        PCUJetShaftScreenItems.Add( gearboxState );
    }
    else if ( isElectricOrSeries )
    {
        PCUJetShaftScreenItems.Add( shaftEngagementOutput );
    }
    // else: No Shaft Engagement control
    PCUJetShaftScreenItems.Add( jetShaftSpeed );
    if ( shaftBrakeIsFitted )
    {
        PCUJetShaftScreenItems.Add( shaftBrakeStatus );
    }
    SlowDownUpdateRateIfNeeded( PCUJetShaftScreenItems );

    // Add PCU Unit Health Screen Items
    PCUUnitHealthScreenItems.Add( propulsionLineControlProviderUnitGUID );
    PCUUnitHealthScreenItems.Add( propulsionLineControlProviderUnitOperatingCondition );
    PCUUnitHealthScreenItems.Add( propulsionLineBackupProviderOperatingCondition );
    PCUUnitHealthScreenItems.Add( pcuPartNumber );
    PCUUnitHealthScreenItems.Add( pcuSerialNumber );
    PCUUnitHealthScreenItems.Add( pcuRevision );
    PCUUnitHealthScreenItems.Add( pcuSubassemblyPartNumber );
    PCUUnitHealthScreenItems.Add( pcuSubassemblySerialNumber );
    PCUUnitHealthScreenItems.Add( pcuSubassemblyRevision );
    PCUUnitHealthScreenItems.Add( pcuBootloaderVersion );
    PCUUnitHealthScreenItems.Add( pcuSoftwareVersion );
    PCUUnitHealthScreenItems.Add( pcuPackageVersion );
    SlowDownUpdateRateIfNeeded( PCUUnitHealthScreenItems );

    // Can't Init JCU diagnostics without a node record
    if ( LCULocalControl::NodeRecordExists() && LCULocalControl::Binding().JetControllerIsFitted )
    {
        // From here down please read 'steering' as "Steering + Bearing + RPM"; and 'reverse' as "Reverse + JHPU".
        //
        // Normal Jets will have:           Steering + (maybe) Bearing + RPM and Reverse + JHPU;        and they may have 1 or 2 JCUs
        // Steerable Boost Jets will have:  Steering + (maybe) Bearing + RPM and JHPU (*NO* Reverse);   and they may have 1 or 2 JCUs
        // Pure Boost Jets will have:       Bearing + RPM ONLY;                                         and ALWAYS *1* JCU ONLY (the 'Steering' one)
        //
        const AVX3Types::DesignReference steeringRef = LCULocalControl::Binding().JetController.SteeringBearingUnitDesignReference;
        const AVX3Types::DesignReference reverseRef = LCULocalControl::Binding().JetController.ReverseHydraulicUnitDesignReference;

        // Jet Steering system function also owns Sources for Bearing + RPM Sensors.
        const bool steeringFunctionHasProvider = IsInRange( steeringRef );
        // Jet Reverse system function also owns Sources for Hydraulic Oil Sensors.
        const bool reverseFunctionHasProvider = IsInRange( reverseRef );

        // Only add if required providers are bound correctly
        // We should ALWAYS have a Steering + Bearing + RPM provider - even if we have no actual steering - in that case it will be
        // providing Bearing + RPM ONLY...
        if ( steeringFunctionHasProvider )
        {
            // PENDING: These could (should?) be split into two screens separating JCU1 and 2, However,
            // we need to add a feature to the menu system to supporting show/hide of menus to achieve this ...

            if ( ( steeringRef == reverseRef ) || !reverseFunctionHasProvider )
            {
                // Same JCU does both jobs; *OR* we have no Reverse + JHPU (and therefore no actual Steering either - just Bearing + RPM)
                // Just add the one...

                // Add JCU Unit Health Screen Items
                JCUUnitHealthScreenItems.Add( jetControlProviderSignalUnitGUID );
                JCUUnitHealthScreenItems.Add( jetControlProviderSignalUnitOperatingCondition );
                JCUUnitHealthScreenItems.Add( jcuSinglePartNumber );
                JCUUnitHealthScreenItems.Add( jcuSingleSerialNumber );
                JCUUnitHealthScreenItems.Add( jcuSingleRevision );
                JCUUnitHealthScreenItems.Add( jcuSingleSubassemblyPartNumber );
                JCUUnitHealthScreenItems.Add( jcuSingleSubassemblySerialNumber );
                JCUUnitHealthScreenItems.Add( jcuSingleSubassemblyRevision );
                JCUUnitHealthScreenItems.Add( jcuSingleBootloaderVersion );
                JCUUnitHealthScreenItems.Add( jcuSingleSoftwareVersion );
                JCUUnitHealthScreenItems.Add( jcuSinglePackageVersion );
                SlowDownUpdateRateIfNeeded( JCUUnitHealthScreenItems );

                // Add Jet Power Screen Items
                JetPowerScreenItems.Add( jcuSinglePowerInput48V );
                JetPowerScreenItems.Add( jcuSinglePowerOutputPosition5V );
                JetPowerScreenItems.Add( jcuSinglePowerOutputSensor5V );
                JetPowerScreenItems.Add( jcuSinglePowerOutputJHPU5V );
                JetPowerScreenItems.Add( jcuSinglePowerOutputFlex12V );
                JetPowerScreenItems.Add( jcuSinglePowerOutputRPM12V );
                JetPowerScreenItems.Add( jcuSinglePowerInternal13V6 );
                SlowDownUpdateRateIfNeeded( JetPowerScreenItems );
            }
            else
            {
                // We MUST have Dual JCUs present, add the dual JCUs

                // Add JCU Unit Health Screen Items
                JCUUnitHealthScreenItems.Add( jetControlProviderDualUnit1GUID );
                JCUUnitHealthScreenItems.Add( jetControlProviderDualUnit1OperatingCondition );
                JCUUnitHealthScreenItems.Add( jcuDual1PartNumber );
                JCUUnitHealthScreenItems.Add( jcuDual1SerialNumber );
                JCUUnitHealthScreenItems.Add( jcuDual1Revision );
                JCUUnitHealthScreenItems.Add( jcuDual1SubassemblyPartNumber );
                JCUUnitHealthScreenItems.Add( jcuDual1SubassemblySerialNumber );
                JCUUnitHealthScreenItems.Add( jcuDual1SubassemblyRevision );
                JCUUnitHealthScreenItems.Add( jcuDual1BootloaderVersion );
                JCUUnitHealthScreenItems.Add( jcuDual1SoftwareVersion );
                JCUUnitHealthScreenItems.Add( jcuDual1PackageVersion );

                JCUUnitHealthScreenItems.Add( jetControlProviderDualUnit2GUID );
                JCUUnitHealthScreenItems.Add( jetControlProviderDualUnit2OperatingCondition );
                JCUUnitHealthScreenItems.Add( jcuDual2PartNumber );
                JCUUnitHealthScreenItems.Add( jcuDual2SerialNumber );
                JCUUnitHealthScreenItems.Add( jcuDual2Revision );
                JCUUnitHealthScreenItems.Add( jcuDual2SubassemblyPartNumber );
                JCUUnitHealthScreenItems.Add( jcuDual2SubassemblySerialNumber );
                JCUUnitHealthScreenItems.Add( jcuDual2SubassemblyRevision );
                JCUUnitHealthScreenItems.Add( jcuDual2BootloaderVersion );
                JCUUnitHealthScreenItems.Add( jcuDual2SoftwareVersion );
                JCUUnitHealthScreenItems.Add( jcuDual2PackageVersion );

                SlowDownUpdateRateIfNeeded( JCUUnitHealthScreenItems );

                // Add Jet Power Screen Items
                JetPowerScreenItems.Add( jcuDual1PowerInput48V );
                JetPowerScreenItems.Add( jcuDual1PowerOutputPosition5V );
                JetPowerScreenItems.Add( jcuDual1PowerOutputSensor5V );
                JetPowerScreenItems.Add( jcuDual1PowerOutputJHPU5V );
                JetPowerScreenItems.Add( jcuDual1PowerOutputFlex12V );
                JetPowerScreenItems.Add( jcuDual1PowerOutputRPM12V );
                JetPowerScreenItems.Add( jcuDual1PowerInternal13V6 );

                JetPowerScreenItems.Add( jcuDual2PowerInput48V );
                JetPowerScreenItems.Add( jcuDual2PowerOutputPosition5V );
                JetPowerScreenItems.Add( jcuDual2PowerOutputSensor5V );
                JetPowerScreenItems.Add( jcuDual2PowerOutputJHPU5V );
                JetPowerScreenItems.Add( jcuDual2PowerOutputFlex12V );
                JetPowerScreenItems.Add( jcuDual2PowerOutputRPM12V );
                JetPowerScreenItems.Add( jcuDual2PowerInternal13V6 );

                SlowDownUpdateRateIfNeeded( JetPowerScreenItems );
            }
        }

        // Configure diagnostic items. Setting `isFitted` helps in displaying correct text in the LCU screen.
        // A valid design reference indicates that there is a unit providing the system function and therefore the
        // diagnostic item is fitted.
        // The list may expand
        // Jet Reverse system function also owns Sources for Hydraulic Oil Sensors.
        hydraulicOilLevel.SetIsFitted( reverseFunctionHasProvider );
        hydraulicOilLevelOK.SetIsFitted( reverseFunctionHasProvider );
        hydraulicOilPressure.SetIsFitted( reverseFunctionHasProvider );
        hydraulicOilPressureOK.SetIsFitted( reverseFunctionHasProvider );
        hydraulicOilTemperature.SetIsFitted( reverseFunctionHasProvider );
        hydraulicOilTemperatureOK.SetIsFitted( reverseFunctionHasProvider );

        // Jet Steering system function also owns Sources for Bearing + RPM Sensors.
        bearingOilLevel.SetIsFitted( steeringFunctionHasProvider );
        bearingOilLevelOK.SetIsFitted( steeringFunctionHasProvider );
        bearingOilPressure.SetIsFitted( steeringFunctionHasProvider );
        bearingOilPressureOK.SetIsFitted( steeringFunctionHasProvider );
        bearingOilTemperature.SetIsFitted( steeringFunctionHasProvider );
        bearingOilTemperatureOK.SetIsFitted( steeringFunctionHasProvider );
    }

    // Add LCU Unit Health Screen Items
    LCUUnitHealthScreenItems.Add( localControlProviderUnitGUID );
    LCUUnitHealthScreenItems.Add( localControlProviderUnitOperatingCondition );
    LCUUnitHealthScreenItems.Add( lcuPartNumber );
    LCUUnitHealthScreenItems.Add( lcuSerialNumber );
    LCUUnitHealthScreenItems.Add( lcuRevision );
    LCUUnitHealthScreenItems.Add( lcuSubassemblyPartNumber );
    LCUUnitHealthScreenItems.Add( lcuSubassemblySerialNumber );
    LCUUnitHealthScreenItems.Add( lcuSubassemblyRevision );
    LCUUnitHealthScreenItems.Add( lcuBootloaderVersion );
    LCUUnitHealthScreenItems.Add( lcuSoftwareVersion );
    LCUUnitHealthScreenItems.Add( lcuPackageVersion );
    SlowDownUpdateRateIfNeeded( LCUUnitHealthScreenItems );

    // Initialise the Version info for this LCU
    lcuPartNumber.SetValueText( (const char*)NodeIdentity::UnitPartNumber() );
    lcuSerialNumber.SetValueText( (const char*)NodeIdentity::UnitSerialNumber() );
    lcuRevision.SetValueText( (const char*)NodeIdentity::UnitRevision() );
    lcuSubassemblyPartNumber.SetValueText( (const char*)NodeIdentity::SubAssemblyPartNumber() );
    lcuSubassemblySerialNumber.SetValueText( (const char*)NodeIdentity::SubAssemblySerialNumber() );
    lcuSubassemblyRevision.SetValueText( (const char*)NodeIdentity::SubAssemblyRevision() );

    char versionBuffer[Version::MaxStringLength];
    NodeIdentity::BootloaderVersion().ToString( versionBuffer );
    lcuBootloaderVersion.SetValueText( versionBuffer );

    NodeIdentity::ApplicationVersion().ToString( versionBuffer );
    lcuSoftwareVersion.SetValueText( versionBuffer );

    char packageVersionBuffer[PackageVersion::MaxStringLength];
    NodeIdentity::PackageVersion().ToString( packageVersionBuffer );
    lcuPackageVersion.SetValueText( packageVersionBuffer );

    // Add ESIU Unit Health Screen Items
    ESIUUnitHealthScreenItems.Add( esiuUnitGUID );
    ESIUUnitHealthScreenItems.Add( esiuOperatingCondition );
    ESIUUnitHealthScreenItems.Add( esiuPartNumber );
    ESIUUnitHealthScreenItems.Add( esiuSerialNumber );
    ESIUUnitHealthScreenItems.Add( esiuRevision );
    ESIUUnitHealthScreenItems.Add( esiuSubassemblyPartNumber );
    ESIUUnitHealthScreenItems.Add( esiuSubassemblySerialNumber );
    ESIUUnitHealthScreenItems.Add( esiuSubassemblyRevision );
    ESIUUnitHealthScreenItems.Add( esiuBootloaderVersion );
    ESIUUnitHealthScreenItems.Add( esiuSoftwareVersion );
    ESIUUnitHealthScreenItems.Add( esiuPackageVersion );
    SlowDownUpdateRateIfNeeded( ESIUUnitHealthScreenItems );

    // All systems are Go
    _initialisedOK = true;
}

DiagnosticsMonitor::DiagnosticItems* DiagnosticsMonitor::RelevantDiagnosticItems( uint32_t categoryToGet,
                                                                                  PropulsionLineLocation location /* = PropulsionLineLocation::Unknown */ )
{
    // Local control does not use PropulsionLineLocation.
    _DEBUG_ASSERT_( location == PropulsionLineLocation::Unknown );

    switch ( static_cast<DiagnosticScreenCategory>(categoryToGet) )
    {
        case DiagnosticScreenCategory::PCUPower:
            return &PCUPowerScreenItems;

        case DiagnosticScreenCategory::PCUEngineINCDEC:
            // This screen uses locally created Propulsion Demand, so it must be updated manually
            UpdateLocalPropulsionDemand( _initialisedOK );
            return &PCUEngineINCDECScreenItems;

        case DiagnosticScreenCategory::PCUEngineThrottle:
            return &PCUEngineThrottleScreenItems;

        case DiagnosticScreenCategory::PCUGearbox:
            return &PCUGearboxScreenItems;

        case DiagnosticScreenCategory::PCUJetShaft:
            return &PCUJetShaftScreenItems;

        case DiagnosticScreenCategory::PCURelays:
            return &PCURelayScreenItems;

        case DiagnosticScreenCategory::JCUJetPower:
            return &JetPowerScreenItems;

        case DiagnosticScreenCategory::JCUJetHydraulicOil:
            return &JetHydraulicOilScreenItems;

        case DiagnosticScreenCategory::JCUJetBearingOil:
            return &JetBearingOilScreenItems;

        case DiagnosticScreenCategory::JCUJetSteering:
            // This screen uses locally created Propulsion Demand, so it must be updated manually
            UpdateLocalPropulsionDemand( _initialisedOK );
            return &JetSteeringScreenItems;

        case DiagnosticScreenCategory::JCUJetReverse:
            // This screen uses locally created Propulsion Demand, so it must be updated manually
            UpdateLocalPropulsionDemand( _initialisedOK );
            return &JetReverseScreenItems;

        case DiagnosticScreenCategory::JCUJetShaftSpeed:
            return &JetShaftSpeedScreenItems;

        case DiagnosticScreenCategory::PCUUnitHealth:
            // This screen uses locally tracked Node info, so it must be updated manually
            UpdatePropulsionLineControlProviderNodeStatus( _initialisedOK );
            return &PCUUnitHealthScreenItems;

        case DiagnosticScreenCategory::JCUUnitHealth:
            // This screen uses locally tracked Node info, so it must be updated manually
            UpdateJetControlProviderNodeStatus( _initialisedOK );
            return &JCUUnitHealthScreenItems;

        case DiagnosticScreenCategory::LCUUnitHealth:
            // This screen uses locally tracked Node info, so it must be updated manually
            UpdateLocalDemandControlProviderUnitStatus( _initialisedOK );
            return &LCUUnitHealthScreenItems;

        case DiagnosticScreenCategory::ESIUUnitHealth:
            // This screen uses locally tracked Node info, so it must be updated manually
            UpdateElectricMachineInterfaceProviderUnitStatus( _initialisedOK );
            return &ESIUUnitHealthScreenItems;

        case DiagnosticScreenCategory::None:
        default:
            return nullptr;
    }
}

void DiagnosticsMonitor::UpdateRelevantDiagnosticItems( uint32_t categoryToUpdate )
{
    switch ( static_cast<DiagnosticScreenCategory>( categoryToUpdate ) )
    {
    case DiagnosticScreenCategory::PCUEngineINCDEC:
    case DiagnosticScreenCategory::JCUJetSteering:
    case DiagnosticScreenCategory::JCUJetReverse:
        // This screen uses locally created Propulsion Demand, so it must be updated manually
        UpdateLocalPropulsionDemand( _initialisedOK );
        break;

    case DiagnosticScreenCategory::PCUUnitHealth:
        // This screen uses locally tracked Node info, so it must be updated manually
        UpdatePropulsionLineControlProviderNodeStatus( _initialisedOK );
        break;

    case DiagnosticScreenCategory::JCUUnitHealth:
        // This screen uses locally tracked Node info, so it must be updated manually
        UpdateJetControlProviderNodeStatus( _initialisedOK );
        break;

    case DiagnosticScreenCategory::LCUUnitHealth:
        // This screen uses locally tracked Node info, so it must be updated manually
        UpdateLocalDemandControlProviderUnitStatus( _initialisedOK );
        break;

    case DiagnosticScreenCategory::ESIUUnitHealth:
        // This screen uses locally tracked Node info, so it must be updated manually
        UpdateElectricMachineInterfaceProviderUnitStatus( _initialisedOK );
        break;

    case DiagnosticScreenCategory::None:
    default:
        // Do nothing
        break;
    }
}

const SystemModels::AVX3::NodeNetworkInfo* DiagnosticsMonitor::GetNetworkInfo( DiagnosticProvider diagnosticProvider )
{
    const SystemModels::AVX3::NodeNetworkInfo* pnetworkInfo = nullptr;
    switch ( diagnosticProvider )
    {
        case DiagnosticProvider::PropulsionLine:
            {
                auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
                if ( ppropulsionLine != nullptr )
                {
                    auto* pnode = GetMuxOwningNodeFromFunctionProvider( ppropulsionLine );
                    if ( pnode != nullptr )
                    {
                        pnetworkInfo = pnode->FirstPresentNetworkInfo();
                    }
                }
            }
            break;

        case DiagnosticProvider::JetSteering:
            {
                auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
                if ( ppropulsionLine != nullptr )
                {
                    auto* pnode = GetMuxOwningNodeFromFunctionProvider( ppropulsionLine->JetSteering() );
                    if ( pnode != nullptr )
                    {
                        pnetworkInfo = pnode->FirstPresentNetworkInfo();
                    }
                }
            }
            break;

        case DiagnosticProvider::JetReverse:
            {
                auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
                if ( ppropulsionLine != nullptr )
                {
                    auto* pnode = GetMuxOwningNodeFromFunctionProvider( ppropulsionLine->JetReverse() );
                    if ( pnode != nullptr )
                    {
                        pnetworkInfo = pnode->FirstPresentNetworkInfo();
                    }
                }
            }
            break;
        case DiagnosticProvider::ElectricalSystemInterface:
            {
                if ( auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Context::PropulsionLineLocation() );
                     ppropulsionLine != nullptr )
                {
                    if ( auto* emInterface = ppropulsionLine->ElectricMachineInterfaces().ItemIfExists( 0 );
                         emInterface != nullptr )
                    {
                        const auto* unit = emInterface->BoundUnit();

                        if ( const auto* esiuUnit = SystemModels::AVX3::Caster::Cast<SystemModels::AVX3::ElectricalSystemInterfaceUnit>( unit );
                             esiuUnit != nullptr )
                        {
                            const auto& esiuControlInterfaceNode = esiuUnit->ControlInterfaceNode();
                            return esiuControlInterfaceNode.FirstPresentNetworkInfo();
                        }
                    }
                }
            }
            break;
        default:
            _DEBUG_ASSERT_INFO_( false, "DiagnosticProvider not supported in DiagnosticsMonitor::GetNetworkInfo()" );
            break;
    }

    return pnetworkInfo;
}

void LocalDiagnosticsMonitor::HandleSupplyABStatusUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                      const SystemModels::AVX3::SourceEvents& eventFlags )
{
    supplyAStatus.SetValueFromEnumSource( propulsionLine.SupplyAStatus(), Discrete::Error );
    supplyAVoltage.SetValueFromSource( propulsionLine.SupplyAVoltage() );

    supplyBStatus.SetValueFromEnumSource( propulsionLine.SupplyBStatus(), Discrete::Error );
    supplyBVoltage.SetValueFromSource( propulsionLine.SupplyBVoltage() );
}

void LocalDiagnosticsMonitor::HandleJetHydraulicOilSensorsUpdated( SystemModels::AVX3::JetReverse& owner,
                                                                   const SystemModels::AVX3::SourceEvents& eventFlags )
{
    SystemModels::AVX3::JetReverse& jetReverse = owner;

    hydraulicOilLevel.SetValueFromSource( jetReverse.HydraulicOilLevel() );
    hydraulicOilLevelOK.SetValueFromSource( jetReverse.HydraulicOilLevelOK(),
                                             ( jetReverse.HydraulicOilLevel().Equals( PercentageShort::NotFitted ) ) );

    hydraulicOilPressure.SetValueFromSource( jetReverse.HydraulicOilPressure() );
    hydraulicOilPressureOK.SetValueFromSource( jetReverse.HydraulicOilPressureOK(),
                                                ( jetReverse.HydraulicOilPressure().Equals( PressureShort::NotFitted ) ) );

    hydraulicOilTemperature.SetValueFromSource( jetReverse.HydraulicOilTemperature() );
    hydraulicOilTemperatureOK.SetValueFromSource( jetReverse.HydraulicOilTemperatureOK(),
                                                   ( jetReverse.HydraulicOilTemperature().Equals( TemperatureBipolarShortish::NotFitted ) ) );
}

void LocalDiagnosticsMonitor::HandleJetBearingOilSensorsUpdated( SystemModels::AVX3::JetSteering& owner,
                                                            const SystemModels::AVX3::SourceEvents& eventFlags )
{
    SystemModels::AVX3::JetSteering& jetSteering = owner;

    bearingOilLevel.SetValueFromSource( jetSteering.BearingOilLevel() );
    bearingOilLevelOK.SetValueFromSource( jetSteering.BearingOilLevelOK(),
                                           ( jetSteering.BearingOilLevel().Equals( PercentageShort::NotFitted ) ) );

    bearingOilPressure.SetValueFromSource( jetSteering.BearingOilPressure() );
    bearingOilPressureOK.SetValueFromSource( jetSteering.BearingOilPressureOK(),
                                              ( jetSteering.BearingOilPressure().Equals( PressureShort::NotFitted ) ) );

    bearingOilTemperature.SetValueFromSource( jetSteering.BearingOilTemperature() );
    bearingOilTemperatureOK.SetValueFromSource( jetSteering.BearingOilTemperatureOK(),
                                                 ( jetSteering.BearingOilTemperature().Equals( TemperatureBipolarShortish::NotFitted ) ) );
}

void LocalDiagnosticsMonitor::HandleIndicationFeedbackUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                               const SystemModels::AVX3::SourceEvents& eventFlags )
{
    jetShaftSpeed.SetValueFromSource( propulsionLine.IndicationJetShaftSpeedFeedback() );
    jetSteeringFeedback.SetValueFromSource( propulsionLine.IndicationSteeringFeedback() );
    jetReverseFeedback.SetValueFromSource( propulsionLine.IndicationReverseFeedback() );
}

void LocalDiagnosticsMonitor::HandlePropulsionOutputUpdated( SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                             const SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only THIS Propulsion-Line is bound so this MUST be for us...

    const auto gearState = propulsionOutputController.PhysicalGearboxOutput().Value( GearboxState::Unknown );
    const bool highRatio = propulsionOutputController.GearboxHighRatioOutput().Equals( HJTypes::Discrete::On );
    gearboxState.SetValueViaFormat( "%s%s", HJTypes::ToString( gearState ), highRatio ? "-2" : "" );

    shaftEngagementOutput.SetValueFromEnumSource( propulsionOutputController.ShaftEngagementOutput(), GearboxState::Unknown );
    jetReverseOutput.SetValueFromSource( propulsionOutputController.LinearReverseOutput() );
    jetSteeringOutput.SetValueFromSource( propulsionOutputController.LinearSteeringOutput() );
}

void LocalDiagnosticsMonitor::HandleBackupPropulsionDemandUpdated( SystemModels::AVX3::BackupDemandController& backupDemandController,
                                                                   const SystemModels::AVX3::SourceEvents& eventFlags )
{
    backupSteeringIncDec.SetValueFromEnumSource( backupDemandController.BackupSteeringIncDecDemand(), IncDec::Invalid );
    backupReverseIncDec.SetValueFromEnumSource( backupDemandController.BackupReverseIncDecDemand(), IncDec::Invalid );
    backupThrottleIncDec.SetValueFromEnumSource( backupDemandController.BackupThrottleIncDecDemand(), IncDec::Invalid );
    backupThrottleInc.SetValueFromEnumSource( backupDemandController.BackupThrottleIncrementDemand(), Discrete::Error );
    backupThrottleDec.SetValueFromEnumSource( backupDemandController.BackupThrottleDecrementDemand(), Discrete::Error );
}

void LocalDiagnosticsMonitor::HandleControlThrottleFeedbackUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                    const SystemModels::AVX3::SourceEvents& eventFlags )
{
    throttleFeedback.SetValueFromSource( propulsionLine.ControlThrottleFeedback() );
}

void LocalDiagnosticsMonitor::HandlePropulsionLineModeUpdated( SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                               const SystemModels::AVX3::SourceEvents& eventFlags )
{
    shaftBrakeStatus.SetValueFromEnumSource( propulsionLine.ShaftBrakeStatus(), ShaftBrakeStatus::Error );
}

void DiagnosticsMonitor::ClearScreenItems()
{
    PCUPowerScreenItems.Clear();
    PCUEngineINCDECScreenItems.Clear();
    PCUEngineThrottleScreenItems.Clear();
    PCUGearboxScreenItems.Clear();
    PCUJetShaftScreenItems.Clear();
    JetPowerScreenItems.Clear();
    JetHydraulicOilScreenItems.Clear();
    JetBearingOilScreenItems.Clear();
    JetShaftSpeedScreenItems.Clear();
    JetSteeringScreenItems.Clear();
    JetReverseScreenItems.Clear();
    PCUUnitHealthScreenItems.Clear();
    JCUUnitHealthScreenItems.Clear();
    LCUUnitHealthScreenItems.Clear();
}
