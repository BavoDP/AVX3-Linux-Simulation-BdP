/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a DPIUExternalInterface -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

// Parameter Access for DPIUExternalInterface

// PG RAM copies
namespace
{
    AVX3Protocol::DPInterfaceCalibration dpinterfaceCalibration;
    AVX3Protocol::DPIUIOConfig dpiuioconfig;
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &dpinterfaceCalibration, AVX3Protocol::PGNumber::PGNDPInterfaceCalibration, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( dpinterfaceCalibration ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        dpinterfaceCalibration = {};
    }

    LoadPG( &dpiuioconfig, AVX3Protocol::PGNumber::PGNDPIUIOConfig, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( dpiuioconfig ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        dpiuioconfig = {};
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
        case AVX3Protocol::PGNDPInterfaceCalibration:
        {
            AVX3Protocol::DPInterfaceCalibration pg;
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
        case AVX3Protocol::PGNDPIUIOConfig:
        {
            AVX3Protocol::DPIUIOConfig pg;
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
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNDPInterfaceCalibration - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 1:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNDPIUIOConfig - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// DP Interface Calibration
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::AzimuthFeedbackLowPoint()
{
    return dpinterfaceCalibration.AzimuthFeedbackLowPoint;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::AzimuthFeedbackCentre()
{
    return dpinterfaceCalibration.AzimuthFeedbackCentre;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::AzimuthFeedbackHighPoint()
{
    return dpinterfaceCalibration.AzimuthFeedbackHighPoint;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::MagnitudeFeedbackLowPoint()
{
    return dpinterfaceCalibration.MagnitudeFeedbackLowPoint;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::MagnitudeFeedbackHighPoint()
{
    return dpinterfaceCalibration.MagnitudeFeedbackHighPoint;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::AzimuthInputLowPoint()
{
    return dpinterfaceCalibration.AzimuthInputLowPoint;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::AzimuthInputCentre()
{
    return dpinterfaceCalibration.AzimuthInputCentre;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::AzimuthInputHighPoint()
{
    return dpinterfaceCalibration.AzimuthInputHighPoint;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::MagnitudeInputLowPoint()
{
    return dpinterfaceCalibration.MagnitudeInputLowPoint;
}
HamJet::Types::HJTypes::Signal DPInterfaceCalibrationParameters::MagnitudeInputHighPoint()
{
    return dpinterfaceCalibration.MagnitudeInputHighPoint;
}

// DPIU IO Config
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::AzimuthFeedbackAOUT()
{
    return dpiuioconfig.AzimuthFeedbackAOUT;
}
HamJet::Types::HJTypes::AnalogIOType DPIUIOConfigParameters::AzimuthFeedbackType()
{
    return dpiuioconfig.AzimuthFeedbackType;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::AzimuthFeedbackVoltageMinimum()
{
    return dpiuioconfig.AzimuthFeedbackVoltageMinimum;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::AzimuthFeedbackVoltageMaximum()
{
    return dpiuioconfig.AzimuthFeedbackVoltageMaximum;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::AzimuthFeedbackCurrentMinimum()
{
    return dpiuioconfig.AzimuthFeedbackCurrentMinimum;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::AzimuthFeedbackCurrentMaximum()
{
    return dpiuioconfig.AzimuthFeedbackCurrentMaximum;
}
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::MagnitudeFeedbackAOUT()
{
    return dpiuioconfig.MagnitudeFeedbackAOUT;
}
HamJet::Types::HJTypes::AnalogIOType DPIUIOConfigParameters::MagnitudeFeedbackType()
{
    return dpiuioconfig.MagnitudeFeedbackType;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::MagnitudeFeedbackVoltageMinimum()
{
    return dpiuioconfig.MagnitudeFeedbackVoltageMinimum;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::MagnitudeFeedbackVoltageMaximum()
{
    return dpiuioconfig.MagnitudeFeedbackVoltageMaximum;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::MagnitudeFeedbackCurrentMinimum()
{
    return dpiuioconfig.MagnitudeFeedbackCurrentMinimum;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::MagnitudeFeedbackCurrentMaximum()
{
    return dpiuioconfig.MagnitudeFeedbackCurrentMaximum;
}
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::AzimuthDemandAIN()
{
    return dpiuioconfig.AzimuthDemandAIN;
}
HamJet::Types::HJTypes::AnalogIOType DPIUIOConfigParameters::AzimuthDemandType()
{
    return dpiuioconfig.AzimuthDemandType;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::AzimuthDemandVoltageMinimum()
{
    return dpiuioconfig.AzimuthDemandVoltageMinimum;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::AzimuthDemandVoltageMaximum()
{
    return dpiuioconfig.AzimuthDemandVoltageMaximum;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::AzimuthDemandVoltageOutOfRangeLowLimit()
{
    return dpiuioconfig.AzimuthDemandVoltageOutOfRangeLowLimit;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::AzimuthDemandVoltageOutOfRangeHighLimit()
{
    return dpiuioconfig.AzimuthDemandVoltageOutOfRangeHighLimit;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::AzimuthDemandCurrentMinimum()
{
    return dpiuioconfig.AzimuthDemandCurrentMinimum;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::AzimuthDemandCurrentMaximum()
{
    return dpiuioconfig.AzimuthDemandCurrentMaximum;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::AzimuthDemandCurrentOutOfRangeLowLimit()
{
    return dpiuioconfig.AzimuthDemandCurrentOutOfRangeLowLimit;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::AzimuthDemandCurrentOutOfRangeHighLimit()
{
    return dpiuioconfig.AzimuthDemandCurrentOutOfRangeHighLimit;
}
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::MagnitudeDemandAIN()
{
    return dpiuioconfig.MagnitudeDemandAIN;
}
HamJet::Types::HJTypes::AnalogIOType DPIUIOConfigParameters::MagnitudeDemandType()
{
    return dpiuioconfig.MagnitudeDemandType;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::MagnitudeDemandVoltageMinimum()
{
    return dpiuioconfig.MagnitudeDemandVoltageMinimum;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::MagnitudeDemandVoltageMaximum()
{
    return dpiuioconfig.MagnitudeDemandVoltageMaximum;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::MagnitudeDemandVoltageOutOfRangeLowLimit()
{
    return dpiuioconfig.MagnitudeDemandVoltageOutOfRangeLowLimit;
}
HamJet::Types::HJTypes::Voltage DPIUIOConfigParameters::MagnitudeDemandVoltageOutOfRangeHighLimit()
{
    return dpiuioconfig.MagnitudeDemandVoltageOutOfRangeHighLimit;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::MagnitudeDemandCurrentMinimum()
{
    return dpiuioconfig.MagnitudeDemandCurrentMinimum;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::MagnitudeDemandCurrentMaximum()
{
    return dpiuioconfig.MagnitudeDemandCurrentMaximum;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::MagnitudeDemandCurrentOutOfRangeLowLimit()
{
    return dpiuioconfig.MagnitudeDemandCurrentOutOfRangeLowLimit;
}
HamJet::Types::HJTypes::CurrentUltraLow DPIUIOConfigParameters::MagnitudeDemandCurrentOutOfRangeHighLimit()
{
    return dpiuioconfig.MagnitudeDemandCurrentOutOfRangeHighLimit;
}
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::EnableInputDIO()
{
    return dpiuioconfig.EnableInputDIO;
}
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::AllowedOutputDIO()
{
    return dpiuioconfig.AllowedOutputDIO;
}
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::AvailableOutputDIO()
{
    return dpiuioconfig.AvailableOutputDIO;
}
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::ReadyOutputDIO()
{
    return dpiuioconfig.ReadyOutputDIO;
}
HamJet::Types::HJTypes::ValidatedUInt4 DPIUIOConfigParameters::InputPowerSourceRelay()
{
    return dpiuioconfig.InputPowerSourceRelay;
}
 DPIUIOConfigParameters::()
{
    return dpiuioconfig.;
}

