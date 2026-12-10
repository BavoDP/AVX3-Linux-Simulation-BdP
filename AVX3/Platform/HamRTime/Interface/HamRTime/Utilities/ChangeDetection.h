/// A template for detecting changes in value
///
/// These change detectors set a changed flag when a change is detected and store the value for use for
/// the next comparison. Be aware that the initial value used (which will be used until the first 'change')
/// will be the default construction value of the templated type. A parameterized constructor is provided
/// on each change detector to override this behaviour.
///
/// A `ChangeDetectorWithTolerance` is provided to check when a value has moved more than a tolerance value away from the last 'changed' value.
/// An optional "in-range" checker can be provided to detect out-of-range for HamJet Types.
/// NOTE that the last value is only updated on a change - so a slow creep away from a point will eventually result in a 'change'.
///
///
/// These templates support the following design pattern:
/// In class declaration:
/// HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::HJTypes::GearboxState> _gearboxStateChangeDetector;
/// HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::SignalBipolar, 200> _steeringChangeDetector;
/// HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::SignalBipolar, 200> _reverseChangeDetector;
/// HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::RPM, 10> _shaftSpeedChangeDetector;
///
/// In class method:
/// bool changed = false;
/// _gearboxStateChangeDetector.DetectChange(changed, _indicationFeedbackMessage.Gearbox);
/// _steeringChangeDetector.DetectChange(changed, _indicationFeedbackMessage.Steering);
/// _reverseChangeDetector.DetectChange(changed, _indicationFeedbackMessage.Reverse);
/// _shaftSpeedChangeDetector.DetectChange(changed, _indicationFeedbackMessage.ShaftSpeed);
///
/// _indicationFeedbackSender.Send( &_indicationFeedbackMessage, changed );
///
///
/// There a multi-parameter versions of ChangeDetector that allow simpler usage:
/// static HamJet::RTE::Utilities::ChangeDetector4<HamJet::Types::AVX3Types::LeadershipState, uint8_t, uint8_t, bool> _leadershipStatusChangeDetector;
///
/// bool changed = false;
/// _leadershipStatusChangeDetector.DetectChange( changed,
///     message.LeadershipState, message.TrustingMemberCount, message.FaultCount, message.IsOperational );
///
/// _leadershipStatusSender.Send( &message, changed);
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Math/Arithmetic.h"

// Defines

// Types

namespace HamJet::RTE::Utilities
{

    // Simple change-detecting function to add more brevity in code, that also updates "value" with "newValue" if different.
    // VERY useful when assigning to fields in a static instance of a PG.
    // DetectChange() only ever sets changed to true - it never clears it. This is to enable several calls to made in a row.
    //
    // Example Usage:
    //
    //  static AVX3Protocol::ExampleMessage myMessage;
    //  static RateLimitedSender sender;
    //
    //  ....
    //
    //  bool somethingChanged = false;
    //  DetectChange( somethingChanged, myMessage.SomeField, GetValueForSomeField() );
    //  DetectChange( somethingChanged, myMessage.AnotherField, GetValueForAnotherField() );
    //  DetectChange( somethingChanged, myMessage.BoolField, true );
    //  ....
    //  sender.SendAsRequired( &myMessage, false, somethingChanged )
    //
    //
    template<typename T>
    void DetectChange( bool& changed, T& value, T newValue )
    {
        if ( value != newValue )
        {
            changed = true;
            value = newValue;
        }
    }

    // Simple change-detecting function to add more brevity in code.
    // VERY useful when assigning to fields in a static instance of a PG.
    // DetectChange() only ever sets changed to true - it never clears it. This is to enable several calls to made in a row.
    // If 'changed' is already true on entry, the new value will be blindly accepted so that the most up-to-date value
    // is what is always sent.
    //
    // Example Usage:
    //
    //  DetectChange( somethingChanged, myMessage.SignalField, GetSignal(), Signal::FromConstant( 1 ), IsInRange );
    //
    template<typename T>
    void DetectChange( bool& changed, T& value, T newValue, T tolerance, bool ( *pinRangeChecker )( T ) = nullptr )
    {
        if ( changed )
        {
            // We're already in a "changed" state - just blindly accept the new value as that is what is going to be sent regardless...
            value = newValue;
        }
        else if ( ( pinRangeChecker == nullptr ) || ( ( *pinRangeChecker )( value ) && ( *pinRangeChecker )( newValue ) ) )
        {
            // Both values are In range - perform a moved-by-tolerance check
            if ( !HamJet::RTE::Math::EqualsExclusive( newValue, value, tolerance ) )
            {
                changed = true;
                value = newValue;
            }
        }
        else
        {
            // One of the values is a 'special' - just perform a straight up equality check
            DetectChange<T>( changed, value, newValue );
        }
    }


