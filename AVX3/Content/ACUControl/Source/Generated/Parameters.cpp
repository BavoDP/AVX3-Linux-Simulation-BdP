/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a ACUControl -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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


using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Characteristics::Identity;

// Parameter Access for ACUControl

// PG RAM copies
namespace
{
    AVX3Protocol::AdvancedControlGain advancedControlGainSurge;
    AVX3Protocol::AdvancedControlGain advancedControlGainSway;
    AVX3Protocol::AdvancedControlGain advancedControlGainYaw;
    AVX3Protocol::AdvancedControllerInterface advancedControllerInterface;
    ArrayWrapper<uint8_t, 36> advancedControllerInterfaceGPSSoftwareVersion(advancedControllerInterface.GPSSoftwareVersion);
    AVX3Protocol::AdvancedControlVesselThrustEnvelope advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetOnly;
    AVX3Protocol::AdvancedControlVesselThrustEnvelope advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetOnly;
    AVX3Protocol::AdvancedControlVesselThrustEnvelope advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetOnly;
    AVX3Protocol::AdvancedControlVesselThrustEnvelope advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetAndBowThruster;
    AVX3Protocol::AdvancedControlVesselThrustEnvelope advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetAndBowThruster;
    AVX3Protocol::AdvancedControlVesselThrustEnvelope advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster;
    AVX3Protocol::AdvancedControl advancedControl;
    AVX3Protocol::ThreeAxisInput threeAxisInput;
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &advancedControlGainSurge, AVX3Protocol::PGNumber::PGNAdvancedControlGain, ParameterInstance::Surge );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlGainSurge ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlGainSurge = {};
    }

    LoadPG( &advancedControlGainSway, AVX3Protocol::PGNumber::PGNAdvancedControlGain, ParameterInstance::Sway );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlGainSway ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlGainSway = {};
    }

    LoadPG( &advancedControlGainYaw, AVX3Protocol::PGNumber::PGNAdvancedControlGain, ParameterInstance::Yaw );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlGainYaw ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlGainYaw = {};
    }

    LoadPG( &advancedControllerInterface, AVX3Protocol::PGNumber::PGNAdvancedControllerInterface );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControllerInterface ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControllerInterface = {};
    }

    LoadPG( &advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetOnly, AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope, ParameterInstance::YawUsingSteeringSwayUsingJetOnly );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetOnly ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetOnly = {};
    }

    LoadPG( &advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetOnly, AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope, ParameterInstance::YawUsingDifferentialSwayUsingJetOnly );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetOnly ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetOnly = {};
    }

    LoadPG( &advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetOnly, AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope, ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetOnly );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetOnly ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetOnly = {};
    }

    LoadPG( &advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetAndBowThruster, AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope, ParameterInstance::YawUsingSteeringSwayUsingJetAndBowThruster );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetAndBowThruster ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetAndBowThruster = {};
    }

    LoadPG( &advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetAndBowThruster, AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope, ParameterInstance::YawUsingDifferentialSwayUsingJetAndBowThruster );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetAndBowThruster ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetAndBowThruster = {};
    }

    LoadPG( &advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster, AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope, ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster = {};
    }

    LoadPG( &advancedControl, AVX3Protocol::PGNumber::PGNAdvancedControl );
    if ( !HamJet::Protocols::IsValid( std::as_const( advancedControl ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        advancedControl = {};
    }

    LoadPG( &threeAxisInput, AVX3Protocol::PGNumber::PGNThreeAxisInput );
    if ( !HamJet::Protocols::IsValid( std::as_const( threeAxisInput ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        threeAxisInput = {};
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
        case AVX3Protocol::PGNAdvancedControllerInterface:
        {
            AVX3Protocol::AdvancedControllerInterface pg;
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
        case AVX3Protocol::PGNAdvancedControlGain:
        {
            AVX3Protocol::AdvancedControlGain pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                switch ( instance )
                {
                    case ParameterInstance::Surge:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::Sway:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::Yaw:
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
        case AVX3Protocol::PGNAdvancedControlVesselThrustEnvelope:
        {
            AVX3Protocol::AdvancedControlVesselThrustEnvelope pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                switch ( instance )
                {
                    case ParameterInstance::YawUsingSteeringSwayUsingJetOnly:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::YawUsingDifferentialSwayUsingJetOnly:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetOnly:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::YawUsingSteeringSwayUsingJetAndBowThruster:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::YawUsingDifferentialSwayUsingJetAndBowThruster:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                            );
                    case ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster:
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
        case AVX3Protocol::PGNAdvancedControl:
        {
            AVX3Protocol::AdvancedControl pg;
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
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlGain - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Surge );
            return true;
        }
        case 1:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlGain - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Sway );
            return true;
        }
        case 2:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlGain - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Yaw );
            return true;
        }
        case 3:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControllerInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 4:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::YawUsingSteeringSwayUsingJetOnly );
            return true;
        }
        case 5:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::YawUsingDifferentialSwayUsingJetOnly );
            return true;
        }
        case 6:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetOnly );
            return true;
        }
        case 7:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::YawUsingSteeringSwayUsingJetAndBowThruster );
            return true;
        }
        case 8:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::YawUsingDifferentialSwayUsingJetAndBowThruster );
            return true;
        }
        case 9:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControlVesselThrustEnvelope - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster );
            return true;
        }
        case 10:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNAdvancedControl - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 11:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThreeAxisInput - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// Advanced Control Gain - Surge
