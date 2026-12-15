using System;
using System.ComponentModel;
using System.Diagnostics;
using System.Xml.Serialization;

using HamJet.Models.Support;
using HamJet.Protocols.BaseProtocol;
using HamJet.Types.HJTypes;

namespace HamJet.Diagnostics.System
{
    public abstract class Diagnostic : PGNBasedDataItem, IRetrievableDiagnostic, INotifyPropertyChanged
    {
        private DiagnosticRetrievalStatus _retrievalStatus;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Diagnostic()
            : base()
        {
            this.Code = (UInt16) DiagnosticCode.Invalid;
            this.DoBackgroundRetrieval = false;
            this.BackgroundRetrievalPriority = -1;
            this.Initialise();
        }

        public Diagnostic( UInt16 code, string label, string collection, bool doBackgroundRetrieval, int backgroundRetrievalPriority, DiagnosticInstance instance )
            : base()
        {
            this.Code = (UInt16) code;
            this.Label = label;
            this.Collection = collection;
            this.DoBackgroundRetrieval = doBackgroundRetrieval;
            this.BackgroundRetrievalPriority = backgroundRetrievalPriority;
            this.DiagnosticInstance = instance ?? new DiagnosticInstance();
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlAttribute( "PGN" )]
        public override UInt32 PGN { get; set; }

        [XmlAttribute( "Code" )]
        public UInt16 Code { get; set; }

        [XmlAttribute( "Label" )]
        public string Label { get; set; }

        [XmlAttribute( "Collection" )]
        public string Collection { get; set; }

        [XmlElement( "Failure" )]
        public EnumDataValue<FailureCode> Failure { get; set; }

        [XmlElement( "Instance" )]
        public DiagnosticInstance DiagnosticInstance { get; set; }

        [XmlIgnore()]
        public bool DoBackgroundRetrieval { get; set; }

        [XmlIgnore()]
        public int BackgroundRetrievalPriority { get; set; }

        [XmlIgnore()]
        public DiagnosticRetrievalStatus RetrievalStatus
        {
            get { return _retrievalStatus; }
            set
            {
                if ( _retrievalStatus != value )
                {
                    _retrievalStatus = value;

                    this.SignalPropertyChanged( "RetrievalStatus" );
                }

                if ( _retrievalStatus == DiagnosticRetrievalStatus.Retrieved )
                {
                    this.LastRetrievedAt = DateTime.UtcNow;
                }
            }
        }

        [XmlIgnore()]
        public DateTime LastRetrievedAt { get; private set; }

        [XmlIgnore()]
        public abstract AspectStatus Status { get; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public abstract override bool AssignFromPG(IParameterGroup parameterGroup);

        public void UpdateStatus( uint timeout ) // seconds
        {
            long timeDelta = ( DateTime.UtcNow.Ticks - LastRetrievedAt.Ticks );

            if ( timeDelta > ( timeout * 10000000 ) ) // 10000000 ticks = 1 second
            {
                if ( RetrievalStatus == DiagnosticRetrievalStatus.Retrieved )
                {
                    RetrievalStatus = DiagnosticRetrievalStatus.Stale;
                }
            }
        }

        public override void HandleFailure( PGNBasedOperationResult failureReason )
        {
            if ( PGNBasedOperationResult.FailedNotSupported == failureReason )
            {
                this.RetrievalStatus = DiagnosticRetrievalStatus.NotSupported;
            }
        }

        public override string ToString() { return String.Format("Code={0}", Code.ToString()); }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void Initialise()
        {
            this.Failure = new EnumDataValue<FailureCode>();
            _retrievalStatus = DiagnosticRetrievalStatus.NotRetrieved;
        }

        ///////////////////////////////////////////////
        // INotifyPropertyChanged Members
        ///////////////////////////////////////////////
        /// <summary>
        /// Raised when a property on this object has a new value.
        /// </summary>
        public event PropertyChangedEventHandler PropertyChanged;

        /// <summary>
        /// Raises this object's PropertyChanged event.
        /// </summary>
        /// <param name="propertyName">The property that has a new value.</param>
        protected virtual void SignalPropertyChanged( string propertyName )
        {
            this.VerifyPropertyName( propertyName );

            if ( this.PropertyChanged != null )
            {
                var arguments = new PropertyChangedEventArgs( propertyName );
                this.PropertyChanged( this, arguments );
            }
        }

        #region Debugging Aides
        /// <summary>
        /// Warns the developer if this object does not have
        /// a public property with the specified name. This
        /// method does not exist in a Release build.
        /// </summary>
        //[DebuggerStepThrough]
        [Conditional( "DEBUG" )]
        public void VerifyPropertyName( string propertyName )
        {
            // Verify that the property name matches a real,
            // public, instance property on this object.
            if ( TypeDescriptor.GetProperties( this )[propertyName] == null )
            {
                string msg = "Invalid property name: " + propertyName;

                if ( this.ThrowOnInvalidPropertyName )
                {
                    throw new Exception( msg );
                }
                else
                {
                    Debug.Fail( msg );
                }
            }
        }

        /// <summary>
        /// Returns whether an exception is thrown, or if a Debug.Fail() is used
        /// when an invalid property name is passed to the VerifyPropertyName method.
        /// The default value is false, but subclasses used by unit tests might
        /// override this property's getter to return true.
        /// </summary>
        protected virtual bool ThrowOnInvalidPropertyName { get; private set; }

        #endregion // Debugging Aides
    }

    public abstract class Diagnostic<ExpectedValueType> : Diagnostic
    {

        protected ExpectedValueType _expectedValue;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public Diagnostic()
            : base()
        {
        }

        public Diagnostic( UInt16 code, string label, string collection, ExpectedValueType expectedValue,
                           bool doBackgroundRetrieval, int backgroundRetrievalPriority, DiagnosticInstance instance )
            : base ( code, label, collection, doBackgroundRetrieval, backgroundRetrievalPriority, instance )
        {
            _expectedValue = expectedValue;
        }

    }
}