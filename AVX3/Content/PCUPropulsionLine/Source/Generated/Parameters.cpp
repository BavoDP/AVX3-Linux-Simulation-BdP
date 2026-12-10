/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a PCUPropulsionLine -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
///
/// $generated
///

#include <utility>
#include "Parameters.h"
#include "ParameterManager.h"
#include "AVX3Protocol/Protocol.h"
#include "HJFileSystem/FileSystem.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HJIdentity/NodeIdentity.h"

#include "PropulsionControlParameters.h"
#include "AuxiliaryRelayManager.h"
#include "EngineStateManager.h"
#include "GearboxManager.h"
#include "ThrottleManager.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Characteristics::Identity;

// Parameter Access for PCUPropulsionLine

// PG RAM copies
namespace
{
    AVX3Protocol::AutomaticGearboxControl automaticGearboxControl;
    AVX3Protocol::AuxiliaryClutch auxiliaryClutch;
    AVX3Protocol::EmergencyDisengage emergencyDisengage;
    AVX3Protocol::EngineInterface engineInterface;
    AVX3Protocol::EngineRPMController engineRPMController;
    AVX3Protocol::EngineStartStop engineStartStop;
    AVX3Protocol::ExtendedInputOutput extendedInputOutput;
    ArrayWrapper<uint8_t, 10> extendedInputOutputDigitalIOID(extendedInputOutput.DigitalIOID);
    ArrayWrapper<HamJet::Types::HJTypes::OutputFunction, 10> extendedInputOutputDigitalOutputFunction(extendedInputOutput.DigitalOutputFunction);
    ArrayWrapper<HamJet::Types::HJTypes::InputFunction, 10> extendedInputOutputDigitalInputFunction(extendedInputOutput.DigitalInputFunction);
    ArrayWrapper<HamJet::Types::HJTypes::SwitchState, 10> extendedInputOutputDigitalIOActiveState(extendedInputOutput.DigitalIOActiveState);
    ArrayWrapper<HamJet::Types::HJTypes::TimeIntervalVeryHigh, 10> extendedInputOutputDigitalOutputPulseTime(extendedInputOutput.DigitalOutputPulseTime);
    ArrayWrapper<HamJet::Types::HJTypes::OutputFunction, 2> extendedInputOutputRelayFunction(extendedInputOutput.RelayFunction);
    ArrayWrapper<HamJet::Types::HJTypes::SwitchState, 2> extendedInputOutputRelayActiveState(extendedInputOutput.RelayActiveState);
    ArrayWrapper<HamJet::Types::HJTypes::TimeIntervalVeryHigh, 2> extendedInputOutputRelayPulseTime(extendedInputOutput.RelayPulseTime);
    ArrayWrapper<uint8_t, 2> extendedInputOutputRelayID(extendedInputOutput.RelayID);
    ArrayWrapper<HamJet::Types::HJTypes::AnalogInputFunction, 4> extendedInputOutputAnalogInputFunction(extendedInputOutput.AnalogInputFunction);
    ArrayWrapper<uint8_t, 4> extendedInputOutputAnalogInputID(extendedInputOutput.AnalogInputID);
    ArrayWrapper<HamJet::Types::HJTypes::AnalogOutputFunction, 2> extendedInputOutputAnalogOutputFunction(extendedInputOutput.AnalogOutputFunction);
    ArrayWrapper<uint8_t, 2> extendedInputOutputAnalogOutputID(extendedInputOutput.AnalogOutputID);
    AVX3Protocol::FFSInterface ffsinterface;
    AVX3Protocol::InternalCombustionPowertrain internalCombustionPowertrain;
    AVX3Protocol::GearboxControl gearboxControl;
    AVX3Protocol::GearboxInterface gearboxInterface;
    AVX3Protocol::GearboxInterlocks gearboxInterlocks;
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 6> gearboxInterlocksThrottleOutputEngageLimit(gearboxInterlocks.ThrottleOutputEngageLimit);
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 6> gearboxInterlocksThrottleOutputDisengageLimit(gearboxInterlocks.ThrottleOutputDisengageLimit);
    AVX3Protocol::GearboxRatios gearboxRatios;
    ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6> gearboxRatiosDriveRatio(gearboxRatios.DriveRatio);
    ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6> gearboxRatiosBackflushRatio(gearboxRatios.BackflushRatio);
    ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6> gearboxRatiosAuxiliaryClutchRatio(gearboxRatios.AuxiliaryClutchRatio);
    ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6> gearboxRatiosDriveHighRatio(gearboxRatios.DriveHighRatio);
    AVX3Protocol::HybridPowerCurve hybridPowerCurveGeneration;
    ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar, 15> hybridPowerCurveGenerationShaftSpeed(hybridPowerCurveGeneration.ShaftSpeed);
    ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh, 15> hybridPowerCurveGenerationPower(hybridPowerCurveGeneration.Power);
    AVX3Protocol::HybridPowerCurve hybridPowerCurveAllSpeedBoost;
    ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar, 15> hybridPowerCurveAllSpeedBoostShaftSpeed(hybridPowerCurveAllSpeedBoost.ShaftSpeed);
    ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh, 15> hybridPowerCurveAllSpeedBoostPower(hybridPowerCurveAllSpeedBoost.Power);
    AVX3Protocol::HybridPowerCurve hybridPowerCurveHighSpeedBoost;
    ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar, 15> hybridPowerCurveHighSpeedBoostShaftSpeed(hybridPowerCurveHighSpeedBoost.ShaftSpeed);
    ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh, 15> hybridPowerCurveHighSpeedBoostPower(hybridPowerCurveHighSpeedBoost.Power);
    AVX3Protocol::HybridPropulsion hybridPropulsion;
    AVX3Protocol::JetAxisRamp jetAxisRamp;
    AVX3Protocol::JetCharacteristics jetCharacteristics;
    AVX3Protocol::PropulsionControllerJetAxisSetup propulsionControllerJetAxisSetupReverse;
    AVX3Protocol::PropulsionControllerJetAxisSetup propulsionControllerJetAxisSetupSteering;
    AVX3Protocol::PropulsionLineControl propulsionLineControl;
    AVX3Protocol::PropulsionLineRelay propulsionLineRelay;
    AVX3Protocol::PropulsionLineStateDetection propulsionLineStateDetection;
    AVX3Protocol::RPMLimits rpmlimits;
    ArrayWrapper<HamJet::Types::HJTypes::RPM, 6> rpmlimitsIdleJetShaftRPM(rpmlimits.IdleJetShaftRPM);
    ArrayWrapper<HamJet::Types::HJTypes::RPM, 6> rpmlimitsMaximumJetShaftRPM(rpmlimits.MaximumJetShaftRPM);
    AVX3Protocol::ShaftBrake shaftBrake;
    AVX3Protocol::StaticCavitationProtection staticCavitationProtection;
    AVX3Protocol::ThrottleControl throttleControl;
    AVX3Protocol::ThrottleInterface throttleInterfacePrimary;
    AVX3Protocol::ThrottleInterface throttleInterfaceSecondary;
    AVX3Protocol::ThrottleRamp throttleRamp;
    AVX3Protocol::ThrottleResponse throttleResponse;
    ArrayWrapper<HamJet::Types::HJTypes::RPM, 11> throttleResponseJetShaftSpeed(throttleResponse.JetShaftSpeed);
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 11> throttleResponseThrottleDemand(throttleResponse.ThrottleDemand);
    AVX3Protocol::VesselWidePropulsionLineControl vesselWidePropulsionLineControl;
    AVX3Protocol::PhysicalProperties physicalProperties;
    AVX3Protocol::FiFiControlSetThrottleControl fiFiControlSetThrottleControl;
    ArrayWrapper<HamJet::Types::HJTypes::PercentageShortish, 6> fiFiControlSetThrottleControlThrottleMaximum(fiFiControlSetThrottleControl.ThrottleMaximum);
    AVX3Protocol::DirectPropulsionControl directPropulsionControl;
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &automaticGearboxControl, AVX3Protocol::PGNumber::PGNAutomaticGearboxControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( automaticGearboxControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        automaticGearboxControl = {};
    }

