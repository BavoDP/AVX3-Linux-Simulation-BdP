
#include <utility>
#include "MockJetModelManager.mock.h"
#include "HJDataUtilities/Convert.h"


using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;

namespace
{
    // ( X=Shaft Speed             Y=Throttle Percentage )
    static HamJet::RTE::Utilities::LinearInterpolater2D<MockJetModelManager::Capacity> mockThrottleLookup;
}

void MockJetModelManager::InitialiseThrottleLookup( const HamJet::RTE::Utilities::Point2D( &points )[Capacity] )
{
    mockThrottleLookup.Init( points, Capacity );
}

PhysicalThrottle JetModelManager::ShaftRPMToEngineThrottle( JetShaftRPM rpm )
{
    PercentageUnipolar throttle = PercentageUnipolar::Unknown;
    if ( mockThrottleLookup.IsInitialised() )
    {
        if ( IsInRange( rpm.Value ) )
        {
            if ( float throttleOutput = 0.0f;
                 mockThrottleLookup.YFromX( Convert::ToFloat( rpm.Value ), throttleOutput ) == ErrorNo::ErrorOK )
            {
                throttle = Convert::FloatTo<HJTypes::PercentageUnipolar>( throttleOutput );
            }
        }
    }
    return PhysicalThrottle{ throttle };
}

JetShaftRPM JetModelManager::EngineThrottleToShaftRPM( PhysicalThrottle throttle )
{
    RPM rpm = RPM::Unknown;
    if ( mockThrottleLookup.IsInitialised() )
    {
        if ( IsInRange( throttle.Value ) )
        {
            if ( float rpmFloat = 0.0f;
                 mockThrottleLookup.XFromY( Convert::ToFloat( throttle.Value ), rpmFloat ) == ErrorNo::ErrorOK )
            {
                rpm = Convert::FloatTo<HJTypes::RPM>( rpmFloat );
            }
        }
    }
    return JetShaftRPM{ rpm };
}

