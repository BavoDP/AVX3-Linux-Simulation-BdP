/// Test the ThresholdBasedMonitor class
///
///

// Includes
#include "gtest/gtest.h"

#include "XCTypes/Types.h"
#include "ThresholdBasedMonitor.h"
#include "HJDataUtilities/Discretionary.h"

using AVX3::ThresholdBasedMonitor;
using namespace HamJet::Types::XCTypes;

namespace
{
    struct ConvertAndCheckTestCase
    {
        HamJet::Data::Utilities::Discretionary<Voltage> Voltage;
        MonitoredStatus ExpectedStatus;
        VoltageLow ExpectedVoltage;
    };
}
class TestThresholdBasedMonitor : public testing::Test
{};

TEST_F( TestThresholdBasedMonitor, TestDefaultIsNotFitted )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor{};
    // Without monitoring, any result is OK, even OOR or invalid values
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::OK },
        { VoltageLow::Maximum, MonitoredStatus::OK },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestAllNotFitted )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::NotFitted,
        VoltageLow::NotFitted,
        VoltageLow::NotFitted,
        VoltageLow::NotFitted
    };
    // Without monitoring, any result is OK, even OOR or invalid values
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::OK },
        { VoltageLow::Maximum, MonitoredStatus::OK },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestAlarmHigh )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::NotFitted,
        VoltageLow::NotFitted,
        VoltageLow::NotFitted
    };
    // Anything InRange and above (but not including) 0.7 is an Alarm
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Alarm },
        { VoltageLow::Maximum, MonitoredStatus::Alarm },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestWarningHigh )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::NotFitted,
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::NotFitted,
        VoltageLow::NotFitted
    };
    // Anything InRange and above (but not including) 0.7 is a Warning
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Warning },
        { VoltageLow::Maximum, MonitoredStatus::Warning },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestWarningLow )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::NotFitted,
        VoltageLow::NotFitted,
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::NotFitted
    };
    // Anything InRange and below (but not including) 0.7 is a Warning
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Warning },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::Warning },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::OK },
        { VoltageLow::Maximum, MonitoredStatus::OK },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestAlarmLow )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::NotFitted,
        VoltageLow::NotFitted,
        VoltageLow::NotFitted,
        VoltageLow::FromConstant( 0.7 )
    };
    // Anything InRange and below (but not including) 0.7 is an Alarm
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Alarm },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::Alarm },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::OK },
        { VoltageLow::Maximum, MonitoredStatus::OK },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestAlarmHighAndLow )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::NotFitted,
        VoltageLow::NotFitted,
        VoltageLow::FromConstant( 0.5 ),
    };
    // Anything InRange and above (but not including) 0.7, or below 0.5, is an Alarm
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Alarm },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Alarm },
        { VoltageLow::Maximum, MonitoredStatus::Alarm },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestAlarmHighAndLowInverted )
{
    // Where the "low" threshold given is higher than "high" one, the Monitor will still correctly apply the range.
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::FromConstant( 0.5 ),
        VoltageLow::NotFitted,
        VoltageLow::NotFitted,
        VoltageLow::FromConstant( 0.7 )
    };
    // Anything InRange and above (but not including) 0.7, or below 0.5, is an Alarm
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Alarm },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Alarm },
        { VoltageLow::Maximum, MonitoredStatus::Alarm },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestWarningHighAndLow )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::NotFitted,
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::FromConstant( 0.5 ),
        VoltageLow::NotFitted,
    };
    // Anything InRange and above (but not including) 0.7, or below 0.5, is a Warning
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Warning },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Warning },
        { VoltageLow::Maximum, MonitoredStatus::Warning },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestWarningHighAndLowInverted )
{
    // Where the "low" threshold given is higher than "high" one, the Monitor will still correctly apply the range.
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::NotFitted,
        VoltageLow::FromConstant( 0.5 ),
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::NotFitted
    };
    // Anything InRange and above (but not including) 0.7, or below 0.5, is a Warning
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Warning },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Warning },
        { VoltageLow::Maximum, MonitoredStatus::Warning },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestAllThresholds )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::FromConstant( 1.2 ),
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::FromConstant( 0.6 ),
        VoltageLow::FromConstant( 0.5 ),
    };

    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Alarm },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::Warning },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Warning },
        { VoltageLow::Maximum, MonitoredStatus::Alarm },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestAllThresholdsInverted )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::FromConstant( 0.5 ),
        VoltageLow::FromConstant( 0.6 ),
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::FromConstant( 1.2 ),
    };

    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Alarm },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::Warning },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Warning },
        { VoltageLow::Maximum, MonitoredStatus::Alarm },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestAlarmThresholdsNarrowerThanWarning )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::FromConstant( 1.2 ),
        VoltageLow::FromConstant( 0.5 ),
        VoltageLow::FromConstant( 0.6 ),
    };

    // This is a misconfiguration that should be caught at a higher level,
    // but the behaviour is defined such that only the narrower Alarm threshold will be applied.
    const MonitoredVoltageLow testCases[]
    {
        { VoltageLow::Minimum, MonitoredStatus::Alarm },
        { VoltageLow::FromConstant( 0.5 ), MonitoredStatus::Alarm },
        { VoltageLow::FromConstant( 0.7 ), MonitoredStatus::OK },
        { VoltageLow::FromConstant( 1 ), MonitoredStatus::Alarm },
        { VoltageLow::Maximum, MonitoredStatus::Alarm },
        { VoltageLow::NotFitted, MonitoredStatus::OK },
        { VoltageLow::Error, MonitoredStatus::OK }
    };
    for ( const auto& [voltage, expectedStatus] : testCases )
    {
        const auto result = monitor.Check( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( voltage, result.Value );
    }
}

TEST_F( TestThresholdBasedMonitor, TestConvertAndCheck )
{
    ThresholdBasedMonitor<MonitoredVoltageLow> monitor
    {
        VoltageLow::FromConstant( 1.2 ),
        VoltageLow::FromConstant( 0.7 ),
        VoltageLow::FromConstant( 0.6 ),
        VoltageLow::FromConstant( 0.5 ),
    };

    const ConvertAndCheckTestCase testCases[]
    {
        { { Voltage::Minimum }, MonitoredStatus::Alarm, VoltageLow::FromConstant( 0.0 ) },
        { Voltage::FromConstant( 0.5 ), MonitoredStatus::Warning, VoltageLow::FromConstant( 0.5 ) },
        { Voltage::FromConstant( 0.7 ), MonitoredStatus::OK, VoltageLow::FromConstant( 0.7 ) },
        { Voltage::FromConstant( 1 ), MonitoredStatus::Warning, VoltageLow::FromConstant( 1 ) },
        // Note that Discretionary.ValueAs saturates on conversion to a type with a narrower range:
        { { Voltage::Maximum }, MonitoredStatus::Alarm, VoltageLow::Maximum },
        { { Voltage::NotFitted }, MonitoredStatus::OK, VoltageLow::NotFitted },
        { { Voltage::Error }, MonitoredStatus::OK, VoltageLow::Error },
        { { HamJet::Data::Utilities::NotFitted }, MonitoredStatus::OK, VoltageLow::NotFitted },
        { { HamJet::Data::Utilities::Error }, MonitoredStatus::OK, VoltageLow::Error }
    };
    for ( const auto& [voltage, expectedStatus, expectedValue] : testCases )
    {
        const auto result = monitor.ConvertAndCheck( voltage );
        ASSERT_EQ( expectedStatus, result.Status );
        ASSERT_EQ( expectedValue, result.Value);
    }
}