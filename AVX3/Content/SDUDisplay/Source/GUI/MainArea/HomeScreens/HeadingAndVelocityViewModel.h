/// Class that models the status of Heading And Velocity for display on the GUI
///

#pragma once

// Includes
#include "GUI/MainArea/HomeScreens/AdvancedControlsStatusViewModel.h"


// Types

namespace AVX3
{
    class HeadingAndVelocityViewModel : public AdvancedControlsStatusViewModel
    {
    public:

       explicit HeadingAndVelocityViewModel( const char* pname );

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the state of the Heading attribute
        ///
        bool SetHeading( HamJet::Types::HJTypes::AngleDegreesShortish heading );

        /// Set the state of the Heading Error attribute
        ///
        bool SetHeadingError( HamJet::Types::HJTypes::AngleDegreesBipolarShortish headingError );

        /// Set the state of the Velocity attribute
        ///
        bool SetVelocity( HamJet::Types::HJTypes::VelocityBipolar velocity );

    private:
        // PENDING: Duplicated in SDUQTGUI HeadingAndVelocityViewModel
        // Velocities on the wire are expressed in mm/s, while the GUI will display m/s
        static constexpr int32_t _VelocityScale = 1000;
        // The GUI will display Heading degrees to 1 DP (Angles on the wire are expressed in tenths of degrees)
        static constexpr int32_t _HeadingScale = 10;
        // The GUI will display Heading degrees to 1 DP (Angles on the wire are expressed in 20th of degrees)
        static constexpr int32_t _HeadingErrorScale = 10;

        // Send something just out of range of the type we're using as an invalid value.
        // NOTE: The intention here is to make values guaranteed to be Out-Of-Range for the HamJet Type.
        // Adding `Scale` looks weird, but it guarantees that integer math won't put us directly on the Maximum when we divide by `Scale`.
        static constexpr int32_t _InvalidHeading = ( HamJet::Types::HJTypes::AngleDegreesShortish::Maximum + HamJet::Types::HJTypes::AngleDegreesShortish::Scale ) *
                                                        _HeadingScale / HamJet::Types::HJTypes::AngleDegreesShortish::Scale;
        static constexpr int32_t _InvalidVelocity = ( HamJet::Types::HJTypes::VelocityBipolar::Maximum + HamJet::Types::HJTypes::VelocityBipolar::Scale ) *
                                                        _VelocityScale / HamJet::Types::HJTypes::VelocityBipolar::Scale;
        static constexpr int32_t _InvalidHeadingError = ( ( HamJet::Types::HJTypes::AngleDegreesBipolarShortish::Maximum +
                                                          HamJet::Types::HJTypes::AngleDegreesBipolarShortish::Scale ) *
                                                          _HeadingErrorScale / HamJet::Types::HJTypes::AngleDegreesBipolarShortish::Scale );

        // The attributes of this ViewModel
        GUIAttribute<int32_t> _heading;
        GUIAttribute<int32_t> _headingError;
        GUIAttribute<int32_t> _velocity;
    };

}
