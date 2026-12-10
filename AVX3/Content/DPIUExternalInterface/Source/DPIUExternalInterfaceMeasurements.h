/// Manages the Measurements for the other classes in this Node.
///

#pragma once

// Includes
#include "Measurements.h"
#include "HJFileSystem/File.h"
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"


// Types
namespace AVX3
{
    class DPIUExternalInterfaceMeasurements : public Measurements
    {
    public:
        // This is meant to just initialise the *class* - NOT to load any Measurements.
        static void Init();

        // Setup the Measurements class for this particular DPIU Location and instance
        static void Setup( HamJet::Types::HJTypes::NodeNumber nodeNumber,
                           HamJet::Types::HJTypes::PropulsionLineLocation location = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown,
                           HamJet::Types::HJTypes::DirectPropulsionControlPriority dpPriority = HamJet::Types::HJTypes::DirectPropulsionControlPriority::None );

        // Accessors:
        // NOTE that the Defaults are deliberately in-range and intended to give usable "neutral" values pre-calibration.
        // This means that users of these values don't ever need to check for in-range.

        static HamJet::Types::HJTypes::Signal AzimuthFeedbackLowPoint();
        static HamJet::Types::HJTypes::Signal AzimuthFeedbackCentre();
        static HamJet::Types::HJTypes::Signal AzimuthFeedbackHighPoint();
        static HamJet::Types::HJTypes::Signal MagnitudeFeedbackLowPoint();
        static HamJet::Types::HJTypes::Signal MagnitudeFeedbackHighPoint();

        static HamJet::Types::HJTypes::Signal AzimuthInputLowPoint();
        static HamJet::Types::HJTypes::Signal AzimuthInputCentre();
        static HamJet::Types::HJTypes::Signal AzimuthInputHighPoint();
        static HamJet::Types::HJTypes::Signal MagnitudeInputLowPoint();
        static HamJet::Types::HJTypes::Signal MagnitudeInputHighPoint();


        /// Handle a request for the DP Interface Calibration Data.
        ///
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgment message that can be filled out by the function
        /// @return                 whether or not to send the acknowledgment.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNDPInterfaceCalibrationMeasurements)
        ///
        static bool HandleRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                   HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

        /// Handle a command to set the DP Interface Calibration Data.
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgment message that can be filled out by the function
        /// @return         whether or not to send the acknowledgment.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNDPInterfaceCalibrationMeasurements)
        ///
        static bool HandleCommand( const HamJet::Protocols::AVX3Protocol::DPInterfaceCalibrationMeasurementsParameterPairs& fields,
                                   HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        /// Private & deleted constructor & destructor as this class is only meant to be instantiated by itself.
        /// It is a Highlander that mimics a static class.
        DPIUExternalInterfaceMeasurements() = default;
        virtual ~DPIUExternalInterfaceMeasurements() = default;

        static void Apply( HamJet::Protocols::AVX3Protocol::DPInterfaceCalibrationMeasurements values );

        HamJet::Types::HJTypes::FileID GetFileID( uint32_t index ) const override;

        void ResetMeasurements() override;
        bool LoadMeasurements() override;
        void PullUpdatedTrigger() const override { MeasurementsUpdated(); }
        bool SetupIsValid() const override;


        // PENDING: CAP
        // For Edison only!
        const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* FindBackupNodeNetworkInfo() const override;

    };

}
