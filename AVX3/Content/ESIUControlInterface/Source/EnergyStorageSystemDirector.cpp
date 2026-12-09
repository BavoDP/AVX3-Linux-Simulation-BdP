#include "EnergyStorageSystemDirector.h"
#include "HamRTime/Collections/Flags.h"
#include "HJTypes/Types.h"
#include "ESIUControlInterface.h"
#include "CorvusESSModelManager.h"
#include "CorvusGen1EnergyStorageSystemManager.h"
#include "CorvusGen4EnergyStorageSystemManager.h"
#include "XCPEnergyStorageSystemManager.h"
#include "ChargeControllerDirector.h"
#include "FaultMonitor.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

using HamJet::Types::AVX3Types::ESIUControlInterfaceFaultFlagID;


void EnergyStorageSystemDirector::HandleNewNodeRecordLoaded()
{
    _builder.Destroy();
    if ( ESIUControlInterface::NodeRecordExists() )
    {
        switch ( ESIUControlInterface::Configuration().EnergyStorageSystem.Interface.Type )
        {
        case HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType::Corvus:
        {
            if ( CorvusESSModelManager::IsGen1Interface() )
            {
                _builder.Emplace<CorvusGen1EnergyStorageSystemManager>();
            }
            else if ( CorvusESSModelManager::IsGen4Interface() )
            {
                _builder.Emplace<CorvusGen4EnergyStorageSystemManager>();
            }
            else
            {
                // Unexpected Corvus interface type
                _DEBUG_ASSERT_( false );
            }
            break;
        }
        case HamJet::Types::HJTypes::EnergyStorageSystemInterfaceType::XCP:
                _builder.Emplace<XCPEnergyStorageSystemManager>();
            break;
        default:
            // Leave un-built - we may validly not have an Energy Storage System Interface fitted
            break;
        }
    }
}

void EnergyStorageSystemDirector::Tick()
{
    if ( Exists() )
    {
        Instance().Tick();
    }
}