    LoadPG( &auxiliaryClutch, AVX3Protocol::PGNumber::PGNAuxiliaryClutch, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( auxiliaryClutch ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        auxiliaryClutch = {};
    }

    LoadPG( &emergencyDisengage, AVX3Protocol::PGNumber::PGNEmergencyDisengage, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( emergencyDisengage ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        emergencyDisengage = {};
    }

    LoadPG( &engineInterface, AVX3Protocol::PGNumber::PGNEngineInterface, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( engineInterface ) )
         || !ThrottleManager::CheckParameters( std::as_const( engineInterface ) )
         || !EngineStateManager::CheckParameters( std::as_const( engineInterface ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        engineInterface = {};
    }

    LoadPG( &engineRPMController, AVX3Protocol::PGNumber::PGNEngineRPMController, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( engineRPMController ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        engineRPMController = {};
    }

    LoadPG( &engineStartStop, AVX3Protocol::PGNumber::PGNEngineStartStop, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( engineStartStop ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        engineStartStop = {};
    }

    LoadPG( &extendedInputOutput, AVX3Protocol::PGNumber::PGNExtendedInputOutput, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( extendedInputOutput ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        extendedInputOutput = {};
    }

    LoadPG( &ffsinterface, AVX3Protocol::PGNumber::PGNFFSInterface, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( ffsinterface ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        ffsinterface = {};
    }

    LoadPG( &internalCombustionPowertrain, AVX3Protocol::PGNumber::PGNInternalCombustionPowertrain, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( internalCombustionPowertrain ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        internalCombustionPowertrain = {};
    }

    LoadPG( &gearboxControl, AVX3Protocol::PGNumber::PGNGearboxControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( gearboxControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        gearboxControl = {};
    }

    LoadPG( &gearboxInterface, AVX3Protocol::PGNumber::PGNGearboxInterface, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( gearboxInterface ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        gearboxInterface = {};
    }

    LoadPG( &gearboxInterlocks, AVX3Protocol::PGNumber::PGNGearboxInterlocks );
    if ( !HamJet::Protocols::IsValid( std::as_const( gearboxInterlocks ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        gearboxInterlocks = {};
    }

    LoadPG( &gearboxRatios, AVX3Protocol::PGNumber::PGNGearboxRatios );
    if ( !HamJet::Protocols::IsValid( std::as_const( gearboxRatios ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        gearboxRatios = {};
    }

    LoadPG( &hybridPowerCurveGeneration, AVX3Protocol::PGNumber::PGNHybridPowerCurve, ParameterInstance::Generation, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( hybridPowerCurveGeneration ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        hybridPowerCurveGeneration = {};
    }

    LoadPG( &hybridPowerCurveAllSpeedBoost, AVX3Protocol::PGNumber::PGNHybridPowerCurve, ParameterInstance::AllSpeedBoost, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( hybridPowerCurveAllSpeedBoost ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        hybridPowerCurveAllSpeedBoost = {};
    }

    LoadPG( &hybridPowerCurveHighSpeedBoost, AVX3Protocol::PGNumber::PGNHybridPowerCurve, ParameterInstance::HighSpeedBoost, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( hybridPowerCurveHighSpeedBoost ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        hybridPowerCurveHighSpeedBoost = {};
    }

    LoadPG( &hybridPropulsion, AVX3Protocol::PGNumber::PGNHybridPropulsion, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( hybridPropulsion ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        hybridPropulsion = {};
    }

    LoadPG( &jetAxisRamp, AVX3Protocol::PGNumber::PGNJetAxisRamp );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisRamp ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisRamp = {};
    }

    LoadPG( &jetCharacteristics, AVX3Protocol::PGNumber::PGNJetCharacteristics, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetCharacteristics ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetCharacteristics = {};
    }

    LoadPG( &propulsionControllerJetAxisSetupReverse, AVX3Protocol::PGNumber::PGNPropulsionControllerJetAxisSetup, ParameterInstance::Reverse, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( propulsionControllerJetAxisSetupReverse ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        propulsionControllerJetAxisSetupReverse = {};
    }

    LoadPG( &propulsionControllerJetAxisSetupSteering, AVX3Protocol::PGNumber::PGNPropulsionControllerJetAxisSetup, ParameterInstance::Steering, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( propulsionControllerJetAxisSetupSteering ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        propulsionControllerJetAxisSetupSteering = {};
    }

    LoadPG( &propulsionLineControl, AVX3Protocol::PGNumber::PGNPropulsionLineControl, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( propulsionLineControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        propulsionLineControl = {};
    }

    LoadPG( &propulsionLineRelay, AVX3Protocol::PGNumber::PGNPropulsionLineRelay, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( propulsionLineRelay ) )
         || !AuxiliaryRelayManager::CheckParameters( std::as_const( propulsionLineRelay ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        propulsionLineRelay = {};
    }

    LoadPG( &propulsionLineStateDetection, AVX3Protocol::PGNumber::PGNPropulsionLineStateDetection, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( propulsionLineStateDetection ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        propulsionLineStateDetection = {};
    }

    LoadPG( &rpmlimits, AVX3Protocol::PGNumber::PGNRPMLimits );
    if ( !HamJet::Protocols::IsValid( std::as_const( rpmlimits ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        rpmlimits = {};
    }

    LoadPG( &shaftBrake, AVX3Protocol::PGNumber::PGNShaftBrake, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( shaftBrake ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        shaftBrake = {};
    }

    LoadPG( &staticCavitationProtection, AVX3Protocol::PGNumber::PGNStaticCavitationProtection, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( staticCavitationProtection ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        staticCavitationProtection = {};
    }

    LoadPG( &throttleControl, AVX3Protocol::PGNumber::PGNThrottleControl, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( throttleControl ) )
         || !ThrottleManager::CheckParameters( std::as_const( throttleControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        throttleControl = {};
    }

    LoadPG( &throttleInterfacePrimary, AVX3Protocol::PGNumber::PGNThrottleInterface, ParameterInstance::Primary, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( throttleInterfacePrimary ) )
         || !ThrottleManager::CheckPrimaryParameters( std::as_const( throttleInterfacePrimary ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        throttleInterfacePrimary = {};
    }

    LoadPG( &throttleInterfaceSecondary, AVX3Protocol::PGNumber::PGNThrottleInterface, ParameterInstance::Secondary, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( throttleInterfaceSecondary ) )
         || !ThrottleManager::CheckSecondaryParameters( std::as_const( throttleInterfaceSecondary ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        throttleInterfaceSecondary = {};
    }

    LoadPG( &throttleRamp, AVX3Protocol::PGNumber::PGNThrottleRamp );
    if ( !HamJet::Protocols::IsValid( std::as_const( throttleRamp ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        throttleRamp = {};
    }

    LoadPG( &throttleResponse, AVX3Protocol::PGNumber::PGNThrottleResponse, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( throttleResponse ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        throttleResponse = {};
    }

    LoadPG( &vesselWidePropulsionLineControl, AVX3Protocol::PGNumber::PGNVesselWidePropulsionLineControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( vesselWidePropulsionLineControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        vesselWidePropulsionLineControl = {};
    }

    LoadPG( &physicalProperties, AVX3Protocol::PGNumber::PGNPhysicalProperties );
    if ( !HamJet::Protocols::IsValid( std::as_const( physicalProperties ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        physicalProperties = {};
    }

    LoadPG( &fiFiControlSetThrottleControl, AVX3Protocol::PGNumber::PGNFiFiControlSetThrottleControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( fiFiControlSetThrottleControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        fiFiControlSetThrottleControl = {};
    }

    LoadPG( &directPropulsionControl, AVX3Protocol::PGNumber::PGNDirectPropulsionControl, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( directPropulsionControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        directPropulsionControl = {};
    }

}

/// Check the parameters for a level of consistency and supportability.
///
/// If the check fails on a Commanded set of Parameters, the Command should be ignored.
/// If the check fails on a Loaded set of Parameters, the Parameters exposed to the Node App should remain defaulted.
/// In the latter case, the file is left unmodified.
///
/// These are not checks on whether the Parameters are sensible or normal, they are checks on whether the Node App can actually deliver what's being asked of it.
/// Sensible and normal can change over time, and Field Support is therefore responsible for that.
/// However Field Support does not know the implementation details or hardware to the same level of the Node App code, so here is where we can provide
/// guarantees to the Node App that the Parameters it receives will be suitable for its implementation and environment.
///
bool ParameterManager::CheckParameters( uint32_t pgn,
                                        ParameterInstance instance,
                                        const uint8_t* pdata, uint32_t dataCount )
{
    // dataCount may be larger than we understand the PG to be - we want to save the entire
    // content so that FS can write the 'latest' PG, and node apps will just understand
    // their (potentially older/unextended) versions. In this usecase, we check what we can ...

    switch ( pgn )
    {
        case AVX3Protocol::PGNEngineInterface:
        {
            AVX3Protocol::EngineInterface pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && ThrottleManager::CheckParameters( std::as_const( pg ) )
                         && EngineStateManager::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNFFSInterface:
        {
            AVX3Protocol::FFSInterface pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNJetAxisRamp:
        {
            AVX3Protocol::JetAxisRamp pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNGearboxInterlocks:
        {
            AVX3Protocol::GearboxInterlocks pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNExtendedInputOutput:
        {
            AVX3Protocol::ExtendedInputOutput pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNRPMLimits:
        {
            AVX3Protocol::RPMLimits pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNEngineStartStop:
        {
            AVX3Protocol::EngineStartStop pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNEmergencyDisengage:
        {
            AVX3Protocol::EmergencyDisengage pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNPropulsionLineRelay:
        {
            AVX3Protocol::PropulsionLineRelay pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && AuxiliaryRelayManager::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNThrottleRamp:
        {
            AVX3Protocol::ThrottleRamp pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNThrottleResponse:
        {
            AVX3Protocol::ThrottleResponse pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNShaftBrake:
        {
            AVX3Protocol::ShaftBrake pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNHybridPropulsion:
        {
            AVX3Protocol::HybridPropulsion pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNPhysicalProperties:
        {
            AVX3Protocol::PhysicalProperties pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNStaticCavitationProtection:
        {
            AVX3Protocol::StaticCavitationProtection pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNEngineRPMController:
        {
            AVX3Protocol::EngineRPMController pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNInternalCombustionPowertrain:
        {
            AVX3Protocol::InternalCombustionPowertrain pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNGearboxInterface:
        {
            AVX3Protocol::GearboxInterface pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNJetCharacteristics:
        {
            AVX3Protocol::JetCharacteristics pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNPropulsionControllerJetAxisSetup:
        {
            AVX3Protocol::PropulsionControllerJetAxisSetup pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                switch ( instance )
                {
                    case ParameterInstance::Reverse:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::Steering:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                }
                return false;
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNGearboxControl:
        {
            AVX3Protocol::GearboxControl pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNAuxiliaryClutch:
        {
            AVX3Protocol::AuxiliaryClutch pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNThrottleInterface:
        {
            AVX3Protocol::ThrottleInterface pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                switch ( instance )
                {
                    case ParameterInstance::Primary:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                                 && ThrottleManager::CheckPrimaryParameters( std::as_const( pg ) )
                            );
                    case ParameterInstance::Secondary:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                                 && ThrottleManager::CheckSecondaryParameters( std::as_const( pg ) )
                            );
                }
                return false;
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNGearboxRatios:
        {
            AVX3Protocol::GearboxRatios pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNFiFiControlSetThrottleControl:
        {
            AVX3Protocol::FiFiControlSetThrottleControl pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNThrottleControl:
        {
            AVX3Protocol::ThrottleControl pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && ThrottleManager::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNPropulsionLineStateDetection:
        {
            AVX3Protocol::PropulsionLineStateDetection pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNVesselWidePropulsionLineControl:
        {
            AVX3Protocol::VesselWidePropulsionLineControl pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNDirectPropulsionControl:
        {
            AVX3Protocol::DirectPropulsionControl pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNAutomaticGearboxControl:
        {
            AVX3Protocol::AutomaticGearboxControl pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNPropulsionLineControl:
        {
            AVX3Protocol::PropulsionLineControl pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNHybridPowerCurve:
        {
            AVX3Protocol::HybridPowerCurve pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                switch ( instance )
                {
                    case ParameterInstance::Generation:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::AllSpeedBoost:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::HighSpeedBoost:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                }
                return false;
            }
            else
            {
                return false;
            }
        }
    }

    // If we don't understand it, let it go.
    // We don't check this means we won't be using this parameter locally in this node.
    // We may use it on other node app - the other node app will do the check.
    // We may use it for future extension - we will do the check by then.
    return true;
}

bool ParameterManager::SetupNextParametersFileRequest( uint8_t index,
                                                       AVX3Protocol::ParameterFileParameterPairs& fields )
{
    // Clear the fields first. If we don't end up setting up anything, it will be empty.
    fields.Clear();
    switch ( index )
    {
        case 0:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAutomaticGearboxControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 1:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAuxiliaryClutch - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 2:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNEmergencyDisengage - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 3:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNEngineInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 4:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNEngineRPMController - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 5:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNEngineStartStop - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 6:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNExtendedInputOutput - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 7:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNFFSInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 8:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNInternalCombustionPowertrain - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 9:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNGearboxControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 10:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNGearboxInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 11:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNGearboxInterlocks - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 12:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNGearboxRatios - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 13:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNHybridPowerCurve - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Generation );
            return true;
        }
        case 14:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNHybridPowerCurve - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::AllSpeedBoost );
            return true;
        }
        case 15:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNHybridPowerCurve - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::HighSpeedBoost );
            return true;
        }
        case 16:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNHybridPropulsion - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 17:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisRamp - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 18:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetCharacteristics - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 19:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNPropulsionControllerJetAxisSetup - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Reverse );
            return true;
        }
        case 20:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNPropulsionControllerJetAxisSetup - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Steering );
            return true;
        }
        case 21:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNPropulsionLineControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 22:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNPropulsionLineRelay - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 23:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNPropulsionLineStateDetection - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 24:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNRPMLimits - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 25:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNShaftBrake - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 26:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNStaticCavitationProtection - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 27:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThrottleControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 28:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThrottleInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Primary );
            return true;
        }
        case 29:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThrottleInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Secondary );
            return true;
        }
        case 30:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThrottleRamp - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 31:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThrottleResponse - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 32:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNVesselWidePropulsionLineControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 33:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNPhysicalProperties - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 34:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNFiFiControlSetThrottleControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 35:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNDirectPropulsionControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// Automatic Gearbox Control
HamJet::Types::HJTypes::TimeInterval AutomaticGearboxControlParameters::AutomaticShaftDisengagementDelay()
{
    return automaticGearboxControl.AutomaticShaftDisengagementDelay;
}

// Auxiliary Clutch
HamJet::Types::HJTypes::RPM AuxiliaryClutchParameters::MinimumPTIEngageRPM()
{
    return auxiliaryClutch.MinimumPTIEngageRPM;
}
HamJet::Types::HJTypes::RPM AuxiliaryClutchParameters::MaximumPTIEngageRPM()
{
    return auxiliaryClutch.MaximumPTIEngageRPM;
}
HamJet::Types::HJTypes::RPM AuxiliaryClutchParameters::PTIEngageRPMTolerance()
{
    return auxiliaryClutch.PTIEngageRPMTolerance;
}
HamJet::Types::HJTypes::RPM AuxiliaryClutchParameters::MinimumPTIDisengageRPM()
{
    return auxiliaryClutch.MinimumPTIDisengageRPM;
}
HamJet::Types::HJTypes::RPM AuxiliaryClutchParameters::MaximumPTIDisengageRPM()
{
    return auxiliaryClutch.MaximumPTIDisengageRPM;
}
HamJet::Types::HJTypes::RPM AuxiliaryClutchParameters::PTIDisengageRPMTolerance()
{
    return auxiliaryClutch.PTIDisengageRPMTolerance;
}
HamJet::Types::HJTypes::TimeInterval AuxiliaryClutchParameters::InhibitDurationAfterMainClutchEngagement()
{
    return auxiliaryClutch.InhibitDurationAfterMainClutchEngagement;
}
 AuxiliaryClutchParameters::()
{
    return auxiliaryClutch.;
}

// Emergency Disengage
bool EmergencyDisengageParameters::EmergencyDisengageInput1IsFitted()
{
    return emergencyDisengage.EmergencyDisengageInput1IsFitted;
}
HamJet::Types::HJTypes::TriggeringType EmergencyDisengageParameters::EmergencyDisengageInput1SignalType()
{
    return emergencyDisengage.EmergencyDisengageInput1SignalType;
}
bool EmergencyDisengageParameters::EmergencyDisengageInput2IsFitted()
{
    return emergencyDisengage.EmergencyDisengageInput2IsFitted;
}
HamJet::Types::HJTypes::TriggeringType EmergencyDisengageParameters::EmergencyDisengageInput2SignalType()
{
    return emergencyDisengage.EmergencyDisengageInput2SignalType;
}
HamJet::Types::HJTypes::TimeInterval EmergencyDisengageParameters::NeutralDelay()
{
    return emergencyDisengage.NeutralDelay;
}
 EmergencyDisengageParameters::()
{
    return emergencyDisengage.;
}

// Engine Interface
bool EngineInterfaceParameters::StartInhibitOutputIsFitted()
{
    return engineInterface.StartInhibitOutputIsFitted;
}
bool EngineInterfaceParameters::StateInputIsFitted()
{
    return engineInterface.StateInputIsFitted;
}
bool EngineInterfaceParameters::ShaftSpeedSensorIsFitted()
{
    return engineInterface.ShaftSpeedSensorIsFitted;
}
HamJet::Types::HJTypes::ValidatedUInt8 EngineInterfaceParameters::ShaftFeatureCount()
{
    return engineInterface.ShaftFeatureCount;
}
HamJet::Types::HJTypes::SwitchState EngineInterfaceParameters::ThrottleSelectSwitchPrimaryState()
{
    return engineInterface.ThrottleSelectSwitchPrimaryState;
}
HamJet::Types::HJTypes::ThrottleType EngineInterfaceParameters::PrimaryThrottleOutputType()
{
    return engineInterface.PrimaryThrottleOutputType;
}
HamJet::Types::HJTypes::ThrottleType EngineInterfaceParameters::SecondaryThrottleOutputType()
{
    return engineInterface.SecondaryThrottleOutputType;
}
bool EngineInterfaceParameters::PrimaryAndSecondaryThrottlesAreSimultaneous()
{
    return engineInterface.PrimaryAndSecondaryThrottlesAreSimultaneous;
}
bool EngineInterfaceParameters::ThrottleSelectIsWiredToIncrementDecrement()
{
    return engineInterface.ThrottleSelectIsWiredToIncrementDecrement;
}
HamJet::Types::HJTypes::OutputFunction EngineInterfaceParameters::ThrottleSelectSwitchOutputFunction()
{
    return engineInterface.ThrottleSelectSwitchOutputFunction;
}
HamJet::Types::HJTypes::SwitchState EngineInterfaceParameters::ThrottleSelectSwitchActiveState()
{
    return engineInterface.ThrottleSelectSwitchActiveState;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh EngineInterfaceParameters::ThrottleSelectSwitchPulseTime()
{
    return engineInterface.ThrottleSelectSwitchPulseTime;
}
HamJet::Types::HJTypes::OutputFunction EngineInterfaceParameters::ThrottleIncrementOutputFunction()
{
    return engineInterface.ThrottleIncrementOutputFunction;
}
HamJet::Types::HJTypes::SwitchState EngineInterfaceParameters::ThrottleIncrementActiveState()
{
    return engineInterface.ThrottleIncrementActiveState;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh EngineInterfaceParameters::ThrottleIncrementPulseTime()
{
    return engineInterface.ThrottleIncrementPulseTime;
}
HamJet::Types::HJTypes::OutputFunction EngineInterfaceParameters::ThrottleDecrementOutputFunction()
{
    return engineInterface.ThrottleDecrementOutputFunction;
}
HamJet::Types::HJTypes::SwitchState EngineInterfaceParameters::ThrottleDecrementActiveState()
{
    return engineInterface.ThrottleDecrementActiveState;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh EngineInterfaceParameters::ThrottleDecrementPulseTime()
{
    return engineInterface.ThrottleDecrementPulseTime;
}
HamJet::Types::HJTypes::OutputFunction EngineInterfaceParameters::EngineStartInterlockOutputFunction()
{
    return engineInterface.EngineStartInterlockOutputFunction;
}
HamJet::Types::HJTypes::SwitchState EngineInterfaceParameters::EngineStartInterlockActiveState()
{
    return engineInterface.EngineStartInterlockActiveState;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh EngineInterfaceParameters::EngineStartInterlockPulseTime()
{
    return engineInterface.EngineStartInterlockPulseTime;
}
 EngineInterfaceParameters::()
{
    return engineInterface.;
}

// Engine RPM Controller
HamJet::Types::HJTypes::RPM EngineRPMControllerParameters::MaximumTotalContribution()
{
    return engineRPMController.MaximumTotalContribution;
}
HamJet::Types::HJTypes::GainLow EngineRPMControllerParameters::ProportionalGain()
{
    return engineRPMController.ProportionalGain;
}
HamJet::Types::HJTypes::GainLow EngineRPMControllerParameters::IntegralGain()
{
    return engineRPMController.IntegralGain;
}
HamJet::Types::HJTypes::Gain EngineRPMControllerParameters::AntiWindup()
{
    return engineRPMController.AntiWindup;
}
 EngineRPMControllerParameters::()
{
    return engineRPMController.;
}

// Engine Start-Stop
HamJet::Types::HJTypes::TimeInterval EngineStartStopParameters::AutomaticEngineStartGiveUpTime()
{
    return engineStartStop.AutomaticEngineStartGiveUpTime;
}
HamJet::Types::HJTypes::TimeInterval EngineStartStopParameters::AutomaticEngineStartStaggerDelay()
{
    return engineStartStop.AutomaticEngineStartStaggerDelay;
}
HamJet::Types::HJTypes::TimeInterval EngineStartStopParameters::AutomaticEngineStartRampDelay()
{
    return engineStartStop.AutomaticEngineStartRampDelay;
}
HamJet::Types::HJTypes::TimeInterval EngineStartStopParameters::AutomaticEngineStartRampTime()
{
    return engineStartStop.AutomaticEngineStartRampTime;
}
HamJet::Types::HJTypes::TimeIntervalUltraHigh EngineStartStopParameters::AutomaticEngineStopDelay()
{
    return engineStartStop.AutomaticEngineStopDelay;
}
bool EngineStartStopParameters::RequireFirstEngineStartByOperator()
{
    return engineStartStop.RequireFirstEngineStartByOperator;
}
 EngineStartStopParameters::()
{
    return engineStartStop.;
}

// Extended Input Output
const ArrayWrapper<uint8_t, 10>& ExtendedInputOutputParameters::DigitalIOID()
{
    return extendedInputOutputDigitalIOID;
}
const ArrayWrapper<HamJet::Types::HJTypes::OutputFunction, 10>& ExtendedInputOutputParameters::DigitalOutputFunction()
{
    return extendedInputOutputDigitalOutputFunction;
}
const ArrayWrapper<HamJet::Types::HJTypes::InputFunction, 10>& ExtendedInputOutputParameters::DigitalInputFunction()
{
    return extendedInputOutputDigitalInputFunction;
}
const ArrayWrapper<HamJet::Types::HJTypes::SwitchState, 10>& ExtendedInputOutputParameters::DigitalIOActiveState()
{
    return extendedInputOutputDigitalIOActiveState;
}
const ArrayWrapper<HamJet::Types::HJTypes::TimeIntervalVeryHigh, 10>& ExtendedInputOutputParameters::DigitalOutputPulseTime()
{
    return extendedInputOutputDigitalOutputPulseTime;
}
const ArrayWrapper<HamJet::Types::HJTypes::OutputFunction, 2>& ExtendedInputOutputParameters::RelayFunction()
{
    return extendedInputOutputRelayFunction;
}
const ArrayWrapper<HamJet::Types::HJTypes::SwitchState, 2>& ExtendedInputOutputParameters::RelayActiveState()
{
    return extendedInputOutputRelayActiveState;
}
const ArrayWrapper<HamJet::Types::HJTypes::TimeIntervalVeryHigh, 2>& ExtendedInputOutputParameters::RelayPulseTime()
{
    return extendedInputOutputRelayPulseTime;
}
const ArrayWrapper<uint8_t, 2>& ExtendedInputOutputParameters::RelayID()
{
    return extendedInputOutputRelayID;
}
const ArrayWrapper<HamJet::Types::HJTypes::AnalogInputFunction, 4>& ExtendedInputOutputParameters::AnalogInputFunction()
{
    return extendedInputOutputAnalogInputFunction;
}
const ArrayWrapper<uint8_t, 4>& ExtendedInputOutputParameters::AnalogInputID()
{
    return extendedInputOutputAnalogInputID;
}
const ArrayWrapper<HamJet::Types::HJTypes::AnalogOutputFunction, 2>& ExtendedInputOutputParameters::AnalogOutputFunction()
{
    return extendedInputOutputAnalogOutputFunction;
}
const ArrayWrapper<uint8_t, 2>& ExtendedInputOutputParameters::AnalogOutputID()
{
    return extendedInputOutputAnalogOutputID;
}

// FFS Interface
bool FFSInterfaceParameters::EngineIsShared()
{
    return ffsinterface.EngineIsShared;
}
HamJet::Types::HJTypes::PercentageShortish FFSInterfaceParameters::FixedThrottle()
{
    return ffsinterface.FixedThrottle;
}
HamJet::Types::HJTypes::PercentageShortish FFSInterfaceParameters::PumpStationThrottleMaximum()
{
    return ffsinterface.PumpStationThrottleMaximum;
}
HamJet::Types::HJTypes::TimeInterval FFSInterfaceParameters::ThrottleRampTime()
{
    return ffsinterface.ThrottleRampTime;
}
 FFSInterfaceParameters::()
{
    return ffsinterface.;
}

// Internal Combustion Powertrain
HamJet::Types::HJTypes::RPM InternalCombustionPowertrainParameters::IdleRPMDeadband()
{
    return internalCombustionPowertrain.IdleRPMDeadband;
}
 InternalCombustionPowertrainParameters::()
{
    return internalCombustionPowertrain.;
}

// Gearbox Control
HamJet::Types::HJTypes::TimeInterval GearboxControlParameters::GearChangeWaitTime()
{
    return gearboxControl.GearChangeWaitTime;
}

// Gearbox Interface
bool GearboxInterfaceParameters::RemoteControlAvailableWhileEngineInLocal()
{
    return gearboxInterface.RemoteControlAvailableWhileEngineInLocal;
}
bool GearboxInterfaceParameters::BackupControlAvailableWhileEngineInLocal()
{
    return gearboxInterface.BackupControlAvailableWhileEngineInLocal;
}
bool GearboxInterfaceParameters::LocalControlAvailableWhileEngineInLocal()
{
    return gearboxInterface.LocalControlAvailableWhileEngineInLocal;
}
HamJet::Types::HJTypes::Current GearboxInterfaceParameters::DriveEngagedThreshold()
{
    return gearboxInterface.DriveEngagedThreshold;
}
HamJet::Types::HJTypes::Current GearboxInterfaceParameters::NeutralEngagedThreshold()
{
    return gearboxInterface.NeutralEngagedThreshold;
}
HamJet::Types::HJTypes::Current GearboxInterfaceParameters::BackflushEngagedThreshold()
{
    return gearboxInterface.BackflushEngagedThreshold;
}
bool GearboxInterfaceParameters::DriveOutputIsFitted()
{
    return gearboxInterface.DriveOutputIsFitted;
}
bool GearboxInterfaceParameters::BackflushOutputIsFitted()
{
    return gearboxInterface.BackflushOutputIsFitted;
}
bool GearboxInterfaceParameters::NeutralOutputIsFitted()
{
    return gearboxInterface.NeutralOutputIsFitted;
}
bool GearboxInterfaceParameters::DriveFeedbackIsFitted()
{
    return gearboxInterface.DriveFeedbackIsFitted;
}
bool GearboxInterfaceParameters::BackflushFeedbackIsFitted()
{
    return gearboxInterface.BackflushFeedbackIsFitted;
}
bool GearboxInterfaceParameters::NeutralFeedbackIsFitted()
{
    return gearboxInterface.NeutralFeedbackIsFitted;
}
bool GearboxInterfaceParameters::ShiftInhibit1InputIsInverted()
{
    return gearboxInterface.ShiftInhibit1InputIsInverted;
}
bool GearboxInterfaceParameters::ShiftInhibit2InputIsInverted()
{
    return gearboxInterface.ShiftInhibit2InputIsInverted;
}
bool GearboxInterfaceParameters::FeedbackIsInverted()
{
    return gearboxInterface.FeedbackIsInverted;
}
HamJet::Types::HJTypes::GearboxFeedbackSource GearboxInterfaceParameters::Feedback1()
{
    return gearboxInterface.Feedback1;
}
HamJet::Types::HJTypes::GearboxFeedbackSource GearboxInterfaceParameters::Feedback2()
{
    return gearboxInterface.Feedback2;
}
HamJet::Types::HJTypes::TimeInterval GearboxInterfaceParameters::SimulatedFeedbackEngageTime()
{
    return gearboxInterface.SimulatedFeedbackEngageTime;
}
HamJet::Types::HJTypes::TimeInterval GearboxInterfaceParameters::SimulatedFeedbackDisengageTime()
{
    return gearboxInterface.SimulatedFeedbackDisengageTime;
}
HamJet::Types::HJTypes::OutputFunction GearboxInterfaceParameters::DriveSolenoidOutputFunction()
{
    return gearboxInterface.DriveSolenoidOutputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::DriveSolenoidActiveState()
{
    return gearboxInterface.DriveSolenoidActiveState;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh GearboxInterfaceParameters::DriveSolenoidPulseTime()
{
    return gearboxInterface.DriveSolenoidPulseTime;
}
HamJet::Types::HJTypes::InputFunction GearboxInterfaceParameters::DriveFeedbackInputFunction()
{
    return gearboxInterface.DriveFeedbackInputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::DriveFeedbackActiveState()
{
    return gearboxInterface.DriveFeedbackActiveState;
}
HamJet::Types::HJTypes::OutputFunction GearboxInterfaceParameters::NeutralSolenoidOutputFunction()
{
    return gearboxInterface.NeutralSolenoidOutputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::NeutralSolenoidActiveState()
{
    return gearboxInterface.NeutralSolenoidActiveState;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh GearboxInterfaceParameters::NeutralSolenoidPulseTime()
{
    return gearboxInterface.NeutralSolenoidPulseTime;
}
HamJet::Types::HJTypes::InputFunction GearboxInterfaceParameters::NeutralFeedbackInputFunction()
{
    return gearboxInterface.NeutralFeedbackInputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::NeutralFeedbackActiveState()
{
    return gearboxInterface.NeutralFeedbackActiveState;
}
HamJet::Types::HJTypes::OutputFunction GearboxInterfaceParameters::BackflushSolenoidOutputFunction()
{
    return gearboxInterface.BackflushSolenoidOutputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::BackflushSolenoidActiveState()
{
    return gearboxInterface.BackflushSolenoidActiveState;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh GearboxInterfaceParameters::BackflushSolenoidPulseTime()
{
    return gearboxInterface.BackflushSolenoidPulseTime;
}
HamJet::Types::HJTypes::InputFunction GearboxInterfaceParameters::BackflushFeedbackInputFunction()
{
    return gearboxInterface.BackflushFeedbackInputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::BackflushFeedbackActiveState()
{
    return gearboxInterface.BackflushFeedbackActiveState;
}
HamJet::Types::HJTypes::InputFunction GearboxInterfaceParameters::Feedback1InputFunction()
{
    return gearboxInterface.Feedback1InputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::Feedback1ActiveState()
{
    return gearboxInterface.Feedback1ActiveState;
}
HamJet::Types::HJTypes::InputFunction GearboxInterfaceParameters::Feedback2InputFunction()
{
    return gearboxInterface.Feedback2InputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::Feedback2ActiveState()
{
    return gearboxInterface.Feedback2ActiveState;
}
HamJet::Types::HJTypes::InputFunction GearboxInterfaceParameters::ShiftInhibit1InputFunction()
{
    return gearboxInterface.ShiftInhibit1InputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::ShiftInhibit1ActiveState()
{
    return gearboxInterface.ShiftInhibit1ActiveState;
}
HamJet::Types::HJTypes::InputFunction GearboxInterfaceParameters::ShiftInhibit2InputFunction()
{
    return gearboxInterface.ShiftInhibit2InputFunction;
}
HamJet::Types::HJTypes::SwitchState GearboxInterfaceParameters::ShiftInhibit2ActiveState()
{
    return gearboxInterface.ShiftInhibit2ActiveState;
}

// Gearbox Interlocks
const ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 6>& GearboxInterlocksParameters::ThrottleOutputEngageLimit()
{
    return gearboxInterlocksThrottleOutputEngageLimit;
}
const ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 6>& GearboxInterlocksParameters::ThrottleOutputDisengageLimit()
{
    return gearboxInterlocksThrottleOutputDisengageLimit;
}
 GearboxInterlocksParameters::()
{
    return gearboxInterlocks.;
}

// Gearbox Ratios
const ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6>& GearboxRatiosParameters::DriveRatio()
{
    return gearboxRatiosDriveRatio;
}
const ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6>& GearboxRatiosParameters::BackflushRatio()
{
    return gearboxRatiosBackflushRatio;
}
const ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6>& GearboxRatiosParameters::AuxiliaryClutchRatio()
{
    return gearboxRatiosAuxiliaryClutchRatio;
}
const ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6>& GearboxRatiosParameters::DriveHighRatio()
{
    return gearboxRatiosDriveHighRatio;
}

// Hybrid Power Curve - Generation
const ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar, 15>& HybridPowerCurveParameters::GenerationShaftSpeed()
{
    return hybridPowerCurveGenerationShaftSpeed;
}
const ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh, 15>& HybridPowerCurveParameters::GenerationPower()
{
    return hybridPowerCurveGenerationPower;
}
 HybridPowerCurveParameters::Generation()
{
    return hybridPowerCurveGeneration.;
}

// Hybrid Power Curve - AllSpeedBoost
const ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar, 15>& HybridPowerCurveParameters::AllSpeedBoostShaftSpeed()
{
    return hybridPowerCurveAllSpeedBoostShaftSpeed;
}
const ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh, 15>& HybridPowerCurveParameters::AllSpeedBoostPower()
{
    return hybridPowerCurveAllSpeedBoostPower;
}
 HybridPowerCurveParameters::AllSpeedBoost()
{
    return hybridPowerCurveAllSpeedBoost.;
}

// Hybrid Power Curve - HighSpeedBoost
const ArrayWrapper<HamJet::Types::HJTypes::RPMBipolar, 15>& HybridPowerCurveParameters::HighSpeedBoostShaftSpeed()
{
    return hybridPowerCurveHighSpeedBoostShaftSpeed;
}
const ArrayWrapper<HamJet::Types::HJTypes::PowerUltraHigh, 15>& HybridPowerCurveParameters::HighSpeedBoostPower()
{
    return hybridPowerCurveHighSpeedBoostPower;
}
 HybridPowerCurveParameters::HighSpeedBoost()
{
    return hybridPowerCurveHighSpeedBoost.;
}

// Hybrid Propulsion
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::MaximumElectricOnlyRPM()
{
    return hybridPropulsion.MaximumElectricOnlyRPM;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::MaximumDieselOnlyRPM()
{
    return hybridPropulsion.MaximumDieselOnlyRPM;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::IdleElectricRPM()
{
    return hybridPropulsion.IdleElectricRPM;
}
HamJet::Types::HJTypes::PercentageUnipolar HybridPropulsionParameters::ThrottleForIdenticalDieselAndElectricRPM()
{
    return hybridPropulsion.ThrottleForIdenticalDieselAndElectricRPM;
}
HamJet::Types::HJTypes::TimeInterval HybridPropulsionParameters::AutomaticDieselToElectricDelay()
{
    return hybridPropulsion.AutomaticDieselToElectricDelay;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::MinimumAutomaticDieselRPM()
{
    return hybridPropulsion.MinimumAutomaticDieselRPM;
}
HamJet::Types::HJTypes::TimeInterval HybridPropulsionParameters::TransitionGearChangeWaitTime()
{
    return hybridPropulsion.TransitionGearChangeWaitTime;
}
HamJet::Types::HJTypes::TimeInterval HybridPropulsionParameters::TransitionAuxiliaryClutchChangeWaitTime()
{
    return hybridPropulsion.TransitionAuxiliaryClutchChangeWaitTime;
}
bool HybridPropulsionParameters::AllowTransitionsAtSpeed()
{
    return hybridPropulsion.AllowTransitionsAtSpeed;
}
HamJet::Types::HJTypes::TimeInterval HybridPropulsionParameters::TransitionUpdateOutputsGiveUpTime()
{
    return hybridPropulsion.TransitionUpdateOutputsGiveUpTime;
}
HamJet::Types::HJTypes::PercentageUnipolar HybridPropulsionParameters::TransitionAtSpeedThrottleThreshold()
{
    return hybridPropulsion.TransitionAtSpeedThrottleThreshold;
}
HamJet::Types::HJTypes::TorqueBipolar HybridPropulsionParameters::MatchedTorqueTolerance()
{
    return hybridPropulsion.MatchedTorqueTolerance;
}
HamJet::Types::HJTypes::RPMBipolar HybridPropulsionParameters::ElectricMachineIsStoppedThreshold()
{
    return hybridPropulsion.ElectricMachineIsStoppedThreshold;
}
HamJet::Types::HJTypes::TorqueBipolar HybridPropulsionParameters::BoostIsDisengagedThreshold()
{
    return hybridPropulsion.BoostIsDisengagedThreshold;
}
HamJet::Types::HJTypes::PowerUltraHighBipolar HybridPropulsionParameters::GenerationIsDisengagedThreshold()
{
    return hybridPropulsion.GenerationIsDisengagedThreshold;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::MinimumGenerationEngageRPM()
{
    return hybridPropulsion.MinimumGenerationEngageRPM;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::MaximumGenerationEngageRPM()
{
    return hybridPropulsion.MaximumGenerationEngageRPM;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::GenerationEngageRPMTolerance()
{
    return hybridPropulsion.GenerationEngageRPMTolerance;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::MinimumGenerationDisengageRPM()
{
    return hybridPropulsion.MinimumGenerationDisengageRPM;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::MaximumGenerationDisengageRPM()
{
    return hybridPropulsion.MaximumGenerationDisengageRPM;
}
HamJet::Types::HJTypes::RPM HybridPropulsionParameters::GenerationDisengageRPMTolerance()
{
    return hybridPropulsion.GenerationDisengageRPMTolerance;
}
 HybridPropulsionParameters::()
{
    return hybridPropulsion.;
}

// Jet Axis Ramp
HamJet::Types::HJTypes::TimeInterval JetAxisRampParameters::SteeringRampTime()
{
    return jetAxisRamp.SteeringRampTime;
}
HamJet::Types::HJTypes::TimeInterval JetAxisRampParameters::ReverseRampTime()
{
    return jetAxisRamp.ReverseRampTime;
}

// Jet Characteristics
HamJet::Types::HJTypes::RatioVeryHighBipolarShortish JetCharacteristicsParameters::SteeringSlope()
{
    return jetCharacteristics.SteeringSlope;
}
HamJet::Types::HJTypes::RatioVeryHighBipolarShortish JetCharacteristicsParameters::BucketCylinderSlope()
{
    return jetCharacteristics.BucketCylinderSlope;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::NozzleRadius()
{
    return jetCharacteristics.NozzleRadius;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::HorizontalSplitterToBucketPivot()
{
    return jetCharacteristics.HorizontalSplitterToBucketPivot;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::BucketCylinderEndToBucketPivot()
{
    return jetCharacteristics.BucketCylinderEndToBucketPivot;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::BucketCylinderPivotToBucketPivot()
{
    return jetCharacteristics.BucketCylinderPivotToBucketPivot;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::BucketPivotOffset()
{
    return jetCharacteristics.BucketPivotOffset;
}
HamJet::Types::HJTypes::AngleDegreesBipolar JetCharacteristicsParameters::HorizontalSplitterToBucketCylinderEndAngle()
{
    return jetCharacteristics.HorizontalSplitterToBucketCylinderEndAngle;
}
HamJet::Types::HJTypes::AngleDegreesBipolar JetCharacteristicsParameters::BucketCylinderPivotAngle()
{
    return jetCharacteristics.BucketCylinderPivotAngle;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::BucketPivotToNozzlePivotOffset()
{
    return jetCharacteristics.BucketPivotToNozzlePivotOffset;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::MinimumBucketCylinderPivotToBucketCylinderEnd()
{
    return jetCharacteristics.MinimumBucketCylinderPivotToBucketCylinderEnd;
}
HamJet::Types::HJTypes::AngleDegreesBipolar JetCharacteristicsParameters::DuctOutletAngleInVertical()
{
    return jetCharacteristics.DuctOutletAngleInVertical;
}
HamJet::Types::HJTypes::AngleDegreesBipolar JetCharacteristicsParameters::DuctOutletAngleInHorizontal()
{
    return jetCharacteristics.DuctOutletAngleInHorizontal;
}
HamJet::Types::HJTypes::AngleDegreesBipolar JetCharacteristicsParameters::SteeringNozzleLimit()
{
    return jetCharacteristics.SteeringNozzleLimit;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::MinimumBucketCylinderExtension()
{
    return jetCharacteristics.MinimumBucketCylinderExtension;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::CutBucketCylinderExtension()
{
    return jetCharacteristics.CutBucketCylinderExtension;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::DefaultZeroSpeedBucketCylinderExtension()
{
    return jetCharacteristics.DefaultZeroSpeedBucketCylinderExtension;
}
HamJet::Types::HJTypes::LengthLow JetCharacteristicsParameters::MaximumBucketCylinderExtension()
{
    return jetCharacteristics.MaximumBucketCylinderExtension;
}
HamJet::Types::HJTypes::PercentageUnipolar JetCharacteristicsParameters::FullAheadStroke()
{
    return jetCharacteristics.FullAheadStroke;
}
HamJet::Types::HJTypes::PercentageUnipolar JetCharacteristicsParameters::FullReverseStroke()
{
    return jetCharacteristics.FullReverseStroke;
}
HamJet::Types::HJTypes::AngleDegreesBipolar JetCharacteristicsParameters::FullPortSteeringNozzleAngle()
{
    return jetCharacteristics.FullPortSteeringNozzleAngle;
}
HamJet::Types::HJTypes::AngleDegreesBipolar JetCharacteristicsParameters::FullStarboardSteeringNozzleAngle()
{
    return jetCharacteristics.FullStarboardSteeringNozzleAngle;
}
HamJet::Types::HJTypes::PercentageUnipolar JetCharacteristicsParameters::FullPortSteeringStroke()
{
    return jetCharacteristics.FullPortSteeringStroke;
}
HamJet::Types::HJTypes::PercentageUnipolar JetCharacteristicsParameters::FullStarboardSteeringStroke()
{
    return jetCharacteristics.FullStarboardSteeringStroke;
}
HamJet::Types::HJTypes::PercentageShortish JetCharacteristicsParameters::PumpEfficiency()
{
    return jetCharacteristics.PumpEfficiency;
}
HamJet::Types::HJTypes::PercentageShortish JetCharacteristicsParameters::InletEfficiency()
{
    return jetCharacteristics.InletEfficiency;
}
HamJet::Types::HJTypes::Ratio JetCharacteristicsParameters::WakeFactor()
{
    return jetCharacteristics.WakeFactor;
}
HamJet::Types::HJTypes::RatioHighShort JetCharacteristicsParameters::MaximumStreamToVesselVelocityRatio()
{
    return jetCharacteristics.MaximumStreamToVesselVelocityRatio;
}
HamJet::Types::HJTypes::Ratio JetCharacteristicsParameters::StaticReductionFactor()
{
    return jetCharacteristics.StaticReductionFactor;
}
HamJet::Types::HJTypes::PercentageShortish JetCharacteristicsParameters::DuctEfficiency()
{
    return jetCharacteristics.DuctEfficiency;
}
HamJet::Types::HJTypes::PowerTremendouslyHighLong JetCharacteristicsParameters::ImpellerRatingAt1000RPM()
{
    return jetCharacteristics.ImpellerRatingAt1000RPM;
}
HamJet::Types::HJTypes::AngleDegreesBipolar JetCharacteristicsParameters::JetDeadrise()
{
    return jetCharacteristics.JetDeadrise;
}
HamJet::Types::HJTypes::RPM JetCharacteristicsParameters::VectoredControlUpperJetShaftSpeedLimit()
{
    return jetCharacteristics.VectoredControlUpperJetShaftSpeedLimit;
}
 JetCharacteristicsParameters::()
{
    return jetCharacteristics.;
}

// Propulsion Controller Jet Axis Setup - Reverse
HamJet::Types::HJTypes::PercentageUnipolar PropulsionControllerJetAxisSetupParameters::ReverseMidStroke()
{
    return propulsionControllerJetAxisSetupReverse.MidStroke;
}
 PropulsionControllerJetAxisSetupParameters::Reverse()
{
    return propulsionControllerJetAxisSetupReverse.;
}

// Propulsion Controller Jet Axis Setup - Steering
HamJet::Types::HJTypes::PercentageUnipolar PropulsionControllerJetAxisSetupParameters::SteeringMidStroke()
{
    return propulsionControllerJetAxisSetupSteering.MidStroke;
}
 PropulsionControllerJetAxisSetupParameters::Steering()
{
    return propulsionControllerJetAxisSetupSteering.;
}

// Propulsion Line Control
HamJet::Types::HJTypes::PercentageUnipolar PropulsionLineControlParameters::ReverseDuctClearThrottleLimit()
{
    return propulsionLineControl.ReverseDuctClearThrottleLimit;
}
HamJet::Types::HJTypes::TimeInterval PropulsionLineControlParameters::ReverseDuctClearTimeout()
{
    return propulsionLineControl.ReverseDuctClearTimeout;
}
HamJet::Types::HJTypes::RPM PropulsionLineControlParameters::IdleJetShaftRPM()
{
    return propulsionLineControl.IdleJetShaftRPM;
}
HamJet::Types::HJTypes::RPM PropulsionLineControlParameters::MaximumJetShaftRPM()
{
    return propulsionLineControl.MaximumJetShaftRPM;
}
HamJet::Types::HJTypes::TimeInterval PropulsionLineControlParameters::ZeroThrustElectricStopDelay()
{
    return propulsionLineControl.ZeroThrustElectricStopDelay;
}
 PropulsionLineControlParameters::()
{
    return propulsionLineControl.;
}

// Propulsion Line Relay
HamJet::Types::HJTypes::RelayFunction PropulsionLineRelayParameters::AuxiliaryRelay1Function()
{
    return propulsionLineRelay.AuxiliaryRelay1Function;
}
HamJet::Types::HJTypes::SwitchState PropulsionLineRelayParameters::AuxiliaryRelay1ActiveState()
{
    return propulsionLineRelay.AuxiliaryRelay1ActiveState;
}
HamJet::Types::HJTypes::RelayFunction PropulsionLineRelayParameters::AuxiliaryRelay2Function()
{
    return propulsionLineRelay.AuxiliaryRelay2Function;
}
HamJet::Types::HJTypes::SwitchState PropulsionLineRelayParameters::AuxiliaryRelay2ActiveState()
{
    return propulsionLineRelay.AuxiliaryRelay2ActiveState;
}
HamJet::Types::HJTypes::RelayFunction PropulsionLineRelayParameters::IdleSwitch1Function()
{
    return propulsionLineRelay.IdleSwitch1Function;
}
HamJet::Types::HJTypes::SwitchState PropulsionLineRelayParameters::IdleSwitch1ActiveState()
{
    return propulsionLineRelay.IdleSwitch1ActiveState;
}
HamJet::Types::HJTypes::RelayFunction PropulsionLineRelayParameters::IdleSwitch2Function()
{
    return propulsionLineRelay.IdleSwitch2Function;
}
HamJet::Types::HJTypes::SwitchState PropulsionLineRelayParameters::IdleSwitch2ActiveState()
{
    return propulsionLineRelay.IdleSwitch2ActiveState;
}
HamJet::Types::HJTypes::PercentageUnipolar PropulsionLineRelayParameters::IdleSwitchThreshold()
{
    return propulsionLineRelay.IdleSwitchThreshold;
}
HamJet::Types::HJTypes::PercentageUnipolar PropulsionLineRelayParameters::HighThrottleSwitchThreshold()
{
    return propulsionLineRelay.HighThrottleSwitchThreshold;
}
HamJet::Types::HJTypes::OutputFunction PropulsionLineRelayParameters::AuxiliaryRelay1OutputFunction()
{
    return propulsionLineRelay.AuxiliaryRelay1OutputFunction;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh PropulsionLineRelayParameters::AuxiliaryRelay1PulseTime()
{
    return propulsionLineRelay.AuxiliaryRelay1PulseTime;
}
HamJet::Types::HJTypes::OutputFunction PropulsionLineRelayParameters::AuxiliaryRelay2OutputFunction()
{
    return propulsionLineRelay.AuxiliaryRelay2OutputFunction;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh PropulsionLineRelayParameters::AuxiliaryRelay2PulseTime()
{
    return propulsionLineRelay.AuxiliaryRelay2PulseTime;
}
HamJet::Types::HJTypes::OutputFunction PropulsionLineRelayParameters::IdleSwitch1OutputFunction()
{
    return propulsionLineRelay.IdleSwitch1OutputFunction;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh PropulsionLineRelayParameters::IdleSwitch1PulseTime()
{
    return propulsionLineRelay.IdleSwitch1PulseTime;
}
HamJet::Types::HJTypes::OutputFunction PropulsionLineRelayParameters::IdleSwitch2OutputFunction()
{
    return propulsionLineRelay.IdleSwitch2OutputFunction;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh PropulsionLineRelayParameters::IdleSwitch2PulseTime()
{
    return propulsionLineRelay.IdleSwitch2PulseTime;
}
 PropulsionLineRelayParameters::()
{
    return propulsionLineRelay.;
}

// Propulsion Line State Detection
HamJet::Types::HJTypes::RPM PropulsionLineStateDetectionParameters::JetShaftSpeedThreshold()
{
    return propulsionLineStateDetection.JetShaftSpeedThreshold;
}
HamJet::Types::HJTypes::PressureShort PropulsionLineStateDetectionParameters::JetHydraulicOilPressureThreshold()
{
    return propulsionLineStateDetection.JetHydraulicOilPressureThreshold;
}
HamJet::Types::HJTypes::TimeInterval PropulsionLineStateDetectionParameters::CheckEngineStateDelay()
{
    return propulsionLineStateDetection.CheckEngineStateDelay;
}
HamJet::Types::HJTypes::TimeInterval PropulsionLineStateDetectionParameters::HydraulicPowerTimeThreshold()
{
    return propulsionLineStateDetection.HydraulicPowerTimeThreshold;
}
HamJet::Types::HJTypes::HydraulicPowerDetectionMethod PropulsionLineStateDetectionParameters::HydraulicPowerDetectionMethod()
{
    return propulsionLineStateDetection.HydraulicPowerDetectionMethod;
}
HamJet::Types::HJTypes::RPM PropulsionLineStateDetectionParameters::JetShaftFreewheelingDetectionShaftSpeed()
{
    return propulsionLineStateDetection.JetShaftFreewheelingDetectionShaftSpeed;
}
HamJet::Types::HJTypes::TimeInterval PropulsionLineStateDetectionParameters::JetShaftFreewheelingDetectionTime()
{
    return propulsionLineStateDetection.JetShaftFreewheelingDetectionTime;
}
 PropulsionLineStateDetectionParameters::()
{
    return propulsionLineStateDetection.;
}

// RPM Limits
const ArrayWrapper<HamJet::Types::HJTypes::RPM, 6>& RPMLimitsParameters::IdleJetShaftRPM()
{
    return rpmlimitsIdleJetShaftRPM;
}
const ArrayWrapper<HamJet::Types::HJTypes::RPM, 6>& RPMLimitsParameters::MaximumJetShaftRPM()
{
    return rpmlimitsMaximumJetShaftRPM;
}
 RPMLimitsParameters::()
{
    return rpmlimits.;
}

// Shaft Brake
HamJet::Types::HJTypes::RPM ShaftBrakeParameters::ShaftSpeedThreshold()
{
    return shaftBrake.ShaftSpeedThreshold;
}
HamJet::Types::HJTypes::TimeInterval ShaftBrakeParameters::EngagementDelay()
{
    return shaftBrake.EngagementDelay;
}
HamJet::Types::HJTypes::TimeInterval ShaftBrakeParameters::MonitorDelay()
{
    return shaftBrake.MonitorDelay;
}
HamJet::Types::HJTypes::TimeInterval ShaftBrakeParameters::NeutralDelay()
{
    return shaftBrake.NeutralDelay;
}
 ShaftBrakeParameters::()
{
    return shaftBrake.;
}

// Static Cavitation Protection
HamJet::Types::HJTypes::GainBipolarHigh StaticCavitationProtectionParameters::CoefficientA()
{
    return staticCavitationProtection.CoefficientA;
}
HamJet::Types::HJTypes::GainBipolarHigh StaticCavitationProtectionParameters::CoefficientB()
{
    return staticCavitationProtection.CoefficientB;
}
HamJet::Types::HJTypes::RPM StaticCavitationProtectionParameters::CoefficientC()
{
    return staticCavitationProtection.CoefficientC;
}
 StaticCavitationProtectionParameters::()
{
    return staticCavitationProtection.;
}

// Throttle Control
HamJet::Types::HJTypes::PercentageUnipolar ThrottleControlParameters::MinimumThrottleOutput()
{
    return throttleControl.MinimumThrottleOutput;
}
HamJet::Types::HJTypes::PercentageUnipolar ThrottleControlParameters::MaximumThrottleOutput()
{
    return throttleControl.MaximumThrottleOutput;
}
HamJet::Types::HJTypes::PercentageUnipolar ThrottleControlParameters::ReverseDuctProtectionThrottleLimit()
{
    return throttleControl.ReverseDuctProtectionThrottleLimit;
}
bool ThrottleControlParameters::ReverseDuctThrottleInhibitIsEnabled()
{
    return throttleControl.ReverseDuctThrottleInhibitIsEnabled;
}
HamJet::Types::HJTypes::PercentageUnipolar ThrottleControlParameters::RemoteDriveIdleThrottleJack()
{
    return throttleControl.RemoteDriveIdleThrottleJack;
}
 ThrottleControlParameters::()
{
    return throttleControl.;
}

// Throttle Interface - Primary
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::PrimaryBiasVoltage()
{
    return throttleInterfacePrimary.BiasVoltage;
}
HamJet::Types::HJTypes::CurrentUltraLow ThrottleInterfaceParameters::PrimaryBiasCurrent()
{
    return throttleInterfacePrimary.BiasCurrent;
}
HamJet::Types::HJTypes::ResistanceHigh ThrottleInterfaceParameters::PrimaryInputImpedance()
{
    return throttleInterfacePrimary.InputImpedance;
}
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::PrimaryVoltageMinimum()
{
    return throttleInterfacePrimary.VoltageMinimum;
}
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::PrimaryVoltageMaximum()
{
    return throttleInterfacePrimary.VoltageMaximum;
}
HamJet::Types::HJTypes::CurrentUltraLow ThrottleInterfaceParameters::PrimaryCurrentMinimum()
{
    return throttleInterfacePrimary.CurrentMinimum;
}
HamJet::Types::HJTypes::CurrentUltraLow ThrottleInterfaceParameters::PrimaryCurrentMaximum()
{
    return throttleInterfacePrimary.CurrentMaximum;
}
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::PrimaryFrequencyVoltage()
{
    return throttleInterfacePrimary.FrequencyVoltage;
}
HamJet::Types::HJTypes::Frequency ThrottleInterfaceParameters::PrimaryFrequencyMinimum()
{
    return throttleInterfacePrimary.FrequencyMinimum;
}
HamJet::Types::HJTypes::Frequency ThrottleInterfaceParameters::PrimaryFrequencyMaximum()
{
    return throttleInterfacePrimary.FrequencyMaximum;
}
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::PrimaryPWMVoltage()
{
    return throttleInterfacePrimary.PWMVoltage;
}
HamJet::Types::HJTypes::Frequency ThrottleInterfaceParameters::PrimaryPWMFrequency()
{
    return throttleInterfacePrimary.PWMFrequency;
}
HamJet::Types::HJTypes::PercentageUnipolar ThrottleInterfaceParameters::PrimaryPWMMinimum()
{
    return throttleInterfacePrimary.PWMMinimum;
}
HamJet::Types::HJTypes::PercentageUnipolar ThrottleInterfaceParameters::PrimaryPWMMaximum()
{
    return throttleInterfacePrimary.PWMMaximum;
}
 ThrottleInterfaceParameters::Primary()
{
    return throttleInterfacePrimary.;
}

// Throttle Interface - Secondary
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::SecondaryBiasVoltage()
{
    return throttleInterfaceSecondary.BiasVoltage;
}
HamJet::Types::HJTypes::CurrentUltraLow ThrottleInterfaceParameters::SecondaryBiasCurrent()
{
    return throttleInterfaceSecondary.BiasCurrent;
}
HamJet::Types::HJTypes::ResistanceHigh ThrottleInterfaceParameters::SecondaryInputImpedance()
{
    return throttleInterfaceSecondary.InputImpedance;
}
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::SecondaryVoltageMinimum()
{
    return throttleInterfaceSecondary.VoltageMinimum;
}
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::SecondaryVoltageMaximum()
{
    return throttleInterfaceSecondary.VoltageMaximum;
}
HamJet::Types::HJTypes::CurrentUltraLow ThrottleInterfaceParameters::SecondaryCurrentMinimum()
{
    return throttleInterfaceSecondary.CurrentMinimum;
}
HamJet::Types::HJTypes::CurrentUltraLow ThrottleInterfaceParameters::SecondaryCurrentMaximum()
{
    return throttleInterfaceSecondary.CurrentMaximum;
}
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::SecondaryFrequencyVoltage()
{
    return throttleInterfaceSecondary.FrequencyVoltage;
}
HamJet::Types::HJTypes::Frequency ThrottleInterfaceParameters::SecondaryFrequencyMinimum()
{
    return throttleInterfaceSecondary.FrequencyMinimum;
}
HamJet::Types::HJTypes::Frequency ThrottleInterfaceParameters::SecondaryFrequencyMaximum()
{
    return throttleInterfaceSecondary.FrequencyMaximum;
}
HamJet::Types::HJTypes::Voltage ThrottleInterfaceParameters::SecondaryPWMVoltage()
{
    return throttleInterfaceSecondary.PWMVoltage;
}
HamJet::Types::HJTypes::Frequency ThrottleInterfaceParameters::SecondaryPWMFrequency()
{
    return throttleInterfaceSecondary.PWMFrequency;
}
HamJet::Types::HJTypes::PercentageUnipolar ThrottleInterfaceParameters::SecondaryPWMMinimum()
{
    return throttleInterfaceSecondary.PWMMinimum;
}
HamJet::Types::HJTypes::PercentageUnipolar ThrottleInterfaceParameters::SecondaryPWMMaximum()
{
    return throttleInterfaceSecondary.PWMMaximum;
}
 ThrottleInterfaceParameters::Secondary()
{
    return throttleInterfaceSecondary.;
}

// Throttle Ramp
HamJet::Types::HJTypes::TimeInterval ThrottleRampParameters::ThrottleRampTime()
{
    return throttleRamp.ThrottleRampTime;
}

// Throttle Response
const ArrayWrapper<HamJet::Types::HJTypes::RPM, 11>& ThrottleResponseParameters::JetShaftSpeed()
{
    return throttleResponseJetShaftSpeed;
}
const ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 11>& ThrottleResponseParameters::ThrottleDemand()
{
    return throttleResponseThrottleDemand;
}
 ThrottleResponseParameters::()
{
    return throttleResponse.;
}

// Vessel Wide Propulsion Line Control
bool VesselWidePropulsionLineControlParameters::ForceEngineIdleOnEntryToBackupOrLocal()
{
    return vesselWidePropulsionLineControl.ForceEngineIdleOnEntryToBackupOrLocal;
}
bool VesselWidePropulsionLineControlParameters::ForceEngineDisengageOnEntryToBackupOrLocal()
{
    return vesselWidePropulsionLineControl.ForceEngineDisengageOnEntryToBackupOrLocal;
}
bool VesselWidePropulsionLineControlParameters::ForceEngineDisengageOnExitFromBackupOrLocal()
{
    return vesselWidePropulsionLineControl.ForceEngineDisengageOnExitFromBackupOrLocal;
}
bool VesselWidePropulsionLineControlParameters::ThrottleShutdownOnLossOfJetControl()
{
    return vesselWidePropulsionLineControl.ThrottleShutdownOnLossOfJetControl;
}
bool VesselWidePropulsionLineControlParameters::AllowRemoteJetControlDuringThrottleShutdown()
{
    return vesselWidePropulsionLineControl.AllowRemoteJetControlDuringThrottleShutdown;
}
 VesselWidePropulsionLineControlParameters::()
{
    return vesselWidePropulsionLineControl.;
}

// Physical Properties
HamJet::Types::HJTypes::Density PhysicalPropertiesParameters::WaterDensity()
{
    return physicalProperties.WaterDensity;
}

// FiFi Control Set Throttle Control
const ArrayWrapper<HamJet::Types::HJTypes::PercentageShortish, 6>& FiFiControlSetThrottleControlParameters::ThrottleMaximum()
{
    return fiFiControlSetThrottleControlThrottleMaximum;
}
 FiFiControlSetThrottleControlParameters::()
{
    return fiFiControlSetThrottleControl.;
}

// Direct Propulsion Control
HamJet::Types::HJTypes::ThrustLong DirectPropulsionControlParameters::MagnitudeLimit()
{
    return directPropulsionControl.MagnitudeLimit;
}
HamJet::Types::HJTypes::Signal DirectPropulsionControlParameters::MagnitudeThresholdToFeedbackDemandedAzimuth()
{
    return directPropulsionControl.MagnitudeThresholdToFeedbackDemandedAzimuth;
}
HamJet::Types::HJTypes::PercentageUnipolar DirectPropulsionControlParameters::DPIIdleThrottleJack()
{
    return directPropulsionControl.DPIIdleThrottleJack;
}
 DirectPropulsionControlParameters::()
{
    return directPropulsionControl.;
}

