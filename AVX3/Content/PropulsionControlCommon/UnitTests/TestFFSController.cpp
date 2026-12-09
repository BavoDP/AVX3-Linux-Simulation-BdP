/// Test the FFS Controller
///

// Includes
#include "gtest/gtest.h"

#include "FFSController.h"
#include "PropulsionControlParameters.h"

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"

#include "Dummies/GearboxManagerTestHelper.h"
#include "Dummies/MockPropulsionControlParameters.h"

using namespace HamJet::Types::HJTypes;
using namespace AVX3;


class TestFFSController : public testing::Test
{
public:
    TestFFSController() = default;

    GearboxManagerTestHelper GearboxManagerHelper;

};

TEST_F( TestFFSController, TestInitialise )
{
    EXPECT_FALSE( FFSController::IsActive() );
}
