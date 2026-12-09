/// A Command Station in the Transfluid Lever-controlled Hybrid System Model.
/// Corresponds to EITHER a Transfluid Hybrid Command Lever OR a Hamilton Jet AVX System.
///
#pragma once

#include "HamRTime/Patterns/Visitor.h"
#include "SystemModelBase/ISystemFunction.h"

#include "TransfluidProtocol/Protocol.h"
#include "TransfluidSystemModelDefinitions.h"


namespace  HamJet::Models::System::Transfluid
{

class TransfluidSystemModel;

class CommandStation : public ITickingSystemFunction
{
public:

    explicit CommandStation( HamJet::Types::TransfluidTypes::NodeID stationID ) :
        _stationID( stationID ),
        _sourcesAreEnabled( true ),
        _isEnabled{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::CommandStationIsEnabled ) },
        _isRequestingCommand{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::CommandStationIsRequestingCommand ) },
        _isInCommand{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::CommandStationIsInCommand ) },
        _isInThrottleWarmUp{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::CommandStationIsInThrottleWarmUp ) }
    { }

    /// Model items must host Visitors of IModelItem& for all of the Sources and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    /// System Functions must tick all the Sources and System Functions they own.
    ///
    void Tick() override;

    void SetSourcesEnabled( bool enabled );
    bool SourcesAreEnabled() const { return _sourcesAreEnabled; }


    // Properties
    HamJet::Types::TransfluidTypes::NodeID ID() const { return _stationID; }
    bool IsExternalStation() const { return _stationID == HamJet::Types::TransfluidTypes::NodeID::TransfluidStation; }

    // Sources
    const GenericSource<bool>& IsEnabled() const { return _isEnabled; }
    const GenericSource<bool>& IsRequestingCommand() const { return _isRequestingCommand; }
    const GenericSource<bool>& IsInCommand() const { return _isInCommand; }
    const GenericSource<bool>& IsInThrottleWarmUp() const { return _isInThrottleWarmUp; }
    const GenericSource<HamJet::Types::TransfluidTypes::GearState>& GearboxDemand( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;
    const GenericSource<HamJet::Types::TransfluidTypes::Percent>& ThrottleDemand( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;
    // Only ONE of each of these exists - ONLY the In-Command Station should be controlling these!! The fate of the world depends on it!!!
    // NOTE: Only Boost is a 'Demand' State - other Mode changes are essentially 'Activate' Events (and successive 'Generation' events toggle
    // the Mode On/Off).
    static const GenericSource<bool>& IsDemandingBoostMode() { return _isDemandingBoostMode; }
    static const GenericSource<bool>& ToggleGenerationMode() { return _toggleGenerationMode; }
    static const GenericSource<bool>& ActivateDieselMode() { return _activateDieselMode; }
    static const GenericSource<bool>& ActivateElectricMode() { return _activateElectricMode; }


    // Model
    void SetParentSystem( TransfluidSystemModel& parentSystem );
    const TransfluidSystemModel* ParentSystem() const { return _pparentSystem; }

    // Source Updaters - Update Sources by processing incoming messages
    static void Update( const HamJet::Protocols::TransfluidProtocol::DrivetrainControlRequestHJ& message );
    static void Update( const HamJet::Protocols::TransfluidProtocol::DrivetrainControlRequestTF& message );
    static void Update( const HamJet::Protocols::TransfluidProtocol::DrivetrainControl& message );

private:
    void UpdateDrivetrainControlRequest( const HamJet::Protocols::BaseProtocol::IParameterGroup& message );


    // Triggers
    /// @attribute Trigger(CommandStationUpdated, Function)
    static void CommandStationUpdated( CommandStation& updatee, const SourceEvents& eventFlags );

    // Properties
    const HamJet::Types::TransfluidTypes::NodeID _stationID;

    bool _sourcesAreEnabled;

    // Sources
    BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _isEnabled;
    BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _isRequestingCommand;
    BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _isInCommand;
    BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _isInThrottleWarmUp;
    // Only ONE of each of these exists - ONLY the In-Command Station should be controlling these!! The fate of the world depends on it!!!
    static BasicNonRedundantSource<TransfluidPotentialSourceData, HamJet::Types::TransfluidTypes::GearState> _gearboxDemands[SystemConstraints::MaximumHybridPropulsionLines];
    static BasicNonRedundantSource<TransfluidPotentialSourceData, HamJet::Types::TransfluidTypes::Percent> _throttleDemands[SystemConstraints::MaximumHybridPropulsionLines];
    static BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _isDemandingBoostMode;
    static BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _toggleGenerationMode;
    static BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _activateDieselMode;
    static BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _activateElectricMode;
    static bool _globalSourcesAreEnabled;

    // Model
    // NOTE that this is `static` for the Transfluid System Model - there should be only one after all, and we need it static for use
    // in the Source Updater functions...
    static TransfluidSystemModel* _pparentSystem;
};

}
// namespace HamJet::Models::System::Transfluid
