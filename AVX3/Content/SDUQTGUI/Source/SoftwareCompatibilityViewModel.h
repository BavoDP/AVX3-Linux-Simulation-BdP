/// The ViewModel for the Software Compatibility screen.
///

#pragma once

#include "IPCServer.h"
#include "ViewModel.h"
#include "Types.h"
#include "TableViewModel.h"

namespace AVX3
{
    class SoftwareCompatibilityViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::SoftwareCompatibilityResult result READ result NOTIFY resultChanged )
        Q_PROPERTY( QObject* table READ table CONSTANT )

    public:
        SoftwareCompatibilityViewModel();

        SDUGUITypes::SoftwareCompatibilityResult result() { return _result; }

        QObject* table() { return &_table; }

    signals:
        void resultChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        SDUGUITypes::SoftwareCompatibilityResult _result;
        TableViewModel _table;
    };
}
