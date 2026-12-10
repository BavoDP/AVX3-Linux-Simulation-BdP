/// The ViewModel for a Backup Control Feedback Screen
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include <QString>

namespace AVX3
{
    class RemoteBackupControlFeedbackViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int inControl READ inControl NOTIFY inControlChanged )
        Q_PROPERTY( int steeringInOpenLoop READ steeringInOpenLoop NOTIFY steeringInOpenLoopChanged )
        Q_PROPERTY( int reverseInOpenLoop READ reverseInOpenLoop NOTIFY reverseInOpenLoopChanged )
        Q_PROPERTY( int steeringPort READ steeringPort NOTIFY steeringPortChanged )
        Q_PROPERTY( int steeringCentre READ steeringCentre NOTIFY steeringCentreChanged )
        Q_PROPERTY( int steeringStbd READ steeringStbd NOTIFY steeringStbdChanged )
        Q_PROPERTY( SDUGUITypes::ReverseThrustControlOption reverseThrustControlOption READ reverseThrustControlOption NOTIFY reverseThrustControlOptionChanged )
        Q_PROPERTY( SDUGUITypes::IncDec reverseIncDecFeedback READ reverseIncDecFeedback NOTIFY reverseIncDecFeedbackChanged )
        Q_PROPERTY( SDUGUITypes::IncDec steeringIncDecFeedback READ steeringIncDecFeedback NOTIFY steeringIncDecFeedbackChanged )
        Q_PROPERTY( SDUGUITypes::BackupLocation backupLocation READ backupLocation NOTIFY backupLocationChanged )

    public:
        RemoteBackupControlFeedbackViewModel( );

        int inControl() { return _inControl; }

        int steeringInOpenLoop() { return _steeringInOpenLoop; }

        int reverseInOpenLoop() { return _reverseInOpenLoop; }

        int steeringPort() { return _steeringPort; }

        int steeringCentre() { return _steeringCentre; }

        int steeringStbd() { return _steeringStbd; }

        SDUGUITypes::ReverseThrustControlOption reverseThrustControlOption() { return _reverseThrustControlOption; }

        SDUGUITypes::IncDec reverseIncDecFeedback() { return _reverseIncDecFeedback; }

        SDUGUITypes::IncDec steeringIncDecFeedback() { return _steeringIncDecFeedback; }

        SDUGUITypes::BackupLocation backupLocation() { return _backupLocation; }

    signals:

        void steeringChanged();

        void inControlChanged();

        void steeringInOpenLoopChanged();

        void reverseInOpenLoopChanged();

        void steeringPortChanged();

        void steeringCentreChanged();

        void steeringStbdChanged();

        void reverseThrustControlOptionChanged();

        void reverseIncDecFeedbackChanged();

        void steeringIncDecFeedbackChanged();

        void backupLocationChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char* argv[] ) override;

    private:

        int32_t _inControl;
        int32_t _steeringInOpenLoop;
        int32_t _reverseInOpenLoop;
        int32_t _steeringPort;
        int32_t _steeringCentre;
        int32_t _steeringStbd;
        SDUGUITypes::ReverseThrustControlOption _reverseThrustControlOption;
        SDUGUITypes::IncDec _reverseIncDecFeedback;
        SDUGUITypes::IncDec _steeringIncDecFeedback;
        SDUGUITypes::BackupLocation _backupLocation;
    };
}
