/// The ViewModel for the Enter Setup Warning
///

#pragma once

#include "Types.h"
#include "ViewModel.h"

namespace AVX3
{
    class EnterSetupWarningViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( bool initialising READ initialising NOTIFY initialisingChanged )
        Q_PROPERTY( bool available READ available NOTIFY availableChanged )

    public:
        EnterSetupWarningViewModel();

        bool initialising() { return _initialising; }

        bool available() { return _available; }

    signals:
        void initialisingChanged();
        void availableChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t, char *[] ) override;

    private:
        int32_t _initialising;
        int32_t _available;
    };
}
