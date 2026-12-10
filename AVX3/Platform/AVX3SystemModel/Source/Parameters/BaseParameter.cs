using System;
using System.Xml;
using System.Linq;
using System.Diagnostics;
using System.Collections.Generic;

using HamJet.Diagnostics.App;
using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Models.Support;
using HamJet.Protocols.BaseProtocol;
using HamJet.Protocols.AVX3Protocol;
using System.ComponentModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public enum ParameterMaturity
    {
        Default,
        Estimated,
        Confirmed
    }

    // Note that this enum includes all possible scopes for entire parameters
    // (via Scope) and the entries in an array parameter (via Index). Not all entries are valid
    // in each context. They are included here in a single enum as the superset are possible values for
    // the scope of a column in the parameter table (via ColumnScope)
    public enum ParameterScope
    {
        // Global specifies a Vessel wide parameter - we tend to omit this in definitions files, etc. and consider 'Global' the default scope
        Global,
        PerPropulsionLine,
        PerNode,
        PerStation,
        // `PerOperatingPosition` only counts Operating Positions that have a physical control interface to the vessel systems
        // I.e. It excludes any that are purely 'External' Role
        PerOperatingPosition,
        PerStandardControlSet,
        PerElectricalSystemInterface,
        PerElectricalSystem,
        PerECS,
        PerBSC,
        PerDPInterface,
        PerBowThrusterInterface,
        PerExternalControlInterface,
        // Potential Future additions :- PerAdvancedController, et al.
    }

    public enum ParameterState
    {
        Matched,
        Mismatched,
        Unretrieved
    };

    public struct ParameterKeyType
    {
        public PGNumber PGN;
        public uint FieldNo;
        public ParameterInstance Instance;
        public string LayoutLocation;

        public override string ToString() => $"{PGN}.{FieldNo}.{Instance}.{LayoutLocation ?? ""}";
    }


    public class ParameterValidation
    {
        public static void PopulateValidators( List<ParameterValidation> validators, XmlElement definition )
        {
            var validationElements = definition.SelectNodes( $"IsValid" )?.Cast<XmlElement>();
            if ( validationElements != null )
            {
                foreach ( var validationElement in validationElements )
                {
                    var validationMethod = validationElement.GetAttribute( "Method" );
                    // Optional
                    var validationPG = validationElement.GetAttribute( "PG" );
                    var validationField = validationElement.GetAttribute( "Field" );
                    var validationValue = validationElement.GetAttribute( "Value" );
                    // The xsd should force this to the lowercase "true" already but do our best to be accepting.
                    // The default from the xsd is false, but won't be applied so we have to default it here if it's null or empty.
                    bool allowOutOfRange = validationElement.GetAttribute( "AllowOutOfRange" )
                                                            .RemoveWhitespaceAndPunctuation()
                                                            .ToLower()
                                                            ?.Equals( "true" ) ?? false;

                    bool validatingAgainstParameter = ( !string.IsNullOrEmpty( validationPG ) && !string.IsNullOrEmpty( validationField ) );
                    // For some Methods we need an actual Value (eg IsGreaterThan), for others we don't (eg IsFitted)
                    bool validatingAgainstValue = ( string.IsNullOrEmpty( validationPG ) && string.IsNullOrEmpty( validationField ) );

                    if ( !string.IsNullOrEmpty( validationMethod ) &&
                         ( validatingAgainstParameter || validatingAgainstValue ) )
                    {
                        validators.Add( new ParameterValidation( validationMethod, validationPG, validationField, validationValue, allowOutOfRange ) );
                    }
                }
            }
        }
        public ParameterValidation( string methodName, string pg, string field, string targetValue, bool allowOutOfRange )
        {
            this.MethodName = methodName;
            this.PG = pg;
            this.Field = field;
            this.TargetValue = targetValue;
            this.AllowOutOfRange = allowOutOfRange;
        }

        public string MethodName { get; }

        public string PG { get; }

        public string Field { get; }

        public string TargetValue { get; }

        public bool AllowOutOfRange { get; }
    }

    public abstract class BaseParameter : ObservableModelItem, IValidatableParameter, IRetrievalState, IPlaceable
    {
        public static readonly bool Trace = false;

        public static PropulsionLineLocation? ConvertToPropulsionLineLocation( string layoutLocation, bool preferUnknownOverNull = true )
        {
            PropulsionLineLocation? extractedLocation = preferUnknownOverNull ? PropulsionLineLocation.Unknown : null;

            // All Parameters for p-lines have a layout location formatted PL_%% or DP_%%
            // Check for unsupported input and eject early
            if ( string.IsNullOrEmpty( layoutLocation ) ||
                 ( !layoutLocation.StartsWith( "PL" ) &&
                   !layoutLocation.StartsWith( "DP" ) ) ||
                 ( layoutLocation.Length < 5 ) )

            {
                // Stop blowing holes in my ship!
                return extractedLocation;
            }

            // Get the %%
            var abbreviatedLocation = layoutLocation.Substring( 3, 2 );

            // Match to its original source
            foreach ( PropulsionLineLocation location in Enum.GetValues( typeof( PropulsionLineLocation ) ) )
            {
                if ( abbreviatedLocation.Equals( location.ToTwoLetterLabel() ) )
                {
                    // Found it - done
                    extractedLocation = location;
                    break;
                }
            }

            return extractedLocation;
        }

        protected bool _isValid = false;
        protected readonly FieldMetadata _field;
        private bool _isLocked = false;
        private string _lockedReason = string.Empty;
        private readonly bool? _autoCapture;
        private bool _isApplicable = true;
        private bool _isRelevant = true;
        private bool _hidden = false;
        protected bool _isDisabled = false;

        protected readonly Dictionary<PlacedParameterKeyType, PlacedParameter> _placements = new Dictionary<PlacedParameterKeyType, PlacedParameter>();


        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler EditCompletedHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        protected BaseParameter( PGNumber pgn, FieldMetadata field, ParameterInstance instance,
                                 ParameterScope scope, string layoutLocation, XmlElement definition,
                                 bool isApplicable, bool isRelevant )
        {
            this.PGN = pgn;
            _field = field;
            this.Instance = instance;
            this.Scope = scope;
            this.LayoutLocation = layoutLocation;

            if ( bool.TryParse( definition.GetAttribute( "AutoCapture" ), out bool autoCapture ) )
            {
                _autoCapture = autoCapture;
            }
            else
            {
                _autoCapture = null;
            }

            this.ValidationMethod = definition.GetAttribute( "ValidationMethod" );
            this.DisabledDefault = definition.GetAttribute( "DisabledDefault" );

            this.Default = definition.GetAttribute( "Default" ).Split( ',' )[0];

            ParameterValidation.PopulateValidators( this.ParameterValidations, definition );

            EnableCondition.PopulateConditions( this.EnableConditions, definition, scope, instance );

            bool.TryParse( definition.GetAttribute( "Hidden" ), out _hidden );
            _isApplicable = isApplicable;
            _isRelevant = isRelevant;
        }

        // 2nd stage constructor to allow proxies to finalise their creation of placements
        public virtual void CreationComplete()
        {
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public abstract string SerialisedIntendedValue { get; set; }

        public PGNumber PGN { get; }

        public string Identifier => $"{this.PGName}_{this.FieldName}_{this.Instance}";

        /// <summary>
        /// FieldNum is 1-based
        /// </summary>
        public uint FieldNum => _field.FieldNo;

        public string PGName => AVX3ProtocolMap.GetPGName( this.PGN );

        public string FieldName => _field.Name;

        public ParameterScope Scope { get; }

        public ParameterInstance Instance { get; }

        /// <summary>
        /// True (AutoCapture="True" in XML) -> We consider this a measurement (for Legacy vessels) and capture the intended value from the measurements retrieved value.
        /// False (AutoCapture="False" in XML) -> We consider this a measurement (for Legacy vessels), but do not capture the value on retrieval.
        /// null (AutoCapture attribute not present in XML) -> a normal parameter.
        /// parameters with non-null AutoCapture do not populate retrieved values from node records.
        /// </summary>
        public bool? AutoCapture => _autoCapture;

        public virtual ParameterState ParameterState
        {
            get
            {
                // If any of the retrieved values do not match our intended value, we have a mismatch ...
                // If all the values that have been retrieved match, but there are some unretrieved, then our state is Unretrieved
                // i.e. Mismatched has a higher priority in our state than Unretrieved
                // If there are no placements then Unretrieved
                bool allRetrieved = _placements.Any();
                foreach ( var placedParameter in _placements.Values )
                {
                    if ( placedParameter.RetrievedValue == null )
                    {
                        allRetrieved = false;
                    }
                    else if ( !this.EqualsRetrievedValue( placedParameter.RetrievedValue ) )
                    {
                        return ParameterState.Mismatched;
                    }
                }

                return allRetrieved ? ParameterState.Matched : ParameterState.Unretrieved;
            }
        }

        public ParameterKeyType Key => BaseParameter.CreateKey( this.PGN, this.FieldNum, this.Instance, this.LayoutLocation );

        public IEnumerable<IPlacement> Placements => _placements.Values;

        public ParameterMaturity Maturity { get; set; } = ParameterMaturity.Default;

        // A Parameter is Hidden from the user when it is required to build the parameter
        // PG's but its value is not used because:
        //     - the TargetPackage or Relevance blocks it
        //     - it has been explicitly hidden with a Hidden="true" attribute in the parameter definition
        // PENDING: We will likely want to add to this with 'conditional' support ... and make it's use by the ViewModel more dynamic
        public bool IsHidden => !_isApplicable || !_isRelevant || _hidden;

        public bool Ignore => !_isRelevant || !_isApplicable;

        //public bool IsLocked { get; set; } = false;

        //public string LockedReason { get; set; } = "Unlocked";

        public bool IsLocked
        {
            get => _isLocked;
            set
            {
                _isLocked = value;
                this.SignalPropertyChanged();
                this.SignalPropertyChanged( nameof( this.LockedReason ) );
            }
        }

        public string LockedReason
        {
            get
            {
                if ( string.IsNullOrEmpty( _lockedReason ) )
                {
                    return this.IsLocked ? "Locked" : "Unlocked";
                }
                else
                {
                    return _lockedReason;
                }
            }
            set
            {
                _lockedReason = value;
                base.SignalPropertyChanged();
            }
        }

        public string LayoutLocation { get; }

        public string ValidationMethod { get; } = string.Empty;

        public List<ParameterValidation> ParameterValidations { get; } = new List<ParameterValidation>();

        public List<EnableCondition> EnableConditions { get; } = new List<EnableCondition>();

        public string Default { get; set; } = string.Empty;

        public string DisabledDefault { get; } = string.Empty;

        public bool IsValid
        {
            get => _isValid;
            set
            {
                _isValid = value;
                this.SignalPropertyChanged();
            }
        }

        public abstract bool IsDisabled { get; set; }

        public abstract bool IntendedValueIsValid { get; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public bool CaptureAsRequired()
        {
            bool captured = false;

            if ( this.AutoCapture != true )
            {
                // No capture required
                return captured;
            }

            var mostCommonRetrievedValue = _placements.Values.GroupBy( p => p.RetrievedValue )
                                                            .OrderByDescending( g => g.Count() )
                                                            .FirstOrDefault()
                                                            ?.Key;

            if ( mostCommonRetrievedValue is null )
            {
                Debug.WriteLine( $"Unable to capture {this.PGN}.{this.FieldName} - no retrievals" );
            }
            else
            {
                if ( this.RetrievedValueIsOkForAutocapture( mostCommonRetrievedValue ) )
                {
                    Record.Info( $"{this.PGName}.{this.FieldName} {this.SerialisedIntendedValue} => {mostCommonRetrievedValue}", "Parameter Capture" );
                    this.SerialisedIntendedValue = mostCommonRetrievedValue;
                    captured = true;
                }
            }

            return captured;
        }

        public IEnumerable<(DesignReference DesignReference, uint NodeNumber)> RetrievalsRequired()
        {
            if ( this.IsDisabled )
            {
                return Enumerable.Empty<(DesignReference DesignReference, uint NodeNumber)>();
            }
            else
            {
                return _placements.Values.Where( p => string.IsNullOrEmpty( p.RetrievedValue ) )
                                         .Select( p => (p.DesignReference, p.NodeNumber) );
            }
        }

        public IEnumerable<(DesignReference DesignReference, uint NodeNumber)> DeliveriesRequired()
        {
            return _placements.Values.Where( p => !this.EqualsRetrievedValue( p.RetrievedValue ) )
                                     .Select( p => (p.DesignReference, p.NodeNumber) );
        }

        public void ClearRetrieval( DesignReference designReference, uint nodeNumber )
        {
            var key = PlacedParameter.CreateKey( designReference, nodeNumber );
            if ( _placements.TryGetValue( key, out var placement ) )
            {
                placement.RetrievedValue = null;
            }
            else
            {
                Debug.Assert( false, $"ERROR - placement for {designReference}.{nodeNumber} does not exist on parameter {this.PGName}.{this.FieldName}" );
            }
        }

        public void CreatePlacement( string unitLabel, DesignReference designReference,
                                     uint nodeNumber )
        {
            var key = PlacedParameter.CreateKey( designReference, nodeNumber );
            if ( !_placements.ContainsKey( key ) )
            {
                var placedParameter = new PlacedParameter( key, unitLabel );
                _placements.Add( key, placedParameter );
            };
        }

        public PlacedParameter FindPlacement( PlacedParameterKeyType key )
        {
            if ( _placements.TryGetValue( key, out var placedParameter ) )
            {
                return placedParameter;
            };
            return null;
        }

        public bool PlacementExists( DesignReference designReference, uint nodeNumber )
        {
            var key = PlacedParameter.CreateKey( designReference, nodeNumber );
            return _placements.ContainsKey( key );
        }

        public IEnumerable<PlacedParameterKeyType> EnumeratePlacements()
        {
            return _placements.Keys;
        }

        public void ClearRetrievedPlacementValues()
        {
            foreach ( var placement in _placements.Values )
            {
                placement.RetrievedValue = null;
            }
        }

        // Return true if the DR/NN was found in the placements collections and the retrievedValue saved.
        public bool AssignRetrievedValue( DesignReference designReference, uint nodeNumber, string retrievedValue )
        {
            var key = PlacedParameter.CreateKey( designReference, nodeNumber );
            if ( _placements.TryGetValue( key, out var placedParameter ) )
            {
                if ( placedParameter.RetrievedValue != retrievedValue )
                {
                    string instanceText = ( this.Instance != ParameterInstance.None ) ? $"{this.Instance} " : string.Empty;

                    Record.Info( $"{instanceText}{this.PGName}.{this.FieldName} => {retrievedValue}", "Parameter Retrieval" );

                    placedParameter.RetrievedValue = retrievedValue;
                    this.SignalPropertyChanged( nameof( this.ParameterState ) );
                }
                return true;
            }
            else
            {
                return false;
            }
        }

        public static ParameterKeyType CreateKey( PGNumber pgn, uint fieldnum, ParameterInstance instance, string layoutLocation )
        {
            return new ParameterKeyType()
            {
                PGN = pgn,
                FieldNo = fieldnum,
                Instance = instance,
                LayoutLocation = layoutLocation
            };
        }

        public void SignalEditCompleted()
        {
            this.EditCompletedHandler?.Invoke( this, new EventArgs() );
        }

        public static bool IsRelevant( LayoutMap layoutMap, XmlElement definition )
        {
            var relevant = definition.GetAttribute( "Relevant" );
            if ( string.IsNullOrWhiteSpace( relevant ) )
            {
                // Always relevant when not specified
                return true;
            }

            if ( layoutMap.DesignedSystem.UsesCombinedControl )
            {
                return ( relevant == "CombinedControl" );
            }
            else
            {
                return ( relevant == "DistributedControl" );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected and Private methods
        ///////////////////////////////////////////////////////////////////////
        protected abstract bool EqualsRetrievedValue( string retrievedValue );

        protected virtual bool RetrievedValueIsOkForAutocapture( string retrievedValue )
        {
            return ( this.SerialisedIntendedValue != retrievedValue );
        }

        private void HandleValuePropertyChanged( object sender, PropertyChangedEventArgs e )
        {
            if ( e.PropertyName == nameof( IParameterValue.SerialisedValue ) )
            {
                this.SignalPropertyChanged( nameof( this.SerialisedIntendedValue ) );
                this.SignalPropertyChanged( nameof( this.ParameterState ) );
            }
        }
    }
}
