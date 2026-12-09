#pragma once

#include <stdint.h>
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/BitArithmetic.h"
#include "HamRTime/Math/Binary.h"
#include "HJDataUtilities/Enum.h"
#include "Notification.h"

namespace AVX3
{
    // Note that Electrical System Sub-Codes are EITHER Scope+Instance or Scope+SystemInstance+SubSystemInstance based,
    // and you have to tell from the context which it is (i.e. based on the error).. this saves bits on the bus.
    // In the future it would be nice to wrap all of this up in one class with better code-gen to avoid coding errors.
    struct ElectricalSystemSubCode
    {
    public:
        using KeyBaseT = HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey::BaseT;

        enum class SubCodeVariant
        {
            ScopeAndInstance,
            ScopeAndSystemAndInstance,
        };

        template<SubCodeVariant Variant>
        static constexpr bool IsSystemAndSubSystemBased = ( Variant == SubCodeVariant::ScopeAndSystemAndInstance );

        static constexpr ElectricalSystemSubCode::SubCodeVariant VariantFromComponent( HamJet::Types::HJTypes::ElectricalSystemComponent component )
        {
            switch ( component )
            {
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ACHouseLoadInverter:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::GensetInverter:
                    return ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance;
                default:
                    return ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance;
            }
        }

        ElectricalSystemSubCode() = default;

        explicit constexpr ElectricalSystemSubCode( uint16_t value, SubCodeVariant variant = SubCodeVariant::ScopeAndInstance ) :
            _variant( variant ),
            _key( value )
        {}

        // Create an ElectricalSystemSubCode with ScopeAndInstance variant. This is templatised so that Cyclers, which have a SubCodeVariant field
        // cannot accidentally create a SubCode with an incorrect variant.
        template<SubCodeVariant Variant>
        static ElectricalSystemSubCode CreateSubCode( HamJet::Types::HJTypes::ElectricalSystemScope scope,
                                                      HamJet::Types::HJTypes::InstanceLonger instance = HamJet::Types::HJTypes::InstanceLonger::None )
        {
            static_assert( Variant == SubCodeVariant::ScopeAndInstance );
            return ElectricalSystemSubCode { Variant, scope, instance, {}, {} };
        }

        // Create and ElectricalSystemSubCode with a ScopeAndSystemAndInstance variant. This is templatised so that Cyclers, which have a SubCodeVariant field
        // cannot accidentally create a SubCode with an incorrect variant.
        template<SubCodeVariant Variant>
        static ElectricalSystemSubCode CreateSubCode( HamJet::Types::HJTypes::ElectricalSystemScope scope,
                                                      HamJet::Types::HJTypes::SystemInstance system,
                                                      HamJet::Types::HJTypes::SubSystemInstance subSystem )
        {
            static_assert( Variant == SubCodeVariant::ScopeAndSystemAndInstance );
            return ElectricalSystemSubCode { Variant, scope, {}, system, subSystem };
        }

        // Return the SubCode's Scope field. This can be called regardless of variant.
        HamJet::Types::HJTypes::ElectricalSystemScope Scope() const;

        // Return the SubCode's Instance field. Should only be called on a ScopeAndInstance variant.
        // Will return ::InstanceLonger::None if called with the wrong variant.
        HamJet::Types::HJTypes::InstanceLonger Instance() const;

        // Return the SubCode's SystemInstance field. Should only be called on a ScopeAndSystemAndInstance variant.
        // Will return ::SystemInstance::None if called with the wrong variant.
        HamJet::Types::HJTypes::SystemInstance SystemInstance() const;

        // Return the SubCode's SubSystemInstance field. Should only be called on a ScopeAndSystemAndInstance variant.
        // Will return ::SubSystemInstance::None if called with the wrong variant.
        HamJet::Types::HJTypes::SubSystemInstance SubSystemInstance() const;

        bool operator==( const ElectricalSystemSubCode& other ) const
        {
            return ( _key == other._key );
        }

        HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey Key() const { return _key; }

        SubCodeVariant Variant() const { return _variant; }

        // Convert an Electrical System Error Subcode to a Notification SubCode. The Scope and Instance fields are preserved in the conversion.
        static Notification::SubCodeKeyType ToNotificationSubCode( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey subCode,
                                                                   HamJet::Types::HJTypes::ElectricalSystemComponent component );

        static constexpr HamJet::Types::HJTypes::ElectricalSystemComponent ToNotificationSubCodeResult( HamJet::Types::HJTypes::ElectricalSystemComponent component )
        {
            // ToNotificationSubCode does not transform the component at all:
            return component;
        }

