
#include "SelectionListViewModel.h"

using namespace AVX3;

const char* SelectionListViewModel::_viewmodelName = "selection_list";

SelectionListViewModel::SelectionListViewModel() :
    ListViewModel( _viewmodelName, Mode::FullControl, 0, false ),
    _statusText( _viewmodelName, "statusText", 0 ),
    _pulseStatus( _viewmodelName, "pulseStatus", false ),
    _showStatus( _viewmodelName, "showStatus", true ),
    _itemEnabled( _viewmodelName, "enabled_", false )
{ }

void SelectionListViewModel::SetStatusText( const char* pstatusText )
{
    _statusText.SetValue( ( pstatusText != nullptr ) ? pstatusText : "" );
}

void SelectionListViewModel::SetPulseStatus( bool pulse )
{
    _pulseStatus.SetValue( pulse );
}

void SelectionListViewModel::SetShowStatus( bool show )
{
    _showStatus.SetValue( show );
}

void SelectionListViewModel::Refresh()
{
    ListViewModel::Refresh();

    _statusText.NotifyChanged();
    _pulseStatus.NotifyChanged();
    _showStatus.NotifyChanged();
    _itemEnabled.NotifyChanged();
}

void SelectionListViewModel::SetItemEnabled( uint32_t index, bool enabled )
{
    _itemEnabled.SetValue( index, enabled );
}
