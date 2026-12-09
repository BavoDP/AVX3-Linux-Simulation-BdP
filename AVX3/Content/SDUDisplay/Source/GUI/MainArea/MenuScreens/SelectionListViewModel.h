
#pragma once

#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "SettingsModel.h"
#include "ListViewModel.h"

namespace AVX3
{

class SelectionListViewModel : public ListViewModel<SettingsModel::SelectionList::MaximumListItems>
{
public:
    SelectionListViewModel();

    // The lifetime of the status text pointer given must persist for the duration for which it is set.
    // May be safely set to nullptr to clear the status text.
    void SetStatusText( const char* pstatusText );

    void SetPulseStatus( bool pulse );

    void SetShowStatus( bool show );

    void Refresh() override;

    void SetItemEnabled( uint32_t index, bool enabled );

    // This number was selected arbitrarily and can be bumped if required.
    static constexpr uint32_t MaximumListItems = 10;

private:
    static const char* _viewmodelName;

    GUIAttribute<const char*> _statusText;
    GUIAttribute<bool> _pulseStatus;
    GUIAttribute<bool> _showStatus;
    GUIAttributeList<bool, MaximumListItems> _itemEnabled;
};

}
