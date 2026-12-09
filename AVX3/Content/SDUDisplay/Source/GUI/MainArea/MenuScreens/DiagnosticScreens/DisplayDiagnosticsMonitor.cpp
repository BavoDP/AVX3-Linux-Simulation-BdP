/// Manages tracking relevant 'diagnostics' and their string-field values for displaying in the various 'diagnostic' screens on the SDU
///

#include "DiagnosticsMonitor.h"
#include "Context.h"
#include "DisplayDiagnosticsMonitor.h"
#include "MembershipManager.h"
#include "SDUDisplay.h"

#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Utilities/StringHelper.h"
#include "HJTypes/Utilities.h"
#include "SystemModelBase/ElectricalSystemScopeSpecific.h"
#include "SystemModelBase/PropulsionLineMap.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities::Convert;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Models;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using HamJet::Models::System::PropulsionLineSpecific;
using HamJet::Models::System::ElectricalSystemScopeSpecific;


// Local data

namespace
{

// Fixed string
//
const char* PortString = " Port";
const char* StbdString = " Stbd";
const char* DownString = " Down";
const char* UpString = " Up";

// Vessel Summary
//
// Initialise all the screen item lists
DiagnosticsMonitor::DiagnosticItems SteeringNozzlePositionsScreenItems;
DiagnosticsMonitor::DiagnosticItems ReverseDuctPositionsScreenItems;
DiagnosticsMonitor::DiagnosticItems ImpellerSpeedsScreenItems;
DiagnosticsMonitor::DiagnosticItems HydraulicOilTemperatureScreenItems;
DiagnosticsMonitor::DiagnosticItems BearingOilTemperatureScreenItems;
DiagnosticsMonitor::DiagnosticItems JetRuntimeScreenItems;
//
// Blank labels for now. They will be setup when we know more about propulsion lines from the system model.
PropulsionLineSpecific<DiagnosticTextItem> shaftSpeed( "" );
PropulsionLineSpecific<DiagnosticTextItem> jetSteeringFeedback( "" );
PropulsionLineSpecific<DiagnosticTextItem> jetReverseFeedback( "" );
PropulsionLineSpecific<DiagnosticTextItem> hydraulicOilTemperature( "" );
PropulsionLineSpecific<DiagnosticTextItem> bearingOilTemperature( "" );
PropulsionLineSpecific<DiagnosticTextItem> jetOperatingHours( "" );

// Propulsion Line Diagnostics
//
// Initialise all the screen item lists
PropulsionLineSpecific<DiagnosticsMonitor::DiagnosticItems> propulsionLineSteeringReverseScreenItems;
PropulsionLineSpecific<DiagnosticsMonitor::DiagnosticItems> propulsionLineElectricMachineScreenItems;
PropulsionLineSpecific<DiagnosticsMonitor::DiagnosticItems> propulsionLineEngineAndGearboxScreenItems;
PropulsionLineSpecific<DiagnosticsMonitor::DiagnosticItems> propulsionLineJetSensorsScreenItems;
//
// Steering and Reverse
PropulsionLineSpecific<DiagnosticTextItem> propulsionSteeringDemand( "Steering Demand" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionSteeringFeedback( "Steering Feedback" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionReverseDemand( "Reverse Demand" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionReverseFeedback( "Reverse Feedback" );
//
// Engine and Gearbox
PropulsionLineSpecific<DiagnosticTextItem> propulsionThrottleDemand( "Throttle Demand" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionGearboxFeedback( "Gearbox Feedback" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionShaftSpeed( "Shaft Speed" );
PropulsionLineSpecific<DiagnosticEnumItem<ThrottleSurface>> propulsionActiveThrottleCircuit( "Active Throttle Circuit",
                                                                                              DiagnosticProvider::PropulsionLine,
                                                                                              DiagnosticType::Enum,
                                                                                              AVX3Types::DiagnosticCode::SelectedThrottleSurface );
PropulsionLineSpecific< DiagnosticValueItem<CurrentBipolar> > gearboxDriveOutputCurrent( "Gearbox Current",
                                                                                          DiagnosticProvider::PropulsionLine,
                                                                                          DiagnosticType::Level,
                                                                                          AVX3Types::DiagnosticCode::GearboxDriveOutputCurrent,
                                                                                          3 );
PropulsionLineSpecific<DiagnosticValueItem<CurrentBipolar>> gearboxNeutralOutputCurrent( "Gearbox Current",
                                                                                          DiagnosticProvider::PropulsionLine,
                                                                                          DiagnosticType::Level,
                                                                                          AVX3Types::DiagnosticCode::GearboxNeutralOutputCurrent,
                                                                                          3 );
PropulsionLineSpecific<DiagnosticValueItem<CurrentBipolar>> gearboxBackflushOutputCurrent( "Gearbox Current",
                                                                                            DiagnosticProvider::PropulsionLine,
                                                                                            DiagnosticType::Level,
                                                                                            AVX3Types::DiagnosticCode::GearboxBackflushOutputCurrent,
                                                                                            3 );

PropulsionLineSpecific<DiagnosticValueItem<CurrentBipolar>*> gearboxOutputCurrent( nullptr );

//Jet Sensors.
//
PropulsionLineSpecific<DiagnosticTextItem> propulsionHydraulicOilTemperature( "Hyd. Oil Temperature" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionHydraulicOilPressure( "Hyd. Oil Pressure" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionHydraulicOilLevel( "Hyd. Oil Level" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionBearingOilTemperature( "Brg. Oil Temperature" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionBearingOilPressure( "Brg. Oil Pressure" );
PropulsionLineSpecific<DiagnosticTextItem> propulsionBearingOilLevel( "Brg. Oil Level" );
//
//Electric Machine
PropulsionLineSpecific<DiagnosticTextItem> electricMachineMode( "Mode" );
PropulsionLineSpecific<DiagnosticTextItem> electricMachinePowerFeedback( "Power Feedback" );
PropulsionLineSpecific<DiagnosticTextItem> electricMachineRPMFeedback( "RPM Feedback" );
PropulsionLineSpecific<DiagnosticTextItem> electricMachinePowerOutput( "Power Demand" );
PropulsionLineSpecific<DiagnosticTextItem> electricMachineRPMOutput( "RPM Demand" );

// Bow Thruster Diagnostics
//  PENDING: BT: Single Bow Thruster Support only. For multiple bow thruster we may need to
//  implement something similar to `PropulsionLineSpecific` and `PropulsionLineMap`
//
// Initialise all the screen item lists
DiagnosticsMonitor::DiagnosticItems bowThrusterControlInterfaceScreenItems;
DiagnosticsMonitor::DiagnosticItems bowThrusterHydraulicPowerUnitScreenItems;
//
// Control Interface
DiagnosticTextItem bowThrusterDemand( "Thruster Demand" );
DiagnosticTextItem bowThrusterRPMFeedback( "RPM Feedback" );
DiagnosticTextItem bowThrusterIsDeployed( "Deployed Output" );
DiagnosticTextItem bowThrusterFaultInput( "Fault Input" );
//
// Hydraulic Power Unit
DiagnosticTextItem bowThrusterHydraulicOilTemperature( "Hyd. Oil Temperature" );
DiagnosticTextItem bowThrusterHydraulicOilPressure( "Hyd. Oil Pressure" );
DiagnosticTextItem bowThrusterHydraulicOilLevel( "Hyd. Oil Level" );

// Shore Charging Diagnostics
//
// Initialise all the screen item lists
DiagnosticsMonitor::DiagnosticItems shoreChargingPlugLockCountScreenItems;
//
// Blank labels for now. They will be setup when we know more about electrical systems from the system model.
ElectricalSystemScopeSpecific<DiagnosticTextItem> shoreChargingPlugLockCount( "" );
}

namespace DisplayTypes
{
    // ****************POWER, ULTRA HIGH, BIPOLAR******************
    // Exactly the same range and resolution as HJTypes::Power Ultra High, Bipolar, however represented in kW for display only.
    // Elements of the code-gen type that are not required have been removed, for simplicity.
    // Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution.
    class PowerUltraHighBipolar
    {
    public:
        static constexpr PowerUltraHighBipolar FromHJType( HamJet::Types::HJTypes::PowerUltraHighBipolar value )
        {

            if ( !HamJet::Types::IsValid( value ) )
            {
                return PowerUltraHighBipolar::Values::Error;
            }
            else if ( !HamJet::Types::IsInRange( value ) )
            {
                return PowerUltraHighBipolar::Values::NotFitted;
            }
            else
            {
                // Divide by 1000 as the base type for power is W but we want to show kW
                // Only need kW resolution
                const auto watts = value.ToFloat();
                const auto kilowatts = watts / 1000.0f;
                return HamJet::Data::Utilities::Convert::FloatTo<PowerUltraHighBipolar>( kilowatts );
            }
        }
        static constexpr auto& UnitsASCII = " kW";
        static constexpr auto& Units = u8" kW";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32750 };
        static constexpr Values Maximum{ 32750 };
        static constexpr Values NominalMinimum{ -32750 };
        static constexpr Values NominalMaximum{ 32750 };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString( PowerUltraHighBipolar myPowerUltraHighBipolar )
        {
            switch ( myPowerUltraHighBipolar.BaseValue() )
            {
                case Values::Error:
                    return "Error";
                case Values::NotFitted:
                    return "Not Fitted";
                default:
                    return nullptr;
            }
        }

        template<typename T>
        static constexpr PowerUltraHighBipolar FromConstant( T value )
        {
            return PowerUltraHighBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PowerUltraHighBipolar() : _value( PowerUltraHighBipolar::Values::Error ) {}

        constexpr explicit PowerUltraHighBipolar( BaseT value ) : _value( value ) {}
        constexpr PowerUltraHighBipolar( Values value ) : _value( value ) {}

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch ( _value )
            {
                case PowerUltraHighBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                : fallback;
        }

    protected:
        BaseT _value;
    };
}

// Class Implementation
void DiagnosticsMonitor::Init()
{
    // We're running on an SDU
    DiagnosticItemBase::SetUnitsInclusion( HamJet::Data::Utilities::Convert::UnitsInclusion::Include );

    ClearScreenItems();

    // Update jet sensor fitted status
    for ( uint_fast8_t i = 0; i < Context::PropulsionLineCount(); i++ )
    {
        const auto& propulsionLineData = SDUDisplay::Binding().PropulsionLine[i];
        if ( const auto location = propulsionLineData.PropulsionController.Location;
             IsValid( location ) )
        {
            const bool roleHasSteering = Utilities::RoleHasSteering( propulsionLineData.PropulsionController.JetRole );
            const bool roleHasReverse = Utilities::RoleHasReverse( propulsionLineData.PropulsionController.JetRole );

            {
                propulsionHydraulicOilTemperature[location].SetIsFitted( propulsionLineData.Sensors.HydraulicOilTemperatureSensorIsFitted );
                propulsionHydraulicOilPressure[location].SetIsFitted( propulsionLineData.Sensors.HydraulicOilPressureSensorIsFitted );
                propulsionHydraulicOilLevel[location].SetIsFitted( propulsionLineData.Sensors.HydraulicOilLevelSensorIsFitted );

                propulsionBearingOilTemperature[location].SetIsFitted( propulsionLineData.Sensors.BearingOilTemperatureSensorIsFitted );
                propulsionBearingOilPressure[location].SetIsFitted( propulsionLineData.Sensors.BearingOilPressureSensorIsFitted );
                propulsionBearingOilLevel[location].SetIsFitted( propulsionLineData.Sensors.BearingOilLevelSensorIsFitted );

                propulsionGearboxFeedback[location].SetIsFitted( propulsionLineData.PropulsionController.ShaftEngagementControlIsFitted );

                // Steering and reverse fitted will depend on jet role
                propulsionSteeringDemand[location].SetIsFitted( roleHasSteering );
                propulsionSteeringFeedback[location].SetIsFitted( roleHasSteering );
                propulsionReverseDemand[location].SetIsFitted( roleHasReverse );
                propulsionReverseFeedback[location].SetIsFitted( roleHasReverse );
            }

            {
                // Vessel Summary Screens.
                jetSteeringFeedback[location].SetIsFitted( roleHasSteering );
                jetReverseFeedback[location].SetIsFitted( roleHasReverse );
                shaftSpeed[location].SetIsFitted( true );
                hydraulicOilTemperature[location].SetIsFitted( propulsionLineData.Sensors.HydraulicOilTemperatureSensorIsFitted );
                bearingOilTemperature[location].SetIsFitted( propulsionLineData.Sensors.BearingOilTemperatureSensorIsFitted );
                // PENDING: This whole menu is enabled or disabled, so we don't need any extra IsFitted detection here for now.
                jetOperatingHours[location].SetIsFitted( true );

                // The TitleText is also the label of this diagnostic item which is based on PropilsionLine location and may have "Boost" suffix.
                const char* label = Utilities::ToString( location, propulsionLineData.PropulsionController.JetRole );
                jetSteeringFeedback[location].SetTitleText( label );
                jetReverseFeedback[location].SetTitleText( label );
                shaftSpeed[location].SetTitleText( label );
                hydraulicOilTemperature[location].SetTitleText( label );
                bearingOilTemperature[location].SetTitleText( label );
                jetOperatingHours[location].SetTitleText( label );
            }
        }
    }

    {
        // For phase 1, hard coded to single location
        //
        // Bow Thruster control interface
        AddFittedDiagnosticItem( bowThrusterControlInterfaceScreenItems, bowThrusterDemand );
        AddFittedDiagnosticItem( bowThrusterControlInterfaceScreenItems, bowThrusterRPMFeedback );
        AddFittedDiagnosticItem( bowThrusterControlInterfaceScreenItems, bowThrusterIsDeployed );
        AddFittedDiagnosticItem( bowThrusterControlInterfaceScreenItems, bowThrusterFaultInput );

        // Bow Thruster hydraulic power unit
        AddFittedDiagnosticItem( bowThrusterHydraulicPowerUnitScreenItems, bowThrusterHydraulicOilTemperature );
        AddFittedDiagnosticItem( bowThrusterHydraulicPowerUnitScreenItems, bowThrusterHydraulicOilPressure );
        AddFittedDiagnosticItem( bowThrusterHydraulicPowerUnitScreenItems, bowThrusterHydraulicOilLevel );
    }

    // PENDING: BT: commented code for now as BoostJet branch don't have bow thruster support.
    // PENDING: BT: Multi bow thruster support.
    //// Hard coded index to `0`.
    //if ( Context::BowThrusterCount() != 0 )
    //{
    //    const auto& bowThrusterData = SDUDisplay::Binding().BowThruster[0];
    //    bowThrusterIsDeployed.SetIsFitted( bowThrusterData.Configuration.DeployOutputIsFitted );
    //    bowThrusterFaultInput.SetIsFitted( bowThrusterData.Configuration.FaultInputSensorIsFitted );
    //    bowThrusterHydraulicOilTemperature.SetIsFitted( bowThrusterData.Configuration.HydraulicOilTemperatureSensorIsFitted );
    //    bowThrusterHydraulicOilPressure.SetIsFitted( bowThrusterData.Configuration.HydraulicOilPressureSensorIsFitted );
    //    bowThrusterHydraulicOilLevel.SetIsFitted( bowThrusterData.Configuration.HydraulicOilLevelSensorIsFitted );
    //}
    //
    // Once merged with bow thruster, it should delete this and enable the commented code above.
    bowThrusterIsDeployed.SetIsFitted( false );
    bowThrusterFaultInput.SetIsFitted( false );
    bowThrusterHydraulicOilTemperature.SetIsFitted( false );
    bowThrusterHydraulicOilPressure.SetIsFitted( false );
    bowThrusterHydraulicOilLevel.SetIsFitted( false );

    // Add all diagnostic items. For some sensors, only shown when fitted.
    auto& systemModel = DisplayModelManager::Instance().SystemModel();
    for ( auto& propulsionLine : systemModel.PropulsionLines() )
    {
        if ( const PropulsionLineLocation location = propulsionLine.Item().BoundLocation();
             IsValid( location ) )
        {
            // Steering
            AddFittedDiagnosticItem( propulsionLineSteeringReverseScreenItems[location], propulsionSteeringDemand[location] );
            AddFittedDiagnosticItem( propulsionLineSteeringReverseScreenItems[location], propulsionSteeringFeedback[location] );

            // Reverse
            AddFittedDiagnosticItem( propulsionLineSteeringReverseScreenItems[location], propulsionReverseDemand[location] );
            AddFittedDiagnosticItem( propulsionLineSteeringReverseScreenItems[location], propulsionReverseFeedback[location] );

            // Throttle
            AddFittedDiagnosticItem( propulsionLineEngineAndGearboxScreenItems[location], propulsionThrottleDemand[location] );
            AddFittedDiagnosticItem( propulsionLineEngineAndGearboxScreenItems[location], propulsionActiveThrottleCircuit[location] );

            if ( propulsionGearboxFeedback[location].IsFitted() )
            {
                AddFittedDiagnosticItem( propulsionLineEngineAndGearboxScreenItems[location], propulsionGearboxFeedback[location] );

                AddFittedDiagnosticItem( propulsionLineEngineAndGearboxScreenItems[location], gearboxDriveOutputCurrent[location] );
                AddFittedDiagnosticItem( propulsionLineEngineAndGearboxScreenItems[location], gearboxNeutralOutputCurrent[location] );
                AddFittedDiagnosticItem( propulsionLineEngineAndGearboxScreenItems[location], gearboxBackflushOutputCurrent[location] );
            }

            AddFittedDiagnosticItem( propulsionLineEngineAndGearboxScreenItems[location], propulsionShaftSpeed[location] );

            //Jet Hydraulic sensors.
            AddFittedDiagnosticItem( propulsionLineJetSensorsScreenItems[location], propulsionHydraulicOilTemperature[location] );
            AddFittedDiagnosticItem( propulsionLineJetSensorsScreenItems[location], propulsionHydraulicOilPressure[location] );
            AddFittedDiagnosticItem( propulsionLineJetSensorsScreenItems[location], propulsionHydraulicOilLevel[location] );

            //Jet Bearing sensors.
            AddFittedDiagnosticItem( propulsionLineJetSensorsScreenItems[location], propulsionBearingOilTemperature[location] );
            AddFittedDiagnosticItem( propulsionLineJetSensorsScreenItems[location], propulsionBearingOilPressure[location] );
            AddFittedDiagnosticItem( propulsionLineJetSensorsScreenItems[location], propulsionBearingOilLevel[location] );

            AddFittedDiagnosticItem( propulsionLineElectricMachineScreenItems[location], electricMachineMode[location] );
            AddFittedDiagnosticItem( propulsionLineElectricMachineScreenItems[location], electricMachinePowerOutput[location] );
            AddFittedDiagnosticItem( propulsionLineElectricMachineScreenItems[location], electricMachinePowerFeedback[location] );
            AddFittedDiagnosticItem( propulsionLineElectricMachineScreenItems[location], electricMachineRPMOutput[location] );
            AddFittedDiagnosticItem( propulsionLineElectricMachineScreenItems[location], electricMachineRPMFeedback[location] );


            // Vessel Summary Screens are always added regardless if its fitted.
            SteeringNozzlePositionsScreenItems.Add( jetSteeringFeedback[location] );
            ReverseDuctPositionsScreenItems.Add( jetReverseFeedback[location] );
            ImpellerSpeedsScreenItems.Add( shaftSpeed[location] );
            HydraulicOilTemperatureScreenItems.Add( hydraulicOilTemperature[location] );
            BearingOilTemperatureScreenItems.Add( bearingOilTemperature[location] );
			JetRuntimeScreenItems.Add( jetOperatingHours[location] );
        }
    }

	for ( const auto scope : HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        shoreChargingPlugLockCount[scope].SetTitleText( ToString( scope ) );
        shoreChargingPlugLockCountScreenItems.Add( shoreChargingPlugLockCount[scope] );
    }

    // PENDING! when adding request type diagnostics, have a read on DiagnosticsMonitor::SlowDownUpdateRateIfNeeded!

    // All systems are Go
    _initialisedOK = true;
}

// PENDING: add more arguments - location? area/station/operating position/control set index? GUID?
const NodeNetworkInfo* DiagnosticsMonitor::GetNetworkInfo( DiagnosticProvider diagnosticProvider )
{
    const NodeNetworkInfo* pnetworkInfo = nullptr;
    switch ( diagnosticProvider )
    {
        // To be implemented...
        case DiagnosticProvider::PropulsionLine:
            {
                auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Location() );
                if( ppropulsionLine != nullptr )
                {
                    auto* pnode = GetMuxOwningNodeFromFunctionProvider( ppropulsionLine );
                    if( pnode != nullptr )
                    {
                        pnetworkInfo = pnode->FirstPresentNetworkInfo();
                    }
                }
            }
            break;
        case DiagnosticProvider::JetSteering:
            {
                auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Location() );
                if( ppropulsionLine != nullptr )
                {
                    auto* pnode = GetMuxOwningNodeFromFunctionProvider( ppropulsionLine->JetSteering() );
                    if( pnode != nullptr )
                    {
                        pnetworkInfo = pnode->FirstPresentNetworkInfo();
                    }
                }
            }
            break;
        case DiagnosticProvider::JetReverse:
            {
                auto* ppropulsionLine = SystemModelManager::Instance().SystemModel().FindPropulsionLine( Location() );
                if( ppropulsionLine != nullptr )
                {
                    auto* pnode = GetMuxOwningNodeFromFunctionProvider( ppropulsionLine->JetReverse() );
                    if( pnode != nullptr )
                    {
                        pnetworkInfo = pnode->FirstPresentNetworkInfo();
                    }
                }
            }
            break;
        default:
            _DEBUG_ASSERT_INFO_( false, "DiagnosticProvider not supported in DiagnosticsMonitor::GetNetworkInfo()" );
            break;
    }

    return pnetworkInfo;
}

DiagnosticsMonitor::DiagnosticItems* DiagnosticsMonitor::RelevantDiagnosticItems( uint32_t categoryToGet,
                                                                                  PropulsionLineLocation location /* = PropulsionLineLocation::Unknown */ )
{
    // Its a location based screen items
    switch( static_cast<SDUDiagnosticScreenCategory>(categoryToGet) )
    {
        case SDUDiagnosticScreenCategory::SteeringNozzlePositions:
            return &SteeringNozzlePositionsScreenItems;

        case SDUDiagnosticScreenCategory::ReverseDuctPositions:
            return &ReverseDuctPositionsScreenItems;

        case SDUDiagnosticScreenCategory::ImpellerSpeeds:
            return &ImpellerSpeedsScreenItems;

        case SDUDiagnosticScreenCategory::HydraulicOilTemperature:
            return &HydraulicOilTemperatureScreenItems;

        case SDUDiagnosticScreenCategory::BearingOilTemperature:
            return &BearingOilTemperatureScreenItems;

        case SDUDiagnosticScreenCategory::JetOperatingHours:
            return &JetRuntimeScreenItems;

        case SDUDiagnosticScreenCategory::BowThrusterControlInterface:
            return &bowThrusterControlInterfaceScreenItems;

        case SDUDiagnosticScreenCategory::BowThrusterHydraulicPowerUnit:
            return &bowThrusterHydraulicPowerUnitScreenItems;

        case SDUDiagnosticScreenCategory::PropulsionSteeringAndReverse:
            return IsValid( location ) ? &propulsionLineSteeringReverseScreenItems[location] : nullptr;

        case SDUDiagnosticScreenCategory::PropulsionEngineAndGearbox:
            return IsValid( location ) ? &propulsionLineEngineAndGearboxScreenItems[location] : nullptr;

        case SDUDiagnosticScreenCategory::PropulsionJetSensors:
            return IsValid( location ) ? &propulsionLineJetSensorsScreenItems[location] : nullptr;

        case SDUDiagnosticScreenCategory::PropulsionElectricMachine:
            return IsValid( location ) ? &propulsionLineElectricMachineScreenItems[location] : nullptr;

        case SDUDiagnosticScreenCategory::ShoreChargingPlugLockCount:
            return &shoreChargingPlugLockCountScreenItems;

        case SDUDiagnosticScreenCategory::None:
        default:
            return nullptr;
    }
}

void DisplayDiagnosticsMonitor::HandleIndicationFeedbackUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    if ( const PropulsionLineLocation location = propulsionLine.BoundLocation();
         IsValid( location ) )
    {
        shaftSpeed[location].SetValueFromSource( propulsionLine.IndicationJetShaftSpeedFeedback() );
        jetSteeringFeedback[location].SetValueFromSource( propulsionLine.IndicationSteeringFeedback() );
        jetReverseFeedback[location].SetValueFromSource( propulsionLine.IndicationReverseFeedback() );

        propulsionSteeringFeedback[location].SetValueFromSource( propulsionLine.IndicationSteeringFeedback(), PortString, StbdString );
        propulsionReverseFeedback[location].SetValueFromSource( propulsionLine.IndicationReverseFeedback(), DownString, UpString );
        propulsionShaftSpeed[location].SetValueFromSource( propulsionLine.IndicationJetShaftSpeedFeedback() );
    }
}

void DisplayDiagnosticsMonitor::HandleJetBearingOilSensorsUpdated( JetSteering& owner, const SourceEvents& eventFlags )
{
    if( owner.Parent() != nullptr )
    {
        SystemModels::AVX3::JetSteering& jetSteering = owner;
        if ( const PropulsionLineLocation location = owner.Parent()->BoundLocation();
             IsValid( location ) )
        {
            propulsionBearingOilTemperature[location].SetValueFromSource( jetSteering.BearingOilTemperature() );
            propulsionBearingOilPressure[location].SetValueFromSource( jetSteering.BearingOilPressure() );
            propulsionBearingOilLevel[location].SetValueFromSource( jetSteering.BearingOilLevelOK(),
                                                                    jetSteering.BearingOilLevel().Equals( PercentageShort::NotFitted ) );

            bearingOilTemperature[location].SetValueFromSource( jetSteering.BearingOilTemperature() );
        }
    }
}

void DisplayDiagnosticsMonitor::HandleJetHydraulicOilSensorsUpdated( JetReverse& owner, const SourceEvents& eventFlags )
{
    if( owner.Parent() != nullptr )
    {
        SystemModels::AVX3::JetReverse& jetReverse = owner;
        PropulsionLineLocation location = owner.Parent()->BoundLocation();

        propulsionHydraulicOilTemperature[location].SetValueFromSource( jetReverse.HydraulicOilTemperature() );
        propulsionHydraulicOilPressure[location].SetValueFromSource( jetReverse.HydraulicOilPressure() );
        propulsionHydraulicOilLevel[location].SetValueFromSource( jetReverse.HydraulicOilLevelOK(),
                                                                  jetReverse.HydraulicOilLevel().Equals( PercentageShort::NotFitted ) );

        hydraulicOilTemperature[location].SetValueFromSource( jetReverse.HydraulicOilTemperature() );
    }
}

void DisplayDiagnosticsMonitor::HandleRemotePropulsionDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags )
{
    //PENDING: BT: Do nothing for now until the bowthruster feature is merged.
    //bowThrusterDemand.SetValueFromSource( remoteDemandController.BowThrusterThrustDemand() );
}

void DisplayDiagnosticsMonitor::HandleRemoteGearboxDemandUpdated( RemoteDemandController& remoteDemandController, const SourceEvents& eventFlags )
{
    static PropulsionLineSpecific<GearboxState> previousGearboxState( GearboxState::Unknown );

    for( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
    {
        auto location = iterator.Item().BoundLocation();
        propulsionGearboxFeedback[location].SetValueFromEnumSource( remoteDemandController.RemoteGearboxDemand( location ), GearboxState::Unknown );

        auto gearboxState = remoteDemandController.RemoteGearboxDemand( location ).Value( GearboxState::Unknown );
        if( previousGearboxState[location] != gearboxState )
        {
            previousGearboxState[location] = gearboxState;

            // Rebuild the engine and gearbox screen items to show the correct drive output current.
            propulsionLineEngineAndGearboxScreenItems[location].Clear();

            propulsionLineEngineAndGearboxScreenItems[location].Add( propulsionThrottleDemand[location] );
            propulsionLineEngineAndGearboxScreenItems[location].Add( propulsionActiveThrottleCircuit[location] );

            if( gearboxState == GearboxState::Drive )
            {
                propulsionLineEngineAndGearboxScreenItems[location].Add( propulsionGearboxFeedback[location] );
                propulsionLineEngineAndGearboxScreenItems[location].Add( gearboxDriveOutputCurrent[location] );
            }
            else if( gearboxState == GearboxState::Backflush )
            {
                propulsionLineEngineAndGearboxScreenItems[location].Add( propulsionGearboxFeedback[location] );
                propulsionLineEngineAndGearboxScreenItems[location].Add( gearboxBackflushOutputCurrent[location] );
            }
            else if( gearboxState == GearboxState::Neutral )
            {
                propulsionLineEngineAndGearboxScreenItems[location].Add( propulsionGearboxFeedback[location] );
                propulsionLineEngineAndGearboxScreenItems[location].Add( gearboxNeutralOutputCurrent[location] );
            }
            else
            {
                // nothing to add
            }

            propulsionLineEngineAndGearboxScreenItems[location].Add( propulsionShaftSpeed[location] );
        }
    }
}

void DisplayDiagnosticsMonitor::HandlePropulsionControlResponseUpdated( PropulsionOutputController& propulsionOutputController,
                                                                        const SourceEvents& eventFlags )
{
    if( propulsionOutputController.Parent() != nullptr )
    {
        if( auto location = propulsionOutputController.Parent()->BoundLocation();
            IsValid( location ) )
        {
            propulsionSteeringDemand[location].SetValueFromSource( propulsionOutputController.ControlResponseSteeringOutput(), PortString, StbdString );
            propulsionReverseDemand[location].SetValueFromSource( propulsionOutputController.ControlResponseReverseOutput(), DownString, UpString );
        }
    }
}

void DisplayDiagnosticsMonitor::HandlePropulsionOutputUpdated( PropulsionOutputController& propulsionOutputController,
                                                               const SourceEvents& eventFlags )
{
    if( propulsionOutputController.Parent() != nullptr )
    {
        if( auto location = propulsionOutputController.Parent()->BoundLocation();
            IsValid( location ) )
        {
            propulsionThrottleDemand[location].SetValueFromSource( propulsionOutputController.ThrottleOutput() );
        }
    }
}

void DisplayDiagnosticsMonitor::HandleElectricMachineOutputUpdated( PropulsionOutputController& propulsionOutputController,
                                                                    const SourceEvents& eventFlags )
{
    if ( propulsionOutputController.Parent() != nullptr )
    {
        if ( auto location = propulsionOutputController.Parent()->BoundLocation();
             IsValid( location ) )
        {
            const auto sourcePowervalue = propulsionOutputController.ElectricMachinePowerOutput().Value( HJTypes::PowerUltraHighBipolar::Error );
            const auto displayPowervalue = DisplayTypes::PowerUltraHighBipolar::FromHJType( sourcePowervalue );
            electricMachinePowerOutput[location].SetValueFromValueType( displayPowervalue );
            electricMachineRPMOutput[location].SetValueFromSource( propulsionOutputController.ElectricMachineRPMOutput() );
        }
    }
}

void DisplayDiagnosticsMonitor::HandleElectricMachineFeedbackUpdated( ElectricMachineInterface& owner,
                                                                      const SourceEvents& eventFlags )
{
    if ( owner.Parent() != nullptr )
    {
        if ( auto location = owner.Parent()->BoundLocation(); IsValid( location ) )
        {
            // PENDING - Is this check right? Shouldn't we be handling expiries too to set the values to Error?
            // The other handlers in this class don't have this check.
            if ( eventFlags.LatchedSourceUpdated )
            {
                const auto sourcePowervalue = owner.PowerFeedback().Value( HJTypes::PowerUltraHighBipolar::Error );
                const auto displayPowervalue = DisplayTypes::PowerUltraHighBipolar::FromHJType( sourcePowervalue );
                electricMachinePowerFeedback[location].SetValueFromValueType( displayPowervalue );
                electricMachineMode[location].SetValueFromEnumSource( owner.ModeFeedback(), ElectricMachineMode::Unknown );
                electricMachineRPMFeedback[location].SetValueFromSource( owner.RPMFeedback() );
            }
        }
    }
}

void DisplayDiagnosticsMonitor::HandleJetOperatingTimeUpdated( PropulsionLine& propulsionLine, const SourceEvents& eventFlags )
{
    if ( !IsValid( propulsionLine.BoundLocation() ) )
    {
        return;
    }

    // Special handling to format time as hours
    // PENDING - Build this into the DiagnosticItem class structure if needed elsewhere
    char buffer[DiagnosticItemBase::MaxValueLabelSize];

    const auto operatingTime = propulsionLine.JetOperatingTime().Value( HJTypes::TimeIntervalTremendouslyHighLong::Error );

    // Types' ToString returns nullptr if the value does not correspond to one of the defined "text" values.
    // If the value is not valid then the call to Value above will return Error, so engagedTime
    // must either be a valid numeric value or a defined entry.
    const auto* pvalueString = HJTypes::TimeIntervalTremendouslyHighLong::ToString( operatingTime );
    if ( pvalueString != nullptr )
    {
        HamJet::RTE::Utilities::StringHelper::Copy( buffer, NUM_ELEMS( buffer ), pvalueString );
    }
    else
    {
        uint32_t engagedSeconds = ToInteger<uint32_t>( operatingTime );
        // We want to display hours, rounded down
        uint32_t engagedHours = engagedSeconds / 3600u;

        HamJet::RTE::Utilities::StringHelper::Format( buffer, NUM_ELEMS( buffer ), "%u h", engagedHours );
    }

    jetOperatingHours[propulsionLine.BoundLocation()].SetValueText( buffer );
}

void DisplayDiagnosticsMonitor::HandleShoreChargingLockCountUpdated( ElectricalSystem& electricalSystem, const SourceEvents& eventFlags )
{
    static_assert( HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem == 1,
                   "Implementation only supports 1 inlet per electrical system" );

    // We may have multiple representations of the same ElectricalSystem in the model
    // This update will have come from one of them, but to avoid flip-flopping if they're
    // reporting different values or one has gone dysfunctional, we report the highest in-range value.
    // PENDING - It would be better to do this on Tick to avoid updating multiple time.
    // But since we only expect the ShoreChargingLockCount to update once per second, this isn't too bad
    HJTypes::ValidatedUInt16 lockCountToReport = HJTypes::ValidatedUInt16::Error;
    for ( const auto& system : ElectricalSystemLookup::ElectricalSystems( electricalSystem.Scope() ) )
    {

        const auto systemLockCount = system.Item2->ShoreChargingPlugLockCount( 0 ).Value( HJTypes::ValidatedUInt16::Error );
        if ( IsInRange( systemLockCount ) &&
             ( !IsInRange( lockCountToReport ) || systemLockCount > lockCountToReport ) )
        {
            lockCountToReport = systemLockCount;
        }
    }

    shoreChargingPlugLockCount[electricalSystem.Scope()].SetValueFromValueType( lockCountToReport );
}


void DiagnosticsMonitor::ClearScreenItems()
{
    // Clear all screen items
    SteeringNozzlePositionsScreenItems.Clear();
    ReverseDuctPositionsScreenItems.Clear();
    ImpellerSpeedsScreenItems.Clear();
    HydraulicOilTemperatureScreenItems.Clear();
    BearingOilTemperatureScreenItems.Clear();
    JetRuntimeScreenItems.Clear();

    propulsionLineSteeringReverseScreenItems.ForAll( []( DiagnosticsMonitor::DiagnosticItems& item ) -> void { item.Clear(); } );
    propulsionLineElectricMachineScreenItems.ForAll( []( DiagnosticsMonitor::DiagnosticItems& item ) -> void { item.Clear(); } );
    propulsionLineEngineAndGearboxScreenItems.ForAll( []( DiagnosticsMonitor::DiagnosticItems& item ) -> void { item.Clear(); } );
    propulsionLineJetSensorsScreenItems.ForAll( []( DiagnosticsMonitor::DiagnosticItems& item ) -> void { item.Clear(); } );


    bowThrusterControlInterfaceScreenItems.Clear();
    bowThrusterHydraulicPowerUnitScreenItems.Clear();

    shoreChargingPlugLockCountScreenItems.Clear();

    propulsionHydraulicOilTemperature.ForAll( []( DiagnosticTextItem& item ) -> void { item.SetIsFitted( false ); } );
    propulsionHydraulicOilPressure.ForAll( []( DiagnosticTextItem& item ) -> void { item.SetIsFitted( false ); } );
    propulsionHydraulicOilLevel.ForAll( []( DiagnosticTextItem& item ) -> void { item.SetIsFitted( false ); } );

    propulsionBearingOilTemperature.ForAll( []( DiagnosticTextItem& item ) -> void { item.SetIsFitted( false ); } );
    propulsionBearingOilPressure.ForAll( []( DiagnosticTextItem& item ) -> void { item.SetIsFitted( false ); } );
    propulsionBearingOilLevel.ForAll( []( DiagnosticTextItem& item ) -> void { item.SetIsFitted( false ); } );

    bowThrusterFaultInput.SetIsFitted( false );
    bowThrusterHydraulicOilTemperature.SetIsFitted( false );
    bowThrusterHydraulicOilLevel.SetIsFitted( false );

    gearboxOutputCurrent.SetAll( nullptr );
}
