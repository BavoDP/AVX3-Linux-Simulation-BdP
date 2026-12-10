/// The ViewModel for the Softkey Area.
///

#pragma once

#include "ViewModel.h"
#include "SoftkeyViewModel.h"

#include <QObject>

namespace AVX3
{
    class SoftkeyAreaViewModel : public ViewModel
    {
    Q_OBJECT
    Q_PROPERTY( QList<QObject*> softkey READ softkey CONSTANT )

    public:
        SoftkeyAreaViewModel();

        QList<QObject*> softkey() { return _softkeyList; }

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char* argv[] ) override;

    private:
        // Must be kept up to date with SDUDisplay/.../SoftkeyViewModel.h
        static const uint32_t _SoftkeyCount = 5;

        SoftkeyViewModel _softkey[_SoftkeyCount];

        QList<QObject*> _softkeyList;

    };
}
