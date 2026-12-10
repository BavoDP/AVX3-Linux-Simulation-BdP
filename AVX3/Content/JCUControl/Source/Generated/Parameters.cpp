/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a JCUControl -t ../Common//Templates/Parameters.cpp.tmpl -o Source/Generated/Parameters.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

#include "JetControlParameters.h"
#include "JetAxesManager.h"
#include "JetOilMonitor.h"
#include "JetShaftSpeedMonitor.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Characteristics::Identity;

// Parameter Access for JCUControl

// PG RAM copies
namespace
{
    AVX3Protocol::BearingOilLevel bearingOilLevel;
    AVX3Protocol::BearingOilPressure bearingOilPressure;
    AVX3Protocol::BearingOilTemperature bearingOilTemperature;
    AVX3Protocol::HydraulicOilLevel hydraulicOilLevel;
    AVX3Protocol::HydraulicOilPressure hydraulicOilPressure;
    AVX3Protocol::HydraulicOilTemperature hydraulicOilTemperature;
    AVX3Protocol::JetAxisPosition jetAxisPositionReverse;
    AVX3Protocol::JetAxisPosition jetAxisPositionSteering;
    AVX3Protocol::JetAxisRamp jetAxisRamp;
    AVX3Protocol::JetAxisResponse jetAxisResponseReverse;
    ArrayWrapper<HamJet::Types::HJTypes::Ratio, 15> jetAxisResponseReverseSensorRatio(jetAxisResponseReverse.SensorRatio);
    ArrayWrapper<HamJet::Types::HJTypes::Position, 15> jetAxisResponseReverseExtension(jetAxisResponseReverse.Extension);
    AVX3Protocol::JetAxisResponse jetAxisResponseSteering;
    ArrayWrapper<HamJet::Types::HJTypes::Ratio, 15> jetAxisResponseSteeringSensorRatio(jetAxisResponseSteering.SensorRatio);
    ArrayWrapper<HamJet::Types::HJTypes::Position, 15> jetAxisResponseSteeringExtension(jetAxisResponseSteering.Extension);
    AVX3Protocol::JetAxisEndStops jetAxisEndStopsReverse;
    AVX3Protocol::JetAxisEndStops jetAxisEndStopsSteering;
    AVX3Protocol::JetAxisIDeadband jetAxisIDeadbandReverse;
    AVX3Protocol::JetAxisIDeadband jetAxisIDeadbandSteering;
    AVX3Protocol::JetInterface jetInterface;
}


