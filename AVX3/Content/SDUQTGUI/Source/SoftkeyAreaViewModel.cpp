/// The ViewModel for the Softkey Area.
///

#include "IPCServer.h"
#include "SoftkeyAreaViewModel.h"
#include "Protocol.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

SoftkeyAreaViewModel::SoftkeyAreaViewModel()
{
    IPCServer::RegisterViewModel( "softkey", this );

    for ( uint8_t i = 0; i < _SoftkeyCount; i++ )
    {
        _softkeyList.append( &(_softkey[i]) );
    }
}

IPCResult SoftkeyAreaViewModel::Populate( int argc, char* argv[] )
{
    int32_t value;
    char softkeyName[20];
    char highlightedName[20];
    char shaftBrakeStatus[20];
    IPCResult result = IPCResult::Unknown;

    if ( argc <= 3 || sscanf( argv[3], "%d", &value ) != 1 )
    {
        result = IPCResult::BadInteger;
    }
    else
    {
        for ( uint_fast8_t softkeyIndex = 0; softkeyIndex < _SoftkeyCount; softkeyIndex++ )
        {
            sprintf( highlightedName, "highlighted_%d", softkeyIndex );

            sprintf( shaftBrakeStatus, "shaftBrakeStatus_%d", softkeyIndex );

            for ( int labelIndex = 0; labelIndex < SoftkeyViewModel::MaximumSoftkeyLabels; labelIndex++ )
            {
                // Argument form:
                //  <label>_<keynumber> <value>
                // Label IDs are specified by letter: a,b,... and keynumber is enumerated from 0 (being the
                // leftmost key). Values are mapped to the SoftkeyState enum.
                //
                // keynumber    0      1     ...
                // label     | abcd | abcd | ...

                char labelID = 'a' + labelIndex;
                sprintf( softkeyName, "%c_%d", labelID, softkeyIndex );

                if ( strcmp( argv[2], softkeyName ) == 0 )
                {
                    return _softkey[softkeyIndex].SetState( labelIndex, static_cast<SDUGUITypes::SoftkeyState>( value ) );
                }
            }

            if ( strcmp( argv[2], highlightedName ) == 0 )
            {
                return _softkey[softkeyIndex].SetHighlighted( static_cast<bool>( value ) );
            }
            else if (  strcmp( argv[2], shaftBrakeStatus ) == 0)
            {
                 return _softkey[softkeyIndex].SetShaftBrakeStatus( static_cast<SDUGUITypes::ShaftBrakeStatus>( value ) );
            }
            else
            {
                // Continue...
            }
        }
    }

    return result;
}
