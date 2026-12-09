/// Notification Data with summary
///
///

// Includes
#include "SummaryNotificationData.h"
#include "SystemModelManager.h"
#include "ElectricalSystemSubCode.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"
#include "HJTypes/Utilities.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using AVX3::NotificationData;
using namespace HamJet::Types;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


void SummaryNotificationData::ProcessSubcode( const NotificationSubCode& subCode )
{
    // Call the base implementation first
    NotificationData::ProcessSubcode( subCode );

    // Find the values we need
    SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    ControlStationName station = systemModel.ControlStationName( subCode.AreaIndex, subCode.ControlStationIndex );
    PropulsionLineLocation location = subCode.Location;
    ControlMode mode = subCode.Mode;
    ControlAction action = subCode.Action;

    auto electricalSystemSubCodeVariant = subCode.ElectricalSystemSubCodeIsSystemAndSubSystemBased ?
                                            ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance :
                                            ElectricalSystemSubCode::SubCodeVariant::ScopeAndInstance;
    ElectricalSystemSubCode electricalSystemSubCode{ subCode.ElectricalSystemSubCode, electricalSystemSubCodeVariant };

    InstanceLonger instance = subCode.Instance.IsInRange() ? InstanceLonger( subCode.Instance.BaseValue() )
                                                           : electricalSystemSubCode.Instance();

    // Process the values into text and icons
    // PENDING: Only Instance support, System Instance is not yet supported (but fortunately also not yet needed)
    ReplaceTokens( _ptokenizedSummary, _summary, MaximumSummaryTextLength, station, location, mode, action,
                   instance, electricalSystemSubCode.Scope(),
                   // Abbreviate propulsionline location string
                   // For Alarms Summary, the propulsion line location string will exclude
                   // "Bst" for Boost Jets (#HLDM 994)
                   true, false );

}


void SummaryNotificationData::ReplaceTokens( const char* pinput, char* poutput, uint32_t outputSize,
                                             ControlStationName station, PropulsionLineLocation location,
                                             ControlMode mode, ControlAction action, InstanceLonger instance,
                                             ElectricalSystemScope electricalSystemScope, bool abbreviate,
                                             bool includeJetRoleInLocation /* = true */ )
{

    // PENDING: Implementation is hand-rolled for now for flexibility
    // Once everything settles down evaluate replacing with standard string functions
    // if appropriate
    uint32_t in = 0;
    uint32_t out = 0;
    bool skip = false;
    if ( pinput == nullptr || poutput == nullptr )
    {
        // No such string (this is fine, not all Notifications have all strings populated)
        return;
    }
    while ( pinput[in] != '\0' )
    {
        if ( pinput[in] == _OpenOptional )
        {
            uint32_t lookAhead = in + 1;
            // We assume that the first token in the optional block corresponds to the condition
            // Look ahead to find it
            while ( pinput[lookAhead] != '\0' && pinput[lookAhead] != _OpenToken && pinput[lookAhead] != _CloseOptional )
            {
                lookAhead++;
            }
            if ( pinput[lookAhead] == _OpenToken )
            {
                // Find out what the optional condition is (every character past the first is ignored for now)
                char condition = pinput[lookAhead + 1];
                skip = !OptionalConditionIsMet( condition, station, location, mode, action, instance, electricalSystemScope );
            }
            else
            {
                // Either an unterminated optional, or one with no token
                // This must be a mistake in the input string, so debug assert
                // In Release, just leave skip = false
                _DEBUG_ASSERT_( false );
            }
        }
        else if ( pinput[in] == _CloseOptional )
        {
            skip = false;
        }
        else if ( pinput[in] == _OpenToken && !skip )
        {
            // Find out what the token is (every character past the first is ignored for now)
            char token = pinput[in + 1];
            const char* preplace = nullptr;
            static char instanceString[4] = "0";

            switch ( token )
            {
            case _StationToken:
                preplace = ToString( station, abbreviate );
                break;
            case _LocationToken:
                preplace = LocationToString( location, abbreviate, includeJetRoleInLocation );
                break;
            case _ModeToken:
                preplace = ControlModeToString( mode, abbreviate );
                break;
            case _ActionToken:
                // We used to handle invalid Control Actions here by checking for IsValid leaving
                // preplace as nullptr, but now we handle that in the NotificationDatabase using the optional
                // syntax (i.e. {[A] }) which has the bonus of not creating double spaces unless that's what we really want.
                preplace = ControlActionToString( action, abbreviate );
                break;
            case _InstanceToken:
                // We need to be able to +1 the instance to convert it from a 0-based instance to a 1-based instance for the user,
                // without rolling over into 4 digits.
                static_assert( decltype( instance )::Maximum <= 998, "Invalid assumption about Instance string length" );
                if ( IsInRange( instance ) )
                {
                    StringHelper::Format( instanceString, std::size( instanceString ), "%u", instance.BaseValue() + 1 );
                }
                else
                {
                    StringHelper::Copy( instanceString, std::size( instanceString ), "?" );
                }
                preplace = instanceString;
                break;
            case _ElectricalSystemScopeToken:
                preplace = ToString( electricalSystemScope, abbreviate );
                break;
            default:
                // Unsupported token
                _DEBUG_ASSERT_( false );
                break;
            }

            if ( preplace != nullptr )
            {
                uint32_t replaceIndex = 0;
                // Just truncate if we try to write too much to poutput and let the code below handle it.
                while ( ( preplace[replaceIndex] != '\0' ) &&
                        ( out < outputSize ) )
                {
                    poutput[out++] = preplace[replaceIndex++];
                }
            }
            // Skip to the end of the token
            while ( pinput[in] != '\0' && pinput[in] != _CloseToken )
            {
                in++;
                // DEBUG ASSERT on unterminated token
                _DEBUG_ASSERT_( pinput[in] != '\0' );
            }
        }
        else if ( !skip )
        {
            // Just copy straight from the pinput
            poutput[out++] = pinput[in];
        }
        // else skip this character
        in++;

        // Be sure to only write as many characters as can fit, always leaving room for one null terminator at the end
        // Not done as a loop condition so we can DEBUG_ASSERT on it as it should never happen with a valid NotificationDatabase.
        if ( out >= outputSize )
        {
            // Step back to leave room for a null terminator
            out = outputSize - 1;

            // Null terminate the poutput before we print it out. Yes, this will be done again at the end,
            // but I don't want to add anything extra outside of this condition. We *should* only get here during development.
            poutput[out] = '\0';
            _DEBUG_ASSERT_INFO_( false, poutput );
            break;
        }
    }
    // If skip is true at this point, it indicates an unterminated "optional" sequence which
    // is likely an error in the Notification Data
    _DEBUG_ASSERT_( skip == false );
    // Null terminate the poutput
    poutput[out] = '\0';
}

