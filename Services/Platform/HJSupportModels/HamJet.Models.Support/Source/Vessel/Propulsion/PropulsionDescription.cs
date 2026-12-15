using System.Linq;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Types.HJTypes;
using HamJet.Models.Support.VesselProjects;

namespace HamJet.Models.Support.Vessels
{
    public class PropulsionDescription : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public PropulsionDescription()
        {
            // Initialise Propulsion-line configuration as Invalid. This will ensure that when the configuration
            // is set there will be a change between the existing and new value which will trigger update behaviour.
            this.PropulsionLineConfiguration = new EnumDataValue<PropulsionLineConfiguration>( Vessels.PropulsionLineConfiguration.Invalid );
            this.PropulsionLineDescriptions = new Collection<PropulsionLineDescription>();
        }

        /// <summary>
        /// Deep copy constructor, with optional override of isOwnedByPLSRepo
        /// </summary>
        /// <param name="isOwnedByPLSRepo">Optional. If present, the overridden value</param>
        public PropulsionDescription( PropulsionDescription source, bool? isOwnedByPLSRepo = null )
        {
            this.PropulsionLineConfiguration = new EnumDataValue<PropulsionLineConfiguration>( source.PropulsionLineConfiguration, isOwnedByPLSRepo );
            this.PropulsionLineDescriptions = new Collection<PropulsionLineDescription>();
            foreach ( PropulsionLineDescription desc in source.PropulsionLineDescriptions )
            {
                this.PropulsionLineDescriptions.Add( new PropulsionLineDescription( desc, isOwnedByPLSRepo ) );
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement( "PropulsionLineConfiguration" )]
        public EnumDataValue<PropulsionLineConfiguration> PropulsionLineConfiguration { get; set; }

        [XmlArray( "PropulsionLineDescriptions" )]
        [XmlArrayItem( "PropulsionLineDescription" )]
        public Collection<PropulsionLineDescription> PropulsionLineDescriptions { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Helpers
        ////////////////////////////////////////////////////////////////////////
        static public Collection<PropulsionLineLocation> GetLocations( PropulsionLineConfiguration propulsionLineConfiguration )
        {
            var propulsionLineLocations = new Collection<PropulsionLineLocation>();

            int propulsionLineCount = (int)propulsionLineConfiguration;

            if ( propulsionLineCount % 2 != 0 )
            {
                // number is Odd, so we have a centre
                propulsionLineLocations.Add( PropulsionLineLocation.Centre );
            }
            if ( propulsionLineCount >= 2 )
            {
                propulsionLineLocations.Add( PropulsionLineLocation.PortOuter );
                propulsionLineLocations.Add( PropulsionLineLocation.StarboardOuter );
            }
            if ( propulsionLineCount >= 4 )
            {
                propulsionLineLocations.Add( PropulsionLineLocation.PortInner );
                propulsionLineLocations.Add( PropulsionLineLocation.StarboardInner );
            }
            if ( propulsionLineCount >= 6 )
            {
                propulsionLineLocations.Add( PropulsionLineLocation.CentrePort );
                propulsionLineLocations.Add( PropulsionLineLocation.CentreStarboard );
            }

            // For 0 / Invalid, we'll return an empty collection

            return propulsionLineLocations;
        }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Given a propulsion-line configuration, create a propulsionLineDescription
        /// for each propulsion-line location
        /// </summary>
        public void OnPropulsionLineConfigurationUpdated( PropulsionLineDescription propulsionLineDescription )
        {
            this.PropulsionLineDescriptions.Clear();

            // Create as many PropulsionLineDescriptions as required by the number of PLines
            foreach ( PropulsionLineLocation location in PropulsionDescription.GetLocations( this.PropulsionLineConfiguration.Value ) )
            {
                propulsionLineDescription.PropulsionLineLocation = location;

                // Copy the propulsionLineDescription passed in and add it to the collection
                this.PropulsionLineDescriptions.Add( new PropulsionLineDescription( propulsionLineDescription ) );
            }
        }

        /// <summary>
        /// Sensibly add/remove propulsion line descriptions to/from the PropulsionLineDescriptions collection,
        /// So that we have the correct set of PropulsionLineDescriptions for the current PropulsionLineConfiguration
        /// </summary>
        public void Adjust()
        {
            Collection<PropulsionLineLocation> locationsRequired = GetLocations( this.PropulsionLineConfiguration.Value );

            // Figure out what we have to add & remove from our collection
            var locationsToAdd = Enumerable.Except( locationsRequired, this.PropulsionLineDescriptions.Select( p => p.PropulsionLineLocation ) );
            var locationsToRemove = Enumerable.Except( this.PropulsionLineDescriptions.Select( p => p.PropulsionLineLocation ), locationsRequired );

            // Get source descriptions to copy
            PropulsionLineDescription portOuter = this.PropulsionLineDescriptions.FirstOrDefault( p => p.PropulsionLineLocation == PropulsionLineLocation.PortOuter );
            PropulsionLineDescription starboardOuter = this.PropulsionLineDescriptions.FirstOrDefault( p => p.PropulsionLineLocation == PropulsionLineLocation.StarboardOuter );
            PropulsionLineDescription centre = this.PropulsionLineDescriptions.FirstOrDefault( p => p.PropulsionLineLocation == PropulsionLineLocation.Centre );

            // Add the locations we need to
            foreach ( PropulsionLineLocation location in locationsToAdd )
            {
                // For the source, use the outer, or the centre if the outer doesn't exist
                PropulsionLineDescription source = centre;
                switch ( location )
                {
                    case PropulsionLineLocation.PortInner:
                    case PropulsionLineLocation.CentrePort:
                        source = portOuter;
                        break;
                    case PropulsionLineLocation.StarboardInner:
                    case PropulsionLineLocation.CentreStarboard:
                        source = starboardOuter;
                        break;
                }
                var propulsionLineDescription = ( source == null ) ? new PropulsionLineDescription() : source.Copy() as PropulsionLineDescription;
                propulsionLineDescription.PropulsionLineLocation = location;

                this.PropulsionLineDescriptions.Add( propulsionLineDescription );
            }

            // Remove the locations we need to (iterate in reverse, so we can remove items)
            for ( int i = this.PropulsionLineDescriptions.Count - 1; i >= 0; --i )
            {
                if ( locationsToRemove.Contains( this.PropulsionLineDescriptions[i].PropulsionLineLocation ) )
                {
                    this.PropulsionLineDescriptions.RemoveAt( i );
                }
            }
        }

        public void SetOwnership( bool? isOwnedByPLSRepo )
        {
            this.PropulsionLineConfiguration.IsOwnedByPLSRepo = isOwnedByPLSRepo;

            foreach ( var plineDescription in this.PropulsionLineDescriptions )
            {
                plineDescription.SetOwnership( isOwnedByPLSRepo );
            }
        }
    }
}
