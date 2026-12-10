/// The Standard Control Set Screen View Model is made up of several overlapping ViewModels
///

#pragma once

#include "ViewModel.h"
#include "StandardControlSetViewModel.h"
#include "StandardControlSetAlignmentViewModel.h"

namespace AVX3
{
    class StandardControlSetScreenViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QObject* inControl READ inControl CONSTANT )
        Q_PROPERTY( QObject* alignment READ alignment CONSTANT )
        Q_PROPERTY( QObject* input READ input CONSTANT )
        Q_PROPERTY( QObject* target READ target CONSTANT )
        Q_PROPERTY( SDUGUITypes::LeverType leverType READ leverType NOTIFY leverTypeChanged )
        Q_PROPERTY( SDUGUITypes::MixedLeverOrientation mixedLeverOrientation READ mixedLeverOrientation NOTIFY mixedLeverOrientationChanged )
        Q_PROPERTY( int swapReverseThrottle READ swapReverseThrottle NOTIFY swapReverseThrottleChanged )

    public:
        StandardControlSetScreenViewModel();

        QObject* inControl() { return &_inControl; }

        QObject* alignment() { return &_alignment; }

        QObject* input() { return &_input; }

        QObject* target() { return &_target; }

        int swapReverseThrottle() { return _swapReverseThrottle; }

        SDUGUITypes::LeverType leverType() { return _leverType; }
        SDUGUITypes::MixedLeverOrientation mixedLeverOrientation() { return _mixedLeverOrientation; }

    signals:
        void leverTypeChanged();
        void mixedLeverOrientationChanged();

        void swapReverseThrottleChanged();

    public slots:
        void reevaluateLeverType();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        // The Standard Control Set Screen contains several overlapping ViewModels:
        StandardControlSetViewModel _inControl;
        StandardControlSetAlignmentViewModel _alignment;
        StandardControlSetViewModel _input;
        StandardControlSetViewModel _target;
        // And a derived property that must be updated manually from the combination of their properties:
        SDUGUITypes::LeverType _leverType;
        SDUGUITypes::MixedLeverOrientation _mixedLeverOrientation;
        // And a property of its very own
        int32_t _swapReverseThrottle;
    };
}
