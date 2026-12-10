/// The ViewModel for the current Lamp Test
///

#include "JetSetupSummaryViewModel.h"
#include "IPCServer.h"

using namespace AVX3;
using HamJet::Protocols::GUIProtocol::IPCResult;

JetSetupSummaryViewModel::JetSetupSummaryViewModel()
    :
    CollectionViewModel( "jet_setup_sum" ),
    // { steering, reverse }
    _high0{ 0.0, 0.0 },
    _mid0{ 0.0, 0.0 },
    _low0{ 0.0, 0.0 },
    _high1{ 0.0, 0.0 },
    _mid1{ 0.0, 0.0 },
    _low1{ 0.0, 0.0 },
    _deadbandPlus{ 0.0, 0.0 },
    _deadbandMinus{ 0.0, 0.0 }
{
    IPCServer::RegisterViewModel( "jet_setup_sum", this );
}

IPCResult JetSetupSummaryViewModel::Populate( int32_t argc, char *argv[] )
{
    IPCResult result = CollectionViewModel::Populate( argc, argv );

    char n[1] = { '\0' };
    char* attrib = ( argc > 2 && argv[2] != nullptr ) ? argv[2] : n;
    char* value = ( argc > 3 && argv[3] != nullptr ) ? argv[3] : n;

    bool changed = false;

    if ( strcmp( attrib, "s_high_0" ) == 0 )
    {
        result = PopulateQReal( _high0[0], value, changed );
        if ( changed )
        {
            emit high0Changed();
        }
    }
    else if ( strcmp( attrib, "s_mid_0" ) == 0 )
    {
        result = PopulateQReal( _mid0[0], value, changed );
        if ( changed )
        {
            emit mid0Changed();
        }
    }
    else if ( strcmp( attrib, "s_low_0" ) == 0 )
    {
        result = PopulateQReal( _low0[0], value, changed );
        if ( changed )
        {
            emit low0Changed();
        }
    }
    else if ( strcmp( attrib, "s_high_1" ) == 0 )
    {
        result = PopulateQReal( _high1[0], value, changed );
        if ( changed )
        {
            emit high1Changed();
        }
    }
    else if ( strcmp( attrib, "s_mid_1" ) == 0 )
    {
        result = PopulateQReal( _mid1[0], value, changed );
        if ( changed )
        {
            emit mid1Changed();
        }
    }
    else if ( strcmp( attrib, "s_low_1" ) == 0 )
    {
        result = PopulateQReal( _low1[0], value, changed );
        if ( changed )
        {
            emit low1Changed();
        }
    }
    else if ( strcmp( attrib, "s_plus" ) == 0 )
    {
        result = PopulateQReal( _deadbandPlus[0], value, changed );
        if ( changed )
        {
            emit deadbandPlusChanged();
        }
    }
    else if ( strcmp( attrib, "s_minus" ) == 0 )
    {
        result = PopulateQReal( _deadbandMinus[0], value, changed );
        if ( changed )
        {
            emit deadbandMinusChanged();
        }
    }
    // Reverse
    else if ( strcmp( attrib, "r_high_0" ) == 0 )
    {
        result = PopulateQReal( _high0[1], value, changed );
        if ( changed )
        {
            emit high0Changed();
        }
    }
    else if ( strcmp( attrib, "r_mid_0" ) == 0 )
    {
        result = PopulateQReal( _mid0[1], value, changed );
        if ( changed )
        {
            emit mid0Changed();
        }
    }
    else if ( strcmp( attrib, "r_low_0" ) == 0 )
    {
        result = PopulateQReal( _low0[1], value, changed );
        if ( changed )
        {
            emit low0Changed();
        }
    }
    else if ( strcmp( attrib, "r_high_1" ) == 0 )
    {
        result = PopulateQReal( _high1[1], value, changed );
        if ( changed )
        {
            emit high1Changed();
        }
    }
    else if ( strcmp( attrib, "r_mid_1" ) == 0 )
    {
        result = PopulateQReal( _mid1[1], value, changed );
        if ( changed )
        {
            emit mid1Changed();
        }
    }
    else if ( strcmp( attrib, "r_low_1" ) == 0 )
    {
        result = PopulateQReal( _low1[1], value, changed );
        if ( changed )
        {
            emit low1Changed();
        }
    }
    else if ( strcmp( attrib, "r_plus" ) == 0 )
    {
        result = PopulateQReal( _deadbandPlus[1], value, changed );
        if ( changed )
        {
            emit deadbandPlusChanged();
        }
    }
    else if ( strcmp( attrib, "r_minus" ) == 0 )
    {
        result = PopulateQReal( _deadbandMinus[1], value, changed );
        if ( changed )
        {
            emit deadbandMinusChanged();
        }
    }
    else
    {
    }

    return result;
}