        // Convert an Electrical System Error Subcode to a Notification SubCode. The Scope field is retained, but Instance fields are set to the default value.
        static Notification::SubCodeKeyType ToNotificationSubCodeScopeOnly( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey subCode,
                                                                            HamJet::Types::HJTypes::ElectricalSystemComponent component );
        static constexpr HamJet::Types::HJTypes::ElectricalSystemComponent ToNotificationSubCodeScopeOnlyResult( HamJet::Types::HJTypes::ElectricalSystemComponent component )
        {
            // ToNotificationSubCodeScopeOnly transforms components to Electrical System Scope only:
            switch ( component )
            {
                case HamJet::Types::HJTypes::ElectricalSystemComponent::None:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::Invalid:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricalSystem:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricPropulsionLine:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ShoreChargingSystem:
                    // Already Scope only in effect, as the instance is always defaulted:
                    return component;
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricMachine:
                    // ElectricMachine errors use the same subcode as ElectricPropulsionLine. Though we do not currently
                    // have a cycler for this component.
                case HamJet::Types::HJTypes::ElectricalSystemComponent::PropulsionInverter:
                    // The instance refers to the inverter instance, so if we strip the instance,
                    // we get back to the Electric Propulsion-Line.
                    return HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricPropulsionLine;
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricalSystemInterface:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricalControlSystem:
                    // The Instance here refers to the Interface/Control System instance, the Scope refers back to the Electrical System.
                    // So if we strip the instance, we get back to just the Electrical System.
                    return HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricalSystem;
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ShoreChargingInlet:
                    // The Scope of a Shore Charging Inlet is the parent Shore Charging System:
                    return HamJet::Types::HJTypes::ElectricalSystemComponent::ShoreChargingSystem;
                case HamJet::Types::HJTypes::ElectricalSystemComponent::EnergyStorageSystem:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryStringGroup:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryConverter:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryStringArray:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryString:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::DCHouseLoad:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::DCHouseLoadConverter:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ACHouseLoad:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ACHouseLoadInverter:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::Genset:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::GensetInverter:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryStack:
                default:
                    // For all of the above, the Scope refers to the Electrical System
                    return HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricalSystem;
            }
        }

        // Convert an Electrical System Error Subcode to a Notification SubCode. The Scope and Instance field is retained if present, or the parent Instance is used in the case of System and SubSystem Errors.
        static Notification::SubCodeKeyType ToNotificationSubCodeScopeAndInstance( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey subCode,
                                                                                   HamJet::Types::HJTypes::ElectricalSystemComponent component );
        static constexpr HamJet::Types::HJTypes::ElectricalSystemComponent ToNotificationSubCodeScopeAndInstanceResult( HamJet::Types::HJTypes::ElectricalSystemComponent component )
        {
            switch ( component )
            {
                case HamJet::Types::HJTypes::ElectricalSystemComponent::ACHouseLoadInverter:
                    return HamJet::Types::HJTypes::ElectricalSystemComponent::ACHouseLoad;
                case HamJet::Types::HJTypes::ElectricalSystemComponent::GensetInverter:
                    return HamJet::Types::HJTypes::ElectricalSystemComponent::Genset;
                default:
                    // If the component is already the correct variant, it will be passed through unmodified.
                    // Otherwise, it is an error to try and convert a Scope, System and Subsystem variant that doesn't have an explicit "promotion" implemented.
                    return ( VariantFromComponent( component ) == SubCodeVariant::ScopeAndInstance ) ? component :
                        HamJet::Types::HJTypes::ElectricalSystemComponent::Invalid;
            }
        }

        // Convert an Electrical System Error Subcode to a Notification SubCode, referring to a Battery String Group.
        // The Scope is always retained, but the Instance field may be promoted from a Battery String into the owning Battery String Group.
        static Notification::SubCodeKeyType ToNotificationSubCodeBatteryStringGroup( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey subCode,
                                                                                     HamJet::Types::HJTypes::ElectricalSystemComponent component );
        static constexpr HamJet::Types::HJTypes::ElectricalSystemComponent ToNotificationSubCodeBatteryStringGroupResult( HamJet::Types::HJTypes::ElectricalSystemComponent component )
        {
            switch ( component )
            {
                case HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryString:
                    return HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryStringGroup;
                case HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryStringGroup:
                case HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryStringArray:
                    // Unmodified:
                    return component;
                default:
                    // It is an error to try and convert a subCode reflecting any other component to a Battery String Group.
                    // Even though in the current implementation we *could* convert a Battery Stack to a String Group subcode,
                    // we don't need to and would just be creating a headache for ourselves when we need to support Stacks that
                    // contain Strings from multiple String Groups.
                    return HamJet::Types::HJTypes::ElectricalSystemComponent::Invalid;
            }
        }


        static_assert( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey::Width >= HamJet::Types::HJTypes::ElectricalSystemSubCodeInstanceBased::Width );
        static_assert( HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey::Width >= HamJet::Types::HJTypes::ElectricalSystemSubCodeSystemBased::Width );

    private:
        ElectricalSystemSubCode( SubCodeVariant variant,
                                 HamJet::Types::HJTypes::ElectricalSystemScope scope,
                                 HamJet::Types::HJTypes::InstanceLonger instance = HamJet::Types::HJTypes::InstanceLonger::None,
                                 HamJet::Types::HJTypes::SystemInstance system = HamJet::Types::HJTypes::SystemInstance::None,
                                 HamJet::Types::HJTypes::SubSystemInstance subSystem = HamJet::Types::HJTypes::SubSystemInstance::None );

        SubCodeVariant _variant;
        HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey _key;
    };
}
