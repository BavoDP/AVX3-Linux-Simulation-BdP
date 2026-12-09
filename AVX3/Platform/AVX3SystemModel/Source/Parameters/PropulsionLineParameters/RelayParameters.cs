using System.Xml.Serialization;
using System.Collections.Generic;

using HamJet.Types.HJTypes;
using HamJet.Models.Support;
using HamJet.Diagnostics.App;
// PENDING CAP - Delete file, these are now PG parameters
namespace HamJet.Models.SystemModels.AVX3
{
    public class RelayParameters
    {
        private const bool _Trace = true;

        private static SwitchState _defaultSwitchActiveState;
        private static RelayFunction _defaultRelayFunction;

        //////////////////////////////////////////////////////////////////////////
        //// Constructors
        //////////////////////////////////////////////////////////////////////////
        public RelayParameters()
        {
            SetDefaultValues();
            this.AuxiliaryRelay1Function = new EnumDataValue<RelayFunction>( _defaultRelayFunction );
            this.AuxiliaryRelay1ActiveState = new EnumDataValue<SwitchState>( _defaultSwitchActiveState );
            this.AuxiliaryRelay2Function = new EnumDataValue<RelayFunction>( _defaultRelayFunction );
            this.AuxiliaryRelay2ActiveState = new EnumDataValue<SwitchState>( _defaultSwitchActiveState );
            this.IdleSwitch1Function = new EnumDataValue<RelayFunction>( _defaultRelayFunction );
            this.IdleSwitch1ActiveState = new EnumDataValue<SwitchState>( _defaultSwitchActiveState );
            this.IdleSwitch2Function = new EnumDataValue<RelayFunction>( _defaultRelayFunction );
            this.IdleSwitch2ActiveState = new EnumDataValue<SwitchState>( _defaultSwitchActiveState );
        }

        //////////////////////////////////////////////////////////////////////////
        //// Exposed Data
        //////////////////////////////////////////////////////////////////////////
        [XmlElement( "AuxiliaryRelay1Function" )]
        public EnumDataValue<RelayFunction> AuxiliaryRelay1Function { get; set; }

        [XmlElement( "AuxiliaryRelay1ActiveState" )]
        public EnumDataValue<SwitchState> AuxiliaryRelay1ActiveState { get; set; }

        [XmlElement( "AuxiliaryRelay2Function" )]
        public EnumDataValue<RelayFunction> AuxiliaryRelay2Function { get; set; }

        [XmlElement( "AuxiliaryRelay2ActiveState" )]
        public EnumDataValue<SwitchState> AuxiliaryRelay2ActiveState { get; set; }

        [XmlElement( "IdleSwitch1Function" )]
        public EnumDataValue<RelayFunction> IdleSwitch1Function { get; set; }

        [XmlElement( "IdleSwitch1ActiveState" )]
        public EnumDataValue<SwitchState> IdleSwitch1ActiveState { get; set; }

        [XmlElement( "IdleSwitch2Function" )]
        public EnumDataValue<RelayFunction> IdleSwitch2Function { get; set; }

        [XmlElement( "IdleSwitch2ActiveState" )]
        public EnumDataValue<SwitchState> IdleSwitch2ActiveState { get; set; }

        //////////////////////////////////////////////////////////////////////////
        //// Public Routines
        //////////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.AuxiliaryRelay1Function.IsEnumDefault )
            {
                this.AuxiliaryRelay1Function.AssignDefaultValue( _defaultRelayFunction );
            }
            if ( this.AuxiliaryRelay1ActiveState.IsEnumDefault )
            {
                this.AuxiliaryRelay1ActiveState.AssignDefaultValue( _defaultSwitchActiveState );
            }

            if ( this.AuxiliaryRelay2Function.IsEnumDefault )
            {
                this.AuxiliaryRelay2Function.AssignDefaultValue( _defaultRelayFunction );
            }
            if ( this.AuxiliaryRelay2ActiveState.IsEnumDefault )
            {
                this.AuxiliaryRelay2ActiveState.AssignDefaultValue( _defaultSwitchActiveState );
            }

