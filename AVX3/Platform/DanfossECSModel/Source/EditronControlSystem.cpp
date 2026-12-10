#include "DanfossECSModel/EditronControlSystem.h"
#include "DanfossECSModel/DanfossECSModel.h"

using namespace HamJet::Models::System::DanfossECS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;

bool EditronControlSystem::Host( IVisitor<IModelItem&>& visitor )
{
    bool keepHosting =
        visitor.Visit( _liveCounter ) &&
        visitor.Visit( _ioWarningWord1 ) &&
        visitor.Visit( _ioWarningWord2 ) &&
        visitor.Visit( _ecsStatusWord ) &&
        visitor.Visit( _ecsWarningWord1 ) &&
        visitor.Visit( _ecsWarningWord2 ) &&
        visitor.Visit( _ecsFaultWord );

    return keepHosting;
}

void EditronControlSystem::SetParentSystem( DanfossECSModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    parentSystem.AddEditronControlSystem( *this );
}