    template<typename T1>
    class ChangeDetector
    {
    public:
        // Default Constructor will use an initial value given by T1's default constructor
        ChangeDetector() {}

        explicit ChangeDetector( T1 initialValue )
        {
            _lastValue = initialValue;
        }

        // User defined conversion operator. Note that this is OK as there is no tolerance
        // so there is no ambiguity between the last value used with DetectChange,
        // and the last value that actually changed.
        operator T1() const
        {
            return _lastValue;
        }

        /// DetectChange() only ever sets changed to true - it never clears it.
        /// This is to enable several change detectors to be called in a row.
        void DetectChange( bool& changed, T1 newValue )
        {
            HamJet::RTE::Utilities::DetectChange<T1>( changed, _lastValue, newValue );
        }

    private:
        T1 _lastValue = {};
    };

    template<typename T1>
    class ChangeOrFirstSetDetector
    {
    public:
        // Default Constructor will use an initial value given by T1's default constructor
        ChangeOrFirstSetDetector() :
            _hasBeenSet( false )
        {}

        explicit ChangeOrFirstSetDetector( T1 initialValue ) :
            _lastValue( initialValue ),
            _hasBeenSet( false )
        {}

        // User defined conversion operator. Note that this is OK as there is no tolerance
        // so there is no ambiguity between the last value used with DetectChange,
        // and the last value that actually changed.
        operator T1() const
        {
            return _lastValue;
        }

        /// DetectChange() only ever sets changed to true - it never clears it.
        /// This is to enable several change detectors to be called in a row.
        void DetectChange( bool& changed, T1 newValue )
        {
            if ( (newValue != _lastValue) || !_hasBeenSet )
            {
                changed = true;
                _hasBeenSet = true;
                _lastValue = newValue;
            }
            // else - No change and not the first set...
        }

    private:
        T1 _lastValue = {};
        bool _hasBeenSet;
    };

    template<typename T1, typename T2>
    class ChangeDetector2
    {
    public:
        // Default Constructor will use an initial value given by T's default constructors
        ChangeDetector2() {}

        ChangeDetector2( T1 initialValue1, T2 initialValue2 )
        {
            _lastValue1 = initialValue1;
            _lastValue2 = initialValue2;
        }

        /// DetectChange() only ever sets changed to true - it never clears it
        /// This is to enable several change detectors to be called in a row
        void DetectChange( bool& changed, T1 newValue1, T2 newValue2 )
        {
            HamJet::RTE::Utilities::DetectChange<T1>( changed, _lastValue1, newValue1 );
            HamJet::RTE::Utilities::DetectChange<T2>( changed, _lastValue2, newValue2 );
        }

    private:
        T1 _lastValue1 = {};
        T2 _lastValue2 = {};
    };

    template<typename T1, typename T2, typename T3>
    class ChangeDetector3
    {
    public:
        // Default Constructor will use an initial value given by T's default constructors
        ChangeDetector3() {}

        ChangeDetector3( T1 initialValue1, T2 initialValue2, T3 initialValue3 )
        {
            _lastValue1 = initialValue1;
            _lastValue2 = initialValue2;
            _lastValue3 = initialValue3;
        }

        /// DetectChange() only ever sets changed to true - it never clears it
        /// This is to enable several change detectors to be called in a row
        void DetectChange( bool& changed, T1 newValue1, T2 newValue2, T3 newValue3 )
        {
            HamJet::RTE::Utilities::DetectChange<T1>( changed, _lastValue1, newValue1 );
            HamJet::RTE::Utilities::DetectChange<T2>( changed, _lastValue2, newValue2 );
            HamJet::RTE::Utilities::DetectChange<T3>( changed, _lastValue3, newValue3 );
        }

    private:
        T1 _lastValue1 = {};
        T2 _lastValue2 = {};
        T3 _lastValue3 = {};
    };

