/// The class of View Models for the StandardControlSet Screen
///

#pragma once

#include "ViewModel.h"
#include "Types.h"

namespace AVX3
{
    class StandardControlSetViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int steering READ steering NOTIFY steeringChanged )
        Q_PROPERTY( int reverse0 READ reverse0 NOTIFY reverse0Changed )
        Q_PROPERTY( int reverse1 READ reverse1 NOTIFY reverse1Changed )
        Q_PROPERTY( int throttle0 READ throttle0 NOTIFY throttle0Changed )
        Q_PROPERTY( int throttle1 READ throttle1 NOTIFY throttle1Changed )
        Q_PROPERTY( SDUGUITypes::LeverType leverType READ leverType NOTIFY leverTypeChanged )
        Q_PROPERTY( SDUGUITypes::MixedLeverOrientation mixedLeverOrientation READ mixedLeverOrientation NOTIFY leverOrientationChanged )
        Q_PROPERTY( int combined0 READ combined0 NOTIFY combined0Changed )
        Q_PROPERTY( int combined1 READ combined1 NOTIFY combined1Changed )

    public:
        StandardControlSetViewModel( const char* pname );

        int steering() { return _steering; }

        int reverse0() { return _reverse0; }

        int reverse1() { return _reverse1; }

        int throttle0() { return _throttle0; }

        int throttle1() { return _throttle1; }

        SDUGUITypes::LeverType leverType() { return _leverType; }

        SDUGUITypes::MixedLeverOrientation mixedLeverOrientation() { return _mixedLeverOrientation; }

        int combined0() { return _combined0; }

        int combined1() { return _combined1; }

    signals:
        void steeringChanged();

        void reverse0Changed();

        void reverse1Changed();

        void throttle0Changed();

        void throttle1Changed();

        void leverTypeChanged();

        void leverOrientationChanged();

        void combined0Changed();

        void combined1Changed();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        int _steering;
        int _reverse0;
        int _reverse1;
        int _throttle0;
        int _throttle1;
        SDUGUITypes::LeverType _leverType;
        SDUGUITypes::MixedLeverOrientation _mixedLeverOrientation;
        int _combined0;
        int _combined1;
    };
}
