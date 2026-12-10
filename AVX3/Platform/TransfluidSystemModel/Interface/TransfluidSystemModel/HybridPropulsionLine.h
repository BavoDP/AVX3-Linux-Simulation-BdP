/// A Hybrid Propulsion-line in the Transfluid Lever-controlled Hybrid System Model
///
#pragma once

#include "HamRTime/Patterns/Visitor.h"
#include "SystemModelBase/ISystemFunction.h"

#include "TransfluidProtocol/Protocol.h"
#include "TransfluidSystemModelDefinitions.h"


namespace  HamJet::Models::System::Transfluid
{

class TransfluidSystemModel;

class HybridPropulsionLine : public ITickingSystemFunction
{
public:

    explicit HybridPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location ) :
        _location{ location },
        _sourcesAreEnabled( true ),
        _driveMode{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::DriveMode ) },
        _dieselModeAvailable{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::DieselModeAvailable ) },
        _electricModeAvailable{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::ElectricModeAvailable ) },
        _boostModeAvailable{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::BoostModeAvailable ) },
        _generationModeAvailable{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::GenerationModeAvailable ) },
        _rpmOutput{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::RPMOutput ) },
        _throttleAttenuation{ ToHJDiagnosticCode( HamJet::Types::TransfluidTypes::DiagnosticCode::ThrottleAttenuation ) }
    { }

    /// Model items must host Visitors of IExternalSourceStatus& for all of the Sources and other Source Owners they own.
    /// @see HamJet::RTE::Patterns::IHost::Host()
    ///
    bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

    /// System Functions must tick all the Sources and System Functions they own.
    ///
    void Tick() override;

    void SetSourcesEnabled( bool enabled );
    bool SourcesAreEnabled() const { return _sourcesAreEnabled; }


    // Properties
    HamJet::Types::HJTypes::PropulsionLineLocation Location() const { return _location; }

    // Sources
    // The AVX equivalent of "Drive Mode" is called "Power Mode" (not to be confused with the Power Mode of Electric Machines).
    // We perform the translation in the XCIU (see TransfluidControlInterface.cpp)
    const GenericSource<HamJet::Types::TransfluidTypes::DriveMode>& DriveMode() const { return _driveMode; }
    const GenericSource<bool>& DieselModeAvailable() const { return _dieselModeAvailable; }
    const GenericSource<bool>& ElectricModeAvailable() const { return _electricModeAvailable; }
    const GenericSource<bool>& BoostModeAvailable() const { return _boostModeAvailable; }
    const GenericSource<bool>& GenerationModeAvailable() const { return _generationModeAvailable; }
    const GenericSource<HamJet::Types::TransfluidTypes::RPM>& RPMOutput() const { return _rpmOutput; }
    const GenericSource<HamJet::Types::TransfluidTypes::Percent>& ThrottleAttenuation() const { return _throttleAttenuation; }

    // Model
    void SetParentSystem( TransfluidSystemModel& parentSystem );
    const TransfluidSystemModel* ParentSystem() const { return _pparentSystem; }

    // Source Updaters - Update Sources by processing incoming messages
    static void Update( const HamJet::Protocols::TransfluidProtocol::ControlFeedbackPort& message );
    static void Update( const HamJet::Protocols::TransfluidProtocol::ControlFeedbackStarboard& message );
    static void Update( const HamJet::Protocols::TransfluidProtocol::ThrottleAttenuationPort& message );
    static void Update( const HamJet::Protocols::TransfluidProtocol::ThrottleAttenuationStarboard& message );

private:
    void UpdateControlFeedback( const HamJet::Protocols::BaseProtocol::IParameterGroup& message );
    void UpdateThrottleAttenuation( const HamJet::Protocols::BaseProtocol::IParameterGroup& message );


    // Triggers
    /// @attribute Trigger(HybridPropulsionLineFeedbackUpdated, Function)
    static void HybridPropulsionLineFeedbackUpdated( HybridPropulsionLine& updatee, const SourceEvents& eventFlags );

    /// @attribute Trigger(HybridPropulsionLineThrottleAttenuationUpdated, Function)
    static void HybridPropulsionLineThrottleAttenuationUpdated( HybridPropulsionLine& updatee, const SourceEvents& eventFlags );


    // Properties
    const HamJet::Types::HJTypes::PropulsionLineLocation _location;

    bool _sourcesAreEnabled;

    // Sources
    BasicNonRedundantSource<TransfluidPotentialSourceData, HamJet::Types::TransfluidTypes::DriveMode> _driveMode;
    BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _dieselModeAvailable;
    BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _electricModeAvailable;
    BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _boostModeAvailable;
    BasicNonRedundantSource<TransfluidPotentialSourceData, bool> _generationModeAvailable;
    BasicNonRedundantSource<TransfluidPotentialSourceData, HamJet::Types::TransfluidTypes::RPM> _rpmOutput;
    BasicNonRedundantSource<TransfluidPotentialSourceData, HamJet::Types::TransfluidTypes::Percent> _throttleAttenuation;

    // Model
    // NOTE that this is `static` for the Transfluid System Model - there should be only one after all, and we need it static for use
    // in the Source Updater functions...
    static TransfluidSystemModel* _pparentSystem;
};

}
// namespace HamJet::Models::System::Transfluid
