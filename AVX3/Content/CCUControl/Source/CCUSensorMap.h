/// A helper class for mapping from JetSensorInput to its corresponding
/// configuration pins.
///
///


#pragma once

// Includes
#include "CCUControlParameters.h"
#include "AVX3Types/Types.h"
#include "Generated/HWMap.h"

#include "HamRTime/Collections/StaticMap.h"


// Types
namespace AVX3
{
    class CCUSensorMap
    {
    public:
        struct ConfigurationPins
        {
            HamJet::Drivers::HWMap::OutputPin Power12VSelect;
            HamJet::Drivers::HWMap::OutputPin EnablePullUp;
            HamJet::Drivers::HWMap::OutputPin EnablePullDown;
        };

        using CCUSensorStaticMap = HamJet::RTE::Collections::StaticMap< HamJet::Types::AVX3Types::JetSensorInput, ConfigurationPins>;

        /// Get the pins. Return false if not found.
        ///
        static bool GetConfigurationPins( HamJet::Types::AVX3Types::JetSensorInput input, ConfigurationPins& pins )
        {
            if ( CCUSensorStaticMap::ContainsKey( _Map, _MapCount, input ) )
            {
                pins = *CCUSensorStaticMap::Find( _Map, _MapCount, input );
                return true;
            }

            return false;
        }

    private:
        static constexpr CCUSensorStaticMap _Map[] =
        {
            { HamJet::Types::AVX3Types::JetSensorInput::FILT_A,
              { HamJet::Drivers::HWMap::OutputPin::OutputSNS_PWR_12V_A,
                HamJet::Drivers::HWMap::OutputPin::OutputSNS_PULLUP_A,
                HamJet::Drivers::HWMap::OutputPin::OutputSNS_PULLDOWN_A } },
            { HamJet::Types::AVX3Types::JetSensorInput::FILT_B,
              { HamJet::Drivers::HWMap::OutputPin::OutputSNS_PWR_12V_B,
                HamJet::Drivers::HWMap::OutputPin::OutputSNS_PULLUP_B,
                HamJet::Drivers::HWMap::OutputPin::OutputSNS_PULLDOWN_B } },
            { HamJet::Types::AVX3Types::JetSensorInput::FILT_C,
              { HamJet::Drivers::HWMap::OutputPin::OutputSNS_PWR_12V_C,
                HamJet::Drivers::HWMap::OutputPin::OutputSNS_PULLUP_C,
                HamJet::Drivers::HWMap::OutputPin::OutputSNS_PULLDOWN_C } },
            { HamJet::Types::AVX3Types::JetSensorInput::FILT_D,
              { HamJet::Drivers::HWMap::OutputPin::OutputSNS_PWR_12V_D,
                HamJet::Drivers::HWMap::OutputPin::OutputSNS_PULLUP_D,
                HamJet::Drivers::HWMap::OutputPin::OutputSNS_PULLDOWN_D } },
        };

        static constexpr uint32_t _MapCount = NUM_ELEMS( _Map );

    };
}