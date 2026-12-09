/// The ViewModel for the ThreeAxisControlSet Screen
///

#pragma once

#include "ViewModel.h"
#include "Protocol.h"
#include <QObject>

namespace AVX3
{
    class ThreeAxisControlSetViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int surge READ surge NOTIFY surgeChanged )
        Q_PROPERTY( int sway READ sway NOTIFY swayChanged )
        Q_PROPERTY( int yaw READ yaw NOTIFY yawChanged )
    public:
        ThreeAxisControlSetViewModel();

        int surge() { return _surge; }

        int sway() { return _sway; }

        int yaw() { return _yaw; }

    signals:
        void surgeChanged();

        void swayChanged();

        void yawChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        int _surge;
        int _sway;
        int _yaw;

    };
}
