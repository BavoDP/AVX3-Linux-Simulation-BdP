/// Interface to a generic Filter.
///

#pragma once

#include <stdint.h>

namespace HamJet::RTE::Utilities
{
    class IFilter
    {
    public:
        virtual uint16_t Add( uint16_t sample ) = 0;

        virtual uint16_t Value() const = 0;

        virtual bool IsPrimed() const = 0;

        virtual void Reset() = 0;

    protected:

    private:

    };

}
