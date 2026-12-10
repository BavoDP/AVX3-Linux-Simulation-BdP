/// Mapping for xJU indicators
///

#pragma once

// Includes
#include "IndicatorMappings.h"
#include "PWMIndicator.h"
#include "HamRTime/ErrorNo.h"


// Types

namespace AVX3
{
    class xJUConsoleIndicatorMap
    {
    public:
        static void Init();

        // Mapping accessors (read only)
        static PWMIndicator& InControlIndicator() { return *_pinControlIndicator; }
        static PWMIndicator& LockedIndicator() { return *_plockedIndicator; }
        static PWMIndicator& TakeControlAvailableIndicator() { return *_ptakeControlAvailableIndicator; }

        static PWMIndicator& VirtualAnchorAvailableIndicator() { return *_pvaAvailableIndicator; }
        static PWMIndicator& StationKeepingAvailableIndicator() { return *_pskAvailableIndicator; }
        static PWMIndicator& VirtualAnchorActiveIndicator() { return *_pvaActiveIndicator; }
        static PWMIndicator& StationKeepingActiveIndicator() { return *_pskActiveIndicator; }
        static PWMIndicator& VesselIndicator() { return *_pvesselIndicator; }
        static PWMIndicator& TextIndicator() { return *_ptextIndicator; }

        static PWMIndicator& AlarmIndicator() { return *_palarmIndicator; }

        static ErrorNo Status;

    private:
        // Private constructor as this is a static class
        xJUConsoleIndicatorMap() = delete;
        virtual ~xJUConsoleIndicatorMap() = default;

        static PWMIndicator* _ptakeControlAvailableIndicator;
        static PWMIndicator* _pinControlIndicator;
        static PWMIndicator* _plockedIndicator;

        static PWMIndicator* _pvaAvailableIndicator;
        static PWMIndicator* _pskAvailableIndicator;
        static PWMIndicator* _pvaActiveIndicator;
        static PWMIndicator* _pskActiveIndicator;
        static PWMIndicator* _pvesselIndicator;
        static PWMIndicator* _ptextIndicator;

        static PWMIndicator* _palarmIndicator;

    };

}
