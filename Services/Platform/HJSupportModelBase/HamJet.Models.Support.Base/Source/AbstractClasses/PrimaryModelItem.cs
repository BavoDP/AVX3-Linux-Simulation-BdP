using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    // Objects of this type are stored as files in the repository
    // When the repository items are saved, objects of this type are only updated
    // if the DoUpdate flag is set.
    public abstract class PrimaryModelItem : ObservableModelItem
    {
        private bool _doUpdate;

        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public PrimaryModelItem()
        {
            this.DoUpdate = false;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public bool DoUpdate
        {
            get => _doUpdate;
            set
            {
                if ( _doUpdate != value )
                {
                    _doUpdate = value;
                    base.SignalPropertyChanged();
                }
            }
        }
    }
}
