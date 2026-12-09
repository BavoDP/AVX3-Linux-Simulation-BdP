/// Class to manage the Adjustments Menu Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "SettingsModel.h"
#include "HybridSettingsModel.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/RemoteController.h"

// Defines

// Types

namespace AVX3
{
    class SettingsMenuScreen : public MenuScreen
    {
    public:
        using ExitToAdjustmentCategoryHandler = void( SettingsModel::SettingCategory& selectedAdjustmentCategory );

        /// Construct the SettingsMenuScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        explicit SettingsMenuScreen( ExitToAdjustmentCategoryHandler* pexitToAdjustmentList );

        /// Populate the View Model with a list of the Categories (but only those that actually have something)
        ///
        void Populate();

        /// Expose the Engine Settings Adjustment Category so that it can be navigated
        /// to via a shortcut
        ///
        SettingsModel::SettingCategory& EngineAdjustmentCategory();

        /// Expose the Night Vision Category so that it can be navigated
        /// to via a shortcut
        ///
        SettingsModel::SettingCategory& NightVisionCategory();

        /// Expose the Engine Idle Adjust Adjustment
        ///
        SettingsModel::BaseAdjustment& EngineIdleAdjustment();

        /// Expose the Three Axis Gain Adjust Adjustment
        ///
        SettingsModel::BaseAdjustment& EngineSyncAdjustment();

        /// Expose the Three Axis Gain Adjust Adjustment
        ///
        SettingsModel::BaseAdjustment& ThreeAxisGainAdjustment();

        /// Expose the Night Vision Mode Adjustment
        ///
        SettingsModel::BaseAdjustment& NightVisionAdjustment();

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Called when the system model is updated (on NodeRecord loaded).
        ///
        void OnSystemModelUpdated();

        /// Looks like a Code-Gen System Model Trigger handler, but isn't static.
        /// Called in response to the actual System Model Trigger handler of the same name.
        ///
        void HandleRemoteElectricalSystemControlAvailabilityUpdated( const HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

    private:
        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override;

        ExitToAdjustmentCategoryHandler& _exitToAdjustmentList;

        // Adjustment Categories:
        static constexpr uint32_t _EngineAdjustmentCount = 3;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShort> _vesselIdleThrottle;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShort> _engineSync;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShort> _threeAxisGain;
        SettingsModel::Setting* _pengineAdjustments[_EngineAdjustmentCount];

        static constexpr uint32_t _JetAdjustmentCount = 2;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar> _vesselDeadAhead;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar> _vesselZeroSpeed;
        SettingsModel::Setting* _pjetAdjustments[_JetAdjustmentCount];

        static constexpr uint32_t _NightVisionModeCount = 1;
        SettingsModel::Adjustment<bool> _nightVisionMode;
        SettingsModel::Setting* _pnightVisionModeAdjustments[_NightVisionModeCount];

        static constexpr uint32_t ElectricalSystemCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems;
        // 1 Setting for Vessel Power Mode, and 1 per-Electrical System for Start/Stop:
        static constexpr uint32_t _HybridSettingsCount = 1 + ElectricalSystemCount;
        SettingsModel::PowerModeSelectionList _vesselPowerMode;
        SettingsModel::ElectricalSystemOperationSelectionList _electricalSystemOperation[ElectricalSystemCount];
        SettingsModel::Setting* _phybridSettings[_HybridSettingsCount];

        static constexpr uint32_t _ShoreChargingSettingsCount = 1;
        SettingsModel::ShoreCharging _shoreCharging;
        SettingsModel::Setting* _pshoreChargingSettings[_ShoreChargingSettingsCount];

        static constexpr uint32_t _CategoryCount = 5;
        // PENDING:(WLF:) This *could* be `const` - but requires following that through quite a way...
        SettingsModel::SettingCategory _categories[_CategoryCount];

        // ViewModel:
        ListViewModel<_CategoryCount> _viewModel;
        uint8_t _populatedCategories[_CategoryCount];

        // Sanity checks:
        static_assert( _EngineAdjustmentCount <= SettingsModel::SettingCategory::MaximumSettingsCount,
                       "The Engine Adjustment Category is larger than is currently supported." );
        static_assert( _JetAdjustmentCount <= SettingsModel::SettingCategory::MaximumSettingsCount,
                       "The Jet Adjustment Category is larger than is currently supported." );

    };
}
