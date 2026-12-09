#pragma once
#include "HJDataUtilities/Polyglot.h"

#include "EnergyStorageSystemManager.h"
#include "CorvusGen1EnergyStorageSystemManager.h"
#include "CorvusGen4EnergyStorageSystemManager.h"
#include "XCPEnergyStorageSystemManager.h"

namespace AVX3
{
    // A class that doesn't do anything apart from defining a strategy and delegating work to a manager
    class EnergyStorageSystemDirector : public HamJet::Data::Utilities::Polyglot<EnergyStorageSystemDirector, EnergyStorageSystemManager,
        CorvusGen1EnergyStorageSystemManager, CorvusGen4EnergyStorageSystemManager, XCPEnergyStorageSystemManager>
    {
    public:
        /// Handle a new node record loaded
        ///
        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        static_assert( EnergyStorageSystemManager::ExpectedTickRate == 100 );
        /// Tick the EnergyStorageSystemDirector.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        static const EnergyStorageSystemManagerDiagnostics& Diagnostics()
        {
            if ( Exists() )
            {
                return Instance();
            }
            return DefaultEnergyStorageSystemManagerDiagnostics;
        }

        static ExternalSystemInterface ExternalCommunicationInterface()
        {
            if ( Exists() )
            {
                return Instance().ExternalCommunicationInterface();
            }
            return ExternalSystemInterface::None;
        }

        static HamJet::Types::HJTypes::ElectricalSystemScope Scope()
        {
            if ( !Exists() )
            {
                return HamJet::Types::HJTypes::ElectricalSystemScope::Unknown;
            }
            return Instance().Scope();
        }

        static HamJet::Types::HJTypes::Signal StateOfCharge()
        {
            if ( !Exists() )
            {
                return HamJet::Types::HJTypes::Signal::NotFitted;
            }
            return Instance().StateOfCharge();
        }

        static HamJet::Types::HJTypes::Energy AvailableEnergy()
        {
            if ( !Exists() )
            {
                return HamJet::Types::HJTypes::Energy::NotFitted;
            }
            return Instance().AvailableEnergy();
        }

        static bool StatusIsDysfunctional()
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().StatusIsDysfunctional();
        }

        static bool HasCommsToAnyBatterySystemController()
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().HasCommsToAnyBatterySystemController();
        }

        static bool BatteryStringIsFlat( uint32_t batteryStringIndex )
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().BatteryStringIsFlat( batteryStringIndex );
        }

        static bool BatteryStringIsDeadFlat( uint32_t batteryStringIndex )
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().BatteryStringIsDeadFlat( batteryStringIndex );
        }

        static bool AnyConnectedBatteryStringIsFlat()
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().AnyConnectedBatteryStringIsFlat();
        }

        static bool AnyConnectedBatteryStringIsDeadFlat()
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().AnyConnectedBatteryStringIsDeadFlat();
        }

        static bool AllConnectedBatteryStringsAreFull()
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().AllConnectedBatteryStringsAreFull();
        }

        static bool AnyBatteryStringInGroupIsDeadFlat( uint32_t batteryStringGroupIndex )
        {
            if ( !Exists() )
            {
                return false;
            }
            return Instance().AnyBatteryStringInGroupIsDeadFlat( batteryStringGroupIndex );
        }

    };
}

