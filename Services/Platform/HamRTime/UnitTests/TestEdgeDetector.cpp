/// Test the Edge Detector class.
///

// Includes

#include "gtest/gtest.h"
#include "HamRTime/Utilities/EdgeDetector.h"

using HamJet::RTE::Utilities::EdgeDetector;

class TestEdgeDetector : public testing::Test
{
public:
    enum class Button
    {
        Pressed,
        Released,
        Unchanged
    };
    using ButtonEdgeDetector = EdgeDetector<Button, Button::Unchanged>;

    enum class Direction
    {
        Up,
        Down,
        Left,
        Right,
        None
    };
    using DirectionEdgeDetector = EdgeDetector<Direction, Direction::None>;

};

TEST_F( TestEdgeDetector, TestInitialState )
{
    ASSERT_EQ( Button::Unchanged, ButtonEdgeDetector{}.Value() );
    ASSERT_EQ( Direction::None, DirectionEdgeDetector{}.Value() );
}

TEST_F( TestEdgeDetector, TestTriState )
{
    ButtonEdgeDetector button;
    // Press
    EXPECT_EQ( Button::Pressed, button.Update( Button::Pressed ) );
    EXPECT_EQ( Button::Unchanged, button.Update( Button::Pressed ) );
    EXPECT_EQ( Button::Unchanged, button.Update( Button::Pressed ) );

    // Release
    EXPECT_EQ( Button::Released, button.Update( Button::Released ) );
    EXPECT_EQ( Button::Unchanged, button.Update( Button::Released ) );
    EXPECT_EQ( Button::Unchanged, button.Update( Button::Released ) );

    // Press again
    EXPECT_EQ( Button::Pressed, button.Update( Button::Pressed ) );
    EXPECT_EQ( Button::Unchanged, button.Update( Button::Pressed ) );
    EXPECT_EQ( Button::Unchanged, button.Update( Button::Pressed ) );

    // Update with Unchanged
    EXPECT_EQ( Button::Unchanged, button.Update( Button::Unchanged ) );

    // Quick toggle
    EXPECT_EQ( Button::Pressed, button.Update( Button::Pressed ) );
    EXPECT_EQ( Button::Released, button.Update( Button::Released ) );
}

TEST_F( TestEdgeDetector, TestQuinState )
{
    DirectionEdgeDetector direction;
    // Up
    EXPECT_EQ( Direction::Up, direction.Update( Direction::Up ) );
    EXPECT_EQ( Direction::None, direction.Update( Direction::Up ) );
    EXPECT_EQ( Direction::None, direction.Update( Direction::Up ) );

    // Down
    EXPECT_EQ( Direction::Down, direction.Update( Direction::Down ) );
    EXPECT_EQ( Direction::None, direction.Update( Direction::Down ) );
    EXPECT_EQ( Direction::None, direction.Update( Direction::Down ) );

    // Left
    EXPECT_EQ( Direction::Left, direction.Update( Direction::Left ) );
    EXPECT_EQ( Direction::None, direction.Update( Direction::Left ) );
    EXPECT_EQ( Direction::None, direction.Update( Direction::Left ) );

    // Right
    EXPECT_EQ( Direction::Right, direction.Update( Direction::Right ) );
    EXPECT_EQ( Direction::None, direction.Update( Direction::Right ) );
    EXPECT_EQ( Direction::None, direction.Update( Direction::Right ) );

    // Update with None
    EXPECT_EQ( Direction::None, direction.Update( Direction::None ) );

    // Quick toggle
    EXPECT_EQ( Direction::Up, direction.Update( Direction::Up ) );
    EXPECT_EQ( Direction::Down, direction.Update( Direction::Down ) );
    EXPECT_EQ( Direction::Left, direction.Update( Direction::Left ) );
    EXPECT_EQ( Direction::Right, direction.Update( Direction::Right ) );
    // B, A...
}
