#pragma once

#include <type_traits>
#include "HJDataUtilities/BaseTypes.h"
#include "XCTypes/Types.h"

namespace AVX3
{
    /// A Threshold Based Monitor generates XCTypes "Monitored" values,
    /// which is a pattern of structs with a Value and a MonitoredStatus field.
    /// Alarm and Warning Statuses are set based on the value exceeding the given thresholds.
    /// If the value is within all applicable thresholds, it will be marked as OK.
    /// Out Of Range values are always marked as OK.
    template<typename MonitoredT>
    struct ThresholdBasedMonitor
    {
        using ValueT = decltype( MonitoredT::Value );
        using StatusT = HamJet::Types::XCTypes::MonitoredStatus;
        static_assert( std::is_same_v<StatusT, decltype( MonitoredT::Status )> );

        /// Default constructor contains no thresholds, so will always be OK.
        ///
        constexpr ThresholdBasedMonitor() = default;

        /// Thresholds in nominal order from High to Low values, which assumes that the Alarm thresholds are at a more
        /// extreme set of values than Warning thresholds.
        /// If High/Low thresholds are inverted, this will be automatically rectified.
        /// If Alarm thresholds are tighter than Warning thresholds, the Warning thresholds will never be applied.
        /// A value exactly equal to a threshold does not count as exceeding that threshold.
        /// Thresholds may be ignored by setting them to Not Fitted (or other OOR value).
        ///
        constexpr ThresholdBasedMonitor( ValueT alarmHighThreshold, ValueT warnHighThreshold,
                                         ValueT warnLowThreshold, ValueT alarmLowThreshold )
        {
            if ( HamJet::Types::IsInRange( alarmHighThreshold ) &&
                 HamJet::Types::IsInRange( alarmLowThreshold ) &&
                 ( alarmLowThreshold > alarmHighThreshold ) )
            {
                // Inverted
                _alarmHighThreshold = alarmLowThreshold;
                _alarmLowThreshold = alarmHighThreshold;
            }
            else
            {
                // Correctly specified, or one or both OOR, either way not inverted
                _alarmHighThreshold = alarmHighThreshold;
                _alarmLowThreshold = alarmLowThreshold;
            }

            if ( HamJet::Types::IsInRange( warnHighThreshold ) &&
                 HamJet::Types::IsInRange( warnLowThreshold ) &&
                 ( warnLowThreshold > warnHighThreshold ) )
            {
                // Inverted
                _warnHighThreshold = warnLowThreshold;
                _warnLowThreshold = warnHighThreshold;
            }
            else
            {
                // Correctly specified, or one or both OOR, either way not inverted
                _warnHighThreshold = warnHighThreshold;
                _warnLowThreshold = warnLowThreshold;
            }
        }

        /// Check the given value and package it, along with the Status, into the result.
        ///
        MonitoredT Check( ValueT value ) const
        {
            StatusT status = StatusT::OK;
            if ( HamJet::Types::IsInRange( value ) )
            {
                if ( IsOutsideThresholds( value, _alarmHighThreshold, _alarmLowThreshold ) )
                {
                    status = StatusT::Alarm;
                }
                else if ( IsOutsideThresholds( value, _warnHighThreshold, _warnLowThreshold ) )
                {
                    status = StatusT::Warning;
                }
                else
                {
                    // Leave as OK
                }
            }

            return { value, status };
        }

        /// For convenience, convert a Discretionary (of any type) to the correct type for this Monitor
        /// before applying thresholds. Packages the converted value along with the Status into the result.
        ///
        template<typename DiscretionaryT>
        MonitoredT ConvertAndCheck( DiscretionaryT discretionary ) const
        {
            return Check( discretionary.template ValueAs<ValueT>() );
        }

    private:
        ValueT _alarmHighThreshold = ValueT::NotFitted;
        ValueT _warnHighThreshold = ValueT::NotFitted;
        ValueT _warnLowThreshold = ValueT::NotFitted;
        ValueT _alarmLowThreshold = ValueT::NotFitted;

        static bool IsOutsideThresholds( ValueT value, ValueT high, ValueT low )
        {
            // Value is guaranteed to be InRange here, and if both high and low are InRange,
            // high is guaranteed to be greater than or equal to low.
            return ( HamJet::Types::IsInRange( high ) && ( value > high ) ) ||
                   ( HamJet::Types::IsInRange( low ) && ( value < low ) );
        }
    };
}
