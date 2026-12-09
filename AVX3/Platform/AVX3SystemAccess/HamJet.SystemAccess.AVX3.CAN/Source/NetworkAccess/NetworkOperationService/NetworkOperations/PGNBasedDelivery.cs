using System;

using HamJet.Protocols.BaseProtocol;
using HamJet.Diagnostics.App;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class PGNBasedDelivery : DeliveryOperation
    {
        private readonly PGFieldList _payloadFields;

        private readonly ushort _retryTimeout;

        private PGNBasedOperationResult _result;

        ////////////////////////////////////////////////////////////////////////
        // Constructors
        ////////////////////////////////////////////////////////////////////////
        public PGNBasedDelivery( uint PGN, PGFieldList payloadFields, NodeAddress deliveryAddress, ushort retryTimeout, bool blocking = false  )
            : base(deliveryAddress)
        {
            this.DeliveryPGN = PGN;
            this.Blocking = blocking;

            _payloadFields = payloadFields;

            _retryTimeout = retryTimeout;

            _result = PGNBasedOperationResult.NotStarted;
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public uint DeliveryPGN { get; private set; }

        public bool Blocking { get; set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public bool Start()
        {
            _isComplete.Reset();

            bool startOk = false;

            if ( base.ToNodeAddress != null )
            {
                base.Start( this.DeliveryPGN, NetworkAccessService.NetworkPort(this.ToNetwork),
                    (uint) this.ToNetwork, this.ToAddress, this.EncodePayloadFields(), _retryTimeout );

                startOk = true;
            }

            return startOk;
        }

        public PGNBasedOperationResult AwaitCompletion()
        {
            // 3 retries
            if ( !base._isComplete.WaitOne( ( ( _retryTimeout + 1 ) * 3 ) ) )
            {
                _result = PGNBasedOperationResult.FailedLocalTimeout;
            }

            return _result;
        }

        public void OnDeliverySuccess()
        {
            _result = PGNBasedOperationResult.Successful;

            base.Done();

            Record.Detail( $"{base.ToNetwork}:{(byte)base.ToAddress} - {this.DeliveryPGN} delivery successful",
                           "PGNDelivery", base.ToNetwork.ToString() );

            _isComplete.Set();
        }

        public void OnDeliveryError()
        {
            var errorNumber = ErrorNo.ErrorUnknown;

            try
            {
                // The call to LastError has been known to throw exceptions
                errorNumber = base.LastError();
            }
            catch ( Exception e )
            {
                Record.Exception( e );
            }

            _result = NetworkOperationHelpers.MapErrorCodeToResult( errorNumber );

            Record.Error( $"{base.ToNetwork}:{(byte)base.ToAddress} - {errorNumber} occurred while delivering {this.DeliveryPGN}",
                          "PGNDelivery", base.ToNetwork.ToString() );

            _isComplete.Set();
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private HamJet.Protocols.BaseProtocol.EncodedFields EncodePayloadFields()
        {
            var encodedFields = new HamJet.Protocols.BaseProtocol.EncodedFields();

            foreach ( PGField field in _payloadFields )
            {
                if ( field is PGValueField valueField )
                {
                    encodedFields.Add( valueField.Position, valueField.Value, valueField.Width );
                }
                else if ( field is PGTextField textField )
                {
                    // PENDING: This is not (yet) supported in the C++ codebase!

                    byte length  = textField.TextLength;
                    uint8_tArray swigBytes = new uint8_tArray(length);
                    HamJet.RTE.Utilities.ByteArrayConverter.ToSwig(swigBytes, textField.EncodedText, length);

                    // Add the field number and the data, with the length prefixed.
                    encodedFields.Add(textField.Position, swigBytes.cast(), length, true);

                }
                else if ( field is PGBlobField blobField )
                {
                    var length = blobField.Blob.Length;
                    uint8_tArray swigBytes = new uint8_tArray(length);
                    HamJet.RTE.Utilities.ByteArrayConverter.ToSwig(swigBytes, blobField.Blob, (uint)length);

                    // Add the field number and the data, without a length prefixed.
                    encodedFields.Add(blobField.Position, swigBytes.cast(), (uint)length, false);
                }
                else if ( field is PGByteArrayField byteArrayField )
                {
                    int length = byteArrayField.ByteArray.Length;
                    uint8_tArray swigBytes = new uint8_tArray(length);
                    HamJet.RTE.Utilities.ByteArrayConverter.ToSwig(swigBytes, byteArrayField.ByteArray, (uint) length);

                    // Add the field number and the data, with the length prefixed.
                    encodedFields.Add(byteArrayField.Position, swigBytes.cast(), (uint) length, false);
                }
            }

            return encodedFields;
        }

        ////////////////////////////////////////////////////////////////////////
        // Event Handlers
        ////////////////////////////////////////////////////////////////////////
    }
}
