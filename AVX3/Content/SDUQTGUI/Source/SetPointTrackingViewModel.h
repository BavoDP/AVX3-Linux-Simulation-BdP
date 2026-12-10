/// The ViewModel for the Set Point Tracking screen.
///

#pragma once

#include "IPCServer.h"
#include "ViewModel.h"
#include "Types.h"

namespace AVX3
{
    class SetPointTrackingViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::GPSState gpsState READ gpsState NOTIFY gpsStateChanged )
        Q_PROPERTY( SDUGUITypes::ControlModeAndAction mode READ mode NOTIFY modeChanged )
        Q_PROPERTY( float angle READ angle NOTIFY angleChanged )
        Q_PROPERTY( float surge READ surge NOTIFY surgeChanged )
        Q_PROPERTY( float sway READ sway NOTIFY swayChanged )
        Q_PROPERTY( int gain READ gain NOTIFY gainChanged )
        Q_PROPERTY( int invertVessel READ invertVessel NOTIFY invertVesselChanged )
        // Derived properties:
        Q_PROPERTY( float seaRadius READ seaRadius NOTIFY seaRadiusChanged )

    public:
        SetPointTrackingViewModel();

        SDUGUITypes::GPSState gpsState() { return _gpsState; }

        SDUGUITypes::ControlModeAndAction mode() { return _mode; }

        float angle() { return static_cast<float>( _angle ) / _AngleScale; }

        // Note that the surge error is positive ahead, which is negative y. When we put this on the screen we want the y axis
        // and all projectedY and tangentAngles to be inverted. Invert once here and don't use _surge directly except for population.
        float surge() { return static_cast<float>( -1 * _surge ) / _DistanceScale; }

        float sway() { return static_cast<float>( _sway ) / _DistanceScale; }

        int gain() { return _gain; }

        float seaRadius() { return _seaRadius; }

        int invertVessel() { return _invertVessel; }

    signals:
        void gpsStateChanged();

        void modeChanged();

        void angleChanged();

        void surgeChanged();

        void swayChanged();

        void gainChanged();

        void seaRadiusChanged();

        void invertVesselChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        void RecalculateZoom();

        // Distances on the wire are expressed in mm, while the GUI will display m
        static constexpr float _DistanceScale = 1000.0f;
        // Angles on the wire are expressed in tenths of degrees, while the GUI will display degrees
        static constexpr float _AngleScale = 10.0f;

        SDUGUITypes::GPSState _gpsState;
        SDUGUITypes::ControlModeAndAction _mode;
        int32_t _angle;
        int32_t _surge;
        int32_t _sway;
        int32_t _gain;
        SDUGUITypes::SetPointTrackingZoom _zoom;
        float _seaRadius;
        int32_t _invertVessel;
    };
}


