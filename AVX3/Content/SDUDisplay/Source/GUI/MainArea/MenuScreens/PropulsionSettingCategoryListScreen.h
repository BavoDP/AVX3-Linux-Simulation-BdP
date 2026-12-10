/// Class to manage the Propulsion Setting Category List Screen in the MainScreen area

#pragma once

// Includes
#include <stdint.h>
#include "MenuScreen.h"
#include "ListViewModel.h"
#include "SettingsModel.h"

namespace AVX3
{
    class PropulsionSettingCategoryListScreen : public MenuScreen
    {
    public:
        using ExitToSettingListHandler = void ( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                HamJet::Types::HJTypes::JetRole role,
                                                SettingsModel::SettingCategory& selectedSettingCategory );
        /// Construct the SettingListScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        PropulsionSettingCategoryListScreen( ExitToSettingListHandler* pexitToSettingList );

        /// Populate the View Model with a list of the Categories (but only those that actually have something)
        ///
        void Populate();

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Configure the screen for the selected propulsion line + role
        ///
        void Configure( HamJet::Types::HJTypes::PropulsionLineLocation location, HamJet::Types::HJTypes::JetRole role, HamJet::Types::HJTypes::VesselPropulsionType propulsionType );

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

        ExitToSettingListHandler& _exitToSettingList;

        // PENDING - The Power Mode Lock feature isn't ready yet, so don't add it to the Engine Adjustments list
        SettingsModel::Adjustment<HamJet::Types::AVX3Types::PropulsionLinePowerModeLock> _powerModeLock;

        // Adjustment Categories:
        static constexpr uint32_t _EngineAdjustmentCount = 2;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar> _minimumThrottleOutput;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar> _maximumThrottleOutput;
        SettingsModel::Setting* _pengineAdjustments[_EngineAdjustmentCount];

        static constexpr uint32_t _OpenLoopAdjustmentCount = 5;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar> _steeringOpenLoopCurrent;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar> _steeringOpenLoopPulseTime;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar> _reverseOpenLoopCurrent;
        SettingsModel::Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar> _reverseOpenLoopPulseTime;
        SettingsModel::Adjustment<bool> _forceOpenLoopBackup;
        SettingsModel::Setting* _popenLoopAdjustments[_OpenLoopAdjustmentCount];

        static constexpr uint32_t _JetMeasurementCount = 3;
        SettingsModel::JetMeasurement _summary;
        SettingsModel::JetMeasurement _steering;
        SettingsModel::JetMeasurement _reverse;
        SettingsModel::Setting* _pjetMeasurements[_JetMeasurementCount];

        static constexpr uint32_t _CategoryCount = 3;
        // PENDING:(WLF:) This *could* be `const` - but requires following that through quite a way...
        SettingsModel::SettingCategory _categories[_CategoryCount];

        // ViewModel:
        ListViewModel<_CategoryCount> _viewModel;
        uint8_t _populatedCategories[_CategoryCount];

        HamJet::Types::HJTypes::PropulsionLineLocation _selectedLocation;
        HamJet::Types::HJTypes::JetRole _selectedRole;

    };
}
