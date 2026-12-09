/// The ViewModel for displaying the state and progress of Support Procedures
///

#pragma once

#include "Types.h"
#include "ViewModel.h"

namespace AVX3
{
    class SupportProcedureViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::SupportProcedureState state READ state NOTIFY stateChanged )
        Q_PROPERTY( int progress READ progress NOTIFY progressChanged )

    public:
        SupportProcedureViewModel( const char* pname );

        SDUGUITypes::SupportProcedureState state() { return _state; }

        int progress() { return _progress; }

    signals:
        void stateChanged();

        void progressChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t, char *[] ) override;

    private:
        SDUGUITypes::SupportProcedureState _state;
        int32_t _progress;
    };
}

