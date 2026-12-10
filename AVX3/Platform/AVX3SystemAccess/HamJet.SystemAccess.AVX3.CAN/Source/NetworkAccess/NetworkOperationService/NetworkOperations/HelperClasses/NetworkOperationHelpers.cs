using System;

using HamJet.Protocols.BaseProtocol;

using HamJet.Models.SystemModels.AVX3;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class NetworkOperationHelpers
    {
        public static PGNBasedOperationResult MapErrorCodeToResult( ErrorNo errorCode )
        {
            PGNBasedOperationResult result;

            if ( errorCode == ErrorNo.ErrorIllegal )
            {
                result = PGNBasedOperationResult.FailedIllegalArg;
            }
            else if ( errorCode == ErrorNo.ErrorInvalid )
            {
                result = PGNBasedOperationResult.FailedInvalidState;
            }
            else if ( errorCode == ErrorNo.ErrorTimeout )
            {
                result = PGNBasedOperationResult.FailedProtocolTimeout;
            }
            else if ( errorCode == ErrorNo.ErrorAgain )
            {
                result = PGNBasedOperationResult.FailedUnavailable;
            }
            else if ( errorCode == ErrorNo.ErrorAccess )
            {
                result = PGNBasedOperationResult.FailedPermissionDenied;
            }
            else if ( errorCode == ErrorNo.ErrorNotSupported )
            {
                result = PGNBasedOperationResult.FailedNotSupported;
            }
            else
            {
                result = PGNBasedOperationResult.FailedOther;
            }

            return result;
        }
    }
}
