/// SDUAPI-specific HMI
///

// Includes
#include "Generated/HWMap.h"

#include "StatusLamp.h"
#include "SDUAPI.h"
#include "FaultMonitor.h"
#include "SDUapiPowerMonitor.h"
#include "SDUAPIParameters.h"
#include "AutopilotManager.h"

#include "HJIdentity/NodeIdentity.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3Population/SDUapiPopulation.h"
#include "AVX3Calibration/SDUapiCalibration.h"
#include "HJTypes/Types.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Models::SystemModels::AVX3;


namespace AVX3
{
    // Class Implementation
    SDUAPI::SDUAPI() :
        FollowerNode( AVX3Types::Group::Vessel,
                      SDUAPINodeRecord::Version, false )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        SDUapiCalibration::Init();
        SDUapiPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ SDUapiCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor
        SDUapiPowerMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GREEN, HWMap::OutputLED_RED );

        FaultMonitor::Init();

        // -----------------------------------------------------------------------------
        // Initialise AutopilotManager
        AutopilotManager::Init();
    }

    bool SDUAPI::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( SDUAPINodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Parameters
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           AutopilotManager::AutopilotParametersAreSupported( _nodeRecord.Parameters,
                                                                                              _nodeRecord.Configuration ) );

            const auto& localConfig = _nodeRecord.Configuration.Local;
            PerformNodeRecordContentCheck( nodeRecordIsValid, !( localConfig.AutopilotIsFitted && localConfig.IsProvidingExtendedVesselIO ),
                                           "Unsupported: Cannot have both Autopilot and Vessel IO Expander Functions fitted to the same SDU" );
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 SDUAPI::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void SDUAPI::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        SDUAPIParameters::Init();

    }


    SDUAPINodeRecord::BindingSection& SDUAPI::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<SDUAPINodeRecord, SDUAPINodeRecord::BindingSection>();
    }

    SDUAPINodeRecord::ConfigurationSection& SDUAPI::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<SDUAPINodeRecord, SDUAPINodeRecord::ConfigurationSection>();
    }

    SDUAPINodeRecord::ContextSection& SDUAPI::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<SDUAPINodeRecord, SDUAPINodeRecord::ContextSection>();
    }

    SDUAPINodeRecord::ParametersSection& SDUAPI::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<SDUAPINodeRecord, SDUAPINodeRecord::ParametersSection>();
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    // SDU API node is always 3!
    return HamJet::Types::HJTypes::NodeNumber( 3 );
}
