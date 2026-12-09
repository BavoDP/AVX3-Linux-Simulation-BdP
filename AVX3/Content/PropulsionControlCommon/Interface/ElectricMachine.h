#pragma once

#include "HJTypes/Types.h"
#include "PropulsionControlParameters.h"
#include "HJDataUtilities/Convert.h"

namespace AVX3::PropulsionControl
{
    struct ElectricMachine
    {
        HamJet::Types::HJTypes::ElectricMachineMode Mode = HamJet::Types::HJTypes::ElectricMachineMode::Off;
        HamJet::Types::HJTypes::PowerUltraHighBipolar Power = HamJet::Types::HJTypes::PowerUltraHighBipolar::NotFitted;
        HamJet::Types::HJTypes::RPMBipolar RPM = HamJet::Types::HJTypes::RPMBipolar::NotFitted;
        HamJet::Types::HJTypes::TorqueBipolar Torque = HamJet::Types::HJTypes::TorqueBipolar::NotFitted;

        void TurnOff()
        {
            Mode = HamJet::Types::HJTypes::ElectricMachineMode::Off;
            RPM = HamJet::Types::HJTypes::RPMBipolar::NotFitted;
            Power = HamJet::Types::HJTypes::PowerUltraHighBipolar::NotFitted;
            Torque = HamJet::Types::HJTypes::TorqueBipolar::NotFitted;
        }

        void Set( HamJet::Types::HJTypes::PowerUltraHighBipolar power )
        {
            if ( HamJet::Types::IsInRange( power ) ||
                 ( !PropulsionControlParameters::GenerationPowerControlIsFitted() &&
                   ( power == HamJet::Types::HJTypes::PowerUltraHighBipolar::NotFitted ) ) )
            {
                Mode = HamJet::Types::HJTypes::ElectricMachineMode::Power;
                Power = power;
                Torque = HamJet::Types::HJTypes::PowerUltraHighBipolar::NotFitted;
                RPM = HamJet::Types::HJTypes::RPMBipolar::NotFitted;
            }
            else
            {
                TurnOff();
            }
        }

        void Set( HamJet::Types::HJTypes::TorqueBipolar torque )
        {
            if ( HamJet::Types::IsInRange( torque ) )
            {
                Mode = HamJet::Types::HJTypes::ElectricMachineMode::Torque;
                Torque = torque;
                RPM = HamJet::Types::HJTypes::RPMBipolar::NotFitted;
                Power = HamJet::Types::HJTypes::PowerUltraHighBipolar::NotFitted;
            }
            else
            {
                TurnOff();
            }
        }

        void Set( HamJet::Types::HJTypes::RPMBipolar rpm , HamJet::Types::HJTypes::PowerUltraHighBipolar power )
        {
            if ( HamJet::Types::IsInRange( rpm ) )
            {
                Mode = HamJet::Types::HJTypes::ElectricMachineMode::RPM;
                RPM = rpm;
                Power = power;
                Torque = HamJet::Types::HJTypes::TorqueBipolar::NotFitted;
            }
            else
            {
                TurnOff();
            }
        }

        bool operator==( const ElectricMachine& other ) const
        {
            return ( other.Mode == this->Mode ) &&
                ( other.Power == this->Power ) &&
                ( other.RPM == this->RPM ) &&
                ( other.Torque == this->Torque );
        }
    };
}