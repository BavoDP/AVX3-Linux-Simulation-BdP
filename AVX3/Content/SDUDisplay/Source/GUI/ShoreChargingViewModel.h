/// Class that models the View for Shore Charging
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "BatteryStatusViewModel.h"

namespace AVX3
{
    // PENDING - Needs to be kept aligned with
    // shoreChargingLockState in SDUQTGUI Types.h
    enum class ShoreChargingLockState : uint8_t
    {
        NotFitted = 0,
        Unlocked,
        LockOrUnlockInProgress,
        Locked,
        Fault,
        Count
    };

    class ShoreChargingViewModel : public ViewModel
    {
    public:

        /// Construct a ShoreChargingViewModel
        ///
        ShoreChargingViewModel();

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the state of the SystemCount attribute
        ///
        bool SetSystemCount( uint32_t systemCount );

        /// Set the state of the Power attribute
        ///
        bool SetPower( uint32_t index, HamJet::Types::HJTypes::PowerUltraHighBipolar value );

        /// Set the state of the PlugIsConnected attribute
        ///
        bool SetPlugIsConnected( bool isConnected );

        /// Set the state of the PlugIsFaulty attribute
        ///
        bool SetPlugIsFaulty( bool isFaulty );

        /// Set the state of the LockState attribute
        ///
        bool SetLockState( ShoreChargingLockState lockState );

        /// Set the state of the ButtonText attribute
        ///
        bool SetButtonText( const char* buttonText );

        /// Set the state of the ButtonIsAvailable attribute
        ///
        bool SetButtonIsAvailable( bool isAvailable );

    private:
        const char* _pName = "shoreCharging";

        static constexpr uint32_t _MaximumShoreChargingSystems = 2;

        // The attributes of this ViewModel
        GUIAttribute<uint8_t> _systemCount;
        GUIAttributeList<int32_t, _MaximumShoreChargingSystems> _power;
        GUIAttribute<bool> _plugIsConnected;
        GUIAttribute<bool> _plugIsFaulty;
        GUIAttribute<ShoreChargingLockState> _lockState;
        GUIAttribute<const char*> _buttonText;
        GUIAttribute<bool> _buttonIsAvailable;
    };
}
