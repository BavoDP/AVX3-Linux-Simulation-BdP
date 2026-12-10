/// This screen shows a list of text items. One item in the list may be highlighted as the "active" selection.
/// The user can navigate to an item in the list and select it as the active item. Individual items in the list can
/// also be disabled. This prevents them from being selected, and causes the cursor to skip over them when navigating
/// up and down.
///
#pragma once

#include "MenuScreen.h"
#include "SettingsModel.h"
#include "SelectionListViewModel.h"

namespace AVX3
{
    class SelectionListScreen : public MenuScreen
    {
    public:
        SelectionListScreen();

        void Configure( SettingsModel::SelectionList& selectionSetting );

        void Refresh() override;
        void EnterFromTop() override;

    private:
        void HandleNavUp() override;
        void HandleNavSelect() override;
        void HandleNavDown() override;

        SelectionListViewModel _selectionViewModel;
        SettingsModel::SelectionList* _pselectionList;
    };
}