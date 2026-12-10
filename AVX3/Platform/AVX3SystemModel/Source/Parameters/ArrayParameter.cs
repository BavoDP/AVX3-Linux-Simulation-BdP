using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.Linq;
using System.Xml;

using HamJet.Data.Utilities;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Protocols.BaseProtocol;
using HamJet.Types.AVX3Types;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ArrayParameter : BaseParameter, IParameter
    {
        // For Arrays that have an Index attribute ('PerPropulsionLine', 'PerOperatingPosition', etc.):
        // - _proxies is sized and ordered to match _layoutLocations.
        // - _layoutLocations are ordered as per GenerateOrderedLayoutLocations()
        //   (this is port->starboard for PropulsionLines)
        // For Arrays without an Index attribute:
        // - _proxies is sized to match the protocol's field.Count
        // - _layoutLocations is null
        // - are not 'ordered' in any special manner (we just use the integer index)
        // - when packed into NodeRecords, the packed data is sized by removing any 'DisabledDefault' values from the end
        private readonly bool[] _isLocked;
        private readonly string[] _orderedLayoutLocations;
        private readonly ArrayElementProxy[] _proxies;
        private readonly IParameterValue _disabledDefaultValue;
        private readonly int _proxyCount;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ArrayParameter( LayoutMap layoutMap, decimal targetPackageVersion, PGNumber pgn, FieldMetadata field,
                               ParameterInstance instance, ParameterScope scope, string layoutLocation, XmlElement definition,
                               bool isApplicable, bool isRelevant ) :
            base( pgn, field, instance, scope, layoutLocation, definition, isApplicable, isRelevant )
        {
            _disabledDefaultValue = ArrayParameter.CreateParameterValue( pgn, field, definition );
            _disabledDefaultValue.SerialisedValue = definition?.GetAttribute( "DisabledDefault" );

            this.Index = EnumHelpers.DeserialiseValueName<ParameterScope>( definition?.GetAttribute( "Index" ) );
            // By default, we size the array to the field definition
            // If there is an Index attribute specified, we'll use the layout locations to size the array instead
            if ( this.Index != default )
            {
                _orderedLayoutLocations = layoutMap.SystemLayout.GenerateOrderedLayoutLocations( this.Index, targetPackageVersion, layoutLocation ).ToArray();

                if ( ( _orderedLayoutLocations?.Length ?? 0 ) > field.Count )
                {
                    // There are more Layout Locations than the Count for this field
                    // Truncate to what we can fit, and log an error
                    Record.Error($"Array Parameter {pgn}.{field.Name} only has a count of {field.Count} but there are {_orderedLayoutLocations.Length} Layout Locations! Will truncate.", "ArrayParameter");
                    _orderedLayoutLocations = _orderedLayoutLocations.Take( field.Count ).ToArray();
                }
            }

            // When there is no Index attribute, we size the array to the field definition
            _proxyCount = _orderedLayoutLocations?.Length ?? field.Count;

            // Create parameter proxies
            _proxies = new ArrayElementProxy[_proxyCount];
            for ( int index = 0; index < _proxyCount; ++index )
            {
                IParameterValue value = ArrayParameter.CreateParameterValue( pgn, field, definition );
                _proxies[index] = new ArrayElementProxy( this, value, index, layoutLocation );
            }

            var defaultValue = definition.GetAttribute( "Default" );
            if ( !string.IsNullOrWhiteSpace( defaultValue ) )
            {
                // Set the default value
                // Note that the Default value is expected to use array initialisation syntax,
                // so it's OK to assign it like this
                this.SerialisedIntendedValue = defaultValue;
            }

            if ( !isApplicable || !isRelevant || IsHidden )
            {
                // The parameter is either not 'relevant', explicitly hidden, or outside the applicable package range,
                // set the disabled default, if there is one
                var disabledDefault = definition.GetAttribute( "DisabledDefault" );
                if ( !string.IsNullOrWhiteSpace( disabledDefault ) )
                {
                    this.SerialisedIntendedValue = disabledDefault;
                }
                // Initialise to the disabled default
                // Note that the DisabledDefault values is expected to be a single entry value,
                // so we have to apply it to each proxy directly
                foreach( var proxy in _proxies )
                {
                    proxy.SerialisedIntendedValue = _disabledDefaultValue.SerialisedValue;
                }
            }

            _isLocked = new bool[_proxyCount];
        }

        public override void CreationComplete()
        {
            foreach( ArrayElementProxy proxy in _proxies )
            {
                proxy.CreationComplete();
            }
        }
        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public override string SerialisedIntendedValue
        {
            get => string.Join( ",", _proxies.Select( (Func<ArrayElementProxy, string>)(p => (string)p.SerialisedIntendedValue) ) );
            set
            {
                if ( string.IsNullOrEmpty( value ) )
                {
                    var message = $"Attempting to set {( ( value == null ) ? "null" : "empty" )} value for {this.PGName}:{this.FieldName} : {this.Identifier}";
                    Record.Error( message, "ArrayParameter", outputToDebug: true );
                    throw new ArgumentNullException( nameof( this.SerialisedIntendedValue ), message );
                }

                int index = 0;
                var values = value.Split( ',' );

                // This is a "fill" syntax, i.e. this.IntendedValue = "NotFitted,..."
                if ( ( values.Length == 2 ) &&
                     ( values[1] == "..." ) )
                {
                    // Use the value to fill the entire array
                    Array.ForEach( _proxies, p => p.SerialisedIntendedValue = values[0]  );
                }
                else
                {
                    while ( ( index < _proxies.Length ) &&
                            ( index < values.Length ) )
                    {
                        _proxies[index].SerialisedIntendedValue = values[index];
                        index++;
                    }

                    // default the rest of the array
                    while ( index < _proxies.Length )
                    {
                        _proxies[index++].SerialisedIntendedValue = _disabledDefaultValue.SerialisedValue;
                    }
                }


                Debug.WriteLineIf( BaseParameter.Trace, $"ArrayParameter set IntendedValue = {this.SerialisedIntendedValue}" );
                this.SignalPropertyChanged();
                this.SignalPropertyChanged( nameof( this.ParameterState ) );
            }
        }

        public override ParameterState ParameterState
        {
            get
            {
                // Assume they have all been retrieved
                bool allRetrieved = this.Placements.Any();

                foreach ( var placedParameter in this.Placements )
                {
                    // Check if the placed parameter has been retrieved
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

        public override bool IsDisabled
        {
            get => _isDisabled;
            set
            {
                if ( _isDisabled != value )
                {
                    _isDisabled = value;
                    if ( _isDisabled )
                    {
                        // This Array parameter has just become disabled - set the proxies to DisabledDefault
                        foreach ( var element in _proxies )
                        {
                            element.SerialisedIntendedValue = this.DisabledDefault;
                        }
                    }
                    else
                    {
                        // This Array parameter has just become enabled - use the Default, if we have one
                        if ( !string.IsNullOrEmpty( this.Default ) )
                        {
                            this.SerialisedIntendedValue = this.Default;
                        }
                    }
                    this.SignalPropertyChanged();
                }
            }
        }

        public ParameterScope Index { get; }

        public int EncodedElementCount
        {
            get
            {
                //PENDING - CAP PG will be packed according to PropulsionLineMap (to a fixed size of 6)
                // so we may need to reinstate this code whilst also supporting port->starboard ordering for NodeRecords
                //if ( this.Index == ParameterScope.PerPropulsionLine )
                //{
                //    // Protocol-arrays are always sized to Maximum Propulsion Line Count
                //    return 6;
                //}
                if ( this.IsDisabled )
                {
                    // Array is completely disabled - regard as EMPTY
                    return 0;
                }
                if ( this.Index == ParameterScope.PerPropulsionLine )
                {
                    // Always packing for every p-line to allow for individually disabled items
                    return _proxyCount;
                }
                // NOTE: This used to assume that EVERYTHING after the FIRST value that was at the DisabledDefault was ALSO at the DisabledDefault.
                // I.e. it allowed for a partially filled array but not for a sparsely filled / sporadically filled one.
                // Now it will include everything up to the last valid value.
                int lastUsedIndex = Array.FindLastIndex( _proxies, p => p.SerialisedIntendedValue != this.DisabledDefault );
                // If we didn't find anything - then EVERYTHING is at the DisabledDefault => EMPTY!!!
                return ( lastUsedIndex < 0 ) ? 0 : lastUsedIndex + 1;
            }
        }

        public int Count => _proxies.Length;

        public IEnumerable<ArrayElementProxy> Proxies => _proxies?.OfType<ArrayElementProxy>();

        // Proxies have locations for arrays - this exists to make the IParameter interface happy
        public PropulsionLineLocation? Location { get; } = null;

        // Technically, if any of the proxies are Linkable, they all must be
        public bool IsLinkable => this.Proxies.Any( p => p.IsLinkable );

        public List<string> ProxyPlacements
        {
            get
            {
                var placements = new List<string>();

                foreach ( var proxy in this.Proxies )
                {
                    var net0ProxyValue = proxy.Placements.Count() > 0 ? proxy.Placements.ElementAt( 0 ) : default;
                    var net1ProxyValue = proxy.Placements.Count() > 1 ? proxy.Placements.ElementAt( 1 ) : default;

                    if ( net0ProxyValue != null )
                    {
                        placements.Add( net0ProxyValue.RetrievedValue );
                    }
                    else if ( net1ProxyValue != null )
                    {
                        placements.Add( net1ProxyValue.RetrievedValue );
                    }
                    else
                    {
                        placements.Add( string.Empty );
                    }
                }

                return placements;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public methods
        ///////////////////////////////////////////////////////////////////////

        public bool AssignRetrievedValue( IParameterGroup pg, DesignReference designReference, uint nodeNumber, string layoutLocation, string retrievedValue )
        {
            bool assignedOK = false;

            if ( pg.PGN() == (uint)PGNumber.PGNJetThrustEnvelope )
            {
                // Array.IndexOf returns -1 on failure so either of these failures to get an index means -1
                int index = ( _orderedLayoutLocations == null ) ? -1 : Array.IndexOf( _orderedLayoutLocations, layoutLocation );
                assignedOK = ( ( index > -1 ) && this.AssignRetrievedValue( designReference, nodeNumber, index, retrievedValue ) );
            }
            else
            {
                assignedOK = base.AssignRetrievedValue( designReference, nodeNumber, retrievedValue );
            }

            return assignedOK;
        }

        public bool AssignRetrievedValue( DesignReference designReference, uint nodeNumber, int index, string retrievedValue )
        {
            var key = PlacedParameter.CreateKey( designReference, nodeNumber );
            if ( _placements.TryGetValue( key, out var placedParameter ) )
            {
                //PENDING - CAP PG will be packed according to PropulsionLineMap (to a fixed size of 6)
                // so we may need to reinstate this code whilst also supporting port->starboard ordering for NodeRecords
                //if ( this.Index == ParameterScope.PerPropulsionLine )
                //{
                //    // 'PerPropulsionLine' indexed arrays are mapped to correspond to the PropulsionLineMap
                //    var location = PropulsionLineMap.Location( index, _layoutLocations.Count() );
                //    var layoutLocation = SystemLayout.GenerateLayoutLocation( location );
                //    var match = _layoutLocations.Select( ( Location, Index ) => (Location, Index) )
                //                                .FirstOrDefault( e => e.Location == layoutLocation );
                //    if ( match == default )
                //    {
                //        // values are retrieved for locations that 'don't exist' (e.g. 'Center' on a twin)
                //        // In this case, we do nothing, but say we did
                //        return true;
                //    }
                //    // Carry on processing with our newly mapped index
                //    index = match.Index;
                //}

                string[] retrievedValues = placedParameter.RetrievedValue?.Split( ',' ) ?? new string[0];
                if ( index >= retrievedValues.Length )
                {
                    // Increase array size
                    int oldLength = retrievedValues.Length;
                    int newLength = index + 1;
                    Array.Resize( ref retrievedValues, newLength );
                    for ( int i = oldLength; i < newLength; ++i )
                    {
                        retrievedValues[i] = string.Empty;
                    }
                }
                retrievedValues[index] = retrievedValue;
                placedParameter.RetrievedValue = string.Join( ",", retrievedValues );

                this.SignalPropertyChanged( nameof( this.ParameterState ) );
                return true;
            }
            else
            {
                return false;
            }
        }

        public IParameterValue ParameterValue( string layoutLocation )
        {
            var index = ( _orderedLayoutLocations != null ) ? Array.IndexOf( _orderedLayoutLocations, layoutLocation ) : -1;

            return ( index == -1 ) ? _disabledDefaultValue
                                   : _proxies[index].IntendedValue;
        }

        public IParameterValue ParameterValue( int index )
        {
            //PENDING - CAP PG will be packed according to PropulsionLineMap (to a fixed size of 6)
            // so we may need to reinstate this code whilst also supporting port->starboard ordering for NodeRecords
            //if ( this.Index == ParameterScope.PerPropulsionLine )
            //{
            //    // 'PerPropulsionLine' index arrays are mapped to correspond to the PropulsionLineMap
            //    var location = PropulsionLineMap.Location( index, _layoutLocations.Count() );
            //    return this.GetBaseValue( location );
            //}
            //else
            return ( index >= 0 && index < _proxies.Length ) ? _disabledDefaultValue
                                                             : _proxies[index].IntendedValue;
        }
        public ArrayElementProxy GetElementProxy( string layoutLocation )
        {
            var match = _orderedLayoutLocations?.Select( ( Location, Index ) => ( Location, Index ) )
                                               ?.FirstOrDefault( e => e.Location == layoutLocation );

            return ( match?.Location is null ) ? null
                                               : _proxies[match.Value.Index];
        }

        public ArrayElementProxy GetElementProxy( int index )
        {
            //PENDING - CAP PG will be packed according to PropulsionLineMap (to a fixed size of 6)
            // so we may need to reinstate this code whilst also supporting port->starboard ordering for NodeRecords
            //if ( this.Index == ParameterScope.PerPropulsionLine )
            //{
            //    // 'PerPropulsionLine' index arrays are mapped to correspond to the PropulsionLineMap
            //    var location = PropulsionLineMap.Location( index, _layoutLocations.Count() );
            //    return this.GetBaseValue( location );
            //}
            //else
            //{
            return ( index >= _proxies.Length ) ? null
                                                : _proxies[index];
            //}
        }

        public object IntendedPGFieldValue( int index )
        {
            if ( this.GetElementProxy( index ).IntendedValue is ISingleFieldParameterValue singleField )
            {
                return singleField.IntendedPGFieldValue();
            }
            else
            {
                throw new NotSupportedException( $"Can't express {this.FieldName} as a single PG field" );
            }
        }

        public object IntendedPGFieldValue( PropulsionLineLocation location )
        {
            Debug.Assert( this.Index == ParameterScope.PerPropulsionLine );
            var proxy = this.GetElementProxy( SystemLayout.GenerateLayoutLocation( location ) );
            if ( proxy.IntendedValue is ISingleFieldParameterValue singleField )
            {
                return singleField.IntendedPGFieldValue();
            }
            else
            {
                throw new NotSupportedException( $"Can't express {this.FieldName} as a single PG field" );
            }
        }

        public override bool IntendedValueIsValid
        {
            get
            {
                bool valuesAreValid = true;

                if ( _proxies != null )
                {
                    foreach ( var validatableProxy in _proxies.OfType<IValidatableParameter>() )
                    {
                        // If any array value isn't valid, fail
                        if ( !validatableProxy.IntendedValueIsValid )
                        {
                            valuesAreValid = false;
                            break;
                        }
                    }
                }

                return valuesAreValid;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected methods
        ///////////////////////////////////////////////////////////////////////
        protected override bool EqualsRetrievedValue( string retrievedValue )
        {
            // This can be called with a null retrieved value. If the retrieved
            // value is null then it is deemed to not equal the intended value.
            if ( retrievedValue == null )
            {
                return false;
            }
            else
            {
                var retrievedValues = retrievedValue.Split( ',' );
                var expectedRetrievedValueCount = this.EncodedElementCount;

                // We must receive at least as many values as we expect
                if ( retrievedValues.Length < expectedRetrievedValueCount )
                {
                    return false;
                }
                // Retrieved values must match our intended values
                int i = 0;
                for ( ; i < expectedRetrievedValueCount; ++i )
                {
                    if ( retrievedValues[i] != _proxies[i].SerialisedIntendedValue )
                    {
                        return false;
                    }
                }
                ++i;
                // and, anything retrieved longer than the _proxies array, must be the disabled default
                while ( i < retrievedValues.Length )
                {
                    if ( retrievedValues[i] != this.DisabledDefault )
                    {
                        return false;
                    }
                    ++i;
                }
                return true;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private methods
        ///////////////////////////////////////////////////////////////////////
        private static IParameterValue CreateParameterValue( PGNumber pgn, FieldMetadata field, XmlElement definition )
        {
            IParameterValue created = null;
            if ( !field.Type.IsArray )
            {
                throw new ArgumentException( $"Attempting to create an ArrayParameter with non array type: {field.Name}, type={field.Type}" );
            }
            if ( definition.Name == "NumericArrayParameter" )
            {
                // field.Width is the Width of each Element - not the entire array...
                created = new NumericParameterValue( field.Type.GetElementType(), field.Width, definition );
            }
            else if ( definition.Name == "IPAddressArrayParameter" )
            {
                created = new IPAddressParameterValue( definition );
            }
            else if ( definition.Name == "CurveParameter" )
            {
                created = new PairParameterValue( field.Type.GetElementType(), field.Width, definition );
            }
            else if ( definition.Name == "EnumArrayParameter" )
            {
                created = new EnumParameterValue( field.Type.GetElementType(), definition );
            }
            else
            {
                // Other array types aren't supported yet - but support could be added here
                // If you're trying to create a raw byte array though, read the comments in ParameterFactory first!
                throw new NotSupportedException( $"Unsupported ArrayParameter type: {definition.Name}" );
            }

            return created;
        }

        public class ArrayPlacementProxy : ObservableModelItem, IPlacement
        {
            private readonly IPlacement _parent;
            private readonly int _index;

            ///////////////////////////////////////////////////////////////////////
            // Constructor
            ///////////////////////////////////////////////////////////////////////
            public ArrayPlacementProxy( IPlacement parent, int index )
            {
                _parent = parent;
                _index = index;

                _parent.PropertyChanged += this.OnParentPropertyChanged;
            }

            ///////////////////////////////////////////////////////////////////////
            // Exposed Data
            ///////////////////////////////////////////////////////////////////////
            public DesignReference DesignReference => _parent.DesignReference;

            public uint NodeNumber => _parent.NodeNumber;

            public string UnitLabel => _parent.UnitLabel;

            public string RetrievedValue => _parent.RetrievedValue?.Split( ',' )?.ElementAtOrDefault( _index );

            ///////////////////////////////////////////////////////////////////////
            // Public Routines
            ///////////////////////////////////////////////////////////////////////
            public void ClearRetrievedValue()
            {
                _parent.ClearRetrievedValue();
            }

            ///////////////////////////////////////////////////////////////////////
            // Private Methods
            ///////////////////////////////////////////////////////////////////////
            private void OnParentPropertyChanged( object sender, PropertyChangedEventArgs e )
            {
                switch ( e.PropertyName )
                {
                    case nameof( IPlacement.RetrievedValue ):
                        this.SignalPropertyChanged( e.PropertyName );
                        break;
                }
            }
        }

        public class ArrayElementProxy : ObservableModelItem, IEditableParameter, IValidatableParameter, IRetrievalState, IPlaceable
        {
            private readonly ArrayParameter _parent;
            private readonly int _index;
            private bool _isValid = true;
            private bool _isDisabled = false;

            ///////////////////////////////////////////////////////////////////////
            // Event Handlers
            ///////////////////////////////////////////////////////////////////////
            public event EventHandler EditCompletedHandler;

            ///////////////////////////////////////////////////////////////////////
            // Constructor
            ///////////////////////////////////////////////////////////////////////
            public ArrayElementProxy( ArrayParameter parent, IParameterValue value, int index, string layoutLocation )
            {
                _parent = parent;
                _index = index;
                this.IntendedValue = value;
                this.IntendedValue.PropertyChanged += this.OnIntendedValuePropertyChanged;

                _parent.PropertyChanged += this.OnParentPropertyChanged;

                this.Location = Parameter.ConvertToPropulsionLineLocation( this.LayoutLocation, preferUnknownOverNull: false );
            }

            public void CreationComplete()
            {
                this.Placements = _parent.Placements
                                         .Select( placement => new ArrayPlacementProxy( placement, _index ) )
                                         .ToList();
            }
            ///////////////////////////////////////////////////////////////////////
            // Exposed Data
            ///////////////////////////////////////////////////////////////////////

            public string ParentIdentifier => _parent.Identifier;

            public IParameterValue IntendedValue { get; }

            public string PGName => _parent.PGName;

            public string FieldName => _parent.FieldName;

            public PGNumber PGN => _parent.PGN;

            public int Index => _index;

            public string Identifier => $"{_parent.Identifier}.{_index}";

            public uint FieldNum => _parent.FieldNum;

            public ParameterScope Scope => _parent.Scope;

            public ParameterInstance Instance => _parent.Instance;

            public bool? AutoCapture => _parent.AutoCapture;

            public ParameterMaturity Maturity
            {
                get => _parent.Maturity;
                set => _parent.Maturity = value;
            }

            public bool IsLocked
            {
                get => _parent._isLocked[_index];
                set
                {
                    _parent._isLocked[_index] = value;
                    this.SignalPropertyChanged();
                }
            }

            public string LockedReason
            {
                get => _parent.LockedReason;
                set => _parent.LockedReason = value;
            }

            public bool IsHidden => _parent.IsHidden;

            public bool Ignore => _parent.Ignore;

            // If this is layout location indexed, return the layout location for this proxy.
            // If this is not layout location indexed, return the layout location for this array parameter.
            public string LayoutLocation => _parent._orderedLayoutLocations?.ElementAt( _index ) ??
                                            _parent.LayoutLocation;

            public ParameterState ParameterState
            {
                get
                {

                    // First off, if the parent Array hasn't retrieved any Placements, and there is at least one element in the array,
                    // we're Unretrieved no matter what else
                    if ( _parent.Placements.All( placement => placement.RetrievedValue == null ) &&
                         _parent.EncodedElementCount > 0 )
                    {
                        return ParameterState.Unretrieved;
                    }

                    if ( _index >= _parent.EncodedElementCount )
                    {
                        // If this element beyond the end of the populated elements, then we don't expect to be retrieved
                        // as we only send the number of elements that are populated, but we still need to check
                        // that none of the placements have an unexpected value in case the vessel has more populated elements
                        // than we do (which is a Mismatch)
                        bool anyMismatched = this.Placements.Any( placedParameter => ( placedParameter.RetrievedValue != null ) &&
                                                                                       !this.IntendedValue.EqualsRetrievedValue( placedParameter.RetrievedValue ) );
                        return ( anyMismatched ) ? ParameterState.Mismatched : ParameterState.Matched;
                    }
                    else
                    {
                        // If any of the retrieved values do not match our intended value, we have a mismatch ...
                        // Additionally if there are _no_ retrieved values, given that the parent has retrieved something, this
                        // is also a mismatch (retrieved array is shorter than expected).
                        // If all the values that have been retrieved match, but there are some unretrieved, then our state is Unretrieved
                        // i.e. Mismatched has a higher priority in our state than Unretrieved

                        var placements = this.Placements;
                        if ( placements.All( placement => placement.RetrievedValue == null ) ||
                             placements.Any( x => x.RetrievedValue != null && !this.IntendedValue.EqualsRetrievedValue( x.RetrievedValue ) ) )
                        {
                            // This is a mismatch as either:
                            //   - our parent has retrieved something (otherwise we would have already returned Unretrieved),
                            //     but this Proxy has not - if we don't it means the retrieved array is shorter than expected.
                            //   - or we have a retrieved value that doesn't match our intended value
                            return ParameterState.Mismatched;
                        }

                        // At this point, we know that at least some of the placements have been retrieved, and that
                        // all the retrieved values match our intended value,
                        // but we still need to check that we have retrieved _all_ the placements - otherwise we're still Unretrieved
                        return placements.All( x => x.RetrievedValue != null ) ? ParameterState.Matched : ParameterState.Unretrieved;
                    }
                }
            }

            public IEnumerable<IPlacement> Placements { get; private set; }

            public bool IsDisabled
            {
                get => _isDisabled;
                set
                {
                    if ( _isDisabled != value )
                    {
                        _isDisabled = value;
                        if ( !_isDisabled )
                        {
                            // The proxy has become enabled, ensure the parent array is also enabled
                            _parent.IsDisabled = false;
                        }

                        this.SerialisedIntendedValue = _parent.DisabledDefault;
                        this.SignalPropertyChanged();
                    }
                }
            }

            public string ValidationMethod => _parent.ValidationMethod;

            public List<ParameterValidation> ParameterValidations => _parent.ParameterValidations;

            public List<EnableCondition> EnableConditions => _parent.EnableConditions;

            public bool IsValid
            {
                get => _isValid;
                set
                {
                    _isValid = value;
                    this.SignalPropertyChanged();
                }
            }

            public string SerialisedIntendedValue
            {
                get => this.IntendedValue.SerialisedValue;
                set => this.IntendedValue.SerialisedValue = value;
            }

            public bool IntendedValueIsValid => this.IntendedValue.ValueIsValid;

            public PropulsionLineLocation? Location { get; }

            public bool IsLinkable => this.Location.IsValid();

            ///////////////////////////////////////////////////////////////////////
            // Public methods
            ///////////////////////////////////////////////////////////////////////

            // This is required for the IPlaceable interface
            public bool CaptureAsRequired()
            {
                return false;
                // PENDING: This is not needed for legacy system support but may be needed PG-based parameters systems.
            }

            public void SignalEditCompleted()
            {
                this.EditCompletedHandler?.Invoke( this, EventArgs.Empty );
            }

            public IEnumerable<(DesignReference DesignReference, uint NodeNumber)> RetrievalsRequired()
            {
                return this.Placements.Where( p => string.IsNullOrEmpty( p.RetrievedValue ) )
                                      .Select( p => (p.DesignReference, p.NodeNumber) );
            }

            public IEnumerable<(DesignReference DesignReference, uint NodeNumber)> DeliveriesRequired()
            {
                return this.Placements.Where( p => p.RetrievedValue != this.SerialisedIntendedValue )
                                      .Select( p => (p.DesignReference, p.NodeNumber) );
            }

            public void ClearRetrievedPlacementValues()
            {
                foreach ( var placement in this.Placements )
                {
                    placement.ClearRetrievedValue();
                }
            }

            public void ClearRetrieval( DesignReference designReference, uint nodeNumber )
            {
                _parent.ClearRetrieval( designReference, nodeNumber );
            }

            ///////////////////////////////////////////////////////////////////////
            // Private methods
            ///////////////////////////////////////////////////////////////////////

            private void OnParentPropertyChanged( object sender, PropertyChangedEventArgs e )
            {
                switch ( e.PropertyName )
                {
                    case nameof( _parent.SerialisedIntendedValue ):
                    case nameof( _parent.Maturity ):
                    case nameof( _parent.IsLocked ):
                    case nameof( _parent.LockedReason ):
                    case nameof( _parent.ParameterState ):
                    case nameof( _parent.IsDisabled ):
                        this.SignalPropertyChanged( e.PropertyName );
                        break;

                    default:
                        break;
                }
            }

            private void OnIntendedValuePropertyChanged( object sender, PropertyChangedEventArgs e )
            {
                if ( e.PropertyName == nameof( IParameterValue.SerialisedValue ) )
                {
                    this.SignalPropertyChanged( nameof( this.SerialisedIntendedValue ) );
                    this.SignalPropertyChanged( nameof( this.ParameterState ) );
                }
            }
        }

    }
}
