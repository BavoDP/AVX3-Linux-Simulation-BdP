using System;

using HamJet.Types.AVX3Types;
using HamJet.Data.Utilities;

namespace HamJet.Data.NodeRecords.AVX3.Base
{
    public interface IParameterStore
    {
        object FetchIntendedParameterValue( string pgName, string fieldName, string instance );
        void AssignRetrievedParameterValue( string pgName, string fieldName, string instance, string retrievedValue );


        int FetchIntendedArraySize( string pgName, string fieldName, string instance );
        object FetchIntendedArrayValue( string pgName, string fieldName, string instance, int index );
        void AssignRetrievedArrayValue( string pgName, string fieldName, string instance, int index, string retrievedValue );
    }

    public abstract class BaseNodeRecord
    {
        // 1785 is the maximum data size of a connected mode transfer
        public const int MaximumPayloadLength = 1785;

        protected const int CountMetadataBitCount = 4;
        protected const int MaximumCount = ( 1 << CountMetadataBitCount ) - 1;
        protected const int OptionMetadataBitCount = 1;

        private readonly NodeRecordHeader _header;
        private IParameterStore _parameterStore = null;

        ///////////////////////////////////////////////////////////////////////
        // Public Events
        ///////////////////////////////////////////////////////////////////////
        public class FieldUnpackedArgs : EventArgs
        {
            ///////////////////////////////////////////////////////////////////////
            // Constructor
            ///////////////////////////////////////////////////////////////////////
            public FieldUnpackedArgs( string fieldType, string fieldName, string fieldValue )
            {
                this.FieldType = fieldType;
                this.FieldName = fieldName;
                this.FieldValue = fieldValue;
            }

            ///////////////////////////////////////////////////////////////////////
            // Exposed Data
            ///////////////////////////////////////////////////////////////////////
            public string FieldType { get; private set; }

            public string FieldName { get; private set; }

            public string FieldValue { get; private set; }
        }

        // This handler will be called every time a field is unpacked during a call to IPackable.UnpackFromBytes from any NodeRecord:
        public delegate void FieldUnpackedHandler( object sender, FieldUnpackedArgs e );

        public event FieldUnpackedHandler FieldUnpacked;

        public class DataEventArgs : EventArgs
        {
            ///////////////////////////////////////////////////////////////////////
            // Constructor
            ///////////////////////////////////////////////////////////////////////
            public DataEventArgs( string dataName )
            {
                this.DataName = dataName;
            }

            ///////////////////////////////////////////////////////////////////////
            // Exposed Data
            ///////////////////////////////////////////////////////////////////////
            public string DataName { get; private set; }
        }

        // This handler will be called every time a new data structure is entered while unpacking during a call to
        // IPackable.UnpackFromBytes from any NodeRecord:
        // Note that Data structures cannot be nested, so no DataExitedHandler is required
        // This exists to handle the case where there are multiple instances of the same data struct in the same section
        // (ie count > 1)
        public delegate void DataEnteredHandler( object sender, DataEventArgs e );

        public event DataEnteredHandler DataEntered;

        public class SectionEventArgs : EventArgs
        {
            ///////////////////////////////////////////////////////////////////////
            // Constructor
            ///////////////////////////////////////////////////////////////////////
            public SectionEventArgs( string sectionName )
            {
                this.SectionName = sectionName;
            }

            ///////////////////////////////////////////////////////////////////////
            // Exposed Data
            ///////////////////////////////////////////////////////////////////////
            public string SectionName { get; private set; }
        }

        // This handler will be called every time a section is entered while unpacking during a call to IPackable.UnpackFromBytes from any NodeRecord:
        public delegate void SectionEnteredHandler( object sender, SectionEventArgs e );

        public event SectionEnteredHandler SectionEntered;

        // This handler will be called every time a section is exited while unpacking during a call to IPackable.UnpackFromBytes from any NodeRecord:
        public delegate void SectionExitedHandler( object sender, SectionEventArgs e );

