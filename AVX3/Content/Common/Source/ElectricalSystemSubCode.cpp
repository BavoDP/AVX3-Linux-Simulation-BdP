
#include "ElectricalSystemSubCode.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

namespace
{
    Notification::SubCodeKeyType CreateSubCodeKey( ElectricalSystemSubCode subCode )
    {
        return NotificationSubCode::CreateKey(
            subCode.Key(),
            subCode.Variant() == ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance );
    }

    // All usage here is checking Properties, not Sources here. Properties are likely going to be the same.
    // This code does not currently support heterogenous Properties. This is protected by Node Record Content Checks.
    const EnergyStorageSystem* FindEnergyStorageSystem( HJTypes::ElectricalSystemScope scope )
    {
        const auto energyStorageSystems = ElectricalSystemLookup::EnergyStorageSystems( scope );
        return energyStorageSystems.IsEmpty() ? nullptr : energyStorageSystems.begin()->Item2;
    }
}

HJTypes::ElectricalSystemScope ElectricalSystemSubCode::Scope() const
{
    Unpacker unpacker( reinterpret_cast<const uint8_t*>(&_key), sizeof( _key ) );
    // We can use *either* the System or Instance based struct here - Scope is in the same place on both
    HJTypes::ElectricalSystemSubCodeSystemBased subCode( unpacker );
    return subCode.Scope;
}

HJTypes::InstanceLonger ElectricalSystemSubCode::Instance() const
{
    if ( Variant() == SubCodeVariant::ScopeAndInstance )
    {
        Unpacker unpacker( reinterpret_cast<const uint8_t*>( &_key ), sizeof( _key ) );
        HJTypes::ElectricalSystemSubCodeInstanceBased subCode( unpacker );
        return subCode.Instance;
    }
    return HJTypes::InstanceLonger::None;
}

HJTypes::SystemInstance ElectricalSystemSubCode::SystemInstance() const
{
    if ( Variant() == SubCodeVariant::ScopeAndSystemAndInstance )
    {
        Unpacker unpacker( reinterpret_cast<const uint8_t*>( &_key ), sizeof( _key ) );
        HJTypes::ElectricalSystemSubCodeSystemBased subCode( unpacker );
        return subCode.System;
    }
    return HJTypes::SystemInstance::None;
}

HJTypes::SubSystemInstance ElectricalSystemSubCode::SubSystemInstance() const
{
    if ( Variant() == SubCodeVariant::ScopeAndSystemAndInstance )
    {
        Unpacker unpacker( reinterpret_cast<const uint8_t*>(&_key), sizeof( _key ) );
        HJTypes::ElectricalSystemSubCodeSystemBased subCode( unpacker );
        return subCode.SubSystem;
    }
    return HJTypes::SubSystemInstance::None;
}

Notification::SubCodeKeyType ElectricalSystemSubCode::ToNotificationSubCode( AVX3Types::ElectricalSystemSubCodeKey subCode,
                                                                          HJTypes::ElectricalSystemComponent component )
{
    ElectricalSystemSubCode electricalSystemSubCode( subCode, VariantFromComponent( component ) );
    return CreateSubCodeKey( electricalSystemSubCode );
}

Notification::SubCodeKeyType ElectricalSystemSubCode::ToNotificationSubCodeScopeOnly( AVX3Types::ElectricalSystemSubCodeKey subCode,
                                                                                   HJTypes::ElectricalSystemComponent component )
{
    ElectricalSystemSubCode electricalSystemSubCode( subCode, VariantFromComponent( component ) );

    // Overwrite with a new SubCode, with the instance fields default-initialised.
    electricalSystemSubCode = ElectricalSystemSubCode( VariantFromComponent( component ), electricalSystemSubCode.Scope() );

    return CreateSubCodeKey( electricalSystemSubCode );
}


