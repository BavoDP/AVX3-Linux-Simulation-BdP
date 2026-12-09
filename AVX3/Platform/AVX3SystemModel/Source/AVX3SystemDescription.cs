using System;
using System.Xml.Serialization;
using System.Linq;

using HamJet.Models.Support;
using HamJet.Models.Support.Vessels;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.SystemModels.AVX3
{
    public class AVX3SystemDescription : ControlSystemDescription
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public AVX3SystemDescription()
            : base()
        {
            this.LayoutMap = new LayoutMap();
            this.LayoutMap.SystemLayout.Parameters = new SystemParameters();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public AVX3SystemDescription( AVX3SystemDescription source, bool? isOwnedByPLSRepo = null )
            : base( source, isOwnedByPLSRepo )
        {
            // Copy LayoutMap and Parameters
            this.LayoutMap = source.LayoutMap.Copy() as LayoutMap;
            this.LayoutMap.SystemLayout.Parameters = source.LayoutMap.SystemLayout.Parameters.Copy() as SystemParameters;

            foreach ( PropulsionLine propulsionLine in this.LayoutMap.SystemLayout.PropulsionLines )
            {
                propulsionLine.Parameters = source.LayoutMap.SystemLayout.Parameters.PropulsionLineParameters( propulsionLine.Location );
            }

            this.LayoutMap.LinkLayoutToDesign();

            // Link each operatingPosition.Parameters back to the persisted OperatingPositionParametersCollection
            foreach ( var area in this.LayoutMap.SystemLayout.Areas )
            {
                foreach ( var controlStation in area.ControlStations )
                {
                    foreach ( var operatingPosition in controlStation.OperatingPositions )
                    {
                        var operatingPositionParameters = this.LayoutMap.SystemLayout.Parameters.OperatingPositionParametersCollection
                                                              .FirstOrDefault( param => ( param.AreaIndex == area.Index ) &&
                                                                                        ( param.ControlStationIndex == controlStation.Index ) &&
                                                                                        ( param.OperatingPositionIndex == operatingPosition.Index ) );

                        operatingPosition.Parameters = operatingPositionParameters;
                    }
                }

                foreach ( var engineeringStation in area.EngineeringStations )
                {
                    var engineeringStationParameters = this.LayoutMap.SystemLayout.Parameters.EngineeringStationParametersCollection
                                                             .FirstOrDefault( param => ( param.AreaIndex == area.Index ) &&
                                                                                       ( param.EngineeringStationIndex == engineeringStation.Index ) );

                    engineeringStation.Parameters = engineeringStationParameters;
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // This property is assigned to the latest loaded LayoutMap in VesselProjectProposal.LinkLayoutMap()
        [XmlIgnore()]
        public LayoutMap LayoutMap { get; set; }
    }
}
