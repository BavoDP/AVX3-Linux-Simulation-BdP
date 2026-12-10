/// The ViewModel for the current Lamp Test
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include <QString>

namespace AVX3
{
    class LampTestViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int lampTestTime READ lampTestTime NOTIFY lampTestTimeChanged )
        Q_PROPERTY( bool lampTestInProgress READ lampTestInProgress NOTIFY lampTestInProgressChanged )
        Q_PROPERTY( bool lampTestIsAvailable READ lampTestIsAvailable NOTIFY lampTestIsAvailableChanged )

    public:
        LampTestViewModel();

        int32_t lampTestTime() { return _lampTestTime; }

        bool lampTestInProgress() { return _lampTestInProgress; }

        bool lampTestIsAvailable() { return _lampTestIsAvailable; }

    signals:
        void lampTestTimeChanged();
        void lampTestInProgressChanged();
        void lampTestIsAvailableChanged();

    protected:
        /// @see ViewModel::Populate
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        int32_t _lampTestTime;
        bool _lampTestInProgress;
        bool _lampTestIsAvailable;
    };

}
