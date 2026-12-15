using System.Xml.Serialization;

using HamJet.Types.HJTypes;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    /// <summary>
    /// Class to represent the Power developed by the Engine at a specified RPM
    /// </summary>
    public class EnginePower : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public EnginePower()
        {
            this.Power = new NumericDataValue<PowerTremendouslyHighLong, PowerTremendouslyHighLong.Values>();
            this.RPM = new NumericDataValue<RPM, RPM.Values>();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public EnginePower( EnginePower source, bool? isOwnedByPLSRepo = null )
        {
            this.Power = new NumericDataValue<PowerTremendouslyHighLong, PowerTremendouslyHighLong.Values>( source.Power, isOwnedByPLSRepo );
            this.RPM = new NumericDataValue<RPM, RPM.Values>( source.RPM, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "Power" )]
        public NumericDataValue<PowerTremendouslyHighLong, PowerTremendouslyHighLong.Values> Power { get; set; }

        [XmlElement( "RPM" )]
        public NumericDataValue<RPM, RPM.Values> RPM { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public void UpdateFrom( EnginePower source )
        {
            this.Power.Value = source.Power.Value;
            this.Power.IsOwnedByPLSRepo = source.Power.IsOwnedByPLSRepo;
            this.RPM.Value = source.RPM.Value;
            this.RPM.IsOwnedByPLSRepo = source.RPM.IsOwnedByPLSRepo;
        }

        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.Power.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.RPM.IsOwnedByPLSRepo = isOwnedByPLSRepo;
        }
    }
}