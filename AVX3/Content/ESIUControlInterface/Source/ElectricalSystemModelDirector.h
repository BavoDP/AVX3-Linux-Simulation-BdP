#pragma once

#include "DanfossECSModelManager.h"
#include "HJECSModelManager.h"

namespace AVX3
{
class ElectricalSystemModelDirector
{
public:
    static const HamJet::Comms::Modbus::ModbusTCPClientDiagnostics* ECSClientDiagnostics( HamJet::Types::HJTypes::DiagnosticInstance instance )
    {
        if ( DanfossECSModelManager::Exists() )
        {
            return DanfossECSModelManager::Instance().ClientDiagnostics( instance );
        }
        if ( HJECSModelManager::Exists() )
        {
            return HJECSModelManager::Instance().ClientDiagnostics( instance );
        }
        return nullptr;
    }

    static bool ECSModbusConnectionFault()
    {
        return ( DanfossECSModelManager::Exists() && DanfossECSModelManager::Instance().HasConnectionFault() ) ||
               ( HJECSModelManager::Exists() && HJECSModelManager::Instance().HasConnectionFault() );
    }

    static bool ECSModbusCommunicationFault()
    {
        return ( DanfossECSModelManager::Exists() && DanfossECSModelManager::Instance().HasCommunicationFault() ) ||
               ( HJECSModelManager::Exists() && HJECSModelManager::Instance().HasCommunicationFault() );
    }

    static bool ECSModbusConnectionIntermittentFault()
    {
        return ( DanfossECSModelManager::Exists() && DanfossECSModelManager::Instance().HasIntermittentConnection() ) ||
               ( HJECSModelManager::Exists() && HJECSModelManager::Instance().HasIntermittentConnection() );
    }
};
}
