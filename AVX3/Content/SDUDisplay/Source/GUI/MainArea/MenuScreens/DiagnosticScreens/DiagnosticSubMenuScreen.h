/// Class to manage the Diagnostic Sub Menu Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "../MenuScreen.h"
#include "../ListViewModel.h"
#include "DiagnosticsModel.h"


// Defines

// Types

namespace AVX3
{
    class DiagnosticSubMenuScreenBase : public MenuScreen
    {
    public:

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

    protected:

        /// Protected constructor for use by derived concrete classes
        DiagnosticSubMenuScreenBase();

        /// Configure the DiagnosticSubMenuScreen with the selected DiagnosticSubMenu
        ///
        void Configure( const DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu );

        ListViewModel<DiagnosticsModel::MaximumDiagnosticListsPerSubMenu> _diagnosticListViewModel;
        const DiagnosticsModel::DiagnosticSubMenu* _pselectedDiagnosticSubMenu;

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

        virtual void ExitToDiagnosticList( uint32_t selectedIndex ) = 0;
    };

    class DiagnosticSubMenuScreen : public DiagnosticSubMenuScreenBase
    {
    public:
        using ExitToDiagnosticListHandler = void( const DiagnosticsModel::DiagnosticListVector& selectedDiagnosticList, uint32_t index );

        /// Construct the DiagnosticSubMenuScreen
        ///
        explicit DiagnosticSubMenuScreen( ExitToDiagnosticListHandler* pexitToDiagnosticList );

        /// Configure the DiagnosticSubMenuScreen with the selected DiagnosticSubMenu
        ///
        void Configure( const DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu );

    private:

        void ExitToDiagnosticList( uint32_t selectedIndex ) override;

        ExitToDiagnosticListHandler& _exitToDiagnosticList;
    };

    class PropulsionLineDiagnosticSubMenuScreen : public DiagnosticSubMenuScreenBase
    {
    public:
        using ExitToDiagnosticListHandler = void( const DiagnosticsModel::DiagnosticListVector& selectedDiagnosticList,
                                                  HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                  uint32_t index );

        /// Construct the PropulsionLineDiagnosticSubMenuScreen
        ///
        explicit PropulsionLineDiagnosticSubMenuScreen( ExitToDiagnosticListHandler* pexitToDiagnosticList );

        /// Configure the PropulsionLineDiagnosticSubMenuScreen with the selected DiagnosticSubMenu
        ///
        void Configure( const DiagnosticsModel::DiagnosticSubMenu& selectedDiagnosticSubMenu,
                        HamJet::Types::HJTypes::PropulsionLineLocation location,
                        HamJet::Types::HJTypes::JetRole role );

    private:
        void ExitToDiagnosticList( uint32_t selectedIndex ) override;

        ExitToDiagnosticListHandler& _exitToDiagnosticList;
        HamJet::Types::HJTypes::PropulsionLineLocation _selectedLocation;
    };
}
