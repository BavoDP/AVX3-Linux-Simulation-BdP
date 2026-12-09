/// The ViewModel for the Main Window
/// Not to be confused with the MainAreaViewModel
///

#pragma once

#include "ViewModel.h"

namespace AVX3
{
    class MainViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( bool frameless READ frameless CONSTANT )
        Q_PROPERTY( bool enableFPSCounter READ enableFPSCounter CONSTANT )
        Q_PROPERTY( bool inSupportExternalProgramming READ inSupportExternalProgramming NOTIFY inSupportExternalProgrammingChanged )
        Q_PROPERTY( bool inNightVisionColour READ inNightVisionColour NOTIFY inNightVisionColourChanged )
    public:
        MainViewModel( bool frameless, bool enableFPSCounter );

        bool frameless() { return _Frameless; }
        bool enableFPSCounter() { return _EnableFPSCounter; };

        bool inSupportExternalProgramming() { return ( _externalProgrammingIsInProgress == 0 ? false : true ); }
        bool inNightVisionColour() { return _inNightVisionColour; }

    signals:
        void inSupportExternalProgrammingChanged();
        void inNightVisionColourChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char* argv[] ) override;

    private:
        const bool _Frameless;
        const bool _EnableFPSCounter;
        int32_t _externalProgrammingIsInProgress;
        bool _inNightVisionColour;
    };

}

