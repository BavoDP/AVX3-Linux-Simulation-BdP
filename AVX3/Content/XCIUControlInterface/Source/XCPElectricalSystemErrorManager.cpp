
#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/SystemModel.h"
#include "XCProtocol/Protocol.h"

#include "XCIUControlInterface.h"
#include "XCPElectricalSystemErrorManager.h"
#include "XCIUControlInterfaceModelManager.h"
#include "XCPAddressManager.h"
#include "OperatingConditionManager.h"

using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Comms::Network;

namespace
{
    bool ErrorItemMatch( const AVX3::XCPElectricalSystemErrorManager::ErrorItemT& existing,
                         const AVX3::XCPElectricalSystemErrorManager::ErrorItemT& itemToMatch )
    {
        return ( existing.ID == itemToMatch.ID ) &&
               ( existing.SubCode == itemToMatch.SubCode );
    }
}

namespace AVX3
{
    XCPElectricalSystemErrorManager::ErrorListT XCPElectricalSystemErrorManager::_errorList;
    uint32_t XCPElectricalSystemErrorManager::_tickCount = 0;
    NetworkPortReference XCPElectricalSystemErrorManager::_networkReference = NoNetwork;

    void XCPElectricalSystemErrorManager::Tick()
    {
        if ( !XCIUControlInterface::NodeRecordExists() ||
             ( XCIUControlInterface::Binding().ElectricalSystemInterfaceCount == 0 ) ||
             ( _networkReference == NoNetwork ) ||
             !OperatingConditionManager::IsOperational() )
        {
            return;
        }

        // Currently we only support sending errors from the ElectricalSystemAlarmController address.
        const ISO11783Protocol::Address source = XCPAddressManager::ToAddress( XCTypes::Function::ElectricalSystemAlarmController, 0 );

        if ( _tickCount == 0 )
        {
            // Build the error list from all the upstream ElectricalSystemErrorList Sources on the first tick.
            BuildErrorList();
        }

        // Initialise with default ::None values. If there are no errors we'll send one empty page anyway.
        XCProtocol::ErrorPage page;
        if ( UpdateErrorPage( page, _tickCount ) ||
             _tickCount == 0 )
        {
            NetworkService::SendFrom( &page, source, _networkReference );
        }
        // else - no more pages to send

        _tickCount = ( _tickCount + 1 ) % _TicksPerCycle;
    }

    void XCPElectricalSystemErrorManager::BuildErrorList()
    {
        _errorList.Clear();

        const auto& systemModel = SystemModelManager::Instance().SystemModel();
        for ( const auto& iter : systemModel.ElectricalSystemInterfaces() )
        {
            if ( const auto* perrorController = iter.Item().ElectricalSystemErrorController();
                 perrorController != nullptr )
            {
                const auto& errorList = perrorController->ElectricalSystemErrorList().Value();
                for ( uint32_t i = 0; i < errorList.Count(); i++ )
                {
                    const auto* perror = errorList.Item( i );

                    // If we're only sent ::None then the list is empty.
                    if ( static_cast<AVX3Types::ElectricalSystemErrorID>( perror->ID ) != AVX3Types::ElectricalSystemErrorID::None )
                    {
                        ErrorItemT err;
                        err.ID = static_cast<AVX3Types::ElectricalSystemErrorID>( perror->ID );

                        // If we have the TooManyErrors ID, then set the SubCode to 0. The SubCode gets set to the number
                        // of excess errors in that list and we don't want to end up with duplicate TooManyErrors in our
                        // unified list.
                        err.SubCode = err.ID != AVX3Types::ElectricalSystemErrorID::TooManyErrors ?
                            AVX3Types::ElectricalSystemSubCodeKey( perror->SubCode ) :
                            AVX3Types::ElectricalSystemSubCodeKey( 0 );

                        if ( _errorList.Find( ErrorItemMatch, err ) == nullptr )
                        {
                            _errorList.Add( err );
                        }
                    }
                }
            }
        }
    }

    bool XCPElectricalSystemErrorManager::UpdateErrorPage( XCProtocol::ErrorPage& page, uint32_t pageIndex )
    {
        bool hasErrors = false;
        for ( uint32_t i = 0; i < _MaxErrorsPerPage; i++ )
        {
            uint32_t errIndex = pageIndex * _MaxErrorsPerPage + i;
            if ( errIndex >= _errorList.Count() )
            {
                break;
            }

            auto* perror = _errorList.Item( errIndex );
            page.ErrorCodes[i] = static_cast<XCTypes::ErrorCode::BaseT>( perror->ID );
            page.ErrorSubcodes[i] = static_cast<XCTypes::ErrorSubcode::BaseT>( perror->SubCode );

            hasErrors = true;
        }
        return hasErrors;
    }
}