    template<typename T1, typename T2, typename T3, typename T4>
    class ChangeDetector4
    {
    public:
        // Default Constructor will use an initial value given by T's default constructors
        ChangeDetector4() {}

        ChangeDetector4( T1 initialValue1, T2 initialValue2, T3 initialValue3, T4 initialValue4 )
        {
            _lastValue1 = initialValue1;
            _lastValue2 = initialValue2;
            _lastValue3 = initialValue3;
            _lastValue4 = initialValue4;
        }

        /// DetectChange() only ever sets changed to true - it never clears it
        /// This is to enable several change detectors to be called in a row
        void DetectChange( bool& changed, T1 newValue1, T2 newValue2, T3 newValue3, T4 newValue4 )
        {
            HamJet::RTE::Utilities::DetectChange<T1>( changed, _lastValue1, newValue1 );
            HamJet::RTE::Utilities::DetectChange<T2>( changed, _lastValue2, newValue2 );
            HamJet::RTE::Utilities::DetectChange<T3>( changed, _lastValue3, newValue3 );
            HamJet::RTE::Utilities::DetectChange<T4>( changed, _lastValue4, newValue4 );
        }

    private:
        T1 _lastValue1 = {};
        T2 _lastValue2 = {};
        T3 _lastValue3 = {};
        T4 _lastValue4 = {};
    };

    template<typename T1, typename T2, typename T3, typename T4, typename T5>
    class ChangeDetector5
    {
    public:
        // Default Constructor will use an initial value given by T's default constructors
        ChangeDetector5() {}

        ChangeDetector5( T1 initialValue1, T2 initialValue2, T3 initialValue3, T4 initialValue4, T5 initialValue5 )
        {
            _lastValue1 = initialValue1;
            _lastValue2 = initialValue2;
            _lastValue3 = initialValue3;
            _lastValue4 = initialValue4;
            _lastValue5 = initialValue5;
        }

        /// DetectChange() only ever sets changed to true - it never clears it
        /// This is to enable several change detectors to be called in a row
        void DetectChange( bool& changed, T1 newValue1, T2 newValue2, T3 newValue3, T4 newValue4, T5 newValue5 )
        {
            HamJet::RTE::Utilities::DetectChange<T1>( changed, _lastValue1, newValue1 );
            HamJet::RTE::Utilities::DetectChange<T2>( changed, _lastValue2, newValue2 );
            HamJet::RTE::Utilities::DetectChange<T3>( changed, _lastValue3, newValue3 );
            HamJet::RTE::Utilities::DetectChange<T4>( changed, _lastValue4, newValue4 );
            HamJet::RTE::Utilities::DetectChange<T5>( changed, _lastValue5, newValue5 );
        }

    private:
        T1 _lastValue1 = {};
        T2 _lastValue2 = {};
        T3 _lastValue3 = {};
        T4 _lastValue4 = {};
        T5 _lastValue5 = {};
    };

    class FalseToTrueChangeDetector
    {
    public:
        // Default Constructor will use an initial value of false
        FalseToTrueChangeDetector() {}

        explicit FalseToTrueChangeDetector( bool initialValue )
        {
            _lastValue = initialValue;
        }

        /// DetectChange() only ever sets changed to true - it never clears it
        /// This is to enable several change detectors to be called in a row
        void DetectChange( bool& changed, bool newValue )
        {
            if ( newValue && !_lastValue )
            {
                changed = true;
            }
            _lastValue = newValue;
        }

    private:
        bool _lastValue = false;
    };

    class FalseToTrueChangeDetector3
    {
    public:
        // Default Constructor will use an initial value given by T's default constructors
        FalseToTrueChangeDetector3() {}

        FalseToTrueChangeDetector3( bool initialValue1, bool initialValue2, bool initialValue3 )
        {
            _lastValue1 = initialValue1;
            _lastValue2 = initialValue2;
            _lastValue3 = initialValue3;
        }

        /// DetectChange() only ever sets changed to true - it never clears it
        /// This is to enable several change detectors to be called in a row
        void DetectChange( bool& changed, bool newValue1, bool newValue2, bool newValue3 )
        {
            if ( newValue1 && !_lastValue1 )
            {
                changed = true;
            }
            _lastValue1 = newValue1;

            if ( newValue2 && !_lastValue2 )
            {
                changed = true;
            }
            _lastValue2 = newValue2;

            if ( newValue3 && !_lastValue3 )
            {
                changed = true;
            }
            _lastValue3 = newValue3;
        }

