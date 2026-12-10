/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "LCULocalControlParameters.h"
#include "LCULocalControl.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;


namespace
{
    /// Gearbox Configuration
    /// 2 seconds is a good default for RNLI and simulated feedback
    DataItem<HamJet::Types::HJTypes::TimeInterval> gearChangeWaitTime( Convert::ConstantTo<HJTypes::TimeInterval>( 2 ) );

    /// Sounder Configuration
    DataItem<bool> sounderIsDisabled( false );

    DataItem<HJTypes::VesselPropulsionType> propulsionType( HJTypes::VesselPropulsionType::InternalCombustion );
    DataItem<HJTypes::ShaftBrakeConfiguration> shaftBrakeConfiguration( HJTypes::ShaftBrakeConfiguration::NotFitted );
}
// Anonymous namespace

void LCULocalControlParameters::Init()
{
    if ( LCULocalControl::NodeRecordExists() )
    {
        gearChangeWaitTime.Set( LCULocalControl::Parameters().GearboxControl.GearChangeWaitTime );
        sounderIsDisabled.Set( LCULocalControl::Parameters().Sounder.Disabled );
        propulsionType.Set( LCULocalControl::Configuration().Local.PropulsionType );
        shaftBrakeConfiguration.Set( LCULocalControl::Configuration().Local.ShaftBrakeConfiguration );
    }
    else
    {
        gearChangeWaitTime.ResetToDefault();
        sounderIsDisabled.ResetToDefault();
        propulsionType.ResetToDefault();
        shaftBrakeConfiguration.ResetToDefault();
    }

    NewParametersLoaded();
}

HJTypes::TimeInterval LCULocalControlParameters::GearChangeWaitTime()
{
    return gearChangeWaitTime.Value();
}

bool LCULocalControlParameters::SounderIsDisabled()
{
    return sounderIsDisabled.Value();
}

HJTypes::VesselPropulsionType LCULocalControlParameters::PropulsionType()
{
    return propulsionType.Value();
}

HJTypes::ShaftBrakeConfiguration LCULocalControlParameters::ShaftBrakeConfiguration()
{
    return shaftBrakeConfiguration.Value();
}