void ParameterManager::ReloadParameters()
{
    LoadPG( &bearingOilLevel, AVX3Protocol::PGNumber::PGNBearingOilLevel, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( bearingOilLevel ) )
         || !JetOilMonitor::CheckParameters( std::as_const( bearingOilLevel ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        bearingOilLevel = {};
    }

    LoadPG( &bearingOilPressure, AVX3Protocol::PGNumber::PGNBearingOilPressure, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( bearingOilPressure ) )
         || !JetOilMonitor::CheckParameters( std::as_const( bearingOilPressure ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        bearingOilPressure = {};
    }

    LoadPG( &bearingOilTemperature, AVX3Protocol::PGNumber::PGNBearingOilTemperature, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( bearingOilTemperature ) )
         || !JetOilMonitor::CheckParameters( std::as_const( bearingOilTemperature ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        bearingOilTemperature = {};
    }

    LoadPG( &hydraulicOilLevel, AVX3Protocol::PGNumber::PGNHydraulicOilLevel, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( hydraulicOilLevel ) )
         || !JetOilMonitor::CheckParameters( std::as_const( hydraulicOilLevel ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        hydraulicOilLevel = {};
    }

    LoadPG( &hydraulicOilPressure, AVX3Protocol::PGNumber::PGNHydraulicOilPressure, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( hydraulicOilPressure ) )
         || !JetOilMonitor::CheckParameters( std::as_const( hydraulicOilPressure ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        hydraulicOilPressure = {};
    }

    LoadPG( &hydraulicOilTemperature, AVX3Protocol::PGNumber::PGNHydraulicOilTemperature, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( hydraulicOilTemperature ) )
         || !JetOilMonitor::CheckParameters( std::as_const( hydraulicOilTemperature ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        hydraulicOilTemperature = {};
    }

    LoadPG( &jetAxisPositionReverse, AVX3Protocol::PGNumber::PGNJetAxisPosition, ParameterInstance::Reverse, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisPositionReverse ) )
         || !JetAxesManager::CheckReverseParameters( std::as_const( jetAxisPositionReverse ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisPositionReverse = {};
    }

    LoadPG( &jetAxisPositionSteering, AVX3Protocol::PGNumber::PGNJetAxisPosition, ParameterInstance::Steering, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisPositionSteering ) )
         || !JetAxesManager::CheckSteeringParameters( std::as_const( jetAxisPositionSteering ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisPositionSteering = {};
    }

    LoadPG( &jetAxisRamp, AVX3Protocol::PGNumber::PGNJetAxisRamp );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisRamp ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisRamp = {};
    }

    LoadPG( &jetAxisResponseReverse, AVX3Protocol::PGNumber::PGNJetAxisResponse, ParameterInstance::Reverse, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisResponseReverse ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisResponseReverse = {};
    }

    LoadPG( &jetAxisResponseSteering, AVX3Protocol::PGNumber::PGNJetAxisResponse, ParameterInstance::Steering, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisResponseSteering ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisResponseSteering = {};
    }

    LoadPG( &jetAxisEndStopsReverse, AVX3Protocol::PGNumber::PGNJetAxisEndStops, ParameterInstance::Reverse, true, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisEndStopsReverse ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisEndStopsReverse = {};
    }

    LoadPG( &jetAxisEndStopsSteering, AVX3Protocol::PGNumber::PGNJetAxisEndStops, ParameterInstance::Steering, true, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisEndStopsSteering ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisEndStopsSteering = {};
    }

    LoadPG( &jetAxisIDeadbandReverse, AVX3Protocol::PGNumber::PGNJetAxisIDeadband, ParameterInstance::Reverse, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisIDeadbandReverse ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisIDeadbandReverse = {};
    }

    LoadPG( &jetAxisIDeadbandSteering, AVX3Protocol::PGNumber::PGNJetAxisIDeadband, ParameterInstance::Steering, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetAxisIDeadbandSteering ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetAxisIDeadbandSteering = {};
    }

    LoadPG( &jetInterface, AVX3Protocol::PGNumber::PGNJetInterface, ParameterInstance::None, true );
    if ( !HamJet::Protocols::IsValid( std::as_const( jetInterface ) )
         || !JetShaftSpeedMonitor::CheckParameters( std::as_const( jetInterface ) )
    )
    {
        // Return to the PG defaults
        // PENDING: Signal some Error via Diagnostic?
        jetInterface = {};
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
        case AVX3Protocol::PGNBearingOilLevel:
        {
            AVX3Protocol::BearingOilLevel pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && JetOilMonitor::CheckParameters( std::as_const( pg ) )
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
        case AVX3Protocol::PGNBearingOilTemperature:
        {
            AVX3Protocol::BearingOilTemperature pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && JetOilMonitor::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNBearingOilPressure:
        {
            AVX3Protocol::BearingOilPressure pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && JetOilMonitor::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNJetInterface:
        {
            AVX3Protocol::JetInterface pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && JetShaftSpeedMonitor::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNJetAxisIDeadband:
        {
            AVX3Protocol::JetAxisIDeadband pg;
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
        case AVX3Protocol::PGNHydraulicOilPressure:
        {
            AVX3Protocol::HydraulicOilPressure pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && JetOilMonitor::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNHydraulicOilLevel:
        {
            AVX3Protocol::HydraulicOilLevel pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && JetOilMonitor::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNJetAxisPosition:
        {
            AVX3Protocol::JetAxisPosition pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                switch ( instance )
                {
                    case ParameterInstance::Reverse:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                                 && JetAxesManager::CheckReverseParameters( std::as_const( pg ) )
                            );
                    case ParameterInstance::Steering:
                        return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                                 && JetAxesManager::CheckSteeringParameters( std::as_const( pg ) )
                            );
                }
                return false;
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNJetAxisEndStops:
        {
            AVX3Protocol::JetAxisEndStops pg;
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
        case AVX3Protocol::PGNHydraulicOilTemperature:
        {
            AVX3Protocol::HydraulicOilTemperature pg;
            if ( pg.UnpackFromBytes( pdata, dataCount ) )
            {
                return ( HamJet::Protocols::IsValid( std::as_const( pg ) )
                         && JetOilMonitor::CheckParameters( std::as_const( pg ) )
                    );
            }
            else
            {
                return false;
            }
        }
        case AVX3Protocol::PGNJetAxisResponse:
        {
            AVX3Protocol::JetAxisResponse pg;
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
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNBearingOilLevel - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 1:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNBearingOilPressure - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 2:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNBearingOilTemperature - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 3:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNHydraulicOilLevel - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 4:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNHydraulicOilPressure - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 5:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNHydraulicOilTemperature - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 6:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisPosition - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Reverse );
            return true;
        }
        case 7:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisPosition - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Steering );
            return true;
        }
        case 8:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisRamp - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( DesignReference::None );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
        case 9:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisResponse - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Reverse );
            return true;
        }
        case 10:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisResponse - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Steering );
            return true;
        }
        case 11:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisEndStops - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeIdentity::NodeNumber() );
            fields.Instance.SetValue( ParameterInstance::Reverse );
            return true;
        }
        case 12:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisEndStops - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeIdentity::NodeNumber() );
            fields.Instance.SetValue( ParameterInstance::Steering );
            return true;
        }
        case 13:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisIDeadband - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Reverse );
            return true;
        }
        case 14:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetAxisIDeadband - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::Steering );
            return true;
        }
        case 15:
        {
            fields.ParameterPGNOffset.SetValue( AVX3Protocol::PGNumber::PGNJetInterface - AVX3Protocol::PGNumber::PGNCollectionSystemParametersStart );
            fields.DesignReference.SetValue( NodeDataManager::BindingDesignReference() );
            fields.NodeNumber.SetValue( NodeNumber::Invalid );
            fields.Instance.SetValue( ParameterInstance::None );
            return true;
        }
    }

    // Not handled - no more file to request.
    return false;
}

