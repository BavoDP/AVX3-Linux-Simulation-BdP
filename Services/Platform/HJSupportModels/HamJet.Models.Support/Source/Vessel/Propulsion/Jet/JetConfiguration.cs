using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class JetConfiguration : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public JetConfiguration()
        {
            // PENDING: Needs to be populated with mechanical configuration that the control system 
            // doesn't need to know about for possible future MOVEX integration
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public JetConfiguration( JetConfiguration source, bool? isOwnedByPLSRepo = null )
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
    }
}