const char* SummaryNotificationData::ControlModeToString( ControlMode mode, bool abbreviated )
{
    // Override specific Control Modes text for Notifications
    switch ( mode )
    {
    case ControlMode::Thrust:
        return "Thrust";
    case ControlMode::Velocity:
        return "Manoeuvre";
    case ControlMode::AdvancedControlExternal:
        return abbreviated ? "JA Setup" : "JETanchor Setup";
    case ControlMode::ThreeAxisExternal:
        return abbreviated ? "TA Setup" : "Three Axis Setup";
    default:
        return ToString( mode, abbreviated );
    }
}

const char* SummaryNotificationData::ControlActionToString( ControlAction action, bool abbreviated )
{
    // Override specific Control Actions text for Notifications
    switch ( action )
    {
    case ControlAction::Holding:
        return "Hold";
    default:
        return ToString( action, abbreviated );
    }
}

const char* SummaryNotificationData::LocationToString( PropulsionLineLocation location, bool abbreviated, bool includeJetRole )
{
    if ( includeJetRole )
    {
        // Find our propulsion line and fetch its role-based string
        if ( const auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( location );
             ppropulsionLine != nullptr )
        {
            return HJTypes::Utilities::ToString( location, ppropulsionLine->Role(), abbreviated );
        }
    }

    return ToString( location, abbreviated );
}

bool SummaryNotificationData::OptionalConditionIsMet( const char token, ControlStationName station, PropulsionLineLocation location,
                                                      ControlMode mode, ControlAction action, InstanceLonger instance, ElectricalSystemScope electricalSystemScope )
{
    bool isMet = false;
    switch ( token )
    {
    case _StationToken:
        isMet = IsValid( station );
        break;
    case _LocationToken:
        isMet = IsValid( location );
        break;
    case _ModeToken:
        isMet = IsValid( mode );
        break;
    case _ActionToken:
        isMet = IsValid( action );
        break;
    case _InstanceToken:
        isMet = IsInRange( instance );
        break;
    case _ElectricalSystemScopeToken:
        isMet = IsValid( electricalSystemScope ) && ! ( electricalSystemScope == ElectricalSystemScope::Vessel );
        break;
    default:
        // Unsupported token
        _DEBUG_ASSERT_( false );
        // Default to true
        isMet = true;
        break;
    }
    return isMet;
}