// Bearing Oil Level
HamJet::Types::HJTypes::SignalType BearingOilLevelParameters::SensorSignalType()
{
    return bearingOilLevel.SensorSignalType;
}
HamJet::Types::AVX3Types::JetSensorInput BearingOilLevelParameters::SensorInput()
{
    return bearingOilLevel.SensorInput;
}

// Bearing Oil Pressure
HamJet::Types::HJTypes::SignalType BearingOilPressureParameters::SensorSignalType()
{
    return bearingOilPressure.SensorSignalType;
}
HamJet::Types::AVX3Types::JetSensorInput BearingOilPressureParameters::SensorInput()
{
    return bearingOilPressure.SensorInput;
}

// Bearing Oil Temperature
HamJet::Types::HJTypes::SignalType BearingOilTemperatureParameters::SensorSignalType()
{
    return bearingOilTemperature.SensorSignalType;
}
HamJet::Types::AVX3Types::JetSensorInput BearingOilTemperatureParameters::SensorInput()
{
    return bearingOilTemperature.SensorInput;
}
HamJet::Types::HJTypes::GainSuperHighLong BearingOilTemperatureParameters::SensorGain()
{
    return bearingOilTemperature.SensorGain;
}
HamJet::Types::HJTypes::TemperatureBipolar BearingOilTemperatureParameters::SensorOffset()
{
    return bearingOilTemperature.SensorOffset;
}
HamJet::Types::HJTypes::TemperatureBipolarShortish BearingOilTemperatureParameters::SensorMaximum()
{
    return bearingOilTemperature.SensorMaximum;
}
HamJet::Types::HJTypes::TemperatureBipolarShortish BearingOilTemperatureParameters::SensorMinimum()
{
    return bearingOilTemperature.SensorMinimum;
}
HamJet::Types::HJTypes::TemperatureBipolarShortish BearingOilTemperatureParameters::HighLimit()
{
    return bearingOilTemperature.HighLimit;
}
 BearingOilTemperatureParameters::()
{
    return bearingOilTemperature.;
}

// Hydraulic Oil Level
HamJet::Types::HJTypes::SignalType HydraulicOilLevelParameters::SensorSignalType()
{
    return hydraulicOilLevel.SensorSignalType;
}
HamJet::Types::AVX3Types::JetSensorInput HydraulicOilLevelParameters::SensorInput()
{
    return hydraulicOilLevel.SensorInput;
}

