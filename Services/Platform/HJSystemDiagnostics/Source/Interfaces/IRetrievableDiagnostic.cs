using System;

using HamJet.Protocols.BaseProtocol;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Diagnostics.System
{
    public interface IRetrievableDiagnostic
    {
        UInt16 Code { get; set;}

        UInt32 PGN { get; }

        EnumDataValue<FailureCode> Failure { get; set; }

        void OnRetrievalComplete( PGNBasedOperationResult status );

        bool AssignFromPG( IParameterGroup parameterGroup );
    }
}