            if ( this.IdleSwitch1Function.IsEnumDefault )
            {
                this.IdleSwitch1Function.AssignDefaultValue( _defaultRelayFunction );
            }
            if ( this.IdleSwitch1ActiveState.IsEnumDefault )
            {
                this.IdleSwitch1ActiveState.AssignDefaultValue( _defaultSwitchActiveState );
            }

            if ( this.IdleSwitch2Function.IsEnumDefault )
            {
                this.IdleSwitch2Function.AssignDefaultValue( _defaultRelayFunction );
            }
            if ( this.IdleSwitch2ActiveState.IsEnumDefault )
            {
                this.IdleSwitch2ActiveState.AssignDefaultValue( _defaultSwitchActiveState );
            }
        }

        public List<SystemParameterPair> PairWith( RelayParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "AuxiliaryRelay1Function",
                                                         this.AuxiliaryRelay1Function,
                                                         parameters.AuxiliaryRelay1Function,
                                                         "Relays" ) );
            parameterPairs.Add( new SystemParameterPair( "AuxiliaryRelay1ActiveState",
                                                         this.AuxiliaryRelay1ActiveState,
                                                         parameters.AuxiliaryRelay1ActiveState ) );

            parameterPairs.Add( new SystemParameterPair( "AuxiliaryRelay2Function",
                                                         this.AuxiliaryRelay2Function,
                                                         parameters.AuxiliaryRelay2Function ) );
            parameterPairs.Add( new SystemParameterPair( "AuxiliaryRelay2ActiveState ",
                                                         this.AuxiliaryRelay2ActiveState,
                                                         parameters.AuxiliaryRelay2ActiveState ) );

            parameterPairs.Add( new SystemParameterPair( "IdleSwitch1Function",
                                                         this.IdleSwitch1Function,
                                                         parameters.IdleSwitch1Function ) );
            parameterPairs.Add( new SystemParameterPair( "IdleSwitch1ActiveState",
                                                         this.IdleSwitch1ActiveState,
                                                         parameters.IdleSwitch1ActiveState ) );

            parameterPairs.Add( new SystemParameterPair( "IdleSwitch2Function",
                                                         this.IdleSwitch2Function,
                                                         parameters.IdleSwitch2Function ) );
            parameterPairs.Add( new SystemParameterPair( "IdleSwitch2ActiveState ",
                                                         this.IdleSwitch2ActiveState,
                                                         parameters.IdleSwitch2ActiveState ) );
            return parameterPairs;
        }

        private static void SetDefaultValues()
        {
            // There are multiple switch active state defaults - which should all match - but we only use one here
            _defaultSwitchActiveState = ParameterDefaults.EnumDefault<SwitchState>( "PropulsionLineRelay", "AuxiliaryRelay1ActiveState" );
            if ( !_defaultSwitchActiveState.Equals( ParameterDefaults.EnumDefault<SwitchState>( "PropulsionLineRelay", "AuxiliaryRelay2ActiveState" ) ) ||
                !_defaultSwitchActiveState.Equals( ParameterDefaults.EnumDefault<SwitchState>( "PropulsionLineRelay", "IdleSwitch1ActiveState" ) ) ||
                !_defaultSwitchActiveState.Equals( ParameterDefaults.EnumDefault<SwitchState>( "PropulsionLineRelay", "IdleSwitch2ActiveState" ) ) )
            {
                _defaultSwitchActiveState = SwitchState.Invalid;
            }

            // There are multiple switch function defaults - which should all match - but we only use one here
            _defaultRelayFunction = ParameterDefaults.EnumDefault<RelayFunction>( "PropulsionLineRelay", "AuxiliaryRelay1Function" );
            if ( !_defaultRelayFunction.Equals( ParameterDefaults.EnumDefault<RelayFunction>( "PropulsionLineRelay", "AuxiliaryRelay2Function" ) ) ||
                !_defaultRelayFunction.Equals( ParameterDefaults.EnumDefault<RelayFunction>( "PropulsionLineRelay", "IdleSwitch1Function" ) ) ||
                !_defaultRelayFunction.Equals( ParameterDefaults.EnumDefault<RelayFunction>( "PropulsionLineRelay", "IdleSwitch2Function" ) ) )
            {
                _defaultRelayFunction = RelayFunction.NotFitted;
            }
        }
    }
}