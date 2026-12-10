/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a PCXUInputOutput -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

// Parameter Access for PCXUInputOutput

// PG RAM copies
namespace
{
    AVX3Protocol::ExtendedAnalogIOConfig extendedAnalogIOConfig;
    ArrayWrapper<HamJet::Types::HJTypes::AnalogIOType, 2> extendedAnalogIOConfigOutputType(extendedAnalogIOConfig.OutputType);
    ArrayWrapper<HamJet::Types::HJTypes::Voltage, 2> extendedAnalogIOConfigOutputVoltageMinimum(extendedAnalogIOConfig.OutputVoltageMinimum);
    ArrayWrapper<HamJet::Types::HJTypes::Voltage, 2> extendedAnalogIOConfigOutputVoltageMaximum(extendedAnalogIOConfig.OutputVoltageMaximum);
    ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow, 2> extendedAnalogIOConfigOutputCurrentMinimum(extendedAnalogIOConfig.OutputCurrentMinimum);
    ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow, 2> extendedAnalogIOConfigOutputCurrentMaximum(extendedAnalogIOConfig.OutputCurrentMaximum);
    ArrayWrapper<HamJet::Types::HJTypes::Voltage, 2> extendedAnalogIOConfigOutputFrequencyVoltage(extendedAnalogIOConfig.OutputFrequencyVoltage);
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 2> extendedAnalogIOConfigOutputFrequencyDutyCycle(extendedAnalogIOConfig.OutputFrequencyDutyCycle);
    ArrayWrapper<HamJet::Types::HJTypes::Frequency, 2> extendedAnalogIOConfigOutputFrequencyMinimum(extendedAnalogIOConfig.OutputFrequencyMinimum);
    ArrayWrapper<HamJet::Types::HJTypes::Frequency, 2> extendedAnalogIOConfigOutputFrequencyMaximum(extendedAnalogIOConfig.OutputFrequencyMaximum);
    ArrayWrapper<HamJet::Types::HJTypes::Voltage, 2> extendedAnalogIOConfigOutputPWMVoltage(extendedAnalogIOConfig.OutputPWMVoltage);
    ArrayWrapper<HamJet::Types::HJTypes::Frequency, 2> extendedAnalogIOConfigOutputPWMFrequency(extendedAnalogIOConfig.OutputPWMFrequency);
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 2> extendedAnalogIOConfigOutputPWMMinimum(extendedAnalogIOConfig.OutputPWMMinimum);
    ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 2> extendedAnalogIOConfigOutputPWMMaximum(extendedAnalogIOConfig.OutputPWMMaximum);
    ArrayWrapper<HamJet::Types::HJTypes::AnalogIOType, 4> extendedAnalogIOConfigInputType(extendedAnalogIOConfig.InputType);
    ArrayWrapper<HamJet::Types::HJTypes::Voltage, 4> extendedAnalogIOConfigInputVoltageMinimum(extendedAnalogIOConfig.InputVoltageMinimum);
    ArrayWrapper<HamJet::Types::HJTypes::Voltage, 4> extendedAnalogIOConfigInputVoltageMaximum(extendedAnalogIOConfig.InputVoltageMaximum);
    ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow, 4> extendedAnalogIOConfigInputCurrentMinimum(extendedAnalogIOConfig.InputCurrentMinimum);
    ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow, 4> extendedAnalogIOConfigInputCurrentMaximum(extendedAnalogIOConfig.InputCurrentMaximum);
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &extendedAnalogIOConfig, AVX3Protocol::PGNumber::PGNExtendedAnalogIOConfig, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( extendedAnalogIOConfig ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        extendedAnalogIOConfig = {};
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
        case AVX3Protocol::PGNExtendedAnalogIOConfig:
        {
            AVX3Protocol::ExtendedAnalogIOConfig pg;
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
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNExtendedAnalogIOConfig - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// Extended Analog IO Config
const ArrayWrapper<HamJet::Types::HJTypes::AnalogIOType, 2>& ExtendedAnalogIOConfigParameters::OutputType()
{
    return extendedAnalogIOConfigOutputType;
}
const ArrayWrapper<HamJet::Types::HJTypes::Voltage, 2>& ExtendedAnalogIOConfigParameters::OutputVoltageMinimum()
{
    return extendedAnalogIOConfigOutputVoltageMinimum;
}
const ArrayWrapper<HamJet::Types::HJTypes::Voltage, 2>& ExtendedAnalogIOConfigParameters::OutputVoltageMaximum()
{
    return extendedAnalogIOConfigOutputVoltageMaximum;
}
const ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow, 2>& ExtendedAnalogIOConfigParameters::OutputCurrentMinimum()
{
    return extendedAnalogIOConfigOutputCurrentMinimum;
}
const ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow, 2>& ExtendedAnalogIOConfigParameters::OutputCurrentMaximum()
{
    return extendedAnalogIOConfigOutputCurrentMaximum;
}
const ArrayWrapper<HamJet::Types::HJTypes::Voltage, 2>& ExtendedAnalogIOConfigParameters::OutputFrequencyVoltage()
{
    return extendedAnalogIOConfigOutputFrequencyVoltage;
}
const ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 2>& ExtendedAnalogIOConfigParameters::OutputFrequencyDutyCycle()
{
    return extendedAnalogIOConfigOutputFrequencyDutyCycle;
}
const ArrayWrapper<HamJet::Types::HJTypes::Frequency, 2>& ExtendedAnalogIOConfigParameters::OutputFrequencyMinimum()
{
    return extendedAnalogIOConfigOutputFrequencyMinimum;
}
const ArrayWrapper<HamJet::Types::HJTypes::Frequency, 2>& ExtendedAnalogIOConfigParameters::OutputFrequencyMaximum()
{
    return extendedAnalogIOConfigOutputFrequencyMaximum;
}
const ArrayWrapper<HamJet::Types::HJTypes::Voltage, 2>& ExtendedAnalogIOConfigParameters::OutputPWMVoltage()
{
    return extendedAnalogIOConfigOutputPWMVoltage;
}
const ArrayWrapper<HamJet::Types::HJTypes::Frequency, 2>& ExtendedAnalogIOConfigParameters::OutputPWMFrequency()
{
    return extendedAnalogIOConfigOutputPWMFrequency;
}
const ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 2>& ExtendedAnalogIOConfigParameters::OutputPWMMinimum()
{
    return extendedAnalogIOConfigOutputPWMMinimum;
}
const ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar, 2>& ExtendedAnalogIOConfigParameters::OutputPWMMaximum()
{
    return extendedAnalogIOConfigOutputPWMMaximum;
}
const ArrayWrapper<HamJet::Types::HJTypes::AnalogIOType, 4>& ExtendedAnalogIOConfigParameters::InputType()
{
    return extendedAnalogIOConfigInputType;
}
const ArrayWrapper<HamJet::Types::HJTypes::Voltage, 4>& ExtendedAnalogIOConfigParameters::InputVoltageMinimum()
{
    return extendedAnalogIOConfigInputVoltageMinimum;
}
const ArrayWrapper<HamJet::Types::HJTypes::Voltage, 4>& ExtendedAnalogIOConfigParameters::InputVoltageMaximum()
{
    return extendedAnalogIOConfigInputVoltageMaximum;
}
const ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow, 4>& ExtendedAnalogIOConfigParameters::InputCurrentMinimum()
{
    return extendedAnalogIOConfigInputCurrentMinimum;
}
const ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow, 4>& ExtendedAnalogIOConfigParameters::InputCurrentMaximum()
{
    return extendedAnalogIOConfigInputCurrentMaximum;
}
 ExtendedAnalogIOConfigParameters::()
{
    return extendedAnalogIOConfig.;
}

