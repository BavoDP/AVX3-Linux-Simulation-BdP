/// A View Model for a screen that contains a "Confirmation" style interface:
/// These screens have a title, display some text, and have a single button to confirm the action and advance to the next step.
///
/// However, currently only the ClearElectricalSystemFaultsConfirmationScreen uses this ViewModel, and this ViewModel only contains a title.
/// It is the intention that this is here to be expanded and re-used if and when necessary, which is why this is not just a "TitleViewModel".
///

#pragma once

#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

namespace AVX3
{
    class ConfirmationViewModel : public ViewModel
    {
    public:
        ConfirmationViewModel( const char* name );

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the text in the Title attribute
        /// Note this will copy the value string into a local buffer, up to MaximumTitleTextLength
        ///
        bool SetTitleText( const char* pvalue );

        /// Set the text in the Title attribute
        /// Note this will format the value string into a local buffer, up to MaximumTitleTextLength
        ///
        bool FormatTitleText( const char* pformat, ... );

        // These Lengths need to be changed if the GUI does.
        // (45 + '\0').
        static const uint32_t MaximumTitleTextLength = 46;

    protected:
        GUIAttribute<const char*> _titleText;
        char _titleTextBuffer[MaximumTitleTextLength]{};
    };
}