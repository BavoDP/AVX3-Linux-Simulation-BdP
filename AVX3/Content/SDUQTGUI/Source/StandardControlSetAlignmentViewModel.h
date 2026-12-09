/// A specialisation of the StandardControlSetViewModel
/// It has the same fields but the meanings are Alignment rather than positional values.
/// It also controls the display mode for the overall screen depending on what needs alignment.

#pragma once

#include "Types.h"
#include "ViewModel.h"

namespace AVX3
{
    class StandardControlSetAlignmentViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::AlignmentMode mode READ mode NOTIFY modeChanged )
        Q_PROPERTY( QString text0 READ text0 NOTIFY text0Changed )
        Q_PROPERTY( QString text1 READ text1 NOTIFY text1Changed )
        Q_PROPERTY( SDUGUITypes::Alignment steering READ steering NOTIFY steeringChanged )
        Q_PROPERTY( SDUGUITypes::Alignment reverse0 READ reverse0 NOTIFY reverse0Changed )
        Q_PROPERTY( SDUGUITypes::Alignment reverse1 READ reverse1 NOTIFY reverse1Changed )
        Q_PROPERTY( SDUGUITypes::Alignment throttle0 READ throttle0 NOTIFY throttle0Changed )
        Q_PROPERTY( SDUGUITypes::Alignment throttle1 READ throttle1 NOTIFY throttle1Changed )
        Q_PROPERTY( SDUGUITypes::Alignment combined0 READ combined0 NOTIFY combined0Changed )
        Q_PROPERTY( SDUGUITypes::Alignment combined1 READ combined1 NOTIFY combined1Changed )

    public:
        StandardControlSetAlignmentViewModel();

        SDUGUITypes::AlignmentMode mode() { return _mode; }

        QString text0() { return _text0; }

        QString text1() { return _text1; }

        SDUGUITypes::Alignment steering() { return _steering; }

        SDUGUITypes::Alignment reverse0() { return _reverse0; }

        SDUGUITypes::Alignment reverse1() { return _reverse1; }

        SDUGUITypes::Alignment throttle0() { return _throttle0; }

        SDUGUITypes::Alignment throttle1() { return _throttle1; }

        SDUGUITypes::Alignment combined0() { return _combined0; }

        SDUGUITypes::Alignment combined1() { return _combined1; }

    signals:
        void modeChanged();

        void text0Changed();

        void text1Changed();

        void steeringChanged();

        void reverse0Changed();

        void reverse1Changed();

        void throttle0Changed();

        void throttle1Changed();

        void combined0Changed();

        void combined1Changed();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        SDUGUITypes::AlignmentMode _mode;
        QString _text0;
        QString _text1;
        SDUGUITypes::Alignment _steering;
        SDUGUITypes::Alignment _reverse0;
        SDUGUITypes::Alignment _reverse1;
        SDUGUITypes::Alignment _throttle0;
        SDUGUITypes::Alignment _throttle1;
        SDUGUITypes::Alignment _combined0;
        SDUGUITypes::Alignment _combined1;
    };
}
// namespace AVX3