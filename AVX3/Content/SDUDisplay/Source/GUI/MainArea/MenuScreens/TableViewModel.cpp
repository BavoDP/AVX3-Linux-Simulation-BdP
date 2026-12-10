/// Class that models the view of a Table.
///

#include "TableViewModel.h"

using namespace AVX3;

TableViewModel::TableViewModel( const char* pname ) :
    CollectionViewModel( pname ),
    _row0( pname, "row_0_text_", "" ),
    _row1( pname, "row_1_text_", "" )
{}

void TableViewModel::Refresh()
{
    CollectionViewModel::Refresh();
    _row0.NotifyChanged();
    _row1.NotifyChanged();
}

bool TableViewModel::SetText( uint8_t rowIndex, uint8_t columnIndex, const char* pvalue )
{
    if ( columnIndex >= _MaximumColumnCount )
    {
        return false;
    }
    // PENDING: Extend or fully genericise. For now only two rows supported.
    switch ( rowIndex )
    {
    case 0:
        HamJet::RTE::Utilities::StringHelper::Format( _row0Buffer[columnIndex], _MaximumTextLength, "%s", pvalue );
        return _row0.SetValue( columnIndex, _row0Buffer[columnIndex] );
    case 1:
        HamJet::RTE::Utilities::StringHelper::Format( _row1Buffer[columnIndex], _MaximumTextLength, "%s", pvalue );
        return _row1.SetValue( columnIndex, _row1Buffer[columnIndex] );
    default:
        return false;
    }
}
