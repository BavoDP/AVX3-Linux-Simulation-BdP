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
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("AutopilotCable")]
        public Cable AutopilotCable { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {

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
