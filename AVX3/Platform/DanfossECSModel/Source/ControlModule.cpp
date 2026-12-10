#include "DanfossECSModel/ControlModule.h"


using namespace HamJet::Models::System::DanfossECS;

bool ControlModule::Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor )
{
    return visitor.Visit( _manualStatus ) &&
           visitor.Visit( _resetCommand ) &&
           visitor.Visit( _manualCommand );
}
