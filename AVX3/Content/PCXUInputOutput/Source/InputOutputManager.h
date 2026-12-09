/// A static class that controls the I/O Functions of the PCXU.
/// This include Digital In, Digital Out, Relay Outputs, Analog In and Analog Out.
//

#pragma once

// Includes
#include "BurstOnChangeSender.h"
#include "AVX3SystemModel/SystemModel.h"
#include "GPIUCommon//GPIUInputOutputManager.h"
#include "AVX3NodeRecords/PCXUInputOutputNodeRecord.h"


namespace AVX3
{
    class InputOutputManager
    {
    public:
        static void Init();

        /// This Handler gets called whenever the Inputs are updated. This means *ALL* Inputs - Digital, Relay feedback, and Analog.
        /// If any of the Relay feedbacks or Digital I/P's have changed (including being switched to an Output) `dinHasChanged` will
        /// be 'true'.
        /// Analog I/P change is more of a subjective thing (WRT tolerance) so is left up to the Handler code to track and detect.
        ///
        /// @attribute Handler(GPIUInputsUpdated, Function)
        ///
        static void HandleGPIUInputsUpdated( bool dinHasChanged );

        /// Handle any changes to Digital Outputs (including changes from Input<->Output), Relays and Analog Outputs.
        ///
        /// @attribute Handler(ExtendedIOOutputUpdated, Function)
        ///
        static void HandleExtendedIOOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& owner,
                                                   const HamJet::Models::System::SourceEvents& eventFlags );

        /// Check parameters
        ///
        static const char* ParametersAreSupported( const PCXUInputOutputNodeRecord::ParametersSection& parameters );

    private:
        /// Private / deleted constructor / destructor as this is a static class
        InputOutputManager() = delete;
        ~InputOutputManager() = delete;

        /// True to turn on Debug messages
        static const bool _Trace = false;

        static BurstOnChangeSender _digitalInputSender;
        static BurstOnChangeSender _analogInputSender;

        // Count any change greater than 1% as a 'Change worthy of sending'
        static constexpr HamJet::Types::HJTypes::Signal _AnalogInChangedTolerance = HamJet::Types::HJTypes::Signal::FromConstant( 1 );
        // We need to record what we last sent so that we can detect a long slow change, while still also
        // sending out the latest value on the 1-second send...
        static HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::Signal> _lastSentAINs[GPIUInputOutputManager::AnalogInputCount];

    };

}
// namespace AVX3