        public event SectionExitedHandler SectionExited;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BaseNodeRecord()
        {
            this.PackedSize = -1;
            this.RequestCount = 0;
            this.HasMembers = false;
            _header = new NodeRecordHeader();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public int PackedSize { get; set; }

        public uint RequestCount { get; set; }

        public bool HasMembers { get; set; }

        public uint Checksum
        {
            get => _header.Checksum;
            set
            {
                _header.Checksum = value;
            }
        }

        public uint BindingKey
        {
            get => _header.BindingKey;
            set
            {
                _header.BindingKey = value;
            }
        }

        public NodeType NodeType
        {
            get => _header.NodeType;
            set
            {
                _header.NodeType = value;
            }
        }

        public byte Version
        {
            get => _header.Version;
            protected set
            {
                _header.Version = value;
            }
        }

        public byte DesignReference
        {
            get => _header.DesignReference;
            set
            {
                _header.DesignReference = value;
            }
        }

        public byte[] PackedHeader => _header.Packed;

        public IParameterStore ParameterStore
        {
            get
            {
                if ( _parameterStore == null )
                {
                    throw new NotSupportedException( "BaseNodeRecord.ParameterStore accessed with no ParameterStore set " );
                }
                return _parameterStore;
            }
            set
            {
                _parameterStore = value;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        // Legacy support for Node Records prior to v18. v18 and later call the IParameterStore methods directly.
        // Once (if?) support for everything older than v18 is dropped, these can be removed
        public uint FetchIntendedParameterValue( string pgName, string fieldName, string instance )
        {
            object value = this.ParameterStore.FetchIntendedParameterValue( pgName, fieldName, instance );
            return this.ToUInt( value );
        }

        public void AssignRetrievedParameterValue( string pgName, string fieldName, string instance, string retrievedValue )
        {
            this.ParameterStore.AssignRetrievedParameterValue( pgName, fieldName, instance, retrievedValue );
        }

        public uint FetchIntendedArraySize( string pgName, string fieldName, string instance )
        {
            return (uint)this.ParameterStore.FetchIntendedArraySize( pgName, fieldName, instance );
        }

        public uint FetchIntendedArrayValue( string pgName, string fieldName, string instance, uint index )
        {
            object value = this.ParameterStore.FetchIntendedArrayValue( pgName, fieldName, instance,(int)index );
            return this.ToUInt( value );
        }

        public void AssignRetrievedArrayValue( string pgName, string fieldName, string instance, uint index, string retrievedValue )
        {
            this.ParameterStore.AssignRetrievedArrayValue( pgName, fieldName, instance, (int)index, retrievedValue );
        }
        // End legacy support methods

        public byte[] Pack()
        {
            byte[] nodeRecordData = null;

            // PENDING: Could make NodeRecordHeader IPackable and then just Pack one after the other rather than manually joining byte arrays.
            byte[] nodeRecordHeaderData = this.PackedHeader;

            if ( this is IPackable nodeRecordPayload )
            {
                byte[] nodeRecordPayloadData = nodeRecordPayload.ToBytes();

                nodeRecordData = new byte[nodeRecordHeaderData.Length + nodeRecordPayloadData.Length];

                System.Buffer.BlockCopy( nodeRecordHeaderData, 0, nodeRecordData, 0, nodeRecordHeaderData.Length );
                System.Buffer.BlockCopy( nodeRecordPayloadData, 0, nodeRecordData, nodeRecordHeaderData.Length, nodeRecordPayloadData.Length );
            }

            return nodeRecordData;
        }

        public static NodeRecordHeader GetHeader( byte[] nodeRecordData)
        {
            byte[] nodeRecordHeaderData = new byte[NodeRecordHeader.PackedLength];
            System.Buffer.BlockCopy( nodeRecordData, 0, nodeRecordHeaderData, 0, nodeRecordHeaderData.Length );
            NodeRecordHeader header = new NodeRecordHeader();
            header.Unpack( nodeRecordHeaderData );
            return header;
        }

        public void Unpack( byte[] nodeRecordData )
        {
            // PENDING: Could make NodeRecordHeader IPackable and then just Unpack one after the other rather than manually splitting byte arrays.
            byte[] nodeRecordHeaderData = new byte[NodeRecordHeader.PackedLength];
            byte[] nodeRecordPayloadData = new byte[MaximumPayloadLength];

            System.Buffer.BlockCopy( nodeRecordData, 0, nodeRecordHeaderData, 0, nodeRecordHeaderData.Length );
            System.Buffer.BlockCopy( nodeRecordData, nodeRecordHeaderData.Length, nodeRecordPayloadData,
                0, nodeRecordData.Length - nodeRecordHeaderData.Length );

            _header.Unpack( nodeRecordHeaderData );
            if ( this is IPackable nodeRecordPayload )
            {
                nodeRecordPayload.Unpack( new Unpacker( nodeRecordPayloadData ) );
            }
        }

        public static T[] InitialiseArray<T>( uint count ) where T : new()
        {
            T[] array = new T[count];
            for ( int i = 0; i < count; ++i )
            {
                array[i] = new T();
            }
            return array;
        }

        public virtual void SignalFieldUnpacked( string fieldType, string fieldName, string fieldValue )
        {
            this.FieldUnpacked?.Invoke( this, new FieldUnpackedArgs( fieldType, fieldName, fieldValue ) );
        }

        public virtual void SignalDataEntered( string dataName )
        {
            this.DataEntered?.Invoke( this, new DataEventArgs( dataName ) );
        }

        public virtual void SignalSectionEntered( string sectionName )
        {
            this.SectionEntered?.Invoke( this, new SectionEventArgs( sectionName ) );
        }

        public virtual void SignalSectionExited( string sectionName )
        {
            this.SectionExited?.Invoke( this, new SectionEventArgs( sectionName ) );
        }

        private uint ToUInt( object parameterValue )
        {
            switch ( parameterValue )
            {
                case BaseNumericType numericValue:
                    return (uint)numericValue.BaseValue;
                case Enum enumValue:
                    return (uint)System.Convert.ToInt64( enumValue );
                case bool boolValue:
                    return boolValue ? 1u : 0;
                // Fetching an IPv4Address parameter by index returns a raw byte
                case byte byteValue:
                    return byteValue;
                default:
                    return uint.MaxValue;
            }
        }

    }
}
