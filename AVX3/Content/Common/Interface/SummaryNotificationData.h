/// A class to hold Data about a Notification with summary.
///

#pragma once

#include "NotificationData.h"

namespace AVX3
{
class SummaryNotificationData : public NotificationData
{
public:

    /// Construct some Summary Notification Data with the given values
    /// The intent is for this to only be used by a NotificationDatabase
    ///
    SummaryNotificationData( HamJet::Types::AVX3Types::NotificationID id,
                             NotificationLevel level,
                             const char* psummary,
                             NotificationPriority priority = NotificationPriority::Invalid,
                             HamJet::Types::AVX3Types::NotificationSound sound = HamJet::Types::AVX3Types::NotificationSound::Silence ) :
        NotificationData( id, level, priority, sound ),
        _ptokenizedSummary( psummary ),
        _summary{ '\0' }
    { }

    /// Get the Summary for this notification
    /// May be empty if there is no use case and therefore won't be specified in the database.
    /// Currently the only use case is for Alarms.
    ///
    const char* Summary() const { return _summary; }

    /// @see NotificationData::ProcessSubcode
    ///
    void ProcessSubcode( const HamJet::Models::SystemModels::AVX3::NotificationSubCode& subCode ) override;

    // For reference:
    // This is the length that will fit in the Active Alarms screen ( including terminating '\0' )
    // 1 line, 32 characters = 33
    // Check the code-gen for the assumptions about the length of abbreviations:
    static constexpr uint32_t MaximumSummaryTextLength = ( 1 * ( 32 ) ) + 1;

protected:
    // Search and replace tokens:
    static const char _OpenToken = '[';
    static const char _CloseToken = ']';
    static const char _OpenOptional = '{';
    static const char _CloseOptional = '}';
    static const char _StationToken = 'S';
    static const char _LocationToken = 'J';
    static const char _ModeToken = 'M';
    static const char _ActionToken = 'A';
    static const char _InstanceToken = 'I';
    static const char _ElectricalSystemScopeToken = 'E';

    const char* _ptokenizedSummary;
    char _summary[MaximumSummaryTextLength];

    /// Replace tokens in the given string.
    /// Supported format is [TOKEN] where TOKEN is one of:
    ///    - S: Station
    ///    - J: Location
    ///    - M: Mode
    ///    - A: Action
    ///    - I: Instance
    ///    - E: Electrical System Scope
    /// E.g. "[J] Jet Reverse Fault" => "Port Outer Jet Reverse Fault"
    //
    /// Additionally, 'optional' blocks may be included where the text inside the braces will only be printed if the specified condition is met
    /// Support format is {TEXT}
    /// Where TEXT is any string, which must contain at least one TOKEN. The first TOKEN encountered in the
    /// optional TEXT is taken to be the condition, and is evaluated as:
    ///    - S: Station is valid
    ///    - J: Location is valid
    ///    - M: Mode is valid
    ///    - A: Action is valid
    ///    - I: Instance is valid
    ///    - E: Electrical System Scope is valid AND not equal to Vessel
    ///
    /// E.g. "Battery Fault{: [E]}" => "Battery Fault: Port" for Port scope, "Battery Fault" for Vessel scope
    ///
    void ReplaceTokens( const char* pinput, char* poutput, uint32_t outputSize,
                        HamJet::Types::HJTypes::ControlStationName station,
                        HamJet::Types::HJTypes::PropulsionLineLocation location,
                        HamJet::Types::HJTypes::ControlMode mode,
                        HamJet::Types::HJTypes::ControlAction action,
                        HamJet::Types::HJTypes::InstanceLonger instance,
                        HamJet::Types::HJTypes::ElectricalSystemScope electricalSystemScope,
                        bool abbreviate, bool includeJetRoleInLocation = true );

    /// Notifications specific ToString converters which can override specific text
    /// Done this way so these Notifications specific overrides don't pollute and confuse
    /// the common implementations
    static const char* ControlModeToString( HamJet::Types::HJTypes::ControlMode mode, bool abbreviated );
    static const char* ControlActionToString( HamJet::Types::HJTypes::ControlAction action, bool abbreviated );
    static const char* LocationToString( HamJet::Types::HJTypes::PropulsionLineLocation location, bool abbreviated, bool includeJetRole );

    bool OptionalConditionIsMet( const char token,
                        HamJet::Types::HJTypes::ControlStationName station,
                        HamJet::Types::HJTypes::PropulsionLineLocation location,
                        HamJet::Types::HJTypes::ControlMode mode,
                        HamJet::Types::HJTypes::ControlAction action,
                        HamJet::Types::HJTypes::InstanceLonger instance,
                        HamJet::Types::HJTypes::ElectricalSystemScope electricalSystemScope );

};

}
