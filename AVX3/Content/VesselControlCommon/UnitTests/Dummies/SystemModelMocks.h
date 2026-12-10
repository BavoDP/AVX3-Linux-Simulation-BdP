/// A helper class to mock the required System Model for StandardControlSetProcessor, ThreeAxisControlSetProcessor, and AdvancedControlProcessor
/// Unit Tests.
///

#pragma once

// Includes
#include <vector>

#include "StandardControlSetProcessor.h"
#include "ThreeAxisControlSetProcessor.h"
#include "VesselControlParameters.h"

#include "SystemModelManager.h"

#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"


class SystemModelMocks : public AVX3::SystemModelManager
{
public:
    SystemModelMocks() :
        pStandardControlSet( nullptr ),
        pThreeAxisControlSet( nullptr ),
        pAdvancedController( nullptr ),
        _dummyUnitHeap( _dummyUnitMemory, _DummyUnitHeapSize )
    {
        for ( auto& item : pPropulsionLines )
        {
            item = nullptr;
        }
        for ( auto& item : pPropulsionOutputControllers )
        {
            item = nullptr;
        }
        for ( auto& item : pEngines )
        {
            item = nullptr;
        }
        for ( auto& item : pffsControllers )
        {
            item = nullptr;
        }

        _psourceOwnerHeap = new HamJet::RTE::Memory::Heap( _sourceOwnerMemory, _RequiredSizeOfSourceOwnerHeap );
        _psourceHeap = new HamJet::RTE::Memory::Heap( _sourceMemory, _RequiredSizeOfSourceHeap );
    }


    bool MockCentreDemandAllocationIsCalculated;
    HamJet::Types::HJTypes::PercentageShort MockCentreDemandAllocationBias;

    HamJet::Types::HJTypes::PercentageShort MockMaxAheadThrottle;
    HamJet::Types::HJTypes::PercentageShort MockMaxAsternThrottle;

    HamJet::Models::SystemModels::AVX3::HelmWheelUnit HWU;
    HamJet::Models::SystemModels::AVX3::HelmJoystickUnit HJU;
    HamJet::Models::SystemModels::AVX3::HelmTillerUnit HTU;
    HamJet::Models::SystemModels::AVX3::MouseBoatUnit MBU;
    HamJet::Models::SystemModels::AVX3::AdvancedControlUnit ACU;

