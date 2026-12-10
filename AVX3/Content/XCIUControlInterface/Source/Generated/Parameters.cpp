/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a XCIUControlInterface -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

// Parameter Access for XCIUControlInterface

// PG RAM copies
namespace
{
    AVX3Protocol::ExternalControlAddressing externalControlAddressing;
    ArrayWrapper<HamJet::Types::XCTypes::Address, 6> externalControlAddressingStationsPreferredAddress(externalControlAddressing.StationsPreferredAddress);
    ArrayWrapper<HamJet::Types::XCTypes::Address, 6> externalControlAddressingEnginesPreferredAddress(externalControlAddressing.EnginesPreferredAddress);
    ArrayWrapper<HamJet::Types::XCTypes::Address, 6> externalControlAddressingWaterjetsPreferredAddress(externalControlAddressing.WaterjetsPreferredAddress);
    ArrayWrapper<HamJet::Types::XCTypes::Address, 15> externalControlAddressingAssociatedHMIsSourceAddress(externalControlAddressing.AssociatedHMIsSourceAddress);
    AVX3Protocol::GearboxInterlocks gearboxInterlocks;
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 6> gearboxInterlocksThrottleOutputEngageLimit(gearboxInterlocks.ThrottleOutputEngageLimit);
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 6> gearboxInterlocksThrottleOutputDisengageLimit(gearboxInterlocks.ThrottleOutputDisengageLimit);
    AVX3Protocol::ThreeAxisInput threeAxisInput;
    AVX3Protocol::ExternalInterface externalInterface;
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &externalControlAddressing, AVX3Protocol::PGNumber::PGNExternalControlAddressing, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( externalControlAddressing ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        externalControlAddressing = {};
    }

    LoadPG( &gearboxInterlocks, AVX3Protocol::PGNumber::PGNGearboxInterlocks );
    if ( !HamJet::Protocols::IsValid( std::as_const( gearboxInterlocks ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        gearboxInterlocks = {};
    }

    LoadPG( &threeAxisInput, AVX3Protocol::PGNumber::PGNThreeAxisInput );
    if ( !HamJet::Protocols::IsValid( std::as_const( threeAxisInput ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        threeAxisInput = {};
    }

    LoadPG( &externalInterface, AVX3Protocol::PGNumber::PGNExternalInterface );
    if ( !HamJet::Protocols::IsValid( std::as_const( externalInterface ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        externalInterface = {};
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
        case AVX3Protocol::PGNExternalControlAddressing:
        {
            AVX3Protocol::ExternalControlAddressing pg;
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
        case AVX3Protocol::PGNExternalInterface:
        {
            AVX3Protocol::ExternalInterface pg;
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
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNExternalControlAddressing - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 1:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNGearboxInterlocks - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 2:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNThreeAxisInput - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 3:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNExternalInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// External Control Addressing
HamJet::Types::HJTypes::Discrete ExternalControlAddressingParameters::J1939CANTermination()
{
    return externalControlAddressing.J1939CANTermination;
}
HamJet::Types::HJTypes::Discrete ExternalControlAddressingParameters::CAN2Termination()
{
    return externalControlAddressing.CAN2Termination;
}
bool ExternalControlAddressingParameters::GatewayArbitraryAddressCapable()
{
    return externalControlAddressing.GatewayArbitraryAddressCapable;
}
HamJet::Types::XCTypes::Address ExternalControlAddressingParameters::GatewayLowestArbitraryAddress()
{
    return externalControlAddressing.GatewayLowestArbitraryAddress;
}
HamJet::Types::XCTypes::Address ExternalControlAddressingParameters::GatewayHighestArbitraryAddress()
{
    return externalControlAddressing.GatewayHighestArbitraryAddress;
}
HamJet::Types::XCTypes::Address ExternalControlAddressingParameters::GatewayPreferredAddress()
{
    return externalControlAddressing.GatewayPreferredAddress;
}
const ArrayWrapper<HamJet::Types::XCTypes::Address, 6>& ExternalControlAddressingParameters::StationsPreferredAddress()
{
    return externalControlAddressingStationsPreferredAddress;
}
const ArrayWrapper<HamJet::Types::XCTypes::Address, 6>& ExternalControlAddressingParameters::EnginesPreferredAddress()
{
    return externalControlAddressingEnginesPreferredAddress;
}
const ArrayWrapper<HamJet::Types::XCTypes::Address, 6>& ExternalControlAddressingParameters::WaterjetsPreferredAddress()
{
    return externalControlAddressingWaterjetsPreferredAddress;
}
HamJet::Types::XCTypes::Address ExternalControlAddressingParameters::ElectricalSystemAlarmControllerPreferredAddress()
{
    return externalControlAddressing.ElectricalSystemAlarmControllerPreferredAddress;
}
const ArrayWrapper<HamJet::Types::XCTypes::Address, 15>& ExternalControlAddressingParameters::AssociatedHMIsSourceAddress()
{
    return externalControlAddressingAssociatedHMIsSourceAddress;
}
 ExternalControlAddressingParameters::()
{
    return externalControlAddressing.;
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

// Three Axis Input
HamJet::Types::HJTypes::SignalBipolar ThreeAxisInputParameters::ZeroInputDeadband()
{
    return threeAxisInput.ZeroInputDeadband;
}

// External Interface
HamJet::Types::HJTypes::Velocity ExternalInterfaceParameters::VesselSpeedThreshold()
{
    return externalInterface.VesselSpeedThreshold;
}