Notification::SubCodeKeyType ElectricalSystemSubCode::ToNotificationSubCodeScopeAndInstance( AVX3Types::ElectricalSystemSubCodeKey subCode,
                                                                                          HJTypes::ElectricalSystemComponent component )
{
    ElectricalSystemSubCode electricalSystemSubCode( subCode, VariantFromComponent( component ) );

    if ( ( component == HJTypes::ElectricalSystemComponent::ACHouseLoadInverter ) ||
         ( component == HJTypes::ElectricalSystemComponent::GensetInverter ) )
    {
        static_assert( VariantFromComponent( HJTypes::ElectricalSystemComponent::ACHouseLoadInverter ) == ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance );
        static_assert( VariantFromComponent( HJTypes::ElectricalSystemComponent::GensetInverter ) == ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance );
        // Promote the System Instance to *the* instance.
        // For example, we may have been given a Genset Inverter subcode, where the System *is* the Instance for the Genset subcode.
        // InstanceLonger is a larger width field, there's no possibility of information loss here.
        const auto instance = Convert::InstanceTo<HJTypes::InstanceLonger>( electricalSystemSubCode.SystemInstance() );
        // Overwrite with a new SubCode, with a potentially new variant:
        electricalSystemSubCode = ElectricalSystemSubCode( ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance, electricalSystemSubCode.Scope(), instance );
    }
    else if ( VariantFromComponent( component ) != SubCodeVariant::ScopeAndInstance )
    {
        // Error! This should be prevented by the caller checking ToNotificationSubCodeScopeAndInstanceResult.
        _DEBUG_ASSERT_( false );
        return Notification::SubCodeKeyType{};
    }
    // else: do nothing. We allow being given SubCodes that need no transformation, because the SubCodeDecoder is at the Notification level.
    // This allows errors with different cyclers to co-exist and trigger the same Notification, as long as the resulting component is compatible.
    return CreateSubCodeKey( electricalSystemSubCode );
}

Notification::SubCodeKeyType ElectricalSystemSubCode::ToNotificationSubCodeBatteryStringGroup( AVX3Types::ElectricalSystemSubCodeKey subCode,
                                                                                            HJTypes::ElectricalSystemComponent component )
{
    ElectricalSystemSubCode electricalSystemSubCode( subCode, VariantFromComponent( component ) );
    if ( component == HJTypes::ElectricalSystemComponent::BatteryString )
    {
        static_assert( VariantFromComponent( HJTypes::ElectricalSystemComponent::BatteryString ) == ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance );

        const auto stringInstance = electricalSystemSubCode.Instance();
        if ( const auto* pess = FindEnergyStorageSystem( electricalSystemSubCode.Scope() );
             ( pess != nullptr ) && IsInRange( stringInstance ) )
        {

            // Overwrite with a new SubCode, promoting the Battery String Instance to a Battery String Group Instance:
            electricalSystemSubCode = ElectricalSystemSubCode( ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance,
                                                               electricalSystemSubCode.Scope(),
                                                               HJTypes::InstanceLonger{ pess->StringGroupContaining( stringInstance ) } );
        }
        else
        {
            // We have no ESS binding, or the string instance is None.
            // This may seem like an error, but actually this is perfectly fine.
            // We expect at least one cycle with None if the ESS isn't fitted, or no String information is available.
            // Just keep going with the existing electricalSystemSubCode: String: None is validly mapped to String Group: None
        }
    }
    else if ( ( component != HJTypes::ElectricalSystemComponent::BatteryStringGroup ) &&
              ( component != HJTypes::ElectricalSystemComponent::BatteryStringArray ) )
    {
        // Error! This should be prevented by the caller checking ToNotificationSubCodeBatteryStringGroupResult.
        _DEBUG_ASSERT_( false );
        return Notification::SubCodeKeyType{};
    }
    // else: do nothing. We allow being given SubCodes that need no transformation, because the SubCodeDecoder is at the Notification level.
    // This allows errors with different cyclers to co-exist and trigger the same Notification, as long as the resulting component is compatible.
    return CreateSubCodeKey( electricalSystemSubCode );
}

ElectricalSystemSubCode::ElectricalSystemSubCode( SubCodeVariant variant,
                                                  HJTypes::ElectricalSystemScope scope,
                                                  HJTypes::InstanceLonger instance,
                                                  HJTypes::SystemInstance system,
                                                  HJTypes::SubSystemInstance subSystem ) :
    _variant( variant ),
    _key()
{
    Packer packer( reinterpret_cast<uint8_t*>( &_key ), sizeof( _key ) );

    switch ( variant )
    {
        case SubCodeVariant::ScopeAndInstance:
        {
            _DEBUG_ASSERT_( ( system == HJTypes::SystemInstance::None ) &&
                            ( subSystem == HJTypes::SubSystemInstance::None ) );
            const HJTypes::ElectricalSystemSubCodeInstanceBased subCode( scope, instance );
            subCode.PackInto( packer );
            break;
        }
        case SubCodeVariant::ScopeAndSystemAndInstance:
        {
            _DEBUG_ASSERT_( instance == HJTypes::InstanceLonger::None );
            const HJTypes::ElectricalSystemSubCodeSystemBased subCode( scope, system, subSystem );
            subCode.PackInto( packer );
            break;
        }
        default:
        {
            _DEBUG_ASSERT_( false );
            break;
        }
    }
}
