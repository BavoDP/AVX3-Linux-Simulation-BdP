/// An Electrical System Controller in the HJ ECS Model
/// This corresponds to the physical ESCU unit.
///

#include "HamRTime/Patterns/Visitor.h"
#include "HJECSModel/ElectricalSystemController.h"
#include "SystemModelBase/IModelItem.h"

using namespace HamJet::Models::System;
using namespace HamJet::Models::System::HJECS::Generic::Internal;
using namespace HamJet::RTE::Patterns;

bool ClientElectricalSystemController::Host( IVisitor<IModelItem&>& visitor )
{
    return ECSLiveCounter.Host( visitor ) &&
        VersionMajor.Host( visitor ) &&
        VersionMinor.Host( visitor ) &&
        VersionPatch.Host( visitor ) &&
        AVXLiveCounter.Host( visitor );
}
