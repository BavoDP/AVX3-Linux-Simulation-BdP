/// The ViewModel for the Three-Axis Feedback Screen
///

#pragma once

#include "ViewModel.h"
#include "Types.h"

namespace AVX3
{
    class ThreeAxisFeedbackViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::GPSState gpsState READ gpsState NOTIFY gpsStateChanged )
        Q_PROPERTY( SDUGUITypes::ControlModeAndAction mode READ mode NOTIFY modeChanged )
        Q_PROPERTY( int yaw READ yaw NOTIFY yawChanged )
        Q_PROPERTY( int magnitude READ magnitude NOTIFY magnitudeChanged )
        Q_PROPERTY( int angle READ angle NOTIFY angleChanged )
        Q_PROPERTY( int gain READ gain NOTIFY gainChanged )
        Q_PROPERTY( int invertVessel READ invertVessel NOTIFY invertVesselChanged )

    public:
        ThreeAxisFeedbackViewModel();

        SDUGUITypes::GPSState gpsState() { return _gpsState; }

        SDUGUITypes::ControlModeAndAction mode() { return _mode; }

        int yaw() { return _yaw; }

        int magnitude() { return _magnitude; }

        int angle() { return _angle; }

        int gain() { return _gain; }

        int invertVessel() { return _invertVessel; }

    signals:
        void gpsStateChanged();

        void modeChanged();

        void yawChanged();

        void magnitudeChanged();

        void angleChanged();

        void gainChanged();

        void invertVesselChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        // Only allow magnitudes larger than 5% to be displayed
        static constexpr int _MagnitudeDeadbandPercent = 5;
        void RecalculatePolarVector();

        // Exposed properties:
        SDUGUITypes::GPSState _gpsState;
        SDUGUITypes::ControlModeAndAction _mode;
        int _yaw;
        int _magnitude;
        int _angle;
        int _gain;
        int _invertVessel;

        // Non-exposed protocol values:
        int _surge;
        int _sway;

    };

}
