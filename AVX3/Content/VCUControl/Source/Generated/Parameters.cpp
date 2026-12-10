/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a VCUControl -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

#include "VesselControlParameters.h"
#include "StandardControlSetProcessor.h"
#include "ControlSetProcessorData.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Characteristics::Identity;

// Parameter Access for VCUControl

// PG RAM copies
namespace
{
    AVX3Protocol::AdvancedControlJetThrustEnvelope advancedControlJetThrustEnvelope;
    ArrayWrapper<HamJet::Types::HJTypes::ThrustLong, 6> advancedControlJetThrustEnvelopeJetThrustEnvelopeAheadMax(advancedControlJetThrustEnvelope.JetThrustEnvelopeAheadMax);
    ArrayWrapper<HamJet::Types::HJTypes::ThrustLong, 6> advancedControlJetThrustEnvelopeJetThrustEnvelopeAsternMax(advancedControlJetThrustEnvelope.JetThrustEnvelopeAsternMax);
    ArrayWrapper<HamJet::Types::HJTypes::ThrustLong, 6> advancedControlJetThrustEnvelopeJetThrustEnvelopeSwayMax(advancedControlJetThrustEnvelope.JetThrustEnvelopeSwayMax);
    AVX3Protocol::AutomaticGearboxControl automaticGearboxControl;
    AVX3Protocol::BatteryChargeLevel batteryChargeLevel;
    AVX3Protocol::BowThrusterOffset bowThrusterOffset;
    ArrayWrapper<HamJet::Types::HJTypes::LengthHigh, 3> bowThrusterOffsetInX(bowThrusterOffset.InX);
    ArrayWrapper<HamJet::Types::HJTypes::Length, 3> bowThrusterOffsetInY(bowThrusterOffset.InY);
    AVX3Protocol::VectorControlBowThrusterThrustEnvelope vectorControlBowThrusterThrustEnvelope;
    ArrayWrapper<HamJet::Types::HJTypes::ThrustLong, 3> vectorControlBowThrusterThrustEnvelopeMaximumSwayThrust(vectorControlBowThrusterThrustEnvelope.MaximumSwayThrust);
    AVX3Protocol::GearboxControl gearboxControl;
    AVX3Protocol::JetOffset jetOffset;
    ArrayWrapper<HamJet::Types::HJTypes::LengthHigh, 6> jetOffsetInX(jetOffset.InX);
    ArrayWrapper<HamJet::Types::HJTypes::Length, 6> jetOffsetInY(jetOffset.InY);
    AVX3Protocol::RPMLimits rpmlimits;
    ArrayWrapper<HamJet::Types::HJTypes::RPM, 6> rpmlimitsIdleJetShaftRPM(rpmlimits.IdleJetShaftRPM);
    ArrayWrapper<HamJet::Types::HJTypes::RPM, 6> rpmlimitsMaximumJetShaftRPM(rpmlimits.MaximumJetShaftRPM);
    AVX3Protocol::StandardControl standardControl;
    AVX3Protocol::ThreeAxisControl threeAxisControl;
    AVX3Protocol::ThreeAxisInput threeAxisInput;
    AVX3Protocol::ThrottleLeverCurve throttleLeverCurve;
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 15> throttleLeverCurveInput(throttleLeverCurve.Input);
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 15> throttleLeverCurveDemand(throttleLeverCurve.Demand);
    AVX3Protocol::VesselControl vesselControl;
    AVX3Protocol::VesselFiFiControl vesselFiFiControl;
    ArrayWrapper<HamJet::Types::HJTypes::RatioHighShort, 6> vesselFiFiControlFiFiThrottleSensitivityFactor(vesselFiFiControl.FiFiThrottleSensitivityFactor);
    AVX3Protocol::FiFiControlSetThrottleControl fiFiControlSetThrottleControl;
    ArrayWrapper<HamJet::Types::HJTypes::PercentageShortish, 6> fiFiControlSetThrottleControlThrottleMaximum(fiFiControlSetThrottleControl.ThrottleMaximum);
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &advancedControlJetThrustEnvelope, AVX3Protocol::PGNumber::PGNAdvancedControlJetThrustEnvelope );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlJetThrustEnvelope ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlJetThrustEnvelope = {};
    }

    LoadPG( &automaticGearboxControl, AVX3Protocol::PGNumber::PGNAutomaticGearboxControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( automaticGearboxControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        automaticGearboxControl = {};
    }

    LoadPG( &batteryChargeLevel, AVX3Protocol::PGNumber::PGNBatteryChargeLevel );
    if ( !HamJet::Protocols::IsValid( std::as_const( batteryChargeLevel ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        batteryChargeLevel = {};
    }

    LoadPG( &bowThrusterOffset, AVX3Protocol::PGNumber::PGNBowThrusterOffset );
    if ( !HamJet::Protocols::IsValid( std::as_const( bowThrusterOffset ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        bowThrusterOffset = {};
    }

    LoadPG( &vectorControlBowThrusterThrustEnvelope, AVX3Protocol::PGNumber::PGNVectorControlBowThrusterThrustEnvelope );
    if ( !HamJet::Protocols::IsValid( std::as_const( vectorControlBowThrusterThrustEnvelope ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        vectorControlBowThrusterThrustEnvelope = {};
    }

    LoadPG( &gearboxControl, AVX3Protocol::PGNumber::PGNGearboxControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( gearboxControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        gearboxControl = {};
    }

    LoadPG( &jetOffset, AVX3Protocol::PGNumber::PGNJetOffset );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetOffset ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetOffset = {};
    }

    LoadPG( &rpmlimits, AVX3Protocol::PGNumber::PGNRPMLimits );
    if ( !HamJet::Protocols::IsValid( std::as_const( rpmlimits ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        rpmlimits = {};
    }

    LoadPG( &standardControl, AVX3Protocol::PGNumber::PGNStandardControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( standardControl ) )
         || !StandardControlSetProcessor::CheckParameters( std::as_const( standardControl ) )
         || !ControlSetProcessorData::StandardControlSet::CheckParameters( std::as_const( standardControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        standardControl = {};
    }

    LoadPG( &threeAxisControl, AVX3Protocol::PGNumber::PGNThreeAxisControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( threeAxisControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        threeAxisControl = {};
    }

    LoadPG( &threeAxisInput, AVX3Protocol::PGNumber::PGNThreeAxisInput );
    if ( !HamJet::Protocols::IsValid( std::as_const( threeAxisInput ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        threeAxisInput = {};
    }

    LoadPG( &throttleLeverCurve, AVX3Protocol::PGNumber::PGNThrottleLeverCurve );
    if ( !HamJet::Protocols::IsValid( std::as_const( throttleLeverCurve ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        throttleLeverCurve = {};
    }

    LoadPG( &vesselControl, AVX3Protocol::PGNumber::PGNVesselControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( vesselControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        vesselControl = {};
    }

    LoadPG( &vesselFiFiControl, AVX3Protocol::PGNumber::PGNVesselFiFiControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( vesselFiFiControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        vesselFiFiControl = {};
    }

    LoadPG( &fiFiControlSetThrottleControl, AVX3Protocol::PGNumber::PGNFiFiControlSetThrottleControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( fiFiControlSetThrottleControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        fiFiControlSetThrottleControl = {};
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
        case AVX3Protocol::PGNBowThrusterOffset:
        {
            AVX3Protocol::BowThrusterOffset pg;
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
        case AVX3Protocol::PGNStandardControl:
        {
            AVX3Protocol::StandardControl pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && StandardControlSetProcessor::CheckParameters( std::as_const( pg ) )
                         && ControlSetProcessorData::StandardControlSet::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNThreeAxisControl:
        {
            AVX3Protocol::ThreeAxisControl pg;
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
        case AVX3Protocol::PGNThrottleLeverCurve:
        {
            AVX3Protocol::ThrottleLeverCurve pg;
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
        case AVX3Protocol::PGNVesselFiFiControl:
        {
            AVX3Protocol::VesselFiFiControl pg;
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
        case AVX3Protocol::PGNJetOffset:
        {
            AVX3Protocol::JetOffset pg;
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
        case AVX3Protocol::PGNThreeAxisInput:
        {
            AVX3Protocol::ThreeAxisInput pg;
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
        case AVX3Protocol::PGNBatteryChargeLevel:
        {
            AVX3Protocol::BatteryChargeLevel pg;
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
        case AVX3Protocol::PGNAdvancedControlJetThrustEnvelope:
        {
            AVX3Protocol::AdvancedControlJetThrustEnvelope pg;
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
        case AVX3Protocol::PGNVesselControl:
        {
            AVX3Protocol::VesselControl pg;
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
        case AVX3Protocol::PGNVectorControlBowThrusterThrustEnvelope:
        {
            AVX3Protocol::VectorControlBowThrusterThrustEnvelope pg;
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
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlJetThrustEnvelope - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 1:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAutomaticGearboxControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 2:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNBatteryChargeLevel - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 3:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNBowThrusterOffset - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 4:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNVectorControlBowThrusterThrustEnvelope - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 5:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNGearboxControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 6:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetOffset - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 7:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNRPMLimits - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 8:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNStandardControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 9:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThreeAxisControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 10:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThreeAxisInput - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 11:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThrottleLeverCurve - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 12:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNVesselControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 13:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNVesselFiFiControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 14:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNFiFiControlSetThrottleControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// Advanced Control Jet Thrust Envelope
const ArrayWrapper<HamJet::Types::HJTypes::ThrustLong, 6>& AdvancedControlJetThrustEnvelopeParameters::JetThrustEnvelopeAheadMax()
{
    return advancedControlJetThrustEnvelopeJetThrustEnvelopeAheadMax;
}
const ArrayWrapper<HamJet::Types::HJTypes::ThrustLong, 6>& AdvancedControlJetThrustEnvelopeParameters::JetThrustEnvelopeAsternMax()
{
    return advancedControlJetThrustEnvelopeJetThrustEnvelopeAsternMax;
}
const ArrayWrapper<HamJet::Types::HJTypes::ThrustLong, 6>& AdvancedControlJetThrustEnvelopeParameters::JetThrustEnvelopeSwayMax()
{
    return advancedControlJetThrustEnvelopeJetThrustEnvelopeSwayMax;
}

// Automatic Gearbox Control
HamJet::Types::HJTypes::TimeInterval AutomaticGearboxControlParameters::AutomaticShaftDisengagementDelay()
{
    return automaticGearboxControl.AutomaticShaftDisengagementDelay;
}

// Battery Charge Level
HamJet::Types::HJTypes::PercentageShortish BatteryChargeLevelParameters::DeadFlatIfBelowReportedSOC()
{
    return batteryChargeLevel.DeadFlatIfBelowReportedSOC;
}
HamJet::Types::HJTypes::PercentageShortish BatteryChargeLevelParameters::FlatIfBelowReportedSOC()
{
    return batteryChargeLevel.FlatIfBelowReportedSOC;
}
HamJet::Types::HJTypes::PercentageShortish BatteryChargeLevelParameters::FullIfBelowReportedSOC()
{
    return batteryChargeLevel.FullIfBelowReportedSOC;
}
HamJet::Types::HJTypes::PercentageShortish BatteryChargeLevelParameters::LowIfBelowUserSOC()
{
    return batteryChargeLevel.LowIfBelowUserSOC;
}
HamJet::Types::HJTypes::PercentageShortish BatteryChargeLevelParameters::MediumIfBelowUserSOC()
{
    return batteryChargeLevel.MediumIfBelowUserSOC;
}
 BatteryChargeLevelParameters::()
{
    return batteryChargeLevel.;
}

// Bow Thruster Offset
const ArrayWrapper<HamJet::Types::HJTypes::LengthHigh, 3>& BowThrusterOffsetParameters::InX()
{
    return bowThrusterOffsetInX;
}
const ArrayWrapper<HamJet::Types::HJTypes::Length, 3>& BowThrusterOffsetParameters::InY()
{
    return bowThrusterOffsetInY;
}

// Vector Control Bow Thruster Thrust Envelope
const ArrayWrapper<HamJet::Types::HJTypes::ThrustLong, 3>& VectorControlBowThrusterThrustEnvelopeParameters::MaximumSwayThrust()
{
    return vectorControlBowThrusterThrustEnvelopeMaximumSwayThrust;
}

// Gearbox Control
HamJet::Types::HJTypes::TimeInterval GearboxControlParameters::GearChangeWaitTime()
{
    return gearboxControl.GearChangeWaitTime;
}

// Jet Offset
const ArrayWrapper<HamJet::Types::HJTypes::LengthHigh, 6>& JetOffsetParameters::InX()
{
    return jetOffsetInX;
}
const ArrayWrapper<HamJet::Types::HJTypes::Length, 6>& JetOffsetParameters::InY()
{
    return jetOffsetInY;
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

// Standard Control
HamJet::Types::HJTypes::ValidatedUInt8 StandardControlParameters::HelmWheelCurveId()
{
    return standardControl.HelmWheelCurveId;
}
HamJet::Types::HJTypes::ValidatedUInt8 StandardControlParameters::HelmJoystickCurveId()
{
    return standardControl.HelmJoystickCurveId;
}
HamJet::Types::HJTypes::ValidatedUInt8 StandardControlParameters::HelmTillerCurveId()
{
    return standardControl.HelmTillerCurveId;
}
HamJet::Types::HJTypes::ValidatedUInt8 StandardControlParameters::SteeringJoystickCurveId()
{
    return standardControl.SteeringJoystickCurveId;
}
bool StandardControlParameters::BucketAssistedSteeringOn()
{
    return standardControl.BucketAssistedSteeringOn;
}
HamJet::Types::HJTypes::PercentageShort StandardControlParameters::LeverWidth()
{
    return standardControl.LeverWidth;
}
bool StandardControlParameters::CentreDemandAllocationIsCalculated()
{
    return standardControl.CentreDemandAllocationIsCalculated;
}
HamJet::Types::HJTypes::PercentageShort StandardControlParameters::CentreDemandAllocationBias()
{
    return standardControl.CentreDemandAllocationBias;
}
HamJet::Types::HJTypes::PercentageUnipolar StandardControlParameters::CombinedLeverMaximumAsternThrottle()
{
    return standardControl.CombinedLeverMaximumAsternThrottle;
}
bool StandardControlParameters::ForceEngineIdleOnEntryToRemoteBackup()
{
    return standardControl.ForceEngineIdleOnEntryToRemoteBackup;
}
 StandardControlParameters::()
{
    return standardControl.;
}

// Three Axis Control
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::MaximumSwayThrottle()
{
    return threeAxisControl.MaximumSwayThrottle;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::MaximumSwayThrottleWithBowThruster()
{
    return threeAxisControl.MaximumSwayThrottleWithBowThruster;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::MaximumAheadThrottle()
{
    return threeAxisControl.MaximumAheadThrottle;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::MaximumAsternThrottle()
{
    return threeAxisControl.MaximumAsternThrottle;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::MaximumYawThrottle()
{
    return threeAxisControl.MaximumYawThrottle;
}
HamJet::Types::HJTypes::AngleDegrees ThreeAxisControlParameters::SwayHeadingCompensation()
{
    return threeAxisControl.SwayHeadingCompensation;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::SwaySurgeCompensation()
{
    return threeAxisControl.SwaySurgeCompensation;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::FullAheadDemand()
{
    return threeAxisControl.FullAheadDemand;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::MaximumThrottle()
{
    return threeAxisControl.MaximumThrottle;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::IdleThrottleMaximum()
{
    return threeAxisControl.IdleThrottleMaximum;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::FullThrottleMinimum()
{
    return threeAxisControl.FullThrottleMinimum;
}
HamJet::Types::HJTypes::PercentageShort ThreeAxisControlParameters::FullThrottleMaximum()
{
    return threeAxisControl.FullThrottleMaximum;
}
HamJet::Types::HJTypes::PercentageUnipolar ThreeAxisControlParameters::ThrottleSlew()
{
    return threeAxisControl.ThrottleSlew;
}
HamJet::Types::HJTypes::TimeIntervalHigh ThreeAxisControlParameters::MaximumThrottleSustainTime()
{
    return threeAxisControl.MaximumThrottleSustainTime;
}
HamJet::Types::HJTypes::UnityScalar ThreeAxisControlParameters::AtEndstopMargin()
{
    return threeAxisControl.AtEndstopMargin;
}
bool ThreeAxisControlParameters::UseGatedGain()
{
    return threeAxisControl.UseGatedGain;
}

// Three Axis Input
HamJet::Types::HJTypes::SignalBipolar ThreeAxisInputParameters::ZeroInputDeadband()
{
    return threeAxisInput.ZeroInputDeadband;
}

// Throttle Lever Curve
const ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 15>& ThrottleLeverCurveParameters::Input()
{
    return throttleLeverCurveInput;
}
const ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 15>& ThrottleLeverCurveParameters::Demand()
{
    return throttleLeverCurveDemand;
}
 ThrottleLeverCurveParameters::()
{
    return throttleLeverCurve.;
}

// Vessel Control
HamJet::Types::HJTypes::TimeInterval VesselControlParameters::SettleTimeout()
{
    return vesselControl.SettleTimeout;
}
HamJet::Types::HJTypes::Velocity VesselControlParameters::SurgeStationaryLimit()
{
    return vesselControl.SurgeStationaryLimit;
}
HamJet::Types::HJTypes::Velocity VesselControlParameters::SwayStationaryLimit()
{
    return vesselControl.SwayStationaryLimit;
}
HamJet::Types::HJTypes::AngularVelocity VesselControlParameters::YawStationaryLimit()
{
    return vesselControl.YawStationaryLimit;
}
bool VesselControlParameters::AdvancedControlOnlyUseOuterPropulsionLines()
{
    return vesselControl.AdvancedControlOnlyUseOuterPropulsionLines;
}
HamJet::Types::HJTypes::PercentageShort VesselControlParameters::MaximumIdleThrottleAdjustment()
{
    return vesselControl.MaximumIdleThrottleAdjustment;
}
HamJet::Types::HJTypes::PercentageShort VesselControlParameters::AdvancedControlIdleThrottleLimit()
{
    return vesselControl.AdvancedControlIdleThrottleLimit;
}
HamJet::Types::HJTypes::PercentageShort VesselControlParameters::AdvancedControlIdleThrottleJack()
{
    return vesselControl.AdvancedControlIdleThrottleJack;
}
bool VesselControlParameters::IlluminationOffIsAllowed()
{
    return vesselControl.IlluminationOffIsAllowed;
}
HamJet::Types::HJTypes::PercentageShort VesselControlParameters::AutopilotEngageLimit()
{
    return vesselControl.AutopilotEngageLimit;
}
bool VesselControlParameters::AllowAdvancedControlsInElectricMode()
{
    return vesselControl.AllowAdvancedControlsInElectricMode;
}
bool VesselControlParameters::NightVisionModeIsAllowed()
{
    return vesselControl.NightVisionModeIsAllowed;
}
HamJet::Types::HJTypes::TimeIntervalUltraHigh VesselControlParameters::AdvancedControlMaximumThrustAlarmTimeLimit()
{
    return vesselControl.AdvancedControlMaximumThrustAlarmTimeLimit;
}
HamJet::Types::HJTypes::LengthHigh VesselControlParameters::AdvancedControlCannotHoldPositionWarningLimit()
{
    return vesselControl.AdvancedControlCannotHoldPositionWarningLimit;
}
HamJet::Types::HJTypes::LengthHigh VesselControlParameters::AdvancedControlCannotHoldPositionAlarmLimit()
{
    return vesselControl.AdvancedControlCannotHoldPositionAlarmLimit;
}
HamJet::Types::HJTypes::AngleDegreesShortish VesselControlParameters::AdvancedControlCannotHoldHeadingWarningLimit()
{
    return vesselControl.AdvancedControlCannotHoldHeadingWarningLimit;
}
HamJet::Types::HJTypes::AngleDegreesShortish VesselControlParameters::AdvancedControlCannotHoldHeadingAlarmLimit()
{
    return vesselControl.AdvancedControlCannotHoldHeadingAlarmLimit;
}
HamJet::Types::HJTypes::TimeInterval VesselControlParameters::ElectricShaftEngagementWaitTime()
{
    return vesselControl.ElectricShaftEngagementWaitTime;
}
HamJet::Types::HJTypes::PercentageShortFine VesselControlParameters::AutomaticShaftEngagementThrottleThreshold()
{
    return vesselControl.AutomaticShaftEngagementThrottleThreshold;
}
HamJet::Types::HJTypes::TimeInterval VesselControlParameters::AutomaticShaftEngagementDelay()
{
    return vesselControl.AutomaticShaftEngagementDelay;
}
HamJet::Types::HJTypes::PercentageBipolarShortish VesselControlParameters::AutomaticShaftEngagementReverseDuctThreshold()
{
    return vesselControl.AutomaticShaftEngagementReverseDuctThreshold;
}
bool VesselControlParameters::AutopilotPreventsDP()
{
    return vesselControl.AutopilotPreventsDP;
}
HamJet::Types::HJTypes::TimeIntervalVeryHigh VesselControlParameters::ChargePermissionExpiryTime()
{
    return vesselControl.ChargePermissionExpiryTime;
}
 VesselControlParameters::()
{
    return vesselControl.;
}

// Vessel FiFi Control
const ArrayWrapper<HamJet::Types::HJTypes::RatioHighShort, 6>& VesselFiFiControlParameters::FiFiThrottleSensitivityFactor()
{
    return vesselFiFiControlFiFiThrottleSensitivityFactor;
}
bool VesselFiFiControlParameters::FiFiIsAllowedInThreeAxisControl()
{
    return vesselFiFiControl.FiFiIsAllowedInThreeAxisControl;
}
 VesselFiFiControlParameters::()
{
    return vesselFiFiControl.;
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

