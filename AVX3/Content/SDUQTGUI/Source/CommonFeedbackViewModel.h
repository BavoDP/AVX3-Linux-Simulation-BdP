/// View model for common feedback items
///

#pragma once


#include "ViewModel.h"
#include "Types.h"

namespace AVX3
{
    class CommonFeedbackViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int pLineCount READ pLineCount NOTIFY pLineCountChanged )
        Q_PROPERTY( bool showRPM READ showRPM NOTIFY showRPMChanged )
        Q_PROPERTY( bool showPowerMode READ showPowerMode NOTIFY showPowerModeChanged )
        Q_PROPERTY( QList<int> shaftSpeedRPMs READ shaftSpeedRPMs NOTIFY shaftSpeedRPMsChanged )
        Q_PROPERTY( QList<bool> zeroThrustElectricStopIsActive READ zeroThrustElectricStopIsActive NOTIFY zeroThrustElectricStopIsActiveChanged )
        Q_PROPERTY( QList<int> pLinePowerMode  READ pLinePowerMode NOTIFY pLinePowerModeChanged )
        Q_PROPERTY( QList<bool> powerLimitIsActive READ powerLimitIsActive NOTIFY powerLimitIsActiveChanged )
    public:
        CommonFeedbackViewModel();

        int pLineCount() { return _pLineCount; }
        bool showRPM() { return _showRPM; }
        bool showPowerMode() { return _showPowerMode; }
        QList<int> shaftSpeedRPMs() { return _shaftSpeedRPMs; }
        QList<bool> zeroThrustElectricStopIsActive() { return _ztesIsActive; }
        QList<int> pLinePowerMode() { return _pLinePowerMode; }
        QList<bool> powerLimitIsActive() { return _powerLimitIsActive; }

    signals:
        void pLineCountChanged();
        void showRPMChanged();
        void shaftSpeedRPMsChanged();
        void zeroThrustElectricStopIsActiveChanged();
        void pLinePowerModeChanged();
        void showPowerModeChanged();
        void powerLimitIsActiveChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        //PENDING: Can display shaft speed RPM up to 4-jets.
        static constexpr uint32_t MaximumDisplayedShaftSpeedRPM = 4;

        QList<int> _pLinePowerMode;
        int32_t _pLineCount;
        bool _showRPM;
        bool _showPowerMode;
        QList<bool> _ztesIsActive;
        QList<int> _shaftSpeedRPMs;
        QList<bool> _powerLimitIsActive;
    };
}