HamJet::Types::HJTypes::GainSuperHighLong AdvancedControlGainParameters::SurgePositionKp()
{
    return advancedControlGainSurge.PositionKp;
}
HamJet::Types::HJTypes::GainTremendouslyHighLonger AdvancedControlGainParameters::SurgeRateKp()
{
    return advancedControlGainSurge.RateKp;
}
HamJet::Types::HJTypes::GainTremendouslyHighLonger AdvancedControlGainParameters::SurgeRateKi()
{
    return advancedControlGainSurge.RateKi;
}
HamJet::Types::HJTypes::GainSuperHighLong AdvancedControlGainParameters::SurgeRateKaw()
{
    return advancedControlGainSurge.RateKaw;
}
HamJet::Types::HJTypes::Ratio AdvancedControlGainParameters::SurgeRateKfftb()
{
    return advancedControlGainSurge.RateKfftb;
}
HamJet::Types::HJTypes::Ratio AdvancedControlGainParameters::SurgeRateKff()
{
    return advancedControlGainSurge.RateKff;
}

// Advanced Control Gain - Sway
HamJet::Types::HJTypes::GainSuperHighLong AdvancedControlGainParameters::SwayPositionKp()
{
    return advancedControlGainSway.PositionKp;
}
HamJet::Types::HJTypes::GainTremendouslyHighLonger AdvancedControlGainParameters::SwayRateKp()
{
    return advancedControlGainSway.RateKp;
}
HamJet::Types::HJTypes::GainTremendouslyHighLonger AdvancedControlGainParameters::SwayRateKi()
{
    return advancedControlGainSway.RateKi;
}
HamJet::Types::HJTypes::GainSuperHighLong AdvancedControlGainParameters::SwayRateKaw()
{
    return advancedControlGainSway.RateKaw;
}
HamJet::Types::HJTypes::Ratio AdvancedControlGainParameters::SwayRateKfftb()
{
    return advancedControlGainSway.RateKfftb;
}
HamJet::Types::HJTypes::Ratio AdvancedControlGainParameters::SwayRateKff()
{
    return advancedControlGainSway.RateKff;
}

// Advanced Control Gain - Yaw
HamJet::Types::HJTypes::GainSuperHighLong AdvancedControlGainParameters::YawPositionKp()
{
    return advancedControlGainYaw.PositionKp;
}
HamJet::Types::HJTypes::GainTremendouslyHighLonger AdvancedControlGainParameters::YawRateKp()
{
    return advancedControlGainYaw.RateKp;
}
HamJet::Types::HJTypes::GainTremendouslyHighLonger AdvancedControlGainParameters::YawRateKi()
{
    return advancedControlGainYaw.RateKi;
}
HamJet::Types::HJTypes::GainSuperHighLong AdvancedControlGainParameters::YawRateKaw()
{
    return advancedControlGainYaw.RateKaw;
}
HamJet::Types::HJTypes::Ratio AdvancedControlGainParameters::YawRateKfftb()
{
    return advancedControlGainYaw.RateKfftb;
}
HamJet::Types::HJTypes::Ratio AdvancedControlGainParameters::YawRateKff()
{
    return advancedControlGainYaw.RateKff;
}

