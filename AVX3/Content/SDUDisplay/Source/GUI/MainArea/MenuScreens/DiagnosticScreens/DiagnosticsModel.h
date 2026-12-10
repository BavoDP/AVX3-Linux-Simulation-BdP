/// A model of the Diagnostics subsystem for the SDU GUI.
///

#pragma once

// Includes
#include "DisplayDiagnosticsMonitor.h"
#include "HamRTime/Collections/Vector.h"

// Defines

// Types

namespace AVX3::DiagnosticsModel
{
    struct DiagnosticList
    {
        const char* Title = "";
        SDUDiagnosticScreenCategory DiagnosticScreenCategory = SDUDiagnosticScreenCategory::None;
    };

    // PENDING - This isn't optimal - they're not all the same length!
    static constexpr uint32_t MaximumDiagnosticListsPerSubMenu = 6;
    using DiagnosticListVector = HamJet::RTE::Collections::FixedSizeVector<DiagnosticsModel::DiagnosticList, MaximumDiagnosticListsPerSubMenu>;
    class DiagnosticSubMenu
    {
    public:
        DiagnosticSubMenu( const char* title,
                           DiagnosticListVector& diagnosticLists ) :
            Title( title ),
            _diagnosticLists( diagnosticLists )
        {
        }

        const DiagnosticListVector& DiagnosticLists() const { return _diagnosticLists; }

        const char* Title;
    private:
        DiagnosticListVector& _diagnosticLists;
    };
}
