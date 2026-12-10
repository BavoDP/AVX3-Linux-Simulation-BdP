/// The ViewModel for the Propulsion Line Mode Screen
///

#pragma once

#include "Types.h"
#include "ViewModel.h"

namespace AVX3
{
    class PropulsionLineViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QList<int> propulsionLineMode READ propulsionLineMode NOTIFY propulsionLineModeChanged )
        Q_PROPERTY( int count READ count NOTIFY countChanged )
        Q_PROPERTY( QList<bool> engineLocal READ engineLocal NOTIFY engineLocalChanged )
        Q_PROPERTY( QList<bool> electricMachineLocal READ electricMachineLocal NOTIFY electricMachineLocalChanged )
        Q_PROPERTY( QList<bool> hybridFault READ hybridFault NOTIFY hybridFaultChanged )
        Q_PROPERTY( QList<int> jetFighterStatus READ jetFighterStatus NOTIFY jetFighterStatusChanged )
        Q_PROPERTY( QList<int> role READ role NOTIFY roleChanged )
        Q_PROPERTY( QList<int> nextMode READ nextMode NOTIFY nextModeChanged )
        Q_PROPERTY( QString message READ message NOTIFY messageChanged )
        Q_PROPERTY( bool showMessage READ showMessage NOTIFY showMessageChanged )
        Q_PROPERTY( bool invertVessel READ invertVessel NOTIFY invertVesselChanged )

    public:
        PropulsionLineViewModel();

        QList<int> propulsionLineMode() { return _propulsionLineMode; }

        int32_t count() { return _count; }

        QList<bool> engineLocal() { return _engineLocal; }

        QList<bool> electricMachineLocal() { return _electricMachineLocal; }

        QList<bool> hybridFault() { return _hybridFault; }

        QList<int> jetFighterStatus() { return _jetFighterStatus; }

        QList<int> role() { return _role; }

        QList<int> nextMode() { return _nextMode; }

        QString message() { return _message; }

        bool showMessage() { return _showMessage; }

        bool invertVessel() { return _invertVessel; }

    signals:

        void countChanged();

        void propulsionLineModeChanged();

        void engineLocalChanged();

        void electricMachineLocalChanged();

        void hybridFaultChanged();

        void jetFighterStatusChanged();

        void roleChanged();

        void messageChanged();

        void showMessageChanged();

        void invertVesselChanged();

        void nextModeChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char* argv[] ) override;

    private:
        void ReevaluateCount();

        static constexpr uint32_t _MaximumPropulsionLines = 6;
        QList<int> _propulsionLineMode;
        QList<bool> _engineLocal;
        QList<bool> _electricMachineLocal;
        QList<bool> _hybridFault;
        QList<int> _jetFighterStatus;
        QList<int> _role;
        QList<int> _nextMode;

        int32_t _count;
        QString _message;
        bool _showMessage;
        bool _invertVessel;
    };

}
