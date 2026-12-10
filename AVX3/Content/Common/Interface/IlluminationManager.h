/// A static class to manage the Illumination of Adjustable Indicators on behalf of other Lamp classes.
/// Lamps should add their Indicators on Initialisation, and hand over control of Illumination to this class.
/// It is recommended that classes that wish to hand over control in this way take or create an AdjustableIndicator
/// on Initialisation, but then only store it as a pointer to an Indicator if at all possible.
/// This will avoid any clashes between those classes and this one.
///

#pragma once

// Includes
#include "Indicator.h"
#include "HamRTime/Collections/Array.h"
#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"



// Types

namespace AVX3
{
class IlluminationManager
{
public:
    /// Initialise this class
    ///
    static void Init();

    /// Tick this Manager to reassert the current level in the absence of an external driver.
    ///
    /// @attribute Handler(CommandTick, 10)
    ///
    static void Tick();

    /// Handle every attempt to Load a Node Record (successful or otherwise).
    /// Used to expire the Level immediately at start-up if we don't have a valid Node Record (un-configured).
    ///
    /// @attribute Handler(NewNodeRecordLoaded, Function)
    ///
    static void HandleNodeRecordLoaded();

    /// Add a series of Adjustable Indicators to this class. Will set the level automatically.
    /// Will attempt to add the Array 'Capacity', and will skip over any nullptr's.
    ///
    static void AddIndicators( const HamJet::RTE::Collections::Array<AdjustableIndicator*>& indicators );

    /// Add an Adjustable Indicator to this class.
    /// Will set the level automatically, unless setLevel is set to false.
    /// In rare cases (the SDUDisplay backlight) we don't want to mess with the hardware default on startup.
    ///
    static void AddIndicator( AdjustableIndicator& indicator, bool setLevel = true );

    /// Set the Level of all Adjustable Indicators being controlled by this class.
    ///
    static void SetLevel(HamJet::Types::HJTypes::IlluminationLevel level);

    /// Get the Level of all Adjustable Indicators being controlled by this class.
    ///
    static HamJet::Types::HJTypes::IlluminationLevel Level() { return _level; };

private:
    // Private constructor as this is a static class
    IlluminationManager() = delete;

    static constexpr uint8_t _MaxIndicatorCount = 20;

    static HamJet::RTE::Collections::ReferenceVector<AdjustableIndicator, _MaxIndicatorCount> _indicators;

    static const HamJet::Types::HJTypes::IlluminationLevel _DefaultLevel;
    static HamJet::Types::HJTypes::IlluminationLevel _level;
    static HamJet::RTE::Timing::ExpiryTimer _levelExpiry;
    // Standard timeout is after loss of 3 messages - the Area Illumination messages are every second or on change
    static const uint16_t _LevelExpiryTimeout = 3000;
    // Allow some extra time at system start-up before going full noise
    static const uint16_t _LevelStartupGraceTimeout = 5000;

    // Set the Illumination to the default level
    //
    static void SetToDefault() { SetLevel(_DefaultLevel); };

    // Set an individual Indicator to the current level
    //
    static void SetIndicatorLevel( AdjustableIndicator& indicator );

};

}
