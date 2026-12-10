/// XCIUBusGuardian-specific HMI
///

// Includes
#include "XCIUBusGuardian.h"

#include "StatusLamp.h"
#include "EIUmainPowerMonitor.h"
#include "FaultMonitor.h"
#include "Generated/HWMap.h"

#include "AVX3Population/EIUmainPopulation.h"
#include "AVX3Calibration/EIUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Repositories::System::AVX3Node;


namespace AVX3
{
    // Class Implementation
    XCIUBusGuardian::XCIUBusGuardian() :
        InfrastructureNode( XCIUBusGuardianNodeRecord::Version, true )
    {
        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        EIUmainCalibration::Init();
        EIUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ EIUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GREEN, HWMap::OutputLED_RED );

        EIUmainPowerMonitor::Init();
        FaultMonitor::Init();
    }

    bool XCIUBusGuardian::CheckNodeRecordContent()
    {
        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Nothing extra to check
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 XCIUBusGuardian::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

}
// namespace AVX3

// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
HamJet::Types::HJTypes::NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return (static_cast<HamJet::Types::HJTypes::NodeNumber>(bNotA ? 1 : 0));
    }
    return HamJet::Types::HJTypes::NodeNumber::Invalid;
}
