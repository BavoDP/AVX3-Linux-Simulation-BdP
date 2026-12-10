#include "TrackedAlarm.h"

#include "ElectricalSystemSubCode.h"
#include "SystemModelManager.h"
#include "XCPAddressManager.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;

XCTypes::AlarmSubcode::BaseT TrackedAlarm::AlarmSubcode() const
{
    XCTypes::AlarmSubcode result = 0;

    if ( OwnerFunction == XCTypes::Function::WaterjetController )
    {
        // ALWAYS '0' - Location may be combined with Area + Station, but nothing else....
    }
    else if ( OwnerFunction == XCTypes::Function::ElectricalSystemAlarmController )
    {
        auto subcodeVariant = SubCode.ElectricalSystemSubCodeIsSystemAndSubSystemBased ?
            ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance :
            ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance;
        ElectricalSystemSubCode esSubCode{ SubCode.ElectricalSystemSubCode, subcodeVariant };

        if ( SubCode.ElectricalSystemSubCodeIsSystemAndSubSystemBased )
        {
            result = result + _SubcodeHasSystemAndSubSystemInstance +
                              ( (uint16_t)esSubCode.Scope() << BIT_POSN( _SubcodeElectricalSystemScopeMask ) ) +
                              ( (uint16_t)esSubCode.SystemInstance() << BIT_POSN( _SubcodeSystemInstanceMask ) ) +
                              ( (uint16_t)esSubCode.SubSystemInstance() << BIT_POSN( _SubcodeSubSystemInstanceMask ) );
        }
        else
        {
            result = result + ( (uint16_t)esSubCode.Scope() << BIT_POSN( _SubcodeElectricalSystemScopeMask ) ) +
                              ( (uint16_t)esSubCode.Instance() << BIT_POSN( _SubcodeInstanceMask ) );

        }
    }
    else
    {
        // Must be Function::Station or Function::ExternalControlInterface
        if ( SubCode.Location != HJTypes::PropulsionLineLocation::Unknown )
        {
            result = result + _SubcodeHasLocation +
                              ( (uint16_t)SubCode.Location << BIT_POSN( _SubcodeLocationMask ) );
        }
        if ( SubCode.Mode != HJTypes::ControlMode::Invalid )
        {
            result = result + _SubcodeHasModeAndAction +
                              ( (uint16_t)SubCode.Action << BIT_POSN( _SubcodeActionMask ) ) +
                              ( (uint16_t)SubCode.Mode << BIT_POSN( _SubcodeModeMask ) );
        }
        if ( SubCode.InputTarget != HJTypes::InputTarget::None )
        {
            result = result + _SubcodeHasInputTarget +
                              ( (uint16_t)SubCode.InputTarget << BIT_POSN( _SubcodeInputTargetMask ) );
        }
    }
    return result;
}


XCTypes::Function TrackedAlarm::DetermineFunction( const NotificationSubCode& subCode )
{
    // Default to "XCI"
    auto result = XCTypes::Function::ExternalControlInterface;
    uint32_t key = subCode.CreateKey();

    // Check for 'Area' first as that can be combined with 'Location'...
    if ( subCode.AreaIndex != HJTypes::AreaIndex::None )
    {
        auto* pstation = SystemModelManager::Instance().SystemModel().FindControlStation( subCode.AreaIndex, subCode.ControlStationIndex );
        if ( pstation != nullptr )
        {
            result = XCTypes::Function::Station;
        }
        // else - leave as "XCI"
    }
    else if ( ( key & NotificationSubCode::Key::ElectricalSystemSubCodeBased ) == NotificationSubCode::Key::ElectricalSystemSubCodeBased )
    {
        result = XCTypes::Function::ElectricalSystemAlarmController;
    }
    else if ( ( ( key & NotificationSubCode::Key::LocationBased ) == NotificationSubCode::Key::LocationBased ) &&
              ( subCode.Location != HJTypes::PropulsionLineLocation::Unknown ) )
    {
        // Currently we can't distinguish between Waterjet Alarms and Engine ones - so default to "Waterjet"
        //
        result = XCTypes::Function::WaterjetController;
    }
    else
    {
        // Leave as "XCI" or "Station"
    }
    return result;
}

uint_fast8_t TrackedAlarm::DetermineInstance( const NotificationSubCode& subCode )
{
    XCTypes::Function ownerFunction = DetermineFunction( subCode );
    uint_fast8_t result = 0;

    if ( XCTypes::Function::Station == ownerFunction )
    {
        auto* pstation = SystemModelManager::Instance().SystemModel().FindControlStation( subCode.AreaIndex, subCode.ControlStationIndex );
        if ( pstation != nullptr )
        {
            result = pstation->GlobalIndex();
        }
        // else - WTF??? leave as '0'
    }
    else if ( XCTypes::Function::WaterjetController == ownerFunction )
    {
        result = XCPAddressManager::ToInstance( subCode.Location );
    }
    else if ( XCTypes::Function::ElectricalSystemAlarmController == ownerFunction )
    {
        // Electrical System Alarm Controller - Leave as '0'
    }
    else
    {
        // "XCI" - Leave as '0'
    }
    return result;
}

XCTypes::AlarmOrigin::BaseT TrackedAlarm::DetermineOrigin( const NotificationSubCode& subCode )
{
    XCTypes::Function ownerFunction = DetermineFunction( subCode );
    uint_fast8_t result = XCTypes::AlarmOrigin::NotApplicable;

    if ( XCTypes::Function::Station == ownerFunction )
    {
        if ( subCode.OperatingPositionIndex != HJTypes::OperatingPositionIndex::None )
        {
            result = ( subCode.OperatingPositionIndex << BIT_POSN( _OriginPositionMask ) ) +
                     ( subCode.ControlSetIndex << BIT_POSN( _OriginControlSetMask ) ) +
                     ( (uint_fast8_t)subCode.ControlSetType << BIT_POSN( _OriginControlTypeMask ) );
        }
    }
    else if ( XCTypes::Function::WaterjetController == ownerFunction )
    {
        // ALWAYS N/A
    }
    else if ( XCTypes::Function::ElectricalSystemAlarmController == ownerFunction )
    {
        // ALWAYS N/A
    }
    else
    {
        // "XCI"
        if ( subCode.AreaIndex != HJTypes::AreaIndex::None )
        {
            result = ( subCode.AreaIndex << BIT_POSN( _OriginAreaMask ) ) +
                     ( subCode.ControlStationIndex << BIT_POSN( _OriginStationMask ) );
        }
    }
    return result;
}
