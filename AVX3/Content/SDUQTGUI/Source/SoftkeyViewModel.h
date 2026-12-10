/// The ViewModel for a single Softkey.
///

#pragma once

#include "IPCServer.h"
#include <QObject>
#include "Types.h"

namespace AVX3
{
    class SoftkeyViewModel : public QObject
    {
        Q_OBJECT
        Q_PROPERTY( QList<int> softkeyStates READ softkeyStates NOTIFY softkeyStateChanged )
        Q_PROPERTY( int activeLabelCount READ activeLabelCount NOTIFY activeLabelCountChanged )
        Q_PROPERTY( bool highlighted READ highlighted NOTIFY highlightedChanged )
        Q_PROPERTY( SDUGUITypes::ShaftBrakeStatus shaftBrakeStatus READ shaftBrakeStatus NOTIFY shaftBrakeStatusChanged )
    public:
        // Must be kept up to date with SDUDisplay/.../SoftkeyViewModel.h
        static constexpr int MaximumSoftkeyLabels = 4;

        SoftkeyViewModel();

        /// Set the state of the Softkey to display a different icon
        /// Will have no effect and return IPCResult::BadInteger if the state is invalid,
        /// otherwise will return IPCResult::OK,
        ///
        HamJet::Protocols::GUIProtocol::IPCResult SetState( int labelIndex, SDUGUITypes::SoftkeyState displayState );

        HamJet::Protocols::GUIProtocol::IPCResult SetHighlighted( bool highlighted );

        HamJet::Protocols::GUIProtocol::IPCResult SetShaftBrakeStatus( SDUGUITypes::ShaftBrakeStatus shaftBreakeStatus );

        QList<int> softkeyStates() const { return _softKeyStates; }

        SDUGUITypes::ShaftBrakeStatus shaftBrakeStatus() const { return _shaftBrakeStatus; }

        int activeLabelCount() const;

        bool highlighted() const { return _highlighted; }

    signals:
        void softkeyStateChanged();
        void activeLabelCountChanged();
        void highlightedChanged();
        void shaftBrakeStatusChanged();

    private:
        bool StateIsValid( SDUGUITypes::SoftkeyState state );

        QList<int> _softKeyStates;
        SDUGUITypes::ShaftBrakeStatus _shaftBrakeStatus;
        bool _highlighted;

    };
}
