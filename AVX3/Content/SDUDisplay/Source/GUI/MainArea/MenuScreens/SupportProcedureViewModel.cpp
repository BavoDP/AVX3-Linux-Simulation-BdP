/// Class that models the view of the progress and result of a Support Procedure.
/// Intended to be re-used for both System Recovery and Unit Replacement.
///

// Includes
#include "SupportProcedureViewModel.h"

// Defines & Macros
using namespace AVX3;

// Class Implementation

SupportProcedureViewModel::SupportProcedureViewModel( const char* pname ) :
    _state( pname, "state", static_cast<uint32_t>( SupportProcedureState::Starting ) ),
    _progress( pname, "progress", 0 )
{}

void SupportProcedureViewModel::Refresh()
{
    // Notify progress first to avoid glitches when changing state
    _progress.NotifyChanged();
    _state.NotifyChanged();
}

bool SupportProcedureViewModel::SetState( SupportProcedureState value )
{
    return _state.SetValue( static_cast<uint32_t>( value ) );
}

bool SupportProcedureViewModel::SetProgress( uint32_t value )
{
    return _progress.SetValue( value );
}