using System;

using HamJet.Protocols.BaseProtocol;

using HamJet.Diagnostics.System;
using HamJet.Models.SystemModels.AVX3;
using HamJet.SystemAccess.AVX3.NetworkAccess;

using AVX3Types = HamJet.Types.AVX3Types;
using HJTypes = HamJet.Types.HJTypes;

using AVX3Protocol = HamJet.Protocols.AVX3Protocol;
using HJProtocol = HamJet.Protocols.HJProtocol;
using HamJet.Models.Support;

namespace HamJet.SystemAccess.AVX3
{
    public class DiagnosticsService
    {
        static public PGNBasedOperationResult Retrieve( Diagnostic diagnostic, NodeAddress retrievalAddress, int priority = NetworkOperationQueue.HighestPriority, bool blocking = false, uint maxRetryCount = 0 )
        {
            if ( diagnostic == null )
            {
                return PGNBasedOperationResult.NotStarted;
            }

            // Build SelectionFields
            var selectionFields = new PGFieldList();

            // If this is a source diagnostic add the instance
            if (diagnostic is IRetrievableSourceDiagnostic)
            {
                var sourceDiagnostic = diagnostic as IRetrievableSourceDiagnostic;
                selectionFields.Add( new PGValueField( AVX3Protocol.SourceDiagnostic.DiagnosticMetadata, sourceDiagnostic.Code, ((AVX3Types.DiagnosticCode) diagnostic.Code).ToString() ));
                // NOTE: Instance is no longer an AVX3Types.InstanceCode. We don't set the valueText here from the AVX3Types.InstanceCode enum.
                //       Interpretation of the Instance depends on the diagnostic code.
                selectionFields.Add( new PGValueField( AVX3Protocol.SourceDiagnostic.InstanceMetadata, (long) sourceDiagnostic.Instance ) );
            }
            else if ( diagnostic is LevelDiagnostic )
            {
                selectionFields.Add(
                    new PGValueField(
                        HJProtocol.LevelDiagnostic.DiagnosticMetadata,
                        diagnostic.Code,
                        ( (HJTypes.DiagnosticCode)diagnostic.Code ).ToString() ) );

                if ( diagnostic.DiagnosticInstance.IsInRange() )
                {
                    selectionFields.Add(
                        new PGValueField(
                            HJProtocol.LevelDiagnostic.InstanceMetadata,
                            diagnostic.DiagnosticInstance.BaseValue,
                            diagnostic.DiagnosticInstance.ToString() ) );
                }
            }
            else if ( diagnostic is BooleanDiagnostic ||
                      diagnostic is EnumDiagnostic ||
                      diagnostic is FlagsDiagnostic ||
                      diagnostic is NumericDiagnostic ||
                      diagnostic is UnsignedIntegerDiagnostic ||
                      diagnostic is IPv4AddressDiagnostic ||
                      diagnostic is TextDiagnostic )
            {
                selectionFields.Add( new PGValueField( HJProtocol.ValueDiagnostic.DiagnosticMetadata, diagnostic.Code, ( (HJTypes.DiagnosticCode)diagnostic.Code ).ToString() ) );

                // Add the instance field to the PG if it has been set on the Diagnostic.
                if ( diagnostic.DiagnosticInstance.IsInRange() )
                {
                    selectionFields.Add(
                        new PGValueField(
                            HJProtocol.ValueDiagnostic.InstanceMetadata,
                            diagnostic.DiagnosticInstance.BaseValue,
                            diagnostic.DiagnosticInstance.ToString() ) );
                }
            }
            else
            {
                throw new Exception( "Unsupported Diagnostic type in HamJet.SystemAccess.AVX3DiagnosticsService" );
            }

            // Submit the retrieval
            return NetworkAccessService.Retrieve( diagnostic, retrievalAddress, selectionFields, blocking, priority: priority, maxRetryCount: maxRetryCount );
        }


        static public PGNBasedOperationResult RetrieveByFailureCode<SourceDiagnosticType>(SourceDiagnosticType diagnostic, NodeAddress retrievalAddress, int priority = NetworkOperationQueue.HighestPriority, bool blocking = false )
            where SourceDiagnosticType : Diagnostic, IRetrievableSourceDiagnostic
        {
            // Build SelectionFields
            var selectionFields = new PGFieldList();
            selectionFields.Add( new PGValueField( AVX3Protocol.SourceDiagnostic.FailureMetadata, (long) diagnostic.Failure.Value, diagnostic.Failure.Value.ToString() ) );

            // Submit the retrieval
            return NetworkAccessService.Retrieve( diagnostic as Diagnostic, retrievalAddress, selectionFields, blocking, priority: priority );
        }

    }
}
