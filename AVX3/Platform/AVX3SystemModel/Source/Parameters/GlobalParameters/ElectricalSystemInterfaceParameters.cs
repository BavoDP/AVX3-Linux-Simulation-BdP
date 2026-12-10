using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using HamJet.Models.Support;
using System.Collections.Generic;
using HamJet.Diagnostics.App;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ElectricalSystemInterfaceParameters
    {
        private const bool _Trace = true;

        private static HJTypes.Discrete _defaultEthernetUseAutoNegotiation;
        private static HJTypes.DuplexMode _defaultEthernetDuplexMode;
        private static HJTypes.EthernetSpeed _defaultEthernetSpeed;

        // PENDING - What should the defaults be? These are the same as the
        // defaults in ESIUControlInterfaceParameters, and are based on the IP address configuration on Aria
        private static readonly HJTypes.IPv4Address _DefaultIPAddress = new HJTypes.IPv4Address { Address0 = 192, Address1 = 168, Address2 = 1, Address3 = 10 };
        private static readonly HJTypes.IPv4Address _DefaultIPNetworkMask = new HJTypes.IPv4Address { Address0 = 255, Address1 = 255, Address2 = 255, Address3 = 0 };
        private static readonly HJTypes.IPv4Address _DefaultIPGateway = new HJTypes.IPv4Address { Address0 = 192, Address1 = 168, Address2 = 1, Address3 = 0 };

        // PENDING - InvalidIPAddress should come from Types codegen
        private static readonly HJTypes.IPv4Address _InvalidIPAddress = new HJTypes.IPv4Address { Address0 = 0, Address1 = 0, Address2 = 0, Address3 = 0 };
        private static readonly HJTypes.IPv4Address _DefaultECSIPAddress = _InvalidIPAddress;
        private static uint _defaultECSModbusTCPPort;
        private static readonly HJTypes.IPv4Address _DefaultBSCIPAddress = _InvalidIPAddress;
        private static uint _defaultBSCModbusTCPPort;

        private static HJTypes.PercentageBipolar _defaultSOCFullLimit;
        private static HJTypes.PercentageBipolar _defaultSOCLowLimit;
        private static HJTypes.PercentageBipolar _defaultSOCLowLowLimit;
        private static HJTypes.BatteryConnectionMode _defaultBatteryConnectionMode;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ElectricalSystemInterfaceParameters()
        {
            SetDefaultValues();
            this.EthernetUseAutonegotiation = new EnumDataValue<HJTypes.Discrete>( _defaultEthernetUseAutoNegotiation );
            this.EthernetDuplexMode = new EnumDataValue<HJTypes.DuplexMode>( _defaultEthernetDuplexMode );
            this.EthernetSpeed = new EnumDataValue<HJTypes.EthernetSpeed>( _defaultEthernetSpeed );

            this.IPAddress = new IPv4AddressDataValue( _DefaultIPAddress );
            this.IPNetworkMask = new IPv4AddressDataValue( _DefaultIPNetworkMask );
            this.IPGateway = new IPv4AddressDataValue( _DefaultIPGateway );

            this.ECSIPAddress = new IPv4AddressDataValue( _DefaultECSIPAddress );
            this.ECSModbusTCPPort = new UnsignedIntegerDataValue( _defaultECSModbusTCPPort );

            this.BSCIPAddress = new IPv4AddressDataValue( _DefaultBSCIPAddress );
            this.BSCModbusTCPPort = new UnsignedIntegerDataValue( _defaultBSCModbusTCPPort );

            this.SOCFullLimit = new NumericDataValue<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values>( _defaultSOCFullLimit );
            this.SOCLowLimit = new NumericDataValue<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values>( _defaultSOCLowLimit );
            this.SOCLowLowLimit = new NumericDataValue<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values>( _defaultSOCLowLowLimit );
            this.BatteryConnectionMode = new EnumDataValue<HJTypes.BatteryConnectionMode>( _defaultBatteryConnectionMode );

            this.J1939InterfaceParameters = new J1939InterfaceParameters();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "Index" )]
        public uint Index { get; set; }

        [XmlElement("EthernetUseAutonegotiation")]
        public EnumDataValue<HJTypes.Discrete> EthernetUseAutonegotiation { get; set; }

        [XmlElement("EthernetDuplexMode")]
        public EnumDataValue<HJTypes.DuplexMode> EthernetDuplexMode { get; set; }

        [XmlElement("EthernetSpeed")]
        public EnumDataValue<HJTypes.EthernetSpeed> EthernetSpeed { get; set; }

        [XmlElement("IPAddress")]
        public IPv4AddressDataValue IPAddress { get; set; }

        [XmlElement("IPNetworkMask")]
        public IPv4AddressDataValue IPNetworkMask { get; set; }

        [XmlElement("IPGateway")]
        public IPv4AddressDataValue IPGateway { get; set; }

        [XmlElement("ECSIPAddress")]
        public IPv4AddressDataValue ECSIPAddress { get; set; }

        [XmlElement("ECSModbusTCPPort")]
        public UnsignedIntegerDataValue ECSModbusTCPPort { get; set; }

        [XmlElement("BSCIPAddress")]
        public IPv4AddressDataValue BSCIPAddress { get; set; }

        [XmlElement("BSCModbusTCPPort")]
        public UnsignedIntegerDataValue BSCModbusTCPPort { get; set; }

        [XmlElement("SOCFullLimit")]
        public NumericDataValue<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values> SOCFullLimit { get; set; }

        [XmlElement("SOCLowLimit")]
        public NumericDataValue<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values> SOCLowLimit { get; set; }

        [XmlElement("SOCLowLowLimit")]
        public NumericDataValue<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values> SOCLowLowLimit { get; set; }

        [XmlElement("BatteryConnectionMode")]
        public EnumDataValue<HJTypes.BatteryConnectionMode> BatteryConnectionMode { get; set; }

        [XmlElement("J1939InterfaceParameters")]
        public J1939InterfaceParameters J1939InterfaceParameters { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.EthernetUseAutonegotiation.IsEnumDefault)
            {
                this.EthernetUseAutonegotiation.AssignDefaultValue( _defaultEthernetUseAutoNegotiation );
            }
            if ( this.EthernetDuplexMode.IsEnumDefault )
            {
                this.EthernetDuplexMode.AssignDefaultValue( _defaultEthernetDuplexMode );
            }
            if ( this.EthernetSpeed.IsEnumDefault )
            {
                this.EthernetSpeed.AssignDefaultValue( _defaultEthernetSpeed );
            }
            if ( this.IPAddress.IsIPv4AddressDefault )
            {
                this.IPAddress.AssignDefaultValue( _DefaultIPAddress );
            }
            if ( this.IPNetworkMask.IsIPv4AddressDefault )
            {
                this.IPNetworkMask.AssignDefaultValue( _DefaultIPNetworkMask );
            }
            if ( this.IPGateway.IsIPv4AddressDefault )
            {
                this.IPGateway.AssignDefaultValue( _DefaultIPGateway );
            }
            if ( this.ECSIPAddress.IsIPv4AddressDefault )
            {
                this.ECSIPAddress.AssignDefaultValue( _DefaultECSIPAddress );
            }
            if ( this.ECSModbusTCPPort.IsDefault )
            {
                this.ECSModbusTCPPort.AssignDefaultValue( _defaultECSModbusTCPPort );
            }
            if ( this.BSCIPAddress.IsIPv4AddressDefault )
            {
                this.BSCIPAddress.AssignDefaultValue( _DefaultBSCIPAddress );
            }
            if ( this.BSCModbusTCPPort.IsDefault )
            {
                this.BSCModbusTCPPort.AssignDefaultValue( _defaultBSCModbusTCPPort );
            }
            if ( this.SOCFullLimit.IsNumericTypeDefault )
            {
                this.SOCFullLimit.AssignDefaultValue( _defaultSOCFullLimit );
            }
            if ( this.SOCLowLimit.IsNumericTypeDefault )
            {
                this.SOCLowLimit.AssignDefaultValue( _defaultSOCLowLimit );
            }
            if ( this.SOCLowLowLimit.IsNumericTypeDefault )
            {
                this.SOCLowLowLimit.AssignDefaultValue( _defaultSOCLowLowLimit );
            }
            if ( this.BatteryConnectionMode.IsEnumDefault )
            {
                this.BatteryConnectionMode.AssignDefaultValue( _defaultBatteryConnectionMode );
            }

            this.J1939InterfaceParameters.UpdateDefaultedParameters();
        }

        public List<SystemParameterPair> PairWith( ElectricalSystemInterfaceParameters parameters )
        {
            var parameterPairs = new List<SystemParameterPair>();

            parameterPairs.Add( new SystemParameterPair( "Ethernet Use Autonegotiation", this.EthernetUseAutonegotiation, parameters.EthernetUseAutonegotiation ) );
            parameterPairs.Add( new SystemParameterPair( "Ethernet Duplex Mode", this.EthernetDuplexMode, parameters.EthernetDuplexMode ) );
            parameterPairs.Add( new SystemParameterPair( "Ethernet Speed", this.EthernetSpeed, parameters.EthernetSpeed ) );
            parameterPairs.Add( new SystemParameterPair( "IP Address", this.IPAddress, parameters.IPAddress ) );
            parameterPairs.Add( new SystemParameterPair( "IP Network Mask", this.IPNetworkMask, parameters.IPNetworkMask ) );
            parameterPairs.Add( new SystemParameterPair( "IP Gateway", this.IPGateway, parameters.IPGateway ) );
            parameterPairs.Add( new SystemParameterPair( "ECS IP Address", this.ECSIPAddress, parameters.ECSIPAddress ) );
            parameterPairs.Add( new SystemParameterPair( "ECS Modbus TCP Port", this.ECSModbusTCPPort, parameters.ECSModbusTCPPort ) );
            parameterPairs.Add( new SystemParameterPair( "BSC IP Address", this.ECSIPAddress, parameters.BSCIPAddress ) );
            parameterPairs.Add( new SystemParameterPair( "BSC Modbus TCP Port", this.ECSModbusTCPPort, parameters.BSCModbusTCPPort ) );
            parameterPairs.Add( new SystemParameterPair( "SOC Full Limit", this.SOCFullLimit, parameters.SOCFullLimit ) );
            parameterPairs.Add( new SystemParameterPair( "SOC Low Limit", this.SOCLowLimit, parameters.SOCLowLimit ) );
            parameterPairs.Add( new SystemParameterPair( "SOC Low Low Limit", this.SOCLowLowLimit, parameters.SOCLowLowLimit ) );

            return parameterPairs;
        }

        private static void SetDefaultValues( )
        {
            _defaultEthernetUseAutoNegotiation = ParameterDefaults.EnumDefault<HJTypes.Discrete>( "EthernetInterface", "UseAutonegotiation" );

            _defaultEthernetDuplexMode = ParameterDefaults.EnumDefault <HJTypes.DuplexMode>( "EthernetInterface", "DuplexMode" );

            _defaultEthernetSpeed = ParameterDefaults.EnumDefault<HJTypes.EthernetSpeed>( "EthernetInterface", "Speed" );

            _defaultSOCFullLimit = (HJTypes.PercentageBipolar)ParameterDefaults.NumericDefault<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values>( "ElectricalControlSystem", "SOCFullLimit" );

            _defaultSOCLowLimit = (HJTypes.PercentageBipolar)ParameterDefaults.NumericDefault<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values>( "ElectricalControlSystem", "SOCLowLimit" );

            _defaultSOCLowLowLimit = (HJTypes.PercentageBipolar)ParameterDefaults.NumericDefault<HJTypes.PercentageBipolar, HJTypes.PercentageBipolar.Values>( "ElectricalControlSystem", "SOCLowLowLimit" );

            _defaultBatteryConnectionMode = ParameterDefaults.EnumDefault<HJTypes.BatteryConnectionMode>( "ElectricalControlSystem", "BatteryConnectionMode" );

            _defaultBSCModbusTCPPort = (uint)ParameterDefaults.UnsignedNumericDefault( "BatterySystemController", "ModbusTCPPort" );

            _defaultECSModbusTCPPort = (uint)ParameterDefaults.UnsignedNumericDefault( "ElectricalControlSystem", "ModbusTCPPort" );
        }
    }
}