using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class GearboxInterfaceViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public GearboxInterfaceViewModel( GPIOChannel driveFeedbackA,
                                          GPIOChannel neutralFeedbackA,
                                          GPIOChannel backflushFeedbackA,
                                          GPIOChannel shiftInhibit1A,
                                          GPIOChannel shiftInhibit2A,
                                          ADCChannel driveCurrentMonitorA,
                                          ADCChannel neutralCurrentMonitorA,
                                          ADCChannel backflushCurrentMonitorA,
                                          GPIOChannel driveFeedbackB,
                                          GPIOChannel neutralFeedbackB,
                                          GPIOChannel backflushFeedbackB,
                                          GPIOChannel shiftInhibit1B,
                                          GPIOChannel shiftInhibit2B,
                                          ADCChannel driveCurrentMonitorB,
                                          ADCChannel neutralCurrentMonitorB,
                                          ADCChannel backflushCurrentMonitorB,
                                          string driveFeedbackName = "Drive",
                                          string neutralFeedbackName = "Neutral",
                                          string backflushFeedbackName = "Backflush" )
        {
            // Sources
            this.DriveFeedback = new SharedGPIOInputViewModel( driveFeedbackName, driveFeedbackA, driveFeedbackB );
            this.NeutralFeedback = new SharedGPIOInputViewModel( neutralFeedbackName, neutralFeedbackA, neutralFeedbackB );
            this.BackflushFeedback = new SharedGPIOInputViewModel( backflushFeedbackName, backflushFeedbackA, backflushFeedbackB );
            this.ShiftInhibit1 = new SharedGPIOInputViewModel( "Inhibit1", shiftInhibit1A, shiftInhibit1B );
            this.ShiftInhibit2 = new SharedGPIOInputViewModel( "Inhibit2", shiftInhibit2A, shiftInhibit2B );
            this.DriveCurrentMonitor = new SharedADCInputViewModel( "Drive Current", driveCurrentMonitorA, driveCurrentMonitorB );
            this.NeutralCurrentMonitor = new SharedADCInputViewModel( "Neutral Current", neutralCurrentMonitorA, neutralCurrentMonitorB );
            this.BackflushCurrentMonitor = new SharedADCInputViewModel( "Backflush Current", backflushCurrentMonitorA, backflushCurrentMonitorB );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public SharedGPIOInputViewModel DriveFeedback { get; }
        public SharedGPIOInputViewModel NeutralFeedback { get; }
        public SharedGPIOInputViewModel BackflushFeedback { get; }
        public SharedGPIOInputViewModel ShiftInhibit1 { get; }
        public SharedGPIOInputViewModel ShiftInhibit2 { get; }

        public SharedADCInputViewModel DriveCurrentMonitor { get; }
        public SharedADCInputViewModel NeutralCurrentMonitor { get; }
        public SharedADCInputViewModel BackflushCurrentMonitor { get; }
    }
}
