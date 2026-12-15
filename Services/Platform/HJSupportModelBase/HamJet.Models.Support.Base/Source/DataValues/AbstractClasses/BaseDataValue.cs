using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{
    public abstract class BaseDataValue : ObservableModelItem
    {
        private bool _isDefault;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public BaseDataValue()
        {
            this.Initialise( null, null );
        }

        public BaseDataValue( bool? isOwnedByPLSRepo = null, bool ? isRetrieved = null )
        {
            this.Initialise( isOwnedByPLSRepo, isRetrieved );
        }

        /// <summary>
        /// Deep copy constructor, with optional isOwnedByPLSRepo and isRetrieved overrides
        /// </summary>
        public BaseDataValue( BaseDataValue source, bool? isOwnedByPLSRepo = null, bool? isRetrieved = null )
        {
            this.IsDefault = source.IsDefault;

            if ( isOwnedByPLSRepo != null )
            {
                if ( isOwnedByPLSRepo == false )
                {
                    this.IsOwnedByPLSRepo = isOwnedByPLSRepo;
                }
                else
                {
                    // Leave as null so it doesn't get serialised
                    // Assume true if null.
                }

            }
            else
            {
                if ( source.IsOwnedByPLSRepo == false )
                {
                    this.IsOwnedByPLSRepo = source.IsOwnedByPLSRepo;
                }
                else
                {
                    // Leave as null so it doesn't get serialised
                    // Assume true if null.
                }
            }

            if ( isRetrieved != null )
            {
                this.IsRetrieved = isRetrieved;
            }
            else
            {
                this.IsRetrieved = source.IsRetrieved;
            }
        }

        private void Initialise( bool? isOwnedByPLSRepo, bool? isRetrieved )
        {
            this.IsDefault = true;
            this.IsOwnedByPLSRepo = isOwnedByPLSRepo;
            this.IsRetrieved = isRetrieved;
            this.MustBeSet = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute( "IsDefault" )]
        public bool IsDefault
        {
            get { return _isDefault; }

            set
            {
                if ( _isDefault != value )
                {
                    _isDefault = value;

                    base.SignalPropertyChanged( nameof( this.IsDefault ) );
                    base.SignalPropertyChanged( nameof( this.IsNotDefault ) );
                }
            }
        }

        [XmlAttribute( "IsOwnedByPLSRepo" )]
        public bool IsOwnedByPLSRepoSerialised
        {
            get
            {
                bool isOwnedByPLSRepoSerialised = false;

                if ( this.IsOwnedByPLSRepo != null )
                {
                    isOwnedByPLSRepoSerialised = this.IsOwnedByPLSRepo.Value;
                }

                return isOwnedByPLSRepoSerialised;
            }

            set
            {
                if ( this.IsOwnedByPLSRepo != value )
                {
                    this.IsOwnedByPLSRepo = value;

                    base.SignalPropertyChanged( nameof( this.IsOwnedByPLSRepo ) );
                }
            }
        }

        [XmlIgnore()]
        public bool? IsOwnedByPLSRepo { get; set; }

        [XmlIgnore]
        public bool IsOwnedByPLSRepoSerialisedSpecified => this.IsOwnedByPLSRepo.HasValue;

        [XmlAttribute( "IsRetrieved" )]
        public bool IsRetrievedSerialised
        {
            get
            {
                bool isRetrievedSerialised = false;

                if ( this.IsRetrieved != null )
                {
                    isRetrievedSerialised = this.IsRetrieved.Value;
                }

                return isRetrievedSerialised;
            }

            set
            {
                if ( this.IsRetrieved != value )
                {
                    this.IsRetrieved = value;

                    base.SignalPropertyChanged( nameof( this.IsRetrieved ) );
                }
            }
        }

        [XmlIgnore()]
        public bool? IsRetrieved { get; set; }

        [XmlIgnore]
        public bool IsRetrievedSerialisedSpecified => this.IsRetrieved.HasValue;

        [XmlIgnore()]
        public bool IsNotDefault => !this.IsDefault;

        [XmlIgnore()]
        public virtual bool IsInRange => true;

        [XmlIgnore()]
        public virtual bool IsValid => true;

        [XmlIgnore()]
        public virtual bool MustBeSet { get; set; }

        [XmlIgnore()]
        public virtual string ValueText => String.Empty;

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public virtual void AssignSerialisedValue( string serialisedValue )
        {
        }
    }
}
