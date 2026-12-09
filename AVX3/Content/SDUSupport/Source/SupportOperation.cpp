/// A base class for the set of Support Operations that can be performed by the SDUSupport Node.
/// Used to implement the Strategy Pattern for each of the different Support Operations.
///

// Includes
#include "SupportOperation.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

// Class implementation
PercentageShort SupportOperation::Progress( uint32_t workDone, uint32_t totalWorkload )
{
    return ( workDone == totalWorkload ) ?
           PercentageShort::OK :
           Convert::FractionTo<PercentageShort>( workDone * 100, totalWorkload );
}