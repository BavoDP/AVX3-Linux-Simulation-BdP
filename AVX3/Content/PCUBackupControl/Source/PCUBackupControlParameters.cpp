/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "PCUBackupControlParameters.h"
#include "PCUBackupControl.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

namespace
{
    /// Gearbox Configuration
    /// 2 seconds is a good default for RNLI and simulated feedback
    DataItem<HamJet::Types::HJTypes::TimeInterval> gearChangeWaitTime( Convert::ConstantTo<HJTypes::TimeInterval>( 2 ) );

    DataItem<HJTypes::VesselPropulsionType> propulsionType( HJTypes::VesselPropulsionType::InternalCombustion );
}

void PCUBackupControlParameters::Init()
{
    if ( PCUBackupControl::NodeRecordExists() )
    {
        gearChangeWaitTime.Set( PCUBackupControl::Parameters().GearboxControl.GearChangeWaitTime );
        propulsionType.Set( PCUBackupControl::Configuration().Local.PropulsionType );
    }
    else
    {
        gearChangeWaitTime.ResetToDefault();
        propulsionType.ResetToDefault();
    }
    NewParametersLoaded();
}

HamJet::Types::HJTypes::TimeInterval PCUBackupControlParameters::GearChangeWaitTime()
{
    return gearChangeWaitTime.Value();
}

HJTypes::VesselPropulsionType PCUBackupControlParameters::PropulsionType()
{
    return propulsionType.Value();
}