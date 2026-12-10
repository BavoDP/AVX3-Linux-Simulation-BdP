using System.Runtime.Serialization;

namespace HamJet.SystemAccess.AVX3.SDU.SDUAccess
{
    [DataContract()]
    public class DataChunk
    {
        public DataChunk( int maximumChunkSize )
        {
            this.Length = 0;
            this.Data = new byte[maximumChunkSize];
            this.ReceiveChunkCapacity = maximumChunkSize;
        }

        [DataMember]
        public int Length { get; set; }

        [DataMember]
        public byte[] Data { get; set; }

        [DataMember]
        public int ReceiveChunkCapacity { get; set; }
    }

    [DataContract()]
    public class SDUSessionHandle
    {
        private int _handleValue;

        public SDUSessionHandle()
        {
            _handleValue = 0;
        }

        public SDUSessionHandle( int value )
        {
            _handleValue = value;
        }

        [DataMember]
        public int Value
        {
            get { return _handleValue; }
            set { _handleValue = value; }
        }
    }
}
