/// An implementation of a control input axis from an external source
///

#pragma once

// Includes
#include "Axis.h"
#include "HJTypes/Types.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJDataUtilities/Convert.h"


// Types
namespace AVX3
{
class ExternalAxis : public Axis
{
public:
    /// Create an Externally-driven Axis, with a specified timeout (in ms).
    /// If the External Source doesn't update the Axis within the Timeout, the Axis will revert to the Default Value.
    /// If an "IsConnected()" function is supplied, and the Axis times-out the Axis is set by:
    ///     - IsConnnected() => SignalBipolar::Error
    ///     - !IsConnnected() => Default Value
    ///
    explicit ExternalAxis( HamJet::Types::HJTypes::SignalBipolar movedLimit, uint32_t timeout,
                           HamJet::Types::HJTypes::SignalBipolar defaultValue = HamJet::Types::HJTypes::SignalBipolar::Error,
                           bool ( *isConnected )() = nullptr ) :
        _Timeout( timeout ),
        _timer(),
        _isConnected( isConnected ),
        _DefaultValue( defaultValue ),
        _MovedLimit( movedLimit )
    {
        // Kick-off our first expiry check - Axis Value initializes to 'NotFitted'
        Set( Value );
    }

    /// Updates the Value of the axis based on the last reading of the hardware
    /// Handles errors and used to expire External Axes
    ///
    void Update() override;

    /// Sets the axis to a specific value (from the external source)
    /// @see Axis::Set
    void Set( HamJet::Types::HJTypes::SignalBipolar value ) override;

    /// ALL other overridable functions just use the default implementation
    /// @see Axis::Read
    /// @see Axis::AcknowledgeChanged

private:
    // Signal value at the end-stop (102% according to SID)
    static constexpr auto _SignalAtEndstop = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 102 );
    // Signal value at the warning threshold (115% according to #7214)
    static constexpr auto _SignalAtWarningThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 115 );

    const uint32_t _Timeout;
    HamJet::RTE::Timing::ExpiryTimer _timer;
    // Function to call when the external source is lost to determine if the Default is used or an 'Error' value
    bool( *_isConnected )();
    // Value to default to when the external source is lost IF _isConnected() returns false or is not supplied
    const HamJet::Types::HJTypes::SignalBipolar _DefaultValue;
    // Minimum amount the received value must change to count as moved
    const HamJet::Types::HJTypes::SignalBipolar _MovedLimit;

};

}
// namespace AVX3


// Global data

// Macros

// Functions
