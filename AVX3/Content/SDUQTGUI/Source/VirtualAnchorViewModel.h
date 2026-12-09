/// The ViewModel for the Virtual Anchor screen.
///

#pragma once

#include "IPCServer.h"
#include "ViewModel.h"
#include "Types.h"

namespace AVX3
{
    class VirtualAnchorViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::GPSState gpsState READ gpsState NOTIFY gpsStateChanged )
        Q_PROPERTY( SDUGUITypes::ControlModeAndAction mode READ mode NOTIFY modeChanged )
        Q_PROPERTY( float angle READ angle NOTIFY angleChanged )
        Q_PROPERTY( float distance READ distance NOTIFY distanceChanged )
        Q_PROPERTY( int gain READ gain NOTIFY gainChanged )
        Q_PROPERTY( int invertVessel READ invertVessel NOTIFY invertVesselChanged )

    public:
        VirtualAnchorViewModel();

        SDUGUITypes::GPSState gpsState() { return _gpsState; }

        SDUGUITypes::ControlModeAndAction mode() { return _mode; }

        float angle() { return static_cast<float>( _angle ) / _AngleScale; }

        float distance() { return static_cast<float>( _distance ) / _DistanceScale; }

        int gain() { return _gain; }

        int invertVessel() { return _invertVessel; }

    signals:
        void gpsStateChanged();

        void modeChanged();

        void angleChanged();

        void distanceChanged();

        void gainChanged();

        void invertVesselChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        // Distances on the wire are expressed in mm, while the GUI will display m
        static constexpr float _DistanceScale = 1000.0f;
        // Angles on the wire are expressed in tenths of degrees, while the GUI will display degrees
        static constexpr float _AngleScale = 10.0f;

        SDUGUITypes::GPSState _gpsState;
        SDUGUITypes::ControlModeAndAction _mode;
        int32_t _angle;
        int32_t _distance;
        int32_t _gain;
        int32_t _invertVessel;

    };
}
