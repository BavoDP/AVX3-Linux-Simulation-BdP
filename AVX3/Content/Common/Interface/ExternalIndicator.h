/// An External (proxied) Indicator that simply remembers its state for controlling an external Lamp.
///
/// By definition they are "always enabled". It is the responsibility of the external Lamp to decide
/// whether or not it is too also as well.
///

#pragma once

// Includes
#include "Indicator.h"


namespace AVX3
{
// Types
class ExternalIndicator : public Indicator
{
public:
    /// Create an External (proxied) Indicator
    ///
    ExternalIndicator() :
        // By definition these are "always enabled"
        Indicator( true ),
        _state( false )
    { }

    /// @see Indicator::SetState
    void SetState( bool active ) override
    {
        _state = active;
    }

    bool State()
    {
        return _state;
    }

private:
    bool _state;

};

}
// namespace AVX3
