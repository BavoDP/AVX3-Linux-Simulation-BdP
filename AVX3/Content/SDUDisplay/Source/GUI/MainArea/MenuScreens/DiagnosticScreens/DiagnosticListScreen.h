/// Class to manage the Diagnostic List Screen in the MainScreen area
///
///

#pragma once

// Includes
#include <stdint.h>
#include "../MenuScreen.h"
#include "DiagnosticListViewModel.h"
#include "DiagnosticsModel.h"

// Defines

// Types

namespace AVX3
{
    class DiagnosticListScreen : public MenuScreen
    {
    public:
        /// Construct the DiagnosticListScreen
        ///
        DiagnosticListScreen();

        /// @see MenuScreen::Refresh()
        ///
        void Refresh() override;

        /// @see MenuScreen::EnterFromTop()
        ///
        void EnterFromTop() override;

        /// Configure the Diagnostic List Screen with the selected List Vector and Index
        /// The screen will be populated from the DiagnosticList at the given index,
        /// and will also handle the up/down navigation between different DiagnosticLists in the same Vector.
        ///
        void Configure( const DiagnosticsModel::DiagnosticListVector& diagnosticLists, uint32_t index );

        virtual DiagnosticsMonitor::DiagnosticItems* RelevantDiagnosticItems();

    protected:
        const DiagnosticsModel::DiagnosticList* SelectedDiagnosticList() const;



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

        virtual void SetActiveDiagnosticScreenCategory( uint32_t categoryToSetActive );

        void SetIndex( uint32_t index );

        DiagnosticListViewModel _diagnosticListViewModel;

        // PENDING: BT: This should be set to something that fits on the screen. Font and its size can also affect this value. Just a guess ATM.
        static constexpr uint32_t _MaximumValueTextLength = 20;
        char _valueTextBuffer[DiagnosticListViewModel::MaximumDiagnosticItemsCount][_MaximumValueTextLength];

        const DiagnosticsModel::DiagnosticListVector* _pdiagnosticLists;
        uint32_t _index;
    };

    class PropulsionLineDiagnosticListScreen : public DiagnosticListScreen
    {
    public:
        /// Construct the DiagnosticListScreen
        ///
        PropulsionLineDiagnosticListScreen();

        /// Configure the Diagnostic List Screen with the selected DiagnosticList
        ///
        void Configure( const DiagnosticsModel::DiagnosticListVector& diagnosticLists,
                        uint32_t index,
                        HamJet::Types::HJTypes::PropulsionLineLocation location );

        DiagnosticsMonitor::DiagnosticItems* RelevantDiagnosticItems() override;

    private:

        void SetActiveDiagnosticScreenCategory( uint32_t categoryToSetActive ) override;

        HamJet::Types::HJTypes::PropulsionLineLocation _location;
    };
}
