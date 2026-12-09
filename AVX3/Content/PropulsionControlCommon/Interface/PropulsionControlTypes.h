/// Wrappers for HamJet Types to leverage the type system to ensure correct usage
/// in the context of propulsion control.
/// PENDING - Could these be an extension of the Types code-gen, e.g.
/// <wrapper name="Engine RPM", type="RPM"/>
///
#pragma once

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    template<typename T>
    struct PropulsionControlType
    {
        using BaseType = T;
        static constexpr BaseType NotFitted = BaseType::NotFitted;
        static constexpr BaseType Unknown = BaseType::Unknown;
        static constexpr BaseType Error = BaseType::Error;

        constexpr PropulsionControlType() : Value{} {}
        constexpr explicit PropulsionControlType( BaseType value ) : Value( value ) {}
        BaseType Value;

        // Due to the template in BaseTypes, the presence of the IsValid and IsInRange member functions means all PropulsionControlTypes
        // will work with the standard HamJet::Types::IsInRange/IsValid free functions.
        constexpr bool IsInRange() const { return HamJet::Types::IsInRange( Value ); }
        constexpr bool IsValid() const { return HamJet::Types::IsValid( Value ); }
    };

    // Throttle signal output to the engine (or other mover) expressed as a percentage
    // of the output signal range (e.g 0 to 5 V or 4 to 20 mA)
    struct PhysicalThrottle : public PropulsionControlType<HamJet::Types::HJTypes::PercentageUnipolar>
    {
        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;
    };

    inline bool operator>( const PhysicalThrottle& lhs, const PhysicalThrottle& rhs ) { return lhs.Value > rhs.Value; }
    inline bool operator<( const PhysicalThrottle& lhs, const PhysicalThrottle& rhs ) { return lhs.Value < rhs.Value; }
    inline bool operator>=( const PhysicalThrottle& lhs, const PhysicalThrottle& rhs ) { return lhs.Value >= rhs.Value; }
    inline bool operator<=( const PhysicalThrottle& lhs, const PhysicalThrottle& rhs ) { return lhs.Value <= rhs.Value; }
    inline PhysicalThrottle operator+( const PhysicalThrottle& lhs, const PhysicalThrottle& rhs ) { return PhysicalThrottle{ (PhysicalThrottle::BaseType)( lhs.Value + rhs.Value ) }; }

    // Throttle expressed as a percentage of the nominal RPM range (IdleRPM to MaximumRPM)
    struct LinearThrottle : public PropulsionControlType<HamJet::Types::HJTypes::PercentageUnipolar>
    {
        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;
    };

    inline bool operator==( const LinearThrottle& lhs, const LinearThrottle& rhs ) { return lhs.Value == rhs.Value; }

    inline bool operator>( const LinearThrottle& lhs, const LinearThrottle& rhs ) { return lhs.Value > rhs.Value; }
    inline bool operator<( const LinearThrottle& lhs, const LinearThrottle& rhs ) { return lhs.Value < rhs.Value; }
    inline bool operator>=( const LinearThrottle& lhs, const LinearThrottle& rhs ) { return lhs.Value >= rhs.Value; }
    inline bool operator<=( const LinearThrottle& lhs, const LinearThrottle& rhs ) { return lhs.Value <= rhs.Value; }
    inline LinearThrottle operator+( const LinearThrottle& lhs, const LinearThrottle& rhs ) { return LinearThrottle{ (LinearThrottle::BaseType)( lhs.Value + rhs.Value ) }; }

    // Throttle expressed as a percentage of the nominal Diesel-Only RPM range (IdleRPM to Maximum Diesel Only RPM)
    struct LinearDieselOnlyThrottle : public PropulsionControlType<HamJet::Types::HJTypes::PercentageUnipolar>
    {
        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;
    };

    inline bool operator==( const LinearDieselOnlyThrottle& lhs, const LinearDieselOnlyThrottle& rhs ) { return lhs.Value == rhs.Value; }

    inline bool operator>( const LinearDieselOnlyThrottle& lhs, const LinearDieselOnlyThrottle& rhs ) { return lhs.Value > rhs.Value; }
    inline bool operator<( const LinearDieselOnlyThrottle& lhs, const LinearDieselOnlyThrottle& rhs ) { return lhs.Value < rhs.Value; }
    inline bool operator>=( const LinearDieselOnlyThrottle& lhs, const LinearDieselOnlyThrottle& rhs ) { return lhs.Value >= rhs.Value; }
    inline bool operator<=( const LinearDieselOnlyThrottle& lhs, const LinearDieselOnlyThrottle& rhs ) { return lhs.Value <= rhs.Value; }
    inline LinearDieselOnlyThrottle operator+( const LinearDieselOnlyThrottle& lhs, const LinearDieselOnlyThrottle& rhs )
    {
        return LinearDieselOnlyThrottle{ (LinearDieselOnlyThrottle::BaseType)( lhs.Value + rhs.Value ) };
    }

    struct JetShaftRPM : public PropulsionControlType<HamJet::Types::HJTypes::RPM>
    {
        static constexpr JetShaftRPM FromConstant( double rpm )
        {
            return JetShaftRPM{ BaseType::FromConstant( rpm ) };
        }

        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;

        void ApplyLimit( JetShaftRPM limit )
        {
            if ( HamJet::Types::IsInRange( Value ) &&
                 HamJet::Types::IsInRange( limit.Value ) )
            {
                Value = HamJet::RTE::Math::Min( Value, limit.Value );
            }
        }
    };

    inline bool operator==( const JetShaftRPM& lhs, const JetShaftRPM& rhs ) { return lhs.Value == rhs.Value; }

    inline bool operator>( const JetShaftRPM& lhs, const JetShaftRPM& rhs ) { return lhs.Value > rhs.Value; }
    inline bool operator<( const JetShaftRPM& lhs, const JetShaftRPM& rhs ) { return lhs.Value < rhs.Value; }
    inline bool operator>=( const JetShaftRPM& lhs, const JetShaftRPM& rhs ) { return lhs.Value >= rhs.Value; }
    inline bool operator<=( const JetShaftRPM& lhs, const JetShaftRPM& rhs ) { return lhs.Value <= rhs.Value; }

    inline JetShaftRPM operator+( const JetShaftRPM& lhs, const JetShaftRPM& rhs ) { return JetShaftRPM{ (HamJet::Types::HJTypes::RPM)(lhs.Value + rhs.Value) }; }
    inline JetShaftRPM operator-( const JetShaftRPM& lhs, const JetShaftRPM& rhs ) { return JetShaftRPM{ (HamJet::Types::HJTypes::RPM)(lhs.Value - rhs.Value) }; }

    struct JetShaftRPMBipolar : public PropulsionControlType<HamJet::Types::HJTypes::RPMBipolar>
    {
        static constexpr JetShaftRPMBipolar FromConstant( double rpm )
        {
            return JetShaftRPMBipolar{ BaseType::FromConstant( rpm ) };
        }

        constexpr explicit JetShaftRPMBipolar( HamJet::Types::HJTypes::RPMBipolar value ) : Value( value ) {}
        BaseType Value;

        /// Convert to a JetShaftRPM by taking the absolute value (i.e., ignoring the direction)
        ///
        JetShaftRPM AbsoluteValue() const
        {
            return JetShaftRPM{ HamJet::Data::Utilities::Convert::Abs<typename JetShaftRPM::BaseType>( Value ) };
        }
    };

    inline bool operator==( const JetShaftRPMBipolar& lhs, const JetShaftRPMBipolar& rhs ) { return lhs.Value == rhs.Value; }

    struct EngineRPM : public PropulsionControlType<HamJet::Types::HJTypes::RPM>
    {
        static constexpr EngineRPM FromConstant( double rpm )
        {
            return EngineRPM{ BaseType::FromConstant( rpm ) };
        }

        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;
    };

    inline bool operator==( const EngineRPM& lhs, const EngineRPM& rhs ) { return lhs.Value == rhs.Value; }

    struct EngineRPMBipolar : public PropulsionControlType<HamJet::Types::HJTypes::RPMBipolar>
    {
        static constexpr EngineRPMBipolar FromConstant( double rpm )
        {
            return EngineRPMBipolar{ BaseType::FromConstant( rpm ) };
        }

        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;
    };

    inline bool operator==( const EngineRPMBipolar& lhs, const EngineRPMBipolar& rhs ) { return lhs.Value == rhs.Value; }

    /// An RPM at the gearbox main input shaft
    struct InputShaftRPM : public PropulsionControlType<HamJet::Types::HJTypes::RPM>
    {
        static constexpr InputShaftRPM FromConstant( double rpm )
        {
            return InputShaftRPM{ BaseType::FromConstant( rpm ) };
        }

        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;

        /// Engine RPMs can always be used as Input Shaft RPMs, so we provide a constructor
        /// that will allow implicit conversion
        ///
        constexpr InputShaftRPM( EngineRPM engineRPM ) : PropulsionControlType( engineRPM.Value ) {}
    };

    inline bool operator==( const InputShaftRPM& lhs, const InputShaftRPM& rhs ) { return lhs.Value == rhs.Value; }

    /// An RPM at the gearbox main input shaft
    struct InputShaftRPMBipolar : PropulsionControlType<HamJet::Types::HJTypes::RPMBipolar>
    {
        static constexpr InputShaftRPMBipolar FromConstant( double rpm )
        {
            return InputShaftRPMBipolar{ BaseType::FromConstant( rpm ) };
        }

        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;

        /// Engine RPMs can always be used as Input Shaft RPMs, so we provide a constructor
        /// that will allow implicit conversion
        ///
        constexpr InputShaftRPMBipolar( EngineRPMBipolar engineRPM ) : PropulsionControlType( engineRPM.Value ) {}
    };

    inline bool operator==( const InputShaftRPMBipolar& lhs, const InputShaftRPMBipolar& rhs ) { return lhs.Value == rhs.Value; }

    struct AuxiliaryShaftRPM : public PropulsionControlType<HamJet::Types::HJTypes::RPM>
    {
        static constexpr AuxiliaryShaftRPM FromConstant( double rpm )
        {
            return AuxiliaryShaftRPM{ BaseType::FromConstant( rpm ) };
        }

        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;
    };

    inline bool operator==( const AuxiliaryShaftRPM& lhs, const AuxiliaryShaftRPM& rhs ) { return lhs.Value == rhs.Value; }

    struct AuxiliaryShaftRPMBipolar : public PropulsionControlType<HamJet::Types::HJTypes::RPMBipolar>
    {
        static constexpr AuxiliaryShaftRPMBipolar FromConstant( double rpm )
        {
            return AuxiliaryShaftRPMBipolar{ BaseType::FromConstant( rpm ) };
        }
        // Inherit constructors:
        using PropulsionControlType<BaseType>::PropulsionControlType;
    };

    inline bool operator==( const AuxiliaryShaftRPMBipolar& lhs, const AuxiliaryShaftRPMBipolar& rhs ) { return lhs.Value == rhs.Value; }
}

