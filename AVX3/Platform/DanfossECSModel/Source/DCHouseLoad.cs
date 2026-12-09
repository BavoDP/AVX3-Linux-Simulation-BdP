using System.Collections.ObjectModel;
using System.Linq;
using System.Xml.Serialization;
using HamJet.Models.Support;


namespace HamJet.Models.SystemModels.DanfossECS
{
    public class DCHouseLoad : IndexedModbusSystemFunction
    {
        private ModbusSystemFunctionCollection<Filter> _filters = new ModbusSystemFunctionCollection<Filter>();
        private ModbusSystemFunctionCollection<DCDCConverter> _dcdcConverters = new ModbusSystemFunctionCollection<DCDCConverter>();

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore]
        public override string Name => $"DC House Load [{Index}]";

        [XmlIgnore]
        public FilterLayout FilterLayout { get; set; }

        [XmlIgnore]
        public DCDCConverterLayout DCDCConverterLayout { get; set; }

        [XmlArray( "Filters" )]
        [XmlArrayItem( "Filter" )]
        public Collection<Filter> Filters
        {
            get
            {
                _filters.SetIndices();
                _filters.ToList().ForEach(
                    filter =>
                    {
                        filter.Layout = FilterLayout;
                    } );
                return _filters;
            }
        }

        [XmlArray( "DCDCConverters" )]
        [XmlArrayItem( "DCDCConverter" )]
        public Collection<DCDCConverter> DCDCConverters
        {
            get
            {
                _dcdcConverters.SetIndices();
                _dcdcConverters.ToList().ForEach(
                    dcdcConverter =>
                    {
                        dcdcConverter.Layout = DCDCConverterLayout;
                    } );
                return _dcdcConverters;
            }
        }
    }
}
