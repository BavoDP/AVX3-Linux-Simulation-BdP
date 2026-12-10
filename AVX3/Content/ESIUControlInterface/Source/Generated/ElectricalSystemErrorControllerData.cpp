///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsGen.py
/// XML Model:
///     BuildTools/CodeGen/ErrorAndNotificationsGen/Source/ErrorAndNotificationsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/ErrorControllerData.cpp.tmpl -o Source/Generated/ElectricalSystemErrorControllerData.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml ../../Platform/AVX3NotificationDefinitions/ElectricalSystemErrorsAndNotifications.xml
///
/// $generated
///

// Includes

#include "ElectricalSystemErrorOverrides.h"


#include "ElectricalSystemErrorControllerData.h"
#include "AVX3Errors.h"

using AVX3::ElectricalSystemErrorControllerData;
using HamJet::Types::AVX3Types::ErrorState;

bool ElectricalSystemErrorControllerData::UpdatePrevailingErrors()
{
    // Set all active errors to "Healed" first, and then re-activate the ones we need to.
    // NOTE - this means that we can't detect "Reactivated", but it makes the code a lot simpler.
    // Setting an error to Reactivated doesn't casue any different behaviour to Active, other then getting
    // promoted to Active when sent out - we don't send the State on the bus
    const uint32_t activeErrorCount = HamJet::RTE::Math::Min( _prevailingErrors.Count(), _MaxErrorCount - 1 );
    for ( uint32_t i = 0; i < activeErrorCount; i++ )
    {
        _prevailingErrors.Item( i )->State = HamJet::Types::AVX3Types::ErrorState::Healed;
    }

    // Remove "TooManyErrors" if it is present in the list - we'll re-add it below if needed.
    // It will always be the last item in the list, but not necessarily at (_MaxErrorCount-1) because
    // we may have removed healed errors which will have shifted everything down.
    if ( !_prevailingErrors.IsEmpty() )
    {
        if ( const auto* plast = _prevailingErrors.Item( _prevailingErrors.Count() - 1 );
             ( plast != nullptr ) && ( plast->ID == ErrorIDT::TooManyErrors ) )
        {
            _prevailingErrors.Remove( *plast );
        }
    }
    _maskedErrors.Tick();
    _changed = false;

    AVX3Errors::Init();
    CheckAVX3Errors();
    if ( _useCorvusErrorCheckers )
    {
        CheckCorvusErrors();
    }
    if ( _useDanfossErrorCheckers )
    {
        CheckDanfossErrors();
    }
    if ( _useHJECSErrorCheckers )
    {
        CheckHJECSErrors();
    }
    if ( _useInTechErrorCheckers )
    {
        CheckInTechErrors();
    }
    if ( _useXCPErrorCheckers )
    {
        CheckXCPErrors();
    }

    // Note: the addition of "TooManyErrors", or an increment to its sub-code, is not counted as a change
    // because _change is used to reset the next page to send to zero, but TooManyErrors is _always_ on the
    // last page, so resetting the page to zero will always make it take longer for the rest of the system to see the page!

    return _changed;
}

HamJet::Protocols::BaseProtocol::IParameterGroup& ElectricalSystemErrorControllerData::ErrorPage( uint_fast8_t pageIndex )
{
    ErrorControllerInternal::UpdateErrorPage<ErrorIDT>( pageIndex, _errorPage, _prevailingErrors );
    return _errorPage;
}

void ElectricalSystemErrorControllerData::RemoveHealedErrors()
{
    ErrorControllerInternal::RemoveHealedErrors( _prevailingErrors );
}

/// Configure which sets of error checkers to use
///
void ElectricalSystemErrorControllerData::Configure( bool useCorvusErrorCheckers, bool useDanfossErrorCheckers, bool useHJECSErrorCheckers, bool useInTechErrorCheckers, bool useXCPErrorCheckers )
{
    _useCorvusErrorCheckers = useCorvusErrorCheckers;
    _useDanfossErrorCheckers = useDanfossErrorCheckers;
    _useHJECSErrorCheckers = useHJECSErrorCheckers;
    _useInTechErrorCheckers = useInTechErrorCheckers;
    _useXCPErrorCheckers = useXCPErrorCheckers;
}

void ElectricalSystemErrorControllerData::RecordErrorIsActive( ErrorIDT error, SubCodeKeyT subCode )
{
    // Error overrides are handled here. Note this is separate to the per-Error and SubCode Masking that is handled by MaskedErrors
    if ( ElectricalSystemErrorOverrides::ErrorIsMasked( error ) )
    {
        return;
    }

    // Check if the error was already present
    ErrorListItem* perror = _prevailingErrors.Find( ErrorListItem::ErrorMatch, error, subCode );
    if ( perror != nullptr )
    {
        perror->State = ErrorState::Active;
        // We don't detect re-activated here, so can't mark that as a change, but we don't really care - we don't expose Healed/Active/Reactivated
        // on the bus, so a change from Healed->Active doesn't change the list we send out
    }
    else if ( _prevailingErrors.Count() < ( _MaxErrorCount - 1 ) )
    {
        // Not already present in the list, and there is space to add it
        _prevailingErrors.Add( { error, subCode, ErrorState::Active } );
        _changed = true;
    }
    else if ( _prevailingErrors.IsFull() )
    {
        // Not present in the list, and no space to add it, and we already added "TooManyErrors" - just increment the sub-code
        // Don't count this as a change
        _prevailingErrors.Item( _MaxErrorCount - 1 )->SubCode++;
    }
    else
    {
        // Not present in the list, and no space to add it, and we haven't added "TooManyErrors" yet so do so now
        _prevailingErrors.Add( { ErrorIDT::TooManyErrors, static_cast<SubCodeKeyT>( 1 ), ErrorState::Active } );
        // Don't count as changed - we always remove "TooManyErrors" at the start of each update, so setting _changed here will mean
        // that we forever send out page 0 of the list
    }
}

void ElectricalSystemErrorControllerData::RecordPotentiallyMaskedErrorIsActive( ErrorIDT error, SubCodeKeyT subCode )
{
    _maskedErrors.RecordActive( error, subCode );
    // Even if it wasn't masked before, it may now be masked until it's been active for long enough
    if ( !_maskedErrors.IsMasked( error, subCode ) )
    {
        RecordErrorIsActive( error, subCode );
    }
}

void ElectricalSystemErrorControllerData::RecordErrorIsMasked( ErrorIDT error, SubCodeKeyT subCode )
{
    // Heal if the error was already added by a previous checker.
    // Note this isn't a perfect undo: If a previous checker added this Error, which we now want to mask,
    // but it couldn't fit and caused TooManyErrors to be added or have its subcode incremented, this operation cannot revert that.
    // We can also not reset the `_changed` flag, so a new Error being added but then masked on the first tick (even by a previously existing Error) will count
    // as a change. However, as that Error will now be left Healed for the next round (between the list being cleared),
    // this won't count as a change on subsequent calls, so shouldn't lock the Error Page at 0 permanently.
    // To support a full undo we would need to generate _prevailingErrors after taking masking into account, from a larger capacity internal data store.
    ErrorListItem* perror = _prevailingErrors.Find( ErrorListItem::ErrorMatch, error, subCode );
    if ( perror != nullptr )
    {
        // It may already be Healed, but that's OK
        perror->State = ErrorState::Healed;
    }

    // Register the Mask to prevent subsequent checkers from adding it:
    _maskedErrors.RecordMask( error, subCode );
}
