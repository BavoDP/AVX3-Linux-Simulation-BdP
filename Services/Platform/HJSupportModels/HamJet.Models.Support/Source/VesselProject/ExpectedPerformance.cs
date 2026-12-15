using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support.VesselProjects
{
    public class ExpectedPerformance : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public ExpectedPerformance()
        {
            this.VesselSpeedWithMaximumPowerInput = new ExpectedVesselSpeeds();
            this.VesselSpeedWithContinuousPowerInput = new ExpectedVesselSpeeds();
            this.HullResistanceDataStatus = new HullResistanceDataStatus();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public ExpectedPerformance( ExpectedPerformance source, bool? isOwnedByPLSRepo = null )
        {
            this.VesselSpeedWithMaximumPowerInput = new ExpectedVesselSpeeds( source.VesselSpeedWithMaximumPowerInput, isOwnedByPLSRepo );
            this.VesselSpeedWithContinuousPowerInput = new ExpectedVesselSpeeds( source.VesselSpeedWithContinuousPowerInput, isOwnedByPLSRepo );
            this.HullResistanceDataStatus = new HullResistanceDataStatus( source.HullResistanceDataStatus, isOwnedByPLSRepo );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "VesselSpeedWithMaximumPowerInput" )]
        public ExpectedVesselSpeeds VesselSpeedWithMaximumPowerInput { get; set; }

        [XmlElement( "VesselSpeedWithContinuousPowerInput" )]
        public ExpectedVesselSpeeds VesselSpeedWithContinuousPowerInput { get; set; }

        [XmlElement( "HullResistanceDataStatus" )]
        public HullResistanceDataStatus HullResistanceDataStatus { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.VesselSpeedWithMaximumPowerInput.SetOwnership( isOwnedByPLSRepo );
            this.VesselSpeedWithContinuousPowerInput.SetOwnership( isOwnedByPLSRepo );
            this.HullResistanceDataStatus.SetOwnership( isOwnedByPLSRepo );
        }
    }
}
