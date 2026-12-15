using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Station Display Unit
    //
    public class SDU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public SDU()
        {
            this.GearboxInputs = new Collection<PropulsionLineInput>();
            // This is not really a P-Line *Input* - but has all the same attributes - so to-may-to / to-mah-to...
            // NOTE that the use of Gearbox State Displays is DEPRECATED! It will only ever exist in ONE Waiapu vessel...
            this.GearboxStateDisplays = new Collection<PropulsionLineInput>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("AutopilotCable")]
        public Cable AutopilotCable { get; set; }

        [XmlIgnore()]
        public SupportInterface SupportInterface { get; private set; }

        [XmlIgnore()]
        public SystemLogger Logger { get; private set; }

        [XmlIgnore()]
        public Collection<PropulsionLineInput> GearboxInputs { get; private set; }

        [XmlIgnore()]
        public Collection<PropulsionLineInput> GearboxStateDisplays { get; private set; }

        [XmlIgnore()]
        public OperatorHMI OperatorHMI { get; private set; }

        [XmlIgnore()]
        public bool AutopilotIsActive { get; set; }

        [XmlIgnore()]
        public EngineerHMI EngineerHMI { get; private set; }

        // Time Source Order - this is used in the Node Record, and is assigned in enumeration sequence once everything
        // has been added to the Designed System's buses.
        // SDUs on the Ring Bus are favoured over the Cross-Buses. Maximum value is expected to be limited by System
        // Design limitations and is not checked here.
        [XmlIgnore()]
        public uint TimeSourceOrder { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is SupportInterface )
            {
                this.SupportInterface = systemFunction as SupportInterface;
            }
            else if ( systemFunction is SystemLogger )
            {
                this.Logger = systemFunction as SystemLogger;
            }
            else if ( systemFunction is PropulsionLineInput gearboxIO )
            {
                if ( gearboxIO.Type == FunctionType.Input )
                {
                    this.GearboxInputs.Add( gearboxIO );
                }
                else if ( gearboxIO.Type == FunctionType.StateDisplay )
                {
                    this.GearboxStateDisplays.Add( gearboxIO );
                }
                else
                {
                    // Unknown!!!
                }
            }
            else if ( systemFunction is OperatorHMI )
            {
                this.OperatorHMI = systemFunction as OperatorHMI;
            }
            else if (systemFunction is EngineerHMI )
            {
                this.EngineerHMI = systemFunction as EngineerHMI;
            }

            base.LinkSystemFunction( systemFunction );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        //private AreaParameters FindMatchingAreaParameters( Settings settings, Area area )
        //{
        //    AreaSettings matchedAreaSettings = null;

        //    foreach ( AreaSettings areaSettings in settings.PerAreaSettings.Items )
        //    {
        //        if ( areaSettings.ReferenceKey == area.ReferenceKey )
        //        {
        //            matchedAreaSettings = areaSettings;
        //            break;
        //        }
        //    }

        //    return matchedAreaSettings;
        //}
    }
}