    HamJet::Models::SystemModels::AVX3::SourceEvents Flags;
    HamJet::Models::SystemModels::AVX3::StandardControlSet* pStandardControlSet;
    HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet* pThreeAxisControlSet;
    HamJet::Models::SystemModels::AVX3::AdvancedController* pAdvancedController;
    HamJet::Models::SystemModels::AVX3::PropulsionLine* pPropulsionLines
                                                            [HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    HamJet::Models::SystemModels::AVX3::PropulsionOutputController* pPropulsionOutputControllers
                                                            [HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    HamJet::Models::SystemModels::AVX3::Engine* pEngines[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];
    HamJet::Models::SystemModels::AVX3::FFSController* pffsControllers[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];

    HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand PropulsionDemands
                                                            [HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines];

    enum class JetConfiguration
    {
        SingleJet = 1,
        TwinJets,
        TripleJets,
        QuadJets,
        QuinJets,
        SexJets
    };

    enum class StandardControlSetConfiguration
    {
        Separate,
        Combined,
        ThrottleLeft,
        ThrottleRight,
        ThrottleInner,
        ThrottleOuter,
        DualThrottleLeft,
        DualThrottleRight
    };

    enum class HelmConfiguration
    {
        Wheel,
        Joystick,
        Tiller
    };

    HamJet::Types::HJTypes::PropulsionLineLocation* JetLocations( JetConfiguration configuration )
    {
        HamJet::Types::HJTypes::PropulsionLineLocation* pjetLocations = nullptr;
        switch ( configuration )
        {
        case JetConfiguration::SingleJet:
            pjetLocations = singleJetLocation;
            break;
        case JetConfiguration::TwinJets:
            pjetLocations = twinJetsLocations;
            break;
        case JetConfiguration::TripleJets:
            pjetLocations = tripleJetsLocations;
            break;
        case JetConfiguration::QuadJets:
            pjetLocations = quadJetsLocations;
            break;
        case JetConfiguration::QuinJets:
            pjetLocations = quinJetsLocations;
            break;
        case JetConfiguration::SexJets:
            pjetLocations = sexJetsLocations;
            break;
        default:
            // Unknown
            _DEBUG_ASSERT_( false );
            break;
        }

        return pjetLocations;
    }

    int GetPropulsionLineIndex( JetConfiguration configuration, HamJet::Types::HJTypes::PropulsionLineLocation location )
    {
        HamJet::Types::HJTypes::PropulsionLineLocation* pjetLocations = JetLocations( configuration );
        int index = 0;
        for ( int i = 0; i < ( int )configuration; i++ )
        {
            if ( location == pjetLocations[i] )
            {
                index = i;
                break;
            }
        }
        return index;
    }

    void MockPropulsionLinesInit( JetConfiguration configuration, HamJet::Types::HJTypes::GearboxState initialShaftEngagementState )
    {
        HamJet::Types::HJTypes::PropulsionLineLocation* pjetLocations = JetLocations( configuration );
        for ( int i = 0; i < ( int )configuration; i++ )
        {
            // Build propulsion lines and gearboxes into the system model
            pPropulsionLines[i] = new HamJet::Models::SystemModels::AVX3::PropulsionLine();
            pPropulsionLines[i]->SetParentSystem( SystemModel() );
            pPropulsionLines[i]->SetBoundLocation( pjetLocations[i] );
            pPropulsionLines[i]->SetShaftEngagementControlIsFitted( true );
            pPropulsionLines[i]->AddControlFeedbackSources( *_psourceHeap );
            pPropulsionLines[i]->AddHybridOutputSources( *_psourceHeap );

            pPropulsionOutputControllers[i] = new HamJet::Models::SystemModels::AVX3::PropulsionOutputController();
            if ( pPropulsionOutputControllers[i] != nullptr )
            {
                pPropulsionOutputControllers[i]->AddPowertrainOutputSources( *_psourceHeap );
                pPropulsionOutputControllers[i]->AddHydraulicPowerIsPresentSource( *_psourceHeap );
                pPropulsionOutputControllers[i]->AddControlResponseSources( *_psourceHeap );
                pPropulsionLines[i]->LinkSourceOwner( *pPropulsionOutputControllers[i] );
            }

            pEngines[i] = new HamJet::Models::SystemModels::AVX3::Engine();
            if ( pEngines[i] != nullptr )
            {
                pPropulsionLines[i]->LinkSourceOwner( *pEngines[i] );
            }

            pffsControllers[i] = new HamJet::Models::SystemModels::AVX3::FFSController();
            if ( pffsControllers[i] != nullptr )
            {
                pPropulsionLines[i]->LinkSourceOwner( *pffsControllers[i] );
            }

            // Set the starting shaft engagement output and feedback to match
            // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
            auto& gearboxSource = static_cast<HamJet::Models::SystemModels::AVX3::AutoSource<HamJet::Types::HJTypes::GearboxState>&>
                                                                                                ( pPropulsionOutputControllers[i]->ShaftEngagementOutput() );
            gearboxSource.Update( initialShaftEngagementState, 0, Flags );

            auto& gearboxFeedback = static_cast<HamJet::Models::SystemModels::AVX3::AutoSource<HamJet::Types::HJTypes::GearboxState>&>
                                                                                                ( pPropulsionLines[i]->ControlShaftEngagementFeedback() );
            gearboxFeedback.Update( initialShaftEngagementState, 0, Flags );

            // Set demand to default values
            PropulsionDemands[i] = HamJet::Protocols::AVX3Protocol::RemotePropulsionDemand( pPropulsionLines[i]->BoundLocation(),    // Location
                false,                                                  // Requesting Remote
                true, true, true,                                       // Apply Steering/Reverse/Throttle Ramp
                HamJet::Types::HJTypes::PercentageLowShorter::Unknown,  // Minimum Throttle
                HamJet::Types::HJTypes::GearboxState::Unknown,          // Gearbox
                HamJet::Types::HJTypes::PercentageBipolar::Unknown,     // Steering
                HamJet::Types::HJTypes::PercentageBipolar::Unknown,     // Reverse
                HamJet::Types::HJTypes::PercentageUnipolar::Unknown,    // Throttle
                false );                                                // Control Input At Zero Speed Position
        }
    }

    void MockAdvancedControllerInit()
    {
        using HamJet::Models::SystemModels::AVX3::GroupedAutoSource;
        using HamJet::Types::HJTypes::PercentageBipolar;

        // Initialise a system model just enough for the testing purpose
        pAdvancedController = new HamJet::Models::SystemModels::AVX3::AdvancedController();
        pAdvancedController->AddInputSources( *_psourceHeap );

        // Fake the binding so that the Processor thinks its a ACU
        ACU.BindSourceOwner( *pAdvancedController );

        // Zero input
        // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
        auto* pinputSource = static_cast<GroupedAutoSource<PercentageBipolar>*>( &( pAdvancedController->SurgeInput() ) );
        pinputSource->Update( 0, 0, Flags );
        pinputSource = static_cast<GroupedAutoSource<PercentageBipolar>*>( &( pAdvancedController->SwayInput() ) );
        pinputSource->Update( 0, 0, Flags );
        pinputSource = static_cast<GroupedAutoSource<PercentageBipolar>*>( &( pAdvancedController->YawInput() ) );
        pinputSource->Update( 0, 0, Flags );

    }

    void MockStandardControlSetInit( StandardControlSetConfiguration controlSet,
                                     HelmConfiguration helm,
                                     JetConfiguration propulsionLines )
    {
        using HamJet::Models::SystemModels::AVX3::InputTargetedSignalBipolarAutoSource;
        using HamJet::Types::HJTypes::SignalBipolar;
        using HamJet::Types::HJTypes::ControlSurface;
        using HamJet::Types::HJTypes::InputTarget;
        //using namespace HamJet::Data::Utilities;

        // Initialise a system model just enough for the testing purpose
        pStandardControlSet = new HamJet::Models::SystemModels::AVX3::StandardControlSet();

        auto initInputs = []( std::vector<InputTarget> targets,
                              std::vector<ControlSurface> surfaces,
                              HamJet::Models::SystemModels::AVX3::StandardControlSet *pstandardControlSet,
                              HamJet::Models::SystemModels::AVX3::SourceEvents flags )
        {
            InputTargetedSignalBipolarAutoSource* pinput = nullptr;

            for ( auto t : targets )
            {
                for ( auto s : surfaces )
                {
                    pinput = static_cast<InputTargetedSignalBipolarAutoSource*>( pstandardControlSet->Input( t, s ) );
                    pinput->Update( HamJet::Data::Utilities::Convert::IntegerTo<SignalBipolar>( ( s == ControlSurface::Throttle ) ? -100 : 0 ), 0, flags );
                }
            }
        };

        switch ( controlSet )
        {
        case SystemModelMocks::StandardControlSetConfiguration::Separate:
        {
            HamJet::Types::AVX3Types::DesignReference dualInputReference = 34; // anyvalue ?
            ControlSurface surface[2] = { ControlSurface::Reverse, ControlSurface::Reverse };
            InputTarget target[2] = { InputTarget::Port, InputTarget::Starboard };

            pStandardControlSet->AddDualInput( *_psourceOwnerHeap, dualInputReference, surface, target );

            surface[0] = ControlSurface::Throttle;
            surface[1] = ControlSurface::Throttle;
            pStandardControlSet->AddDualInput( *_psourceOwnerHeap, dualInputReference, surface, target );

            // Inputs are set to zero speed idle dead ahead positions.
            // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
            std::vector<InputTarget> t = { InputTarget::Port, InputTarget::Starboard };
            std::vector<ControlSurface> s = { ControlSurface::Reverse, ControlSurface::Throttle };
            initInputs( t, s, pStandardControlSet, Flags );
        }
            break;
        case SystemModelMocks::StandardControlSetConfiguration::Combined:
        {
            HamJet::Types::AVX3Types::DesignReference dualInputReference = 35; // anyvalue ?
            HamJet::Types::HJTypes::ControlSurface surface[2] = { ControlSurface::Combined, ControlSurface::Combined };
            HamJet::Types::HJTypes::InputTarget target[2] = { InputTarget::Port, InputTarget::Starboard };

            pStandardControlSet->AddDualInput( *_psourceOwnerHeap, dualInputReference, surface, target );

            // Inputs are set to zero speed idle dead ahead positions.
            // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
            std::vector<InputTarget> t = { InputTarget::Port, InputTarget::Starboard };
            std::vector<ControlSurface> s = { ControlSurface::Combined };
            initInputs( t, s, pStandardControlSet, Flags );
        }
            break;
        case SystemModelMocks::StandardControlSetConfiguration::ThrottleOuter:
        case SystemModelMocks::StandardControlSetConfiguration::ThrottleInner:
        {
            bool isTrottleInner = controlSet == SystemModelMocks::StandardControlSetConfiguration::ThrottleInner;
            HamJet::Types::AVX3Types::DesignReference dualInputReference = 36; // anyvalue ?

            {
                HamJet::Types::HJTypes::ControlSurface surface[2] = { ( isTrottleInner ? ControlSurface::Reverse : ControlSurface::Throttle ),
                                                                      ( isTrottleInner ? ControlSurface::Throttle : ControlSurface::Reverse ) };
                HamJet::Types::HJTypes::InputTarget target[2] = { InputTarget::Port, InputTarget::Port };

                pStandardControlSet->AddDualInput( *_psourceOwnerHeap, dualInputReference, surface, target );
            }

            {
                HamJet::Types::HJTypes::ControlSurface surface[2] = { ( isTrottleInner ? ControlSurface::Throttle : ControlSurface::Reverse ),
                                                                      ( isTrottleInner ? ControlSurface::Reverse : ControlSurface::Throttle ) };
                HamJet::Types::HJTypes::InputTarget target[2] = { InputTarget::Starboard, InputTarget::Starboard };

                pStandardControlSet->AddDualInput( *_psourceOwnerHeap, dualInputReference, surface, target );
            }

            // Inputs are set to zero speed idle dead ahead positions.
            // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
            std::vector<InputTarget> t = { InputTarget::Port, InputTarget::Starboard };
            std::vector<ControlSurface> s = { ControlSurface::Reverse, ControlSurface::Throttle };
            initInputs( t, s, pStandardControlSet, Flags );
        }
            break;
        case SystemModelMocks::StandardControlSetConfiguration::DualThrottleLeft:
        case SystemModelMocks::StandardControlSetConfiguration::DualThrottleRight:
        {
            bool isTrottleRight = controlSet == SystemModelMocks::StandardControlSetConfiguration::DualThrottleRight;
            HamJet::Types::AVX3Types::DesignReference dualInputReference = 37; // anyvalue ?

            for ( auto i : { InputTarget::Port, InputTarget::Starboard } )
            {
                HamJet::Types::HJTypes::ControlSurface surface[2] = { ( isTrottleRight ? ControlSurface::Reverse : ControlSurface::Throttle ),
                                                                      ( isTrottleRight ? ControlSurface::Throttle : ControlSurface::Reverse ) };
                HamJet::Types::HJTypes::InputTarget target[2] = { i, i };

                pStandardControlSet->AddDualInput( *_psourceOwnerHeap, dualInputReference, surface, target );
            }

            // Inputs are set to zero speed idle dead ahead positions.
            // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
            std::vector<InputTarget> t = { InputTarget::Port, InputTarget::Starboard };
            std::vector<ControlSurface> s = { ControlSurface::Reverse, ControlSurface::Throttle };
            initInputs( t, s, pStandardControlSet, Flags );
        }
            break;
        case SystemModelMocks::StandardControlSetConfiguration::ThrottleRight:
        {
            HamJet::Types::AVX3Types::DesignReference dualInputReference = 37; // anyvalue ?
            HamJet::Types::HJTypes::ControlSurface surface[2] = { ControlSurface::Reverse, ControlSurface::Throttle };
            HamJet::Types::HJTypes::InputTarget target[2] = { InputTarget::All, InputTarget::All };

            pStandardControlSet->AddDualInput( *_psourceOwnerHeap, dualInputReference, surface, target );

            // Inputs are set to zero speed idle dead ahead positions.
            // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
            std::vector<InputTarget> t = { InputTarget::All };
            std::vector<ControlSurface> s = { ControlSurface::Reverse, ControlSurface::Throttle };
            initInputs( t, s, pStandardControlSet, Flags );
        }
            break;
        case SystemModelMocks::StandardControlSetConfiguration::ThrottleLeft:
        {
            HamJet::Types::AVX3Types::DesignReference dualInputReference = 38; // anyvalue ?
            HamJet::Types::HJTypes::ControlSurface surface[2] = { ControlSurface::Throttle, ControlSurface::Reverse };
            HamJet::Types::HJTypes::InputTarget target[2] = { InputTarget::All, InputTarget::All };

            pStandardControlSet->AddDualInput( *_psourceOwnerHeap, dualInputReference, surface, target );

            // Inputs are set to zero speed idle dead ahead positions.
            // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
            std::vector<InputTarget> t = { InputTarget::All };
            std::vector<ControlSurface> s = { ControlSurface::Reverse, ControlSurface::Throttle };
            initInputs( t, s, pStandardControlSet, Flags );
        }
            break;
        default:
            break;
        }

        auto& steeringSource = static_cast<HamJet::Models::SystemModels::AVX3::AutoSource<SignalBipolar>&>( pStandardControlSet->SteeringInput() );
        steeringSource.Update( 0, 0, Flags );

        switch ( helm )
        {
        case SystemModelMocks::HelmConfiguration::Wheel:
            HWU.BindSourceOwner( *pStandardControlSet );
            break;
        case SystemModelMocks::HelmConfiguration::Joystick:
            HJU.BindSourceOwner( *pStandardControlSet );
            break;
        case SystemModelMocks::HelmConfiguration::Tiller:
            HTU.BindSourceOwner( *pStandardControlSet );
            break;
        default:
            // Do nothing
            break;
        }

        MockPropulsionLinesInit( propulsionLines, HamJet::Types::HJTypes::GearboxState::Drive );

        // Set parameters to default values:
        MockCentreDemandAllocationIsCalculated = true;
        MockCentreDemandAllocationBias = HamJet::Types::HJTypes::PercentageShort( 25 );
    }

    void MockThreeAxisControlSetInit( JetConfiguration configuration )
    {
        using HamJet::Models::SystemModels::AVX3::GroupedAutoSource;
        using HamJet::Types::HJTypes::SignalBipolar;

        // Initialise a system model just enough for the testing purpose
        pThreeAxisControlSet = new HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet();
        pThreeAxisControlSet->AddThreeAxisButtonInputSources( *_psourceHeap );

        // Fake the binding so that the Processor thinks its a MBU
        MBU.BindSourceOwner( *pThreeAxisControlSet );

        MockPropulsionLinesInit( configuration, HamJet::Types::HJTypes::GearboxState::Drive );

        // Set parameters to default values:
        MockMaxAheadThrottle = 100;
        MockMaxAsternThrottle = 100;

        // Centre input
        // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
        auto* pinputSource = static_cast<GroupedAutoSource<SignalBipolar>*>( &( pThreeAxisControlSet->SurgeInput() ) );
        pinputSource->Update( 0, 0, Flags );
        pinputSource = static_cast<GroupedAutoSource<SignalBipolar>*>( &( pThreeAxisControlSet->SwayInput() ) );
        pinputSource->Update( 0, 0, Flags );
        pinputSource = static_cast<GroupedAutoSource<SignalBipolar>*>( &( pThreeAxisControlSet->YawInput() ) );
        pinputSource->Update( 0, 0, Flags );
    }

    void SimpleSystemModelMocksInit( JetConfiguration propulsionLines, HamJet::Types::HJTypes::GearboxState initialShaftEngagementState )
    {
        // Initialise just enough of a system model for the unit tests to work
        HamJet::Models::SystemModels::AVX3::SystemModel theModel;
        auto* pArea = new HamJet::Models::SystemModels::AVX3::Area();
        pArea->SetParentSystem( theModel );

        // One station
        auto* pControlStation = new HamJet::Models::SystemModels::AVX3::ControlStation();
        pControlStation->SetParentArea( *pArea );

        // One operating Position
        auto* pOperatingPosition = new HamJet::Models::SystemModels::AVX3::OperatingPosition();
        pOperatingPosition->SetParentControlStation( *pControlStation );
        pOperatingPosition->SetIsAftFacing( false );

        pStandardControlSet = new HamJet::Models::SystemModels::AVX3::StandardControlSet();
        pStandardControlSet->SetParentOperatingPosition( *pOperatingPosition );
        pStandardControlSet->SetIsInControl( true );


        MockPropulsionLinesInit( propulsionLines, initialShaftEngagementState );
    }

    template <typename SourceT>
    void UpdateSource( HamJet::Models::SystemModels::AVX3::Source<SourceT>& source,
                       SourceT value, uint8_t identifier = 0 )
    {
        // We need to cheat to be able to manually update the Sources, but that's OK 'cos Unit Tests are allowed to cheat...
        auto& autoSource = static_cast<HamJet::Models::SystemModels::AVX3::AutoSource<SourceT>&>( source );
        autoSource.Update( value, identifier, Flags );
    }

    void TearDownAll()
    {
        if ( pStandardControlSet != nullptr )
        {
            delete pStandardControlSet;
            pStandardControlSet = nullptr;
        }
        if ( pThreeAxisControlSet != nullptr )
        {
            delete pThreeAxisControlSet;
            pThreeAxisControlSet = nullptr;
        }
        if ( pThreeAxisControlSet != nullptr )
        {
            delete pAdvancedController;
            pAdvancedController = nullptr;
        }
        SystemModel().PropulsionLines().Clear();
        for ( auto& item : pPropulsionOutputControllers )
        {
            if ( item != nullptr )
            {
                delete item;
                item = nullptr;
            }
        }
        for ( auto& item : pPropulsionLines )
        {
            if ( item != nullptr )
            {
                delete item;
                item = nullptr;
            }
        }
        _psourceOwnerHeap->Clear();
        _psourceHeap->Clear();
        SystemModel().Clear();
    }

    // Implement just enough of the SystemModelManager interface to build
    HamJet::Models::SystemModels::AVX3::UnitHeap& UnitHeap() override { return _dummyUnitHeap;  }
    void UpdateSystemModel() override { }
    bool FailedToAcquire() const override { return false; }
    void ClearModel() override { }

private:
    SystemModelMocks( const SystemModelMocks& ) = delete;
    SystemModelMocks& operator=( const SystemModelMocks& ) = delete;

    HamJet::Types::HJTypes::PropulsionLineLocation singleJetLocation[(int)JetConfiguration::SingleJet] =
    {
        HamJet::Types::HJTypes::PropulsionLineLocation::Centre
    };

    HamJet::Types::HJTypes::PropulsionLineLocation twinJetsLocations[(int)JetConfiguration::TwinJets] =
    {
        HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter
    };
    HamJet::Types::HJTypes::PropulsionLineLocation tripleJetsLocations[(int)JetConfiguration::TripleJets] =
    {
        HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, HamJet::Types::HJTypes::PropulsionLineLocation::Centre,
        HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter
    };
    HamJet::Types::HJTypes::PropulsionLineLocation quadJetsLocations[(int)JetConfiguration::QuadJets] =
    {
        HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, HamJet::Types::HJTypes::PropulsionLineLocation::PortInner,
        HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter
    };
    HamJet::Types::HJTypes::PropulsionLineLocation quinJetsLocations[(int)JetConfiguration::QuinJets] =
    {
        HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, HamJet::Types::HJTypes::PropulsionLineLocation::PortInner,
        HamJet::Types::HJTypes::PropulsionLineLocation::Centre,
        HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter
    };
    HamJet::Types::HJTypes::PropulsionLineLocation sexJetsLocations[(int)JetConfiguration::SexJets] =
    {
        HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, HamJet::Types::HJTypes::PropulsionLineLocation::PortInner,
        HamJet::Types::HJTypes::PropulsionLineLocation::CentrePort, HamJet::Types::HJTypes::PropulsionLineLocation::CentreStarboard,
        HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter
    };


    // These are used in all tests, so are declared once and reset using the MockInit function
    static const uint32_t _RequiredSizeOfSourceOwnerHeap = ( sizeof( HamJet::Models::SystemModels::AVX3::StandardControlSet ) +
                                                             sizeof( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet ) +
                                                             ( sizeof( HamJet::Models::SystemModels::AVX3::PropulsionLine ) * 6 ) +
                                                             ( sizeof( HamJet::Models::SystemModels::AVX3::DualInput ) * 2 ) +
                                                             sizeof( HamJet::Models::SystemModels::AVX3::ThreeAxisButtonInputs ) +
                                                             _MaximumEngineSourceOwnerHeapSize +
                                                             _MaximumFFSControllerSourceOwnerHeapSize );
    uint8_t _sourceOwnerMemory[_RequiredSizeOfSourceOwnerHeap];
    HamJet::RTE::Memory::Heap* _psourceOwnerHeap;

    static const uint32_t _RequiredSizeOfSourceHeap =
        ( ( HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfControlFeedbackSources +
            HamJet::Models::SystemModels::AVX3::PropulsionLine::SizeOfHybridOutputSources +
            HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfPowertrainOutputSources +
            HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfHydraulicPowerIsPresentSource +
            HamJet::Models::SystemModels::AVX3::PropulsionOutputController::SizeOfControlResponseSources ) * 6 ) +
        ( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet::SizeOfThreeAxisButtonInputSources * 1 ) +
        ( HamJet::Models::SystemModels::AVX3::AdvancedController::SizeOfInputSources * 1 );
    uint8_t _sourceMemory[_RequiredSizeOfSourceHeap];
    HamJet::RTE::Memory::Heap* _psourceHeap;


    HamJet::Models::SystemModels::AVX3::RestrictedUnitHeap<HamJet::Models::SystemModels::AVX3::VesselControlUnit> _dummyUnitHeap;
    static constexpr uint32_t _DummyUnitHeapSize = HamJet::Models::SystemModels::AVX3::UnitHeap::VCUHeapSize;
    uint8_t _dummyUnitMemory[_DummyUnitHeapSize];

};


// Get a reference to the one-and-only instance...
SystemModelMocks& Mocks();