    private:
        bool _lastValue1 = false;
        bool _lastValue2 = false;
        bool _lastValue3 = false;
    };

    class FalseToTrueChangeDetector4
    {
    public:
        // Default Constructor will use an initial value given by T's default constructors
        FalseToTrueChangeDetector4() {}

        FalseToTrueChangeDetector4( bool initialValue1, bool initialValue2, bool initialValue3, bool initialValue4 )
        {
            _lastValue1 = initialValue1;
            _lastValue2 = initialValue2;
            _lastValue3 = initialValue3;
            _lastValue4 = initialValue4;
        }

        /// DetectChange() only ever sets changed to true - it never clears it
        /// This is to enable several change detectors to be called in a row
        void DetectChange( bool& changed, bool newValue1, bool newValue2, bool newValue3, bool newValue4 )
        {
            if ( newValue1 && !_lastValue1 )
            {
                changed = true;
            }
            _lastValue1 = newValue1;

            if ( newValue2 && !_lastValue2 )
            {
                changed = true;
            }
            _lastValue2 = newValue2;

            if ( newValue3 && !_lastValue3 )
            {
                changed = true;
            }
            _lastValue3 = newValue3;

            if ( newValue4 && !_lastValue4 )
            {
                changed = true;
            }
            _lastValue4 = newValue4;
        }

    private:
        bool _lastValue1 = false;
        bool _lastValue2 = false;
        bool _lastValue3 = false;
        bool _lastValue4 = false;
    };

    /// ChangeDetectorWithTolerance - checks when a value has moved more than a tolerance value away from the last 'changed' value.
    /// An optional "in-range" checker can be provided to detect out-of-range for HamJet Types.
    /// NOTE that the last value is only updated on a change - so a slow creep away from a point will eventually result in a 'change'.
    ///
    template<typename T>
    class ChangeDetectorWithTolerance
    {
    public:
        ChangeDetectorWithTolerance() = delete;

        ChangeDetectorWithTolerance( T initialValue, T tolerance, bool ( *pinRangeChecker )( T ) = nullptr ) :
            _Tolerance( tolerance ),
            _lastValue( initialValue ),
            _pinRangeChecker( pinRangeChecker )
        { }

        // No user defined conversion operator... we've proven we can't have nice things...
        // A conversion operator that returns the last value that counted as a change will
        // mask changes below the threshold, creating a dangerous interaction with the common use case
        // where a value is sent on tick or on change. If this were to be used, then stale values would
        // be repeatedly sent on tick even though more up to date (but below the change threshold)
        // values are available. Just because a change is not significant enough to send immediately,
        // it doesn't mean that it's OK to ignore it on the next tick.
        // On the other hand, a conversion operator that returns the last value, change or not, would be
        // wasteful as the caller should already have the actual value.

        /// DetectChange() only ever sets changed to true - it never clears it
        /// This is to enable several change detectors to be called in a row
        void DetectChange( bool& changed, T newValue )
        {
            if ( (_pinRangeChecker == nullptr) || ( (*_pinRangeChecker)(_lastValue) && (*_pinRangeChecker)(newValue) ) )
            {
                // Both values are In range - perform a moved-by-tolerance check
                if ( !HamJet::RTE::Math::EqualsExclusive( newValue, _lastValue, _Tolerance ) )
                {
                    changed = true;
                    _lastValue = newValue;
                }
            }
            else
            {
                // One of the values is a 'special' - just perform a straight up equality check
                HamJet::RTE::Utilities::DetectChange<T>( changed, _lastValue, newValue );
            }
        }

        /// This Change Detector only updates its internal value on a *change* - so we need a method to force an update when
        /// we need to update to a different value that is within the tolerance from the current value.
        /// For example, this can be used to update to the last value that was sent on the wire even if it is only slightly
        /// different to what's in the Detector.
        ///
        void ForceUpdate( T newValue )
        {
            _lastValue = newValue;
        }

    private:
        const T _Tolerance;
        T _lastValue;
        bool ( *_pinRangeChecker )( T );

    };

}
// namespace HamJet::RTE::Utilities
