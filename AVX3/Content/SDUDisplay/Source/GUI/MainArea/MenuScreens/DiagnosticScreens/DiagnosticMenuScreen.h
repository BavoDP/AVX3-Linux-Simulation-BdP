/// Class to manage the Diagnostic Menu Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "../MenuScreen.h"
#include "../ListViewModel.h"
#include "DisplayDiagnosticsMonitor.h"
#include "DiagnosticsModel.h"

#include "HJTypes/Types.h"
#include "HamRTime/Collections/LinkedList.h"
#include "HamRTime/Collections/Array.h"

// Defines

// Types

namespace AVX3
{
    class DiagnosticMenuScreenBase : public MenuScreen
    {

    public:

        /// Configure the DiagnosticSubMenuScreen with the selected DiagnosticSubMenu
        ///
        virtual void Configure( DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu, uint_fast8_t itemCount );

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

    protected:

        /// Protected constructor for use by derived concrete classes
        DiagnosticMenuScreenBase();

        // PENDING: BT: Set to 5 to handle the following: Vessel Summary, Propulsion Lines, Bowthruster, Shore Charging, Unit Health (to come from BT?).
        //  Same constant for Propulsion line Menu use, should be able to support up to 5-jets
        static constexpr uint32_t _DiagnosticMenuCount = 5;

        // ViewModel:
        ListViewModel<_DiagnosticMenuCount> _diagnosticMenuViewModel;

        using DiagnosticSubMenuVector = HamJet::RTE::Collections::ReferenceVector<DiagnosticsModel::DiagnosticSubMenu, _DiagnosticMenuCount>;
        DiagnosticSubMenuVector _diagnosticMenu;

    private:
        /// @see MenuScreen::HandleNavUp()
        ///
        void HandleNavUp() override;

        /// @see MenuScreen::HandleNavDown()
        ///
        void HandleNavDown() override;
    };

    class DiagnosticMenuScreen : public DiagnosticMenuScreenBase
    {
    public:
        using ExitToDiagnosticSubMenuHandler = void( DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu );

        /// Construct the DiagnosticMenuScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        DiagnosticMenuScreen( ExitToDiagnosticSubMenuHandler* pexitToDiagnosticSubMenu,
                              ExitToDiagnosticSubMenuHandler* pexitToPropulsionLineMenu );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override { DiagnosticMenuScreenBase::EnterFromTop(); };

        /// Sets menu items based on the information on the number and configuration of Propulsion Lines and Bow Thrusters
        ///
        void SetMenuItems( uint_fast8_t propulsionLineCount,
                           HamJet::Types::HJTypes::VesselPropulsionType propulsionType,
                           uint_fast8_t bowThrusterCount,
                           bool shoreChargingIsFitted );

        void SetSelectedJetRole( HamJet::Types::HJTypes::JetRole role );

     private:
        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        ExitToDiagnosticSubMenuHandler& _exitToDiagnosticSubMenu;
        ExitToDiagnosticSubMenuHandler& _exitToPropulsionLineDiagnosticMenu;

        // Vessel Summary diagnostics lists:
        DiagnosticsModel::DiagnosticListVector _vesselDiagnosticsSummary;
        DiagnosticsModel::DiagnosticListVector _bowThrusterDiagnosticsSummary;
        DiagnosticsModel::DiagnosticListVector _propulsionLineDiagnosticsSummary;
        DiagnosticsModel::DiagnosticListVector _shoreChargingDiagnosticsSummary;

        DiagnosticsModel::DiagnosticSubMenu _vesselSummary;
        DiagnosticsModel::DiagnosticSubMenu _propulsionLines;
        DiagnosticsModel::DiagnosticSubMenu _bowThrusters;
        DiagnosticsModel::DiagnosticSubMenu _shoreCharging;
    };


    class PropulsionLineDiagnosticMenuScreen : public DiagnosticMenuScreenBase
    {
    public:
        using ExitToDiagnosticSubMenuHandler = void( DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu,
                                                     HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                     HamJet::Types::HJTypes::JetRole role );

        /// Construct the PropulsionLineDiagnosticMenuScreen with all of its ExitHandlers.
        /// All handlers are mandatory, these are only taken as pointers
        /// for convenient use with lambdas.
        ///
        explicit PropulsionLineDiagnosticMenuScreen( ExitToDiagnosticSubMenuHandler* pexitToPropulsionLineSubMenu );

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// Configure the DiagnosticSubMenuScreen with the selected DiagnosticSubMenu
        ///
        void Configure( DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu, uint_fast8_t itemCount ) override;

    private:
        /// @see MenuScreen::HandleNavSelect()
        ///
        void HandleNavSelect() override;

        ExitToDiagnosticSubMenuHandler& _exitToDiagnosticSubMenu;
        DiagnosticsModel::DiagnosticSubMenu* _pselectedDiagnosticSubMenu;

    };
}
