/// Splash Screen Selector.
/// Selects what needs to shown as Splash Screen on the next power cycle.
///

#pragma once

// Includes
#include "HamRTime/Utilities/ChangeDetection.h"


namespace AVX3
{

    class SplashScreenSelector
    {
    public:
        // NOTE that this is deliberately UNSCOPED so we can do bit-level manipulation without a lot of casts...
        enum SplashScreenID : uint8_t
        {
            AVXApp = 0,
            AVXAppNVIS = 1,
            AVXexpressApp = 2,
            AVXexpressAppNVIS = 3,
            EHXApp = 4,
            EHXAppNVIS = 5,
            EHXexpressApp = 6,
            EHXexpressAppNVIS = 7,

            IsNVIS = 0x1,
            IsExpress = 0x2,
            IsEHX = 0x4,
        };


        static void Init();

        // PENDING:-EHX: EHX NOT SUPPORTED YET!!! We're waiting for *Full* EHX...
        // And EHXexpress will be even further off - but we allow for it in the interface.
        static void SelectScreen( bool isExpress, bool isEHX );
        static void SelectColours( bool useNVISColours );

        static SplashScreenID CurrentScreenID() { return _currentScreenID; }
        // This interface may look a little odd - but there is meaning behind the madness...
        // The convolution is so that the LinuxSplashScreenSelector can take a copy of the Current Screen ID in a separate thread and
        // still use the same functions for getting the right Path and Image Name.
        // Every other use case should use ScreenName/Path().
        static const char* ScreenName( SplashScreenID id );
        static const char* ScreenPath( SplashScreenID id );
        static const char* ScreenName() { return ScreenName( CurrentScreenID() ); }
        static const char* ScreenPath() { return ScreenPath( CurrentScreenID() ); }

        static const char* PathToSplashScreenImage() { return _pathToSplashScreenImage; }

    private:
        SplashScreenSelector() = delete;

        static constexpr bool _Trace = true;

        static void SaveToFile();

        static HamJet::RTE::Utilities::ChangeDetector<SplashScreenID> _currentScreenID;

        // Longest path is currently "Images/NVIS/HJBackGroundExpress\0" - which is 32 bytes
        //                           0    5    0    5    0    5    0 2
        static constexpr uint32_t _PathBufferSize = 48;
        static char _pathToSplashScreenImage[_PathBufferSize];

    };

}
// namespace AVX3
