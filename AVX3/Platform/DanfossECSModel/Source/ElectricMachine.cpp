/// An Electric Machine in the Danfoss ECS model
///
/// Electric machines may act as either a motor or a genartor, depending on the
/// mode. The electric machine may be controlled by specifying either a power,
/// an RPM or a torque reference. In the case of power, positive values
/// indicate PTI (the EM drives the shaft) and negative values PTO (the EM acts
/// as a generator and draws power from the shaft).
///
/// The control aspects of this protocol are still to be defined
///

#include "DanfossECSModel/ElectricMachine.h"
#include "DanfossECSModel/ElectricMachine.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;

using HamJet::Types::HJTypes::MonitoredStatus;

bool ElectricMachine::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit(_windingTemperature) &&
        visitor.Visit( _uWindingTemperature )&&
        visitor.Visit( _vWindingTemperature )&&
        visitor.Visit( _wWindingTemperature )&&
        visitor.Visit(_bearingTemperatureD) &&
        visitor.Visit(_bearingTemperatureN);

    return keepHosting;
}

