/// The ViewModel for the Not Participating screen.
///

#pragma once

#include "ViewModel.h"

namespace AVX3
{
    class NotParticipatingViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QString splashScreenImagePath READ splashScreenImagePath NOTIFY splashScreenImagePathChanged )

    public:
        NotParticipatingViewModel( QString splashScreenImagePath );

        QString splashScreenImagePath() { return _splashScreenImagePath; }

    signals:
        void splashScreenImagePathChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        QString _splashScreenImagePath;
    };
}