// Advanced Controller Interface
HamJet::Types::HJTypes::UnityScalarBipolarLong AdvancedControllerInterfaceParameters::IMUOrientationQw()
{
    return advancedControllerInterface.IMUOrientationQw;
}
HamJet::Types::HJTypes::UnityScalarBipolarLong AdvancedControllerInterfaceParameters::IMUOrientationQx()
{
    return advancedControllerInterface.IMUOrientationQx;
}
HamJet::Types::HJTypes::UnityScalarBipolarLong AdvancedControllerInterfaceParameters::IMUOrientationQy()
{
    return advancedControllerInterface.IMUOrientationQy;
}
HamJet::Types::HJTypes::UnityScalarBipolarLong AdvancedControllerInterfaceParameters::IMUOrientationQz()
{
    return advancedControllerInterface.IMUOrientationQz;
}
HamJet::Types::HJTypes::LengthBipolar AdvancedControllerInterfaceParameters::GPSAntennaOffsetX()
{
    return advancedControllerInterface.GPSAntennaOffsetX;
}
HamJet::Types::HJTypes::LengthBipolar AdvancedControllerInterfaceParameters::GPSAntennaOffsetY()
{
    return advancedControllerInterface.GPSAntennaOffsetY;
}
HamJet::Types::HJTypes::LengthBipolar AdvancedControllerInterfaceParameters::GPSAntennaOffsetZ()
{
    return advancedControllerInterface.GPSAntennaOffsetZ;
}
HamJet::Types::HJTypes::GPSType AdvancedControllerInterfaceParameters::GPSAntennaType()
{
    return advancedControllerInterface.GPSAntennaType;
}
const ArrayWrapper<uint8_t, 36>& AdvancedControllerInterfaceParameters::GPSSoftwareVersion()
{
    return advancedControllerInterfaceGPSSoftwareVersion;
}
HamJet::Types::HJTypes::FrequencyHigh AdvancedControllerInterfaceParameters::GPSBaudRate()
{
    return advancedControllerInterface.GPSBaudRate;
}
bool AdvancedControllerInterfaceParameters::RTCMIsFitted()
{
    return advancedControllerInterface.RTCMIsFitted;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::LatitudeDelay()
{
    return advancedControllerInterface.LatitudeDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::LongitudeDelay()
{
    return advancedControllerInterface.LongitudeDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::RollDelay()
{
    return advancedControllerInterface.RollDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::PitchDelay()
{
    return advancedControllerInterface.PitchDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::YawDelay()
{
    return advancedControllerInterface.YawDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::RollVelocityDelay()
{
    return advancedControllerInterface.RollVelocityDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::PitchVelocityDelay()
{
    return advancedControllerInterface.PitchVelocityDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::YawVelocityDelay()
{
    return advancedControllerInterface.YawVelocityDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::NorthVelocityDelay()
{
    return advancedControllerInterface.NorthVelocityDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::EastVelocityDelay()
{
    return advancedControllerInterface.EastVelocityDelay;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::RollFilterTimeConstant()
{
    return advancedControllerInterface.RollFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::PitchFilterTimeConstant()
{
    return advancedControllerInterface.PitchFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::RollVelocityFilterTimeConstant()
{
    return advancedControllerInterface.RollVelocityFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::PitchVelocityFilterTimeConstant()
{
    return advancedControllerInterface.PitchVelocityFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::NorthVelocityFilterTimeConstant()
{
    return advancedControllerInterface.NorthVelocityFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControllerInterfaceParameters::EastVelocityFilterTimeConstant()
{
    return advancedControllerInterface.EastVelocityFilterTimeConstant;
}
 AdvancedControllerInterfaceParameters::()
{
    return advancedControllerInterface.;
}

// Advanced Control Vessel Thrust Envelope - YawUsingSteeringSwayUsingJetOnly
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingSteeringSwayUsingJetOnlySurgeAsternMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetOnly.SurgeAsternMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingSteeringSwayUsingJetOnlySwayMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetOnly.SwayMax;
}
HamJet::Types::HJTypes::TorqueTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingSteeringSwayUsingJetOnlyYawMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetOnly.YawMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingSteeringSwayUsingJetOnlySurgeAheadMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetOnly.SurgeAheadMax;
}

// Advanced Control Vessel Thrust Envelope - YawUsingDifferentialSwayUsingJetOnly
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialSwayUsingJetOnlySurgeAsternMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetOnly.SurgeAsternMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialSwayUsingJetOnlySwayMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetOnly.SwayMax;
}
HamJet::Types::HJTypes::TorqueTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialSwayUsingJetOnlyYawMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetOnly.YawMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialSwayUsingJetOnlySurgeAheadMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetOnly.SurgeAheadMax;
}

// Advanced Control Vessel Thrust Envelope - YawUsingDifferentialAndSteeringSwayUsingJetOnly
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialAndSteeringSwayUsingJetOnlySurgeAsternMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetOnly.SurgeAsternMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialAndSteeringSwayUsingJetOnlySwayMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetOnly.SwayMax;
}
HamJet::Types::HJTypes::TorqueTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialAndSteeringSwayUsingJetOnlyYawMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetOnly.YawMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialAndSteeringSwayUsingJetOnlySurgeAheadMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetOnly.SurgeAheadMax;
}

// Advanced Control Vessel Thrust Envelope - YawUsingSteeringSwayUsingJetAndBowThruster
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingSteeringSwayUsingJetAndBowThrusterSurgeAsternMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetAndBowThruster.SurgeAsternMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingSteeringSwayUsingJetAndBowThrusterSwayMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetAndBowThruster.SwayMax;
}
HamJet::Types::HJTypes::TorqueTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingSteeringSwayUsingJetAndBowThrusterYawMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetAndBowThruster.YawMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingSteeringSwayUsingJetAndBowThrusterSurgeAheadMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingSteeringSwayUsingJetAndBowThruster.SurgeAheadMax;
}

// Advanced Control Vessel Thrust Envelope - YawUsingDifferentialSwayUsingJetAndBowThruster
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialSwayUsingJetAndBowThrusterSurgeAsternMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetAndBowThruster.SurgeAsternMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialSwayUsingJetAndBowThrusterSwayMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetAndBowThruster.SwayMax;
}
HamJet::Types::HJTypes::TorqueTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialSwayUsingJetAndBowThrusterYawMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetAndBowThruster.YawMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialSwayUsingJetAndBowThrusterSurgeAheadMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialSwayUsingJetAndBowThruster.SurgeAheadMax;
}

// Advanced Control Vessel Thrust Envelope - YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThrusterSurgeAsternMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster.SurgeAsternMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThrusterSwayMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster.SwayMax;
}
HamJet::Types::HJTypes::TorqueTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThrusterYawMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster.YawMax;
}
HamJet::Types::HJTypes::ThrustTremendouslyHighLonger AdvancedControlVesselThrustEnvelopeParameters::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThrusterSurgeAheadMax()
{
    return advancedControlVesselThrustEnvelopeYawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster.SurgeAheadMax;
}

// Advanced Control
HamJet::Types::HJTypes::Velocity AdvancedControlParameters::MaximumJETanchorSurgeVelocity()
{
    return advancedControl.MaximumJETanchorSurgeVelocity;
}
HamJet::Types::HJTypes::Velocity AdvancedControlParameters::MaximumSurgeAheadVelocity()
{
    return advancedControl.MaximumSurgeAheadVelocity;
}
HamJet::Types::HJTypes::Velocity AdvancedControlParameters::MaximumSurgeAsternVelocity()
{
    return advancedControl.MaximumSurgeAsternVelocity;
}
HamJet::Types::HJTypes::Velocity AdvancedControlParameters::MaximumSwayVelocity()
{
    return advancedControl.MaximumSwayVelocity;
}
HamJet::Types::HJTypes::AngularVelocity AdvancedControlParameters::MaximumYawVelocity()
{
    return advancedControl.MaximumYawVelocity;
}
HamJet::Types::HJTypes::LengthHigh AdvancedControlParameters::WaterlineLength()
{
    return advancedControl.WaterlineLength;
}
bool AdvancedControlParameters::SendExtendedVesselDynamicsMessages()
{
    return advancedControl.SendExtendedVesselDynamicsMessages;
}
HamJet::Types::HJTypes::TimeIntervalUltraHigh AdvancedControlParameters::GPSMajorEventRecoveryTime()
{
    return advancedControl.GPSMajorEventRecoveryTime;
}
HamJet::Types::HJTypes::TimeIntervalUltraHigh AdvancedControlParameters::GPSMinorEventRecoveryTime()
{
    return advancedControl.GPSMinorEventRecoveryTime;
}
HamJet::Types::HJTypes::DistanceSuperHighBipolarLong AdvancedControlParameters::PositionJumpLimit()
{
    return advancedControl.PositionJumpLimit;
}
HamJet::Types::HJTypes::AngleDegrees AdvancedControlParameters::HeadingJumpLimit()
{
    return advancedControl.HeadingJumpLimit;
}
HamJet::Types::HJTypes::AngularVelocityCoarse AdvancedControlParameters::NetRotationalVelocityLimit()
{
    return advancedControl.NetRotationalVelocityLimit;
}
HamJet::Types::HJTypes::PercentageLowShort AdvancedControlParameters::GPSHDOPLimit()
{
    return advancedControl.GPSHDOPLimit;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::VesselSetPointSurgeFilterTimeConstant()
{
    return advancedControl.VesselSetPointSurgeFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::VesselSetPointSwayFilterTimeConstant()
{
    return advancedControl.VesselSetPointSwayFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::VesselSetPointYawFilterTimeConstant()
{
    return advancedControl.VesselSetPointYawFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::VesselVelocitySurgeFilterTimeConstant()
{
    return advancedControl.VesselVelocitySurgeFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::VesselVelocitySwayFilterTimeConstant()
{
    return advancedControl.VesselVelocitySwayFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::VesselVelocityYawFilterTimeConstant()
{
    return advancedControl.VesselVelocityYawFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::ThreeAxisInputSurgeFilterTimeConstant()
{
    return advancedControl.ThreeAxisInputSurgeFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::ThreeAxisInputSwayFilterTimeConstant()
{
    return advancedControl.ThreeAxisInputSwayFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::ThreeAxisInputYawFilterTimeConstant()
{
    return advancedControl.ThreeAxisInputYawFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::StandardInputSurgeFilterTimeConstant()
{
    return advancedControl.StandardInputSurgeFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::StandardInputSwayFilterTimeConstant()
{
    return advancedControl.StandardInputSwayFilterTimeConstant;
}
HamJet::Types::HJTypes::TimeInterval AdvancedControlParameters::StandardInputYawFilterTimeConstant()
{
    return advancedControl.StandardInputYawFilterTimeConstant;
}
HamJet::Types::HJTypes::GainSuperHighLong AdvancedControlParameters::AntiSwayPositionKp()
{
    return advancedControl.AntiSwayPositionKp;
}
HamJet::Types::HJTypes::Ratio AdvancedControlParameters::ControllerEnvelopeProportion()
{
    return advancedControl.ControllerEnvelopeProportion;
}
HamJet::Types::HJTypes::Ratio AdvancedControlParameters::FullThrustSteeringAllocationLimiterMargin()
{
    return advancedControl.FullThrustSteeringAllocationLimiterMargin;
}
HamJet::Types::HJTypes::Velocity AdvancedControlParameters::LowSpeedModeMaximumVelocity()
{
    return advancedControl.LowSpeedModeMaximumVelocity;
}
HamJet::Types::HJTypes::Velocity AdvancedControlParameters::HighSpeedModeMinimumVelocity()
{
    return advancedControl.HighSpeedModeMinimumVelocity;
}
HamJet::Types::HJTypes::Ratio AdvancedControlParameters::SwayWithBowThrusterEnvelopeProportion()
{
    return advancedControl.SwayWithBowThrusterEnvelopeProportion;
}
HamJet::Types::HJTypes::TimeIntervalUltraHigh AdvancedControlParameters::MaximumThrustFaultTimeLimit()
{
    return advancedControl.MaximumThrustFaultTimeLimit;
}
 AdvancedControlParameters::()
{
    return advancedControl.;
}

// Three Axis Input
HamJet::Types::HJTypes::SignalBipolar ThreeAxisInputParameters::ZeroInputDeadband()
{
    return threeAxisInput.ZeroInputDeadband;
}

