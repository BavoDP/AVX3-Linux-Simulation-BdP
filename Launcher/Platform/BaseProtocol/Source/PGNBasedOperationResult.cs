
namespace HamJet.Protocols.BaseProtocol
{
    public enum PGNBasedOperationResult
    {
        NotStarted = 0,
        Started = 1,
        Duplicate = 2,
        Successful = 3,
        FailedLocalTimeout = 4,
        FailedIllegalArg = 5,
        FailedInvalidState = 6,
        FailedProtocolTimeout = 7,
        FailedUnavailable = 8,
        FailedPermissionDenied = 9,
        FailedNotSupported = 10,
        FailedOther = 11
    }
}