namespace HamJet::Types
{
    inline bool IsInRange( const AVX3::EngineRPM& value ) { return HamJet::Types::IsInRange( value.Value ); }
    inline bool IsInRange( const AVX3::EngineRPMBipolar& value ) { return HamJet::Types::IsInRange( value.Value ); }
    inline bool IsInRange( const AVX3::InputShaftRPM& value ) { return HamJet::Types::IsInRange( value.Value ); }
    inline bool IsInRange( const AVX3::InputShaftRPMBipolar& value ) { return HamJet::Types::IsInRange( value.Value ); }
    inline bool IsInRange( const AVX3::AuxiliaryShaftRPM& value ) { return HamJet::Types::IsInRange( value.Value ); }
    inline bool IsInRange( const AVX3::AuxiliaryShaftRPMBipolar& value ) { return HamJet::Types::IsInRange( value.Value ); }

    inline bool IsValid( const AVX3::EngineRPM& value ) { return HamJet::Types::IsValid( value.Value ); }
    inline bool IsValid( const AVX3::EngineRPMBipolar& value ) { return HamJet::Types::IsValid( value.Value ); }
    inline bool IsValid( const AVX3::InputShaftRPM& value ) { return HamJet::Types::IsValid( value.Value ); }
    inline bool IsValid( const AVX3::InputShaftRPMBipolar& value ) { return HamJet::Types::IsValid( value.Value ); }
    inline bool IsValid( const AVX3::AuxiliaryShaftRPM& value ) { return HamJet::Types::IsValid( value.Value ); }
    inline bool IsValid( const AVX3::AuxiliaryShaftRPMBipolar& value ) { return HamJet::Types::IsValid( value.Value ); }
}