// Hydraulic Oil Pressure
HamJet::Types::HJTypes::SignalType HydraulicOilPressureParameters::SensorSignalType()
{
    return hydraulicOilPressure.SensorSignalType;
}
HamJet::Types::AVX3Types::JetSensorInput HydraulicOilPressureParameters::SensorInput()
{
    return hydraulicOilPressure.SensorInput;
}
HamJet::Types::HJTypes::GainSuperHighLong HydraulicOilPressureParameters::SensorGain()
{
    return hydraulicOilPressure.SensorGain;
}
HamJet::Types::HJTypes::PressureBipolar HydraulicOilPressureParameters::SensorOffset()
{
    return hydraulicOilPressure.SensorOffset;
}
HamJet::Types::HJTypes::PressureShort HydraulicOilPressureParameters::SensorMaximum()
{
    return hydraulicOilPressure.SensorMaximum;
}
HamJet::Types::HJTypes::PressureShort HydraulicOilPressureParameters::SensorMinimum()
{
    return hydraulicOilPressure.SensorMinimum;
}
HamJet::Types::HJTypes::PressureShort HydraulicOilPressureParameters::LowLimit()
{
    return hydraulicOilPressure.LowLimit;
}
HamJet::Types::HJTypes::PressureShort HydraulicOilPressureParameters::HighLimit()
{
    return hydraulicOilPressure.HighLimit;
}

// Hydraulic Oil Temperature
HamJet::Types::HJTypes::SignalType HydraulicOilTemperatureParameters::SensorSignalType()
{
    return hydraulicOilTemperature.SensorSignalType;
}
HamJet::Types::AVX3Types::JetSensorInput HydraulicOilTemperatureParameters::SensorInput()
{
    return hydraulicOilTemperature.SensorInput;
}
HamJet::Types::HJTypes::GainSuperHighLong HydraulicOilTemperatureParameters::SensorGain()
{
    return hydraulicOilTemperature.SensorGain;
}
HamJet::Types::HJTypes::TemperatureBipolar HydraulicOilTemperatureParameters::SensorOffset()
{
    return hydraulicOilTemperature.SensorOffset;
}
HamJet::Types::HJTypes::TemperatureBipolarShortish HydraulicOilTemperatureParameters::SensorMaximum()
{
    return hydraulicOilTemperature.SensorMaximum;
}
HamJet::Types::HJTypes::TemperatureBipolarShortish HydraulicOilTemperatureParameters::SensorMinimum()
{
    return hydraulicOilTemperature.SensorMinimum;
}
HamJet::Types::HJTypes::TemperatureBipolarShortish HydraulicOilTemperatureParameters::HighLimit()
{
    return hydraulicOilTemperature.HighLimit;
}
 HydraulicOilTemperatureParameters::()
{
    return hydraulicOilTemperature.;
}

// Jet Axis Position - Reverse
HamJet::Types::HJTypes::Gain JetAxisPositionParameters::ReversePositionKp()
{
    return jetAxisPositionReverse.PositionKp;
}
HamJet::Types::HJTypes::Gain JetAxisPositionParameters::ReversePositionKd()
{
    return jetAxisPositionReverse.PositionKd;
}
HamJet::Types::HJTypes::ValidatedUInt8 JetAxisPositionParameters::ReversePositionN()
{
    return jetAxisPositionReverse.PositionN;
}
HamJet::Types::HJTypes::Current JetAxisPositionParameters::ReversePositionIMax()
{
    return jetAxisPositionReverse.PositionIMax;
}
HamJet::Types::HJTypes::Current JetAxisPositionParameters::ReversePositionIThreshold()
{
    return jetAxisPositionReverse.PositionIThreshold;
}
HamJet::Types::HJTypes::Current JetAxisPositionParameters::ReversePositionISlewLimit()
{
    return jetAxisPositionReverse.PositionISlewLimit;
}
HamJet::Types::HJTypes::PercentageLowShort JetAxisPositionParameters::ReversePositionErrorThreshold()
{
    return jetAxisPositionReverse.PositionErrorThreshold;
}
HamJet::Types::HJTypes::PercentageShort JetAxisPositionParameters::ReverseOpenLoopCurrent()
{
    return jetAxisPositionReverse.OpenLoopCurrent;
}
HamJet::Types::HJTypes::TimeInterval JetAxisPositionParameters::ReverseOpenLoopPulseTime()
{
    return jetAxisPositionReverse.OpenLoopPulseTime;
}
HamJet::Types::HJTypes::TimeIntervalShort JetAxisPositionParameters::ReverseGiveUpOnUnachievedPositionTime()
{
    return jetAxisPositionReverse.GiveUpOnUnachievedPositionTime;
}
HamJet::Types::HJTypes::Discrete JetAxisPositionParameters::ReverseSolenoidPolarityInversion()
{
    return jetAxisPositionReverse.SolenoidPolarityInversion;
}
HamJet::Types::HJTypes::Discrete JetAxisPositionParameters::ReversePositionSensorPolarityInversion()
{
    return jetAxisPositionReverse.PositionSensorPolarityInversion;
}
HamJet::Types::HJTypes::TimeIntervalLowShort JetAxisPositionParameters::ReverseStuckTimeout()
{
    return jetAxisPositionReverse.StuckTimeout;
}
HamJet::Types::HJTypes::ValidatedUInt16 JetAxisPositionParameters::ReverseCurrentKp()
{
    return jetAxisPositionReverse.CurrentKp;
}
HamJet::Types::HJTypes::ValidatedUInt16 JetAxisPositionParameters::ReverseCurrentKi()
{
    return jetAxisPositionReverse.CurrentKi;
}
HamJet::Types::HJTypes::Frequency JetAxisPositionParameters::ReverseCurrentPWMFrequency()
{
    return jetAxisPositionReverse.CurrentPWMFrequency;
}
HamJet::Types::HJTypes::Frequency JetAxisPositionParameters::ReverseCurrentDitherFrequency()
{
    return jetAxisPositionReverse.CurrentDitherFrequency;
}
HamJet::Types::HJTypes::Current JetAxisPositionParameters::ReverseCurrentDitherAmplitude()
{
    return jetAxisPositionReverse.CurrentDitherAmplitude;
}
 JetAxisPositionParameters::Reverse()
{
    return jetAxisPositionReverse.;
}

