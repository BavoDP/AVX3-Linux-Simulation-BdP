using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class VesselUsage : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public VesselUsage()
        {
            this.VesselType = new EnumDataValue<VesselType>();
            this.ApproximateHoursPerDayAtFullPower = new NumericDataValue<ValidatedUInt32, ValidatedUInt32.Values>();
            this.ExpectedOperatingHoursPerYear = new NumericDataValue<ValidatedUInt32, ValidatedUInt32.Values>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "VesselType" )]
        public EnumDataValue<VesselType> VesselType { get; set; }

        [XmlElement( "ApproximateHoursPerDayAtFullPower" )]
        public NumericDataValue<ValidatedUInt32, ValidatedUInt32.Values> ApproximateHoursPerDayAtFullPower { get; set; }

        [XmlElement( "ExpectedOperatingHoursPerYear" )]
        public NumericDataValue<ValidatedUInt32, ValidatedUInt32.Values> ExpectedOperatingHoursPerYear { get; set; }
    }
}
