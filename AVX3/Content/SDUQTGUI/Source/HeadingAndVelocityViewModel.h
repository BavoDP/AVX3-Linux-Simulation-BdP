/// The ViewModel for the Heading And Velocity screen.
///

#pragma once

#include "IPCServer.h"
#include "ViewModel.h"
#include "Types.h"

namespace AVX3
{
    class HeadingAndVelocityViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::GPSState gpsState READ gpsState NOTIFY gpsStateChanged )
        Q_PROPERTY( SDUGUITypes::ControlModeAndAction mode READ mode NOTIFY modeChanged )
        Q_PROPERTY( float headingError READ headingError NOTIFY headingErrorChanged )
        Q_PROPERTY( float heading READ heading NOTIFY headingChanged )
        Q_PROPERTY( float velocity READ velocity NOTIFY velocityChanged )
        Q_PROPERTY( int invertVessel READ invertVessel NOTIFY invertVesselChanged )
        Q_PROPERTY( float seaRadius READ seaRadius CONSTANT )

    public:
        HeadingAndVelocityViewModel();

        SDUGUITypes::GPSState gpsState() { return _gpsState; }

        SDUGUITypes::ControlModeAndAction mode() { return _mode; }

        float headingError() { return static_cast<float>( _headingError ) / _HeadingErrorScale; }

        float heading() { return static_cast<float>( _heading ) / _HeadingScale; }
        float velocity() { return static_cast<float>( _velocity ) / _VelocityScale; }

        float seaRadius() { return 15.0f; }

        int invertVessel() { return _invertVessel; }

    signals:
        void gpsStateChanged();

        void modeChanged();

        void headingChanged();

        void headingErrorChanged();

        void velocityChanged();

        void invertVesselChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        // Velocities on the wire are expressed in mm/s, while the GUI will display m/s
        static constexpr float _VelocityScale = 1000.0f;
        // The GUI will display Heading degrees to 1 DP (Angles on the wire are expressed in tenths of degrees)
        static constexpr float _HeadingScale = 10.0f;
        // The GUI will display Heading degrees to 1 DP (Angles on the wire are expressed in 20th of degrees)
        static constexpr float _HeadingErrorScale = 10.0f;

        SDUGUITypes::GPSState _gpsState;
        SDUGUITypes::ControlModeAndAction _mode;
        int32_t _headingError;
        int32_t _heading;
        int32_t _velocity;
        int32_t _invertVessel;
    };

}
