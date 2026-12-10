/// The ViewModel for an editable setting.
///

#pragma once

#include "Types.h"
#include "ViewModel.h"

namespace AVX3
{
    class SettingViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::SettingState state READ state NOTIFY stateChanged )
        Q_PROPERTY( int selection READ selection NOTIFY selectionChanged )

    public:
        SettingViewModel( const char* pname );

        SDUGUITypes::SettingState state() { return _state; }

        int selection() { return _selection; }

    signals:
        void stateChanged();

        void selectionChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate(int32_t argc, char* argv[]) override;

    private:
        SDUGUITypes::SettingState _state;
        int32_t _selection;

    };
}
