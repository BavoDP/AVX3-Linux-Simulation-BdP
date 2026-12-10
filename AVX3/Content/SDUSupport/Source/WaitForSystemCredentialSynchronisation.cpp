/// The Support Operation to Stop the System
///

// Includes
#include "WaitForSystemCredentialSynchronisation.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::SystemAccess::AVX3;

// Class Implementation
WaitForSystemCredentialSynchronisation::WaitForSystemCredentialSynchronisation( ManualMembership* pmembership,
                                                                                const SupportOperationsSync& operationData ) :
    _pmembership( pmembership ),
    _boundGUID( operationData.BoundUnitGUID ),
    _replacementGUID( operationData.ReplacementUnitGUID )
{
    Trace::WriteLine( __FUNCTION__ );
    if ( _pmembership != nullptr )
    {
        // Keep Overridden and Stopped
        _pmembership->Override();
        _pmembership->Stop();
    }
}

WaitForSystemCredentialSynchronisation::~WaitForSystemCredentialSynchronisation()
{
    Trace::WriteLine( __FUNCTION__ );
}

PercentageShort WaitForSystemCredentialSynchronisation::Poll()
{
    if ( _pmembership == nullptr )
    {
        return PercentageShort::Error;
    }
    // Keep Overridden and Stopped
    _pmembership->Override();
    _pmembership->Stop();

    auto nodeIsTrustedLambda = []( const Node& node ) -> bool
    {
        return ( (node.FirstPresentNetworkInfo() == nullptr) || node.HasTrust() );
    };
    Function<bool, const Node&> nodeIsTrusted( nodeIsTrustedLambda );

    PercentageShort progress = Progress( NodeTracker::Count( nodeIsTrusted ), NodeTracker::NodeCount() );
    Trace::WriteLineIf( _Trace || !IsInRange( progress ), "%s: %u %s", __FUNCTION__, progress.BaseValue(), PercentageShort::ToString( progress ) );
    return progress;
}


PercentageShort WaitForSystemCredentialSynchronisation::ReportFailure()
{
    if ( _pmembership == nullptr )
    {
        return PercentageShort::Error;
    }
    // Keep Overridden and Stopped
    _pmembership->Override();
    _pmembership->Stop();

    // ALWAYS Assume previously bound Unit is OK - in most replacements we will not be able to see it now
    // It's only for 'swaps' that we will be able to see it and check that it has Trust
    bool boundOk = true;
    if ( IsInRange( _boundGUID ) )
    {
        // This is only executed IF this is the after-replacement SystemCredential Synchronisation...
        Unit* punit = NodeTracker::FindUnit( _boundGUID );
        if ( punit != nullptr )
        {
            // The Unit is present in NodeTracker - we must have seen part of it at some time.
            // However we can't really tell if that was before or after the replacement... We say we don't support hot-swaps, but that won't stop
            // people from trying them...
            // Check that either:
            //  a) We can't see ANY Nodes of the Unit, or
            //  b) We can see ALL Nodes (we're in a Dual-Network Node after all) and we Trust ALL of them
            const Node* pnode = nullptr;
            uint_fast8_t nodeCount = 0;
            uint_fast8_t unseenCount = 0;
            for ( uint_fast8_t i = 0; ( (pnode = punit->NodeByNumber( i )) != nullptr ) && boundOk; i++ )
            {
                if ( pnode->Type() == AVX3Types::AppType::RemoteSupportNode )
                {
                    // These don't come into the equation...
                    continue;
                }
                nodeCount++;
                if ( pnode->FirstPresentNetworkInfo() == nullptr )
                {
                    unseenCount++;
                    // We can't see this Node - in which case we shouldn't be able to see ANY Nodes of this Unit
                    // Check the counts match - this will also trigger a bang-out if they don't
                    boundOk = ( nodeCount == unseenCount );
                }
                else if ( (unseenCount != 0) || !pnode->HasTrust() )
                {
                    // We CAN see this Node - but we don't Trust it OR there has been something we couldn't see
                    // This will also trigger a bang-out
                    boundOk = false;
                }
                else
                {
                    // Leave 'boundOk' as true
                }
            }
        }
    }
    // Replacements default to "Not OK" - they need to *prove* they're all Trusted now
    // Also, if this is NOT after a Unit Replacement (GUID is not in-range), then we still want to return 'PercentageShort::Error'...
    bool replacementOk = false;
    if ( IsInRange( _replacementGUID ) )
    {
        // This is only executed IF this is the after-replacement SystemCredential Synchronisation...
        Unit* punit = NodeTracker::FindUnit( _replacementGUID );
        if ( punit != nullptr )
        {
            // Check that we can see ALL Nodes (we're in a Dual-Network Node after all) and we Trust ALL of them
            const Node* pnode = nullptr;
            for ( uint_fast8_t i = 0; (pnode = punit->NodeByNumber( i )) != nullptr; i++ )
            {
                if ( pnode->Type() == AVX3Types::AppType::RemoteSupportNode )
                {
                    // These don't come into the equation...
                    continue;
                }
                // Check that we can see it, AND we Trust it (Trust is not necessarily cleared if we lose sight of a Node)
                replacementOk = (pnode->FirstPresentNetworkInfo() != nullptr) && pnode->HasTrust();
                if ( !replacementOk )
                {
                    // Bang-out on the first un-trusted Replacement Unit Node...
                    break;
                }
            }
        }
    }
    return (boundOk && replacementOk) ? PercentageShort::OK : PercentageShort::Error;
}
