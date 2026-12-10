#include "EmulatedGearbox.h"
#include "HJDataUtilities/Utilities.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Data::Utilities::Convert;

using AVX3::PropulsionControl::EmulatedGearbox;

EmulatedGearbox::EmulatedGearbox() : _shiftInhibitCount( 0 ), _demand( GearboxState::Neutral )
{
}

EmulatedGearbox::State EmulatedGearbox::Step( HamJet::Types::HJTypes::RPM rpmDemand,
                                              HamJet::Types::HJTypes::GearboxState shaftEngagementDemand,
                                              HamJet::Types::HJTypes::RPMBipolar feedback,
                                              HamJet::Types::HJTypes::RPM inGearThreshold,
                                              bool forceFeedbackDriveIfDemandingDrive,
                                              bool shiftInhibited )
{
    RPMBipolar output = RPMBipolar::Error;
    bool alreadyInDemandedGear = Feedback( feedback, inGearThreshold, forceFeedbackDriveIfDemandingDrive ) == shaftEngagementDemand;
    if ( shiftInhibited &&
         ( shaftEngagementDemand != GearboxState::Unknown ) &&
         ( _demand != shaftEngagementDemand ) &&
         // #10420 (http://hamctl/trac/ticket/10420)
         !alreadyInDemandedGear )
    {
        _shiftInhibitCount++;
        shaftEngagementDemand = _demand;
    }

    if ( shaftEngagementDemand == GearboxState::Drive )
    {
        _demand = GearboxState::Drive;
        output = Convert::TypeTo<RPMBipolar>( rpmDemand );
    }
    else if ( shaftEngagementDemand == GearboxState::Neutral )
    {
        // PENDING: We were told not to do this and instead to turn it off
        // However then we can't transition to Electric at Neutral without
        // some other way to "prime" the ECS.
        // Or we could disallow transitions out of Diesel while not in Drive...
        // Or just assume they'll work and pretend.
        output = Zero<RPMBipolar>;
        _demand = GearboxState::Neutral;
    }
    else if ( shaftEngagementDemand == GearboxState::Backflush )
    {
        _demand = GearboxState::Backflush;
        output = AdditiveInverse( Convert::TypeTo<RPMBipolar>( rpmDemand ) );
    }
    else
    {
        // Bad demand, leave RPM output at Error and force Neutral
        _demand = GearboxState::Neutral;
    }
    return { output, Feedback( feedback, inGearThreshold, forceFeedbackDriveIfDemandingDrive ) };
}

GearboxState EmulatedGearbox::Feedback( RPMBipolar feedback, RPM threshold, bool forceFeedbackDriveIfDemandingDrive ) const
{
    // In some cases we want to force the feedback to Drive if the demand is Drive irrespective of the feedback.
    // This is currently only used during Zero Thrust Electric Start (ZTES), to avoid flashing Neutral and potentially dropping out of ZTES.
    if ( ( _demand == GearboxState::Drive ) &&
         ( IsAboveOrEqual( feedback, Convert::TypeTo<RPMBipolar>( threshold ) ) || forceFeedbackDriveIfDemandingDrive ) )
    {
        return GearboxState::Drive;
    }
    else if ( ( _demand == GearboxState::Backflush ) && IsBelowOrEqual( feedback, AdditiveInverse( Convert::TypeTo<RPMBipolar>( threshold ) ) ) )
    {
        return GearboxState::Backflush;
    }
    return GearboxState::Neutral;
}
