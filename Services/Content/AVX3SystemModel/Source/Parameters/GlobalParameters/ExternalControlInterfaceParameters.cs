using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Types.XCTypes;
using HJTypes = HamJet.Types.HJTypes;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class PropulsionLineAddressParameters
    {
        private const Address.Values _DefaultAddress = Address.Values.Global;

        public PropulsionLineAddressParameters()
        {
            this.Index = UInt32.MaxValue;
            this.WaterjetAddress = new NumericDataValue<Address, Address.Values>( _DefaultAddress );
            this.EngineAddress = new NumericDataValue<Address, Address.Values>( _DefaultAddress );
        }

        [XmlElement( "Index" )]
        public uint Index { get; set; }

        [XmlElement( "WaterjetAddress" )]
        public NumericDataValue<Address, Address.Values> WaterjetAddress { get; set; }

        [XmlElement( "EngineAddress" )]
        public NumericDataValue<Address, Address.Values> EngineAddress { get; set; }

        public void UpdateDefaultedParameters()
        {
            if ( this.WaterjetAddress.IsNumericTypeDefault )
            {
                this.WaterjetAddress.AssignDefaultValue( _DefaultAddress );
            }

            if ( this.EngineAddress.IsNumericTypeDefault )
            {
                this.EngineAddress.AssignDefaultValue( _DefaultAddress );
            }
        }
    }


    public class StationAddressParameters
    {
        private const Address.Values _DefaultAddress = Address.Values.Global;

        public StationAddressParameters()
        {
            this.Index = UInt32.MaxValue;
            this.StationAddress = new NumericDataValue<Address, Address.Values>( _DefaultAddress );
        }

        [XmlElement( "Index" )]
        public uint Index { get; set; }

        [XmlElement( "StationAddress" )]
        public NumericDataValue<Address, Address.Values> StationAddress { get; set; }

        public void UpdateDefaultedParameters()
        {
            if ( this.StationAddress.IsNumericTypeDefault )
            {
                this.StationAddress.AssignDefaultValue( _DefaultAddress );
            }
        }
    }

    public class J1939InterfaceParameters
    {
        private const bool _DefaultArbitraryAddressCapable = false;
        private const Address.Values _DefaultLowestArbitraryAddress = Address.Values.First;
        private const Address.Values _DefaultHighestArbitraryAddress = Address.Values.LastAssigned;
        private const Address.Values _DefaultPreferredArbitraryAddress = Address.Values.XCI1;
        // Default the CAN Terminator to OFF - this is likely to cause the least problems
        private const HJTypes.Discrete _DefaultCANTermination = HJTypes.Discrete.Off;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public J1939InterfaceParameters()
        {
            this.ArbitraryAddressCapable = new BooleanDataValue( _DefaultArbitraryAddressCapable );
            this.LowestArbitraryAddress = new NumericDataValue<Address, Address.Values>( _DefaultLowestArbitraryAddress );
            this.HighestArbitraryAddress = new NumericDataValue<Address, Address.Values>( _DefaultHighestArbitraryAddress );
            this.PreferredArbitraryAddress = new NumericDataValue<Address, Address.Values>( _DefaultPreferredArbitraryAddress );
            this.CANTermination = new EnumDataValue<HJTypes.Discrete>( _DefaultCANTermination );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "ArbitraryAddressCapable" )]
        public BooleanDataValue ArbitraryAddressCapable { get; set; }

        [XmlElement( "LowestArbitraryAddress" )]
        public NumericDataValue<Address, Address.Values> LowestArbitraryAddress { get; set; }

        [XmlElement( "HighestArbitraryAddress" )]
        public NumericDataValue<Address, Address.Values> HighestArbitraryAddress { get; set; }

        [XmlElement( "PreferredArbitraryAddress" )]
        public NumericDataValue<Address, Address.Values> PreferredArbitraryAddress { get; set; }

        [XmlElement( "CANTermination" )]
        public EnumDataValue<HJTypes.Discrete> CANTermination { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateDefaultedParameters()
        {
            if ( this.ArbitraryAddressCapable.IsBooleanDefault )
            {
                this.ArbitraryAddressCapable.AssignDefaultValue( _DefaultArbitraryAddressCapable );
            }

            if ( this.LowestArbitraryAddress.IsNumericTypeDefault )
            {
                this.LowestArbitraryAddress.AssignDefaultValue( _DefaultLowestArbitraryAddress );
            }

            if ( this.HighestArbitraryAddress.IsNumericTypeDefault )
            {
                this.HighestArbitraryAddress.AssignDefaultValue( _DefaultHighestArbitraryAddress );
            }

            if ( this.PreferredArbitraryAddress.IsNumericTypeDefault )
            {
                this.PreferredArbitraryAddress.AssignDefaultValue( _DefaultPreferredArbitraryAddress );
            }

            if ( this.CANTermination.IsEnumDefault )
            {
                this.CANTermination.AssignDefaultValue( _DefaultCANTermination );
            }

        }
    }

    public class ExternalControlInterfaceParameters : J1939InterfaceParameters
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ExternalControlInterfaceParameters()
        {
            this.StationAddressCollection = new Collection<StationAddressParameters>();
            this.PropulsionLineAddressCollection = new Collection<PropulsionLineAddressParameters>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        [XmlArray( "StationAddressCollection" )]
        [XmlArrayItem( "StationAddressParameters" )]
        public Collection<StationAddressParameters> StationAddressCollection { get; set; }

        [XmlArray( "PropulsionLineAddressCollection" )]
        [XmlArrayItem( "PropulsionLineAddressParameters" )]
        public Collection<PropulsionLineAddressParameters> PropulsionLineAddressCollection { get; set; }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public new void UpdateDefaultedParameters()
        {
            base.UpdateDefaultedParameters();

            foreach ( StationAddressParameters station in this.StationAddressCollection )
            {
                station.UpdateDefaultedParameters();
            }

            foreach ( PropulsionLineAddressParameters propulsionline in this.PropulsionLineAddressCollection )
            {
                propulsionline.UpdateDefaultedParameters();
            }
        }
    }
}