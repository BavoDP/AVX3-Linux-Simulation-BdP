/// A View Model for a screen that contains a "Confirmation" style interface:
/// These screens have a title, display some text, and have a single button to confirm the action and advance to the next step.
///
/// However, currently only the ClearElectricalSystemFaultsConfirmationScreen uses this ViewModel, and this ViewModel only contains a title.
/// It is the intention that this is here to be expanded and re-used if and when necessary, which is why this is not just a "TitleViewModel".
///

#include "ConfirmationViewModel.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using HamJet::RTE::Utilities::StringHelper;

ConfirmationViewModel::ConfirmationViewModel( const char* name ) :
    _titleText( name, "title_text", "-" )
{
}

void ConfirmationViewModel::Refresh()
{
    _titleText.NotifyChanged();
}

bool ConfirmationViewModel::SetTitleText( const char* pvalue )
{
    StringHelper::Copy( _titleTextBuffer, MaximumTitleTextLength, pvalue );
    return _titleText.SetValue( _titleTextBuffer );
}

bool ConfirmationViewModel::FormatTitleText( const char* pformat, ... )
{
    va_list args;
    va_start( args, pformat );
    HamJet::RTE::Utilities::StringHelper::VFormat( _titleTextBuffer, MaximumTitleTextLength, pformat, args );
    va_end( args );

    return _titleText.SetValue( _titleTextBuffer );
}

