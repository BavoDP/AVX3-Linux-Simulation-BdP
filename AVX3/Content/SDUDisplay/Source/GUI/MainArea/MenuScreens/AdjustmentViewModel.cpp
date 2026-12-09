/// Class that models the View of an Adjustment.
///
/// @file   AdjustmentViewModel.cpp
/// @date   07/11/2018
///

// Includes
#include "AdjustmentViewModel.h"

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

using namespace AVX3;
using namespace AVX3::SettingsModel;

AdjustmentViewModel::AdjustmentViewModel() :
    _type( "adjustment", "type", static_cast<uint32_t>( AdjustmentViewType::Unknown ) ),
    _title( "adjustment", "title", "" ),
    _value( "adjustment", "value", _ErrorValue ),
    _text("adjustment", "text", "" ),
    _plusText( "adjustment", "plus", "" ),
    _minusText( "adjustment", "minus", "" )
{}

void AdjustmentViewModel::Refresh()
{
    _type.NotifyChanged();
    _title.NotifyChanged();
    _value.NotifyChanged();
    _text.NotifyChanged();
    _plusText.NotifyChanged();
    _minusText.NotifyChanged();
}

bool AdjustmentViewModel::SetType( AdjustmentViewType value )
{
    return _type.SetValue( static_cast<uint32_t>( value ) );
}

bool AdjustmentViewModel::SetTitle( const char* value )
{
    return _title.SetValue( value );
}

bool AdjustmentViewModel::SetValue( int8_t value )
{
    return _value.SetValue( value );
}

bool AdjustmentViewModel::SetText( const char* value )
{
    return _text.SetValue( value );
}
bool AdjustmentViewModel::SetArrowText( const char* plus, const char* minus )
{
    bool plusChanged = _plusText.SetValue( plus );
    bool minusChanged = _minusText.SetValue( minus );
    return ( plusChanged || minusChanged );
}
