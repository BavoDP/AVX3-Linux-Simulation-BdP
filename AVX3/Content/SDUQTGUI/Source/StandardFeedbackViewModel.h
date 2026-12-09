/// The class of View Models for the StandardFeedback Screen
///

#pragma once


#include "ViewModel.h"
#include "Types.h"

namespace AVX3
{
    class StandardFeedbackViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int steering READ steering NOTIFY steeringChanged )

        Q_PROPERTY( int reverseLeft READ reverseLeft NOTIFY reverseLeftChanged )
        Q_PROPERTY( int reverseLeftInner READ reverseLeftInner NOTIFY reverseLeftInnerChanged )
        Q_PROPERTY( int reverseCentre READ reverseCentre NOTIFY reverseCentreChanged )
        Q_PROPERTY( int reverseRightInner READ reverseRightInner NOTIFY reverseRightInnerChanged )
        Q_PROPERTY( int reverseRight READ reverseRight NOTIFY reverseRightChanged )

        Q_PROPERTY( int throttleLeft READ throttleLeft NOTIFY throttleLeftChanged )
        Q_PROPERTY( int throttleLeftInner READ throttleLeftInner NOTIFY throttleLeftInnerChanged )
        Q_PROPERTY( int throttleCentre READ throttleCentre NOTIFY throttleCentreChanged )
        Q_PROPERTY( int throttleRightInner READ throttleRightInner NOTIFY throttleRightInnerChanged )
        Q_PROPERTY( int throttleRight READ throttleRight NOTIFY throttleRightChanged )

        Q_PROPERTY( bool fifiActivatedLeft READ fifiActivatedLeft NOTIFY fifiActivatedLeftChanged )
        Q_PROPERTY( bool fifiActivatedLeftInner READ fifiActivatedLeftInner NOTIFY fifiActivatedLeftInnerChanged )
        Q_PROPERTY( bool fifiActivatedCentre READ fifiActivatedCentre NOTIFY fifiActivatedCentreChanged )
        Q_PROPERTY( bool fifiActivatedRightInner READ fifiActivatedRightInner NOTIFY fifiActivatedRightInnerChanged )
        Q_PROPERTY( bool fifiActivatedRight READ fifiActivatedRight NOTIFY fifiActivatedRightChanged )

        Q_PROPERTY( int showLeft READ showLeft NOTIFY showLeftChanged )
        Q_PROPERTY( int showRight READ showRight NOTIFY showRightChanged )
        Q_PROPERTY( int showInners READ showInners NOTIFY showInnersChanged )
        Q_PROPERTY( int showCentre READ showCentre NOTIFY showCentreChanged )

        Q_PROPERTY( int highlightCentreReverse READ highlightCentreReverse NOTIFY highlightCentreReverseChanged )
        Q_PROPERTY( int swapReverseThrottleFeedback READ swapReverseThrottleFeedback NOTIFY swapReverseThrottleFeedbackChanged )
        Q_PROPERTY( int invertVessel READ invertVessel NOTIFY invertVesselChanged )
        Q_PROPERTY( int electricThrottleContibutionLeft READ electricThrottleContibutionLeft NOTIFY electricThrottleContibutionLeftChanged )
        Q_PROPERTY( int electricThrottleContibutionRight READ electricThrottleContibutionRight NOTIFY electricThrottleContibutionRightChanged )

    public:
        StandardFeedbackViewModel();

        int steering() { return _steering; }

        int reverseLeft() { return _reverseLeft; }
        int reverseLeftInner() { return _reverseLeftInner; }
        int reverseCentre() { return _reverseCentre; }
        int reverseRightInner() { return _reverseRightInner; }
        int reverseRight() { return _reverseRight; }

        int throttleLeft() { return _throttleLeft; }
        int throttleLeftInner() { return _throttleLeftInner; }
        int throttleCentre() { return _throttleCentre; }
        int throttleRightInner() { return _throttleRightInner; }
        int throttleRight() { return _throttleRight; }

        bool fifiActivatedLeft() { return _fifiActivatedLeft; }
        bool fifiActivatedLeftInner() { return _fifiActivatedLeftInner; }
        bool fifiActivatedCentre() { return _fifiActivatedCentre; }
        bool fifiActivatedRightInner() { return _fifiActivatedRightInner; }
        bool fifiActivatedRight() { return _fifiActivatedRight; }

        int showLeft() { return _showLeft; }
        int showRight() { return _showRight; }
        int showInners() { return _showInners; }
        int showCentre() { return _showCentre; }

        int highlightCentreReverse() { return _highlightCentreReverse; }

        int swapReverseThrottleFeedback() { return _swapReverseThrottleFeedback; }

        int invertVessel() { return _invertVessel; }

        int electricThrottleContibutionLeft() { return _electricThrottleContibutionLeft; }

        int electricThrottleContibutionRight() { return _electricThrottleContibutionRight; }

    signals:
        void steeringChanged();

        void reverseLeftChanged();
        void reverseLeftInnerChanged();
        void reverseCentreChanged();
        void reverseRightInnerChanged();
        void reverseRightChanged();

        void throttleLeftChanged();
        void throttleLeftInnerChanged();
        void throttleCentreChanged();
        void throttleRightInnerChanged();
        void throttleRightChanged();

        void fifiActivatedLeftChanged();
        void fifiActivatedLeftInnerChanged();
        void fifiActivatedCentreChanged();
        void fifiActivatedRightInnerChanged();
        void fifiActivatedRightChanged();

        void showLeftChanged();
        void showRightChanged();
        void showInnersChanged();
        void showCentreChanged();

        void highlightCentreReverseChanged();

        void swapReverseThrottleFeedbackChanged();

        void invertVesselChanged();

        void electricThrottleContibutionLeftChanged();

        void electricThrottleContibutionRightChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        int32_t _steering;
        int32_t _reverseLeft;
        int32_t _reverseLeftInner;
        int32_t _reverseCentre;
        int32_t _reverseRightInner;
        int32_t _reverseRight;
        int32_t _throttleLeft;
        int32_t _throttleLeftInner;
        int32_t _throttleCentre;
        int32_t _throttleRightInner;
        int32_t _throttleRight;
        bool _fifiActivatedLeft;
        bool _fifiActivatedLeftInner;
        bool _fifiActivatedCentre;
        bool _fifiActivatedRightInner;
        bool _fifiActivatedRight;
        int32_t _showLeft;
        int32_t _showRight;
        int32_t _showInners;
        int32_t _showCentre;
        int32_t _highlightCentreReverse;
        int32_t _swapReverseThrottleFeedback;
        int32_t _invertVessel;
        int32_t _electricThrottleContibutionLeft;
        int32_t _electricThrottleContibutionRight;
    };
}
