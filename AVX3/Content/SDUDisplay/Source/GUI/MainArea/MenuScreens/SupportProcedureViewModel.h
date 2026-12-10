/// Class that models the view of the progress and result of a Support Procedure.
/// Intended to be re-used for both System Recovery and Unit Replacement.
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

// Defines

// Types

namespace AVX3 {

    class SupportProcedureViewModel : public ViewModel
    {
    public:
        /// PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
        /// Must match the corresponding enum in the SDUQTGUI's Types.h
        enum class SupportProcedureState
        {
            Starting = 0,
            InProgress = 1,
            Succeeded = 2,
            Failed = 3,
            SucceededWithErrors = 4
        };

        /// Construct a SupportOperationViewModel
        ///
        explicit SupportProcedureViewModel( const char* pname );

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the state of the Support Operation
        ///
        bool SetState( SupportProcedureState value );

        /// Set the progress of the System Recovery
        /// Valid range 0-100 (inclusive)
        ///
        bool SetProgress( uint32_t percent );

    private:
        // The attributes of this ViewModel
        GUIAttribute<uint32_t> _state;
        GUIAttribute<uint32_t> _progress;
    };
}
