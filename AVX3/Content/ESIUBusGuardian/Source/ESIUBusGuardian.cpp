/// ESIUBusGuardian-specific HMI
///

// Includes
#include "ESIUBusGuardian.h"

#include "StatusLamp.h"
#include "EIUmainPowerMonitor.h"
#include "FaultMonitor.h"
#include "Generated/HWMap.h"
#include "MembershipManager.h"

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
    ESIUBusGuardian::ESIUBusGuardian() :
        InfrastructureNode( ESIUBusGuardianNodeRecord::Version, true, AVX3Types::Group::VesselOrPropulsionLine )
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

    ESIUBusGuardianNodeRecord::ContextSection& ESIUBusGuardian::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<ESIUBusGuardianNodeRecord, ESIUBusGuardianNodeRecord::ContextSection>();
    }

    bool ESIUBusGuardian::CheckNodeRecordContent()
    {
        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            {
                const auto group = _nodeRecord.Context.Local.Group;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                              ( group == AVX3Types::Group::Vessel || group == AVX3Types::Group::PropulsionLine ),
                                               "Nonsense: Group must be Vessel or PropulsionLine" );
            }
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 ESIUBusGuardian::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void ESIUBusGuardian::HandleNewNodeRecord()
    {
        auto* pmembership = MembershipManager::GetVesselOrPropulsionLineMembership();
        _DEBUG_ASSERT_( pmembership != nullptr );
        if ( pmembership != nullptr )
        {
            if ( NodeRecordExists() )
            {
                pmembership->SetBoundGroup( Context().Local.Group );
            }
            else
            {
                pmembership->SetBoundGroup( AVX3Types::Group::None );
            }
        }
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
