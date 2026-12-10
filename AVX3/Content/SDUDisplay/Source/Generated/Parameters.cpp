/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a SDUDisplay -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

// Parameter Access for SDUDisplay

// PG RAM copies
namespace
{
    AVX3Protocol::BatteryChargeLevel batteryChargeLevel;
    AVX3Protocol::DisplayHMI displayHMI;
    AVX3Protocol::GearboxRatios gearboxRatios;
    ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6> gearboxRatiosDriveRatio(gearboxRatios.DriveRatio);
    ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6> gearboxRatiosBackflushRatio(gearboxRatios.BackflushRatio);
    ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6> gearboxRatiosAuxiliaryClutchRatio(gearboxRatios.AuxiliaryClutchRatio);
    ArrayWrapper<HamJet::Types::HJTypes::RatioHigh, 6> gearboxRatiosDriveHighRatio(gearboxRatios.DriveHighRatio);
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &batteryChargeLevel, AVX3Protocol::PGNumber::PGNBatteryChargeLevel );
    if ( !HamJet::Protocols::IsValid( std::as_const( batteryChargeLevel ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        batteryChargeLevel = {};
    }

    LoadPG( &displayHMI, AVX3Protocol::PGNumber::PGNDisplayHMI );
    if ( !HamJet::Protocols::IsValid( std::as_const( displayHMI ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        displayHMI = {};
    }

    LoadPG( &gearboxRatios, AVX3Protocol::PGNumber::PGNGearboxRatios );
    if ( !HamJet::Protocols::IsValid( std::as_const( gearboxRatios ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        gearboxRatios = {};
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
        case AVX3Protocol::PGNDisplayHMI:
        {
            AVX3Protocol::DisplayHMI pg;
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
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNBatteryChargeLevel - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 1:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNDisplayHMI - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 2:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNGearboxRatios - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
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

// Display HMI
HamJet::Types::HJTypes::LanguageCode DisplayHMIParameters::Language()
{
    return displayHMI.Language;
}
bool DisplayHMIParameters::AdjustmentsMenuIsEnabled()
{
    return displayHMI.AdjustmentsMenuIsEnabled;
}
bool DisplayHMIParameters::RPMDisplayIsEnabled()
{
    return displayHMI.RPMDisplayIsEnabled;
}
HamJet::Types::HJTypes::FourDigitPIN DisplayHMIParameters::SupportPIN()
{
    return displayHMI.SupportPIN;
}
 DisplayHMIParameters::()
{
    return displayHMI.;
}
HamJet::Types::HJTypes::VesselImage DisplayHMIParameters::VesselImage()
{
    return displayHMI.VesselImage;
}
 DisplayHMIParameters::()
{
    return displayHMI.;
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

