/// The ViewModel for Jet Setup screen
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include <QString>

namespace AVX3
{
    class JetSetupViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::JetSetupStageState state READ state NOTIFY stateChanged )
        Q_PROPERTY( qreal positionFeedback0 READ positionFeedback0 NOTIFY positionFeedback0Changed )
        Q_PROPERTY( qreal positionFeedback1 READ positionFeedback1 NOTIFY positionFeedback1Changed )
        Q_PROPERTY( QString midPoint READ midPoint NOTIFY midPointChanged )
        Q_PROPERTY( SDUGUITypes::JetSetupResult result READ result NOTIFY resultChanged )
        Q_PROPERTY( QString resultReason READ resultReason NOTIFY resultReasonChanged )

    public:
        JetSetupViewModel();

        SDUGUITypes::JetSetupStageState state() { return _state; }

        qreal positionFeedback0() { return _positionFeedback0; }

        qreal positionFeedback1() { return _positionFeedback1; }

        QString midPoint() { return _midPoint; }

        SDUGUITypes::JetSetupResult result() { return _result; }

        QString resultReason();


    signals:
        void stateChanged();

        void positionFeedback0Changed();

        void positionFeedback1Changed();

        void midPointChanged();

        void resultChanged();

        void resultReasonChanged();

    protected:
        /// @see ViewModel::Populate
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        SDUGUITypes::JetSetupStageState _state;
        qreal _positionFeedback0;
        qreal _positionFeedback1;
        QString _midPoint;
        SDUGUITypes::JetSetupResult _result;
        QString _resultReason;
    };

}