// Jet Axis Position - Steering
HamJet::Types::HJTypes::Gain JetAxisPositionParameters::SteeringPositionKp()
{
    return jetAxisPositionSteering.PositionKp;
}
HamJet::Types::HJTypes::Gain JetAxisPositionParameters::SteeringPositionKd()
{
    return jetAxisPositionSteering.PositionKd;
}
HamJet::Types::HJTypes::ValidatedUInt8 JetAxisPositionParameters::SteeringPositionN()
{
    return jetAxisPositionSteering.PositionN;
}
HamJet::Types::HJTypes::Current JetAxisPositionParameters::SteeringPositionIMax()
{
    return jetAxisPositionSteering.PositionIMax;
}
HamJet::Types::HJTypes::Current JetAxisPositionParameters::SteeringPositionIThreshold()
{
    return jetAxisPositionSteering.PositionIThreshold;
}
HamJet::Types::HJTypes::Current JetAxisPositionParameters::SteeringPositionISlewLimit()
{
    return jetAxisPositionSteering.PositionISlewLimit;
}
HamJet::Types::HJTypes::PercentageLowShort JetAxisPositionParameters::SteeringPositionErrorThreshold()
{
    return jetAxisPositionSteering.PositionErrorThreshold;
}
HamJet::Types::HJTypes::PercentageShort JetAxisPositionParameters::SteeringOpenLoopCurrent()
{
    return jetAxisPositionSteering.OpenLoopCurrent;
}
HamJet::Types::HJTypes::TimeInterval JetAxisPositionParameters::SteeringOpenLoopPulseTime()
{
    return jetAxisPositionSteering.OpenLoopPulseTime;
}
HamJet::Types::HJTypes::TimeIntervalShort JetAxisPositionParameters::SteeringGiveUpOnUnachievedPositionTime()
{
    return jetAxisPositionSteering.GiveUpOnUnachievedPositionTime;
}
HamJet::Types::HJTypes::Discrete JetAxisPositionParameters::SteeringSolenoidPolarityInversion()
{
    return jetAxisPositionSteering.SolenoidPolarityInversion;
}
HamJet::Types::HJTypes::Discrete JetAxisPositionParameters::SteeringPositionSensorPolarityInversion()
{
    return jetAxisPositionSteering.PositionSensorPolarityInversion;
}
HamJet::Types::HJTypes::TimeIntervalLowShort JetAxisPositionParameters::SteeringStuckTimeout()
{
    return jetAxisPositionSteering.StuckTimeout;
}
HamJet::Types::HJTypes::ValidatedUInt16 JetAxisPositionParameters::SteeringCurrentKp()
{
    return jetAxisPositionSteering.CurrentKp;
}
HamJet::Types::HJTypes::ValidatedUInt16 JetAxisPositionParameters::SteeringCurrentKi()
{
    return jetAxisPositionSteering.CurrentKi;
}
HamJet::Types::HJTypes::Frequency JetAxisPositionParameters::SteeringCurrentPWMFrequency()
{
    return jetAxisPositionSteering.CurrentPWMFrequency;
}
HamJet::Types::HJTypes::Frequency JetAxisPositionParameters::SteeringCurrentDitherFrequency()
{
    return jetAxisPositionSteering.CurrentDitherFrequency;
}
HamJet::Types::HJTypes::Current JetAxisPositionParameters::SteeringCurrentDitherAmplitude()
{
    return jetAxisPositionSteering.CurrentDitherAmplitude;
}
 JetAxisPositionParameters::Steering()
{
    return jetAxisPositionSteering.;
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

// Jet Axis Response - Reverse
const ArrayWrapper<HamJet::Types::HJTypes::Ratio, 15>& JetAxisResponseParameters::ReverseSensorRatio()
{
    return jetAxisResponseReverseSensorRatio;
}
const ArrayWrapper<HamJet::Types::HJTypes::Position, 15>& JetAxisResponseParameters::ReverseExtension()
{
    return jetAxisResponseReverseExtension;
}
 JetAxisResponseParameters::Reverse()
{
    return jetAxisResponseReverse.;
}

// Jet Axis Response - Steering
const ArrayWrapper<HamJet::Types::HJTypes::Ratio, 15>& JetAxisResponseParameters::SteeringSensorRatio()
{
    return jetAxisResponseSteeringSensorRatio;
}
const ArrayWrapper<HamJet::Types::HJTypes::Position, 15>& JetAxisResponseParameters::SteeringExtension()
{
    return jetAxisResponseSteeringExtension;
}
 JetAxisResponseParameters::Steering()
{
    return jetAxisResponseSteering.;
}

// Jet Axis End Stops - Reverse
HamJet::Types::HJTypes::Ratio JetAxisEndStopsParameters::ReverseLowPoint()
{
    return jetAxisEndStopsReverse.LowPoint;
}
HamJet::Types::HJTypes::Ratio JetAxisEndStopsParameters::ReverseHighPoint()
{
    return jetAxisEndStopsReverse.HighPoint;
}
HamJet::Types::HJTypes::Ratio JetAxisEndStopsParameters::ReverseCentre()
{
    return jetAxisEndStopsReverse.Centre;
}

// Jet Axis End Stops - Steering
HamJet::Types::HJTypes::Ratio JetAxisEndStopsParameters::SteeringLowPoint()
{
    return jetAxisEndStopsSteering.LowPoint;
}
HamJet::Types::HJTypes::Ratio JetAxisEndStopsParameters::SteeringHighPoint()
{
    return jetAxisEndStopsSteering.HighPoint;
}
HamJet::Types::HJTypes::Ratio JetAxisEndStopsParameters::SteeringCentre()
{
    return jetAxisEndStopsSteering.Centre;
}

// Jet Axis IDeadband - Reverse
HamJet::Types::HJTypes::Current JetAxisIDeadbandParameters::ReversePlusIdeadband()
{
    return jetAxisIDeadbandReverse.PlusIdeadband;
}
HamJet::Types::HJTypes::Current JetAxisIDeadbandParameters::ReverseMinusIdeadband()
{
    return jetAxisIDeadbandReverse.MinusIdeadband;
}

// Jet Axis IDeadband - Steering
HamJet::Types::HJTypes::Current JetAxisIDeadbandParameters::SteeringPlusIdeadband()
{
    return jetAxisIDeadbandSteering.PlusIdeadband;
}
HamJet::Types::HJTypes::Current JetAxisIDeadbandParameters::SteeringMinusIdeadband()
{
    return jetAxisIDeadbandSteering.MinusIdeadband;
}

// Jet Interface
bool JetInterfaceParameters::ShaftSpeedSensorIsFitted()
{
    return jetInterface.ShaftSpeedSensorIsFitted;
}
HamJet::Types::HJTypes::ValidatedUInt8 JetInterfaceParameters::ShaftFeatureCount()
{
    return jetInterface.ShaftFeatureCount;
}
bool JetInterfaceParameters::ShaftSpeedSensorPowerIs12V()
{
    return jetInterface.ShaftSpeedSensorPowerIs12V;
}
bool JetInterfaceParameters::AxisPositionSensorPowerIs12V()
{
    return jetInterface.AxisPositionSensorPowerIs12V;
}
 JetInterfaceParameters::()
{
    return jetInterface.;
}

