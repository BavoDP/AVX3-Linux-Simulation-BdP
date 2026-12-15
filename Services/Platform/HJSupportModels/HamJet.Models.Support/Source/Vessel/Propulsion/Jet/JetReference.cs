using System;
using System.Xml.Serialization;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class JetReference : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public JetReference()
        {
            this.JetModel = new OptionInput<JetModel>( UserInputDependencies.PredicaAnalysis |
                                                       UserInputDependencies.AdvancedControlAnalysis |
                                                       UserInputDependencies.Quoting |
                                                       UserInputDependencies.Ordering |
                                                       UserInputDependencies.Commissioning );
        }

        public JetReference( JetModel model )
        {
            this.JetModel = new OptionInput<JetModel>( model, UserInputDependencies.PredicaAnalysis |
                                                              UserInputDependencies.AdvancedControlAnalysis |
                                                              UserInputDependencies.Quoting |
                                                              UserInputDependencies.Ordering |
                                                              UserInputDependencies.Commissioning );
        }

        /// <summary>
        /// Deep copy constructor, with optional override of DataOwner
        /// </summary>
        /// <param name="dataOwner">Optional. If present, the overridden value</param>
        public JetReference( JetReference source, DataOwner? dataOwner = null )
        {
            this.JetModel = new OptionInput<JetModel>( source.JetModel, dataOwner );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement("Model")]
        public OptionInput<JetModel> JetModel { get; set; }

        // Will eventually include reference to the JetModel-static-data version
    }
}
