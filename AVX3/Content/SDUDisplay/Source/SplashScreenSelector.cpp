/// Splash Screen Selector.
/// Selects what needs to shown as Splash Screen on the next power cycle.
///

#include "SplashScreenSelector.h"
#include "HamRTime/Utilities/StringHelper.h"


using namespace AVX3;
using namespace HamJet::RTE::Utilities;


namespace
{
// NOTE: These MUST be kept aligned with the defaults in:
//  - Linux: "avx3_extras/overlay/etc/init.d/rcS"
//  - SDUQTGUI: "Main.cpp"
const char* const pStandardAVXScreenName = "HJBackGround";
const char* const pAVXexpressScreenName = "HJBackGroundExpress";
const char* const pEHXScreenName = "HJBackGroundEHX";
const char* const pStandardColoursPath = "Images/";
const char* const pNVISColoursPath = "Images/NVIS/";
}

// This is deliberately blank until we fill it in during Init()
char SplashScreenSelector::_pathToSplashScreenImage[_PathBufferSize] = { "\0" };
ChangeDetector<SplashScreenSelector::SplashScreenID> SplashScreenSelector::_currentScreenID( SplashScreenSelector::SplashScreenID::AVXApp );


void SplashScreenSelector::SelectScreen( bool isExpress, bool isEHX )
{
    bool changed = false;
    SplashScreenID newValue = static_cast<SplashScreenID>( ( _currentScreenID & SplashScreenID::IsNVIS ) |
                                                           ( isExpress ? SplashScreenID::IsExpress : 0 ) |
                                                           ( isEHX ? SplashScreenID::IsEHX : 0 ) );
    _currentScreenID.DetectChange( changed, newValue );
    if ( changed )
    {
        // This will be used to update any current Non-Participating Screens...
        StringHelper::Format( _pathToSplashScreenImage, _PathBufferSize, "%s%s", ScreenPath(), ScreenName() );
        // Save it ready for next time...
        SaveToFile();
    }
}

void SplashScreenSelector::SelectColours( bool useNVISColours )
{
    bool changed = false;
    SplashScreenID newValue = static_cast<SplashScreenID>( ( _currentScreenID & (SplashScreenID::IsExpress | SplashScreenID::IsEHX) ) |
                                                           ( useNVISColours ? SplashScreenID::IsNVIS : 0 ) );
    _currentScreenID.DetectChange( changed, newValue );
    if ( changed )
    {
        // This will be used to update any current Non-Participating Screens...
        StringHelper::Format( _pathToSplashScreenImage, _PathBufferSize, "%s%s", ScreenPath(), ScreenName() );
        // Save it ready for next time...
        SaveToFile();
    }
}

const char* SplashScreenSelector::ScreenName( SplashScreenID id )
{
    if ( ( id & SplashScreenID::IsEHX ) != 0 )
    {
        // While EHX on AVXexpress is planned, it's not quite decided whether this
        // will be marketed as "EHX", "EHXexpress" or something else.
        // For now, there is only one screen for EHX, regardless of how it is achieved.
        return pEHXScreenName;
    }
    if ( (id & SplashScreenID::IsExpress) != 0 )
    {
        return pAVXexpressScreenName;
    }
    return pStandardAVXScreenName;
}

const char* SplashScreenSelector::ScreenPath( SplashScreenID id )
{
    if ( (id & SplashScreenID::IsNVIS) != 0 )
    {
        return pNVISColoursPath;
    }
    // MUST be bog-standard Colours...
    return pStandardColoursPath;
}
