/// Sends Voyage Data SentenceT in NMEA0183 sentence
///
/// @file   VoyageDataReporter.h
/// @date   13/05/2019
///

#pragma once

// Includes
#include "VDRIUExternalInterfaceParameters.h"
#include "AVX3NodeRecords/VDRIUExternalInterfaceNodeRecord.h"

#include "HJHAL/USARTDriver.h"
#include "NMEA0183Protocol/Protocol.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Collections/BitArray.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "SystemModelBase/PropulsionLineMap.h"

// Defines

// Types

namespace AVX3
{
    // Interface for all types of VoyageDataReporter<>
    class IVoyageDataReporter
    {
    public:

        // See VoyageDataReporter::Report
        virtual bool Report() = 0;

        // See VoyageDataReporter::HasPendingJobs
        virtual bool HasPendingJobs() = 0;

        // See VoyageDataReporter::Rate
        virtual HamJet::Types::AVX3Types::VoyageDataSentenceRate Rate() = 0;

        // See VoyageDataReporter::AssignJobs
        virtual void AssignJobs() = 0;

        // See VoyageDataReporter::ClearJobs
        virtual void ClearJobs() = 0;
    };

    // PENDING: These are better to be inside VotageDataInterfaceManager. However, we want to use these in
    //          Unit Test without pulling in all the dependencies from VotageDataInterfaceManager.
    namespace VoyageDataReporterHelper
    {
    // Helper functions for initialising Propulsion-Line based VoyageDataReporters:
    /// Enable reporting for the given propulsion-line location, with the corresponding NMEA0183 JetID.
        /// It is expected the caller to check for valid location.
    ///
    template< typename T >
        static void EnableNMEA0183JetID( T& reporter, HamJet::Types::HJTypes::PropulsionLineLocation location, uint8_t jetID,
            bool ( *penableFunction )( HamJet::Types::HJTypes::PropulsionLineLocation location ) )
    {
            if ( ( penableFunction == nullptr ) || ( penableFunction( location ) ) )
            {
        int32_t index = HamJet::Models::System::PropulsionLineMap::Index( location );
        reporter.VoyageData[index].JetID = jetID;
                reporter.VoyageDataEnableMask.Set( index, 1 );
    }
        }

        /// Disable reporting for the given propulsion-line location
        /// It is expected the caller to check for valid location.
        ///
        template< typename T >
        static void DisableNMEA0183JetID( T& reporter, HamJet::Types::HJTypes::PropulsionLineLocation location )
        {
            int32_t index = HamJet::Models::System::PropulsionLineMap::Index( location );
            reporter.VoyageData[index].JetID = HamJet::Types::NMEA0183Types::JetID::Invalid;
            reporter.VoyageDataEnableMask.Set( index, 0 );
        }

    /// Initialise the Jet ID fields for reporter that reports per jet sentence.
    ///
    template< typename T >
        static void InitNMEA0183JetIDs( T& reporter, uint8_t propulsionLineCount,
                                        bool ( *penableFunction )( HamJet::Types::HJTypes::PropulsionLineLocation location ) = nullptr )
    {
            // Default all unused to Invalid Jet ID and make sure they aren't sent.
        for ( uint_fast8_t i = 0;
              i < HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines;
              i++ )
        {
                reporter.VoyageData[i].JetID = HamJet::Types::NMEA0183Types::JetID::Invalid;
        }
            reporter.VoyageDataEnableMask.SetAll( false );

        // Convert from HJ Jet ID to NMEA0183JetID. See Reference document.
        if ( propulsionLineCount == 1 )
        {
            //PENDING: confirm location single jet is set to port outer if supported
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, 0, penableFunction );
        }
        else if ( propulsionLineCount == 2 )
        {
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, 2, penableFunction );
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter, 1, penableFunction );
        }
        else if ( propulsionLineCount == 3 )
        {
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, 2, penableFunction );
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter, 1, penableFunction );
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::Centre, 0, penableFunction );
        }
        else if ( propulsionLineCount == 4 )
        {
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter, 4, penableFunction );
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter, 3, penableFunction );
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::PortInner, 2, penableFunction );
                EnableNMEA0183JetID( reporter, HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner, 1, penableFunction );
        }
        else
        {
            // Not supported yet.
            static_assert( VDRIUExternalInterfaceNodeRecord::BindingSection::MaximumPropulsionLineCount == 4,
                           "Supports up to 4 propulsion lines." );
        }
    }
    }

    template<typename SentenceT, uint8_t Capacity>
    class VoyageDataReporter : public IVoyageDataReporter
    {
    public:
        static_assert( ( ( Capacity == 1 ) ||
                         ( Capacity == HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines ) ),
                       "Only support 1 or max propulsion line capacity" );

        // Constructor
        VoyageDataReporter();

        // Reporter configuration
        void Config( HamJet::Drivers::USARTDriver* pserialPort1,
                     HamJet::Drivers::USARTDriver* pserialPort2,
                     uint8_t boundPropulsionLineCount,
                     HamJet::Types::AVX3Types::VoyageDataSentenceRate rate );

        // Report the voyage data.
        bool Report() override;

        // Assign jobs to this reporter.
        void AssignJobs() override;

        // Return true if this reporter has pending job(s).
        bool HasPendingJobs() override;

        // Clear jobs to this reporter.
        void ClearJobs() override;

        // Get the rate of this reporter
        HamJet::Types::AVX3Types::VoyageDataSentenceRate Rate() override { return _rate; }

        // The data
        SentenceT VoyageData[Capacity];
        // To mask which indexes for Voyage Data are enabled
        HamJet::RTE::Collections::BitArray8 VoyageDataEnableMask;

    private:

        // Helper function to find the output port under Split Mode.
        // AVX3_R1_MISC_033_External Interfaces.xlsx (NOT YET for 5 & 6 Jets)
        uint8_t MapToSplitPort( uint8_t index )
        {
            if ( ( _boundPropulsionLineCount == 0 ) ||
                 ( _boundPropulsionLineCount > HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines ) )
            {
                return 0;
            }

            HamJet::Types::HJTypes::PropulsionLineLocation location =
                    HamJet::Models::System::PropulsionLineMap::Location( index, _boundPropulsionLineCount );
            switch ( location )
            {
            // PENDING: Confirm single jet's location is port outer if supported
            case HamJet::Types::HJTypes::PropulsionLineLocation::PortOuter:
            case HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter:
                return 1;
            case HamJet::Types::HJTypes::PropulsionLineLocation::PortInner:
            case HamJet::Types::HJTypes::PropulsionLineLocation::StarboardInner:
            case HamJet::Types::HJTypes::PropulsionLineLocation::Centre:
                return 2;
            case HamJet::Types::HJTypes::PropulsionLineLocation::CentrePort:
            case HamJet::Types::HJTypes::PropulsionLineLocation::CentreStarboard:
            case HamJet::Types::HJTypes::PropulsionLineLocation::Unknown:
            default:
                _DEBUG_ASSERT_(false);
                // NOT supported!!!
                return 0;
            }
        }

        HamJet::Drivers::USARTDriver* _pserialPort1;
        HamJet::Drivers::USARTDriver* _pserialPort2;

        HamJet::Types::AVX3Types::VoyageDataSentenceRate _rate;
        uint8_t _remainingJobs;
        uint8_t _boundPropulsionLineCount;
    };

    template<typename SentenceT, uint8_t Capacity>
    VoyageDataReporter<SentenceT, Capacity>::VoyageDataReporter()
    {
        if constexpr( Capacity == HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines )
        {
            // Do nothing here.
            // Each Propulsion-Line will be enabled individually as required
        }
        else
        {
            // Only one VoyageData to send (protected by static_assert)
            VoyageDataEnableMask.Set( 0, 1 );
        }
        _boundPropulsionLineCount = 0;
    }

    template<typename SentenceT, uint8_t Capacity>
    void VoyageDataReporter<SentenceT, Capacity>::Config( HamJet::Drivers::USARTDriver* pserialPort1,
                                                          HamJet::Drivers::USARTDriver* pserialPort2,
                                                          uint8_t boundPropulsionLineCount,
                                                          HamJet::Types::AVX3Types::VoyageDataSentenceRate rate )
    {
        _pserialPort1 = pserialPort1;
        _pserialPort2 = pserialPort2;
        _boundPropulsionLineCount = boundPropulsionLineCount;
        _rate = rate;
        _remainingJobs = 0;
    }

    template<typename SentenceT, uint8_t Capacity>
    bool VoyageDataReporter<SentenceT, Capacity>::Report()
    {
        bool enoughTxSpace = true;
        if ( ( ( _pserialPort1 != nullptr ) || ( _pserialPort2 != nullptr ) ) &&
             HasPendingJobs() )
        {
            uint8_t frameBuffer[HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength];

            static uint8_t currentDataIndex = 0;
            for ( uint_fast8_t i = currentDataIndex; i < Capacity; i++ )
            {
                uint32_t messageSize = 0;
                bool reportToPort1 = false, reportToPort2 = false;
                if ( VoyageDataEnableMask.Get( i ) )
                {
                    messageSize = VoyageData[i].PackIntoBytes( VDRIUExternalInterfaceParameters::VoyageDataTalkerID(),
                                                               frameBuffer,
                                                               HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength );

                    HamJet::Types::AVX3Types::VoyageDataReportMode reportMode = VDRIUExternalInterfaceParameters::ReportMode();
                    reportToPort1 = ( _pserialPort1 != nullptr ) &&
                                    ( ( reportMode == HamJet::Types::AVX3Types::VoyageDataReportMode::NMEA0 ) ||
                                      ( reportMode == HamJet::Types::AVX3Types::VoyageDataReportMode::Both ) ||
                                      ( ( reportMode == HamJet::Types::AVX3Types::VoyageDataReportMode::Split ) &&
                                        ( ( Capacity == 1) || ( ( Capacity > 1 ) && MapToSplitPort( i ) == 1 ) ) ) );
                    reportToPort2 = ( _pserialPort2 != nullptr ) &&
                                    ( ( reportMode == HamJet::Types::AVX3Types::VoyageDataReportMode::NMEA1 ) ||
                                      ( reportMode == HamJet::Types::AVX3Types::VoyageDataReportMode::Both ) ||
                                      ( ( reportMode == HamJet::Types::AVX3Types::VoyageDataReportMode::Split ) &&
                                        ( ( Capacity == 1 ) || ( ( Capacity > 1 ) && MapToSplitPort( i ) == 2 ) ) ) );
                }

                enoughTxSpace &= ( reportToPort1 ? ( _pserialPort1->AvailableTxSpace() >= messageSize ) : true );
                enoughTxSpace &= ( reportToPort2 ? ( _pserialPort2->AvailableTxSpace() >= messageSize ) : true );

                if ( enoughTxSpace )
                {
                    if ( reportToPort1 )
                    {
                        // Ignore the result - we have already checked there was enough room.
                        // And even if it DOES fail, it is recorded in the Serial Port 'TxOverruns' Diagnostic
                        // (`DiagnosticCode::ExternalSerial1/2USARTTransmitOverrunCount`)
                        (void)_pserialPort1->Write( frameBuffer, messageSize );
                    }

                    if ( reportToPort2 )
                    {
                        // Ignore the result - we have already checked there was enough room.
                        // And even if it DOES fail, it is recorded in the Serial Port 'TxOverruns' Diagnostic
                        // (`DiagnosticCode::ExternalSerial1/2USARTTransmitOverrunCount`)
                        (void)_pserialPort2->Write( frameBuffer, messageSize );
                    }

                    _remainingJobs--;
                    if ( _remainingJobs == 0 )
                    {
                        // Finished all jobs!
                        currentDataIndex = 0;
                        break;
                    }
                }
                else
                {
                    // Remember which one we got up to
                    currentDataIndex = i;
                    // Not enough space! give up
                    break;
                }
            }
        }

        return enoughTxSpace;
    }

    template<typename SentenceT, uint8_t Capacity>
    void VoyageDataReporter<SentenceT, Capacity>::AssignJobs()
    {
        if ( _rate != HamJet::Types::AVX3Types::VoyageDataSentenceRate::Off )
        {
            _remainingJobs = Capacity;
        }
    }

    template<typename SentenceT, uint8_t Capacity>
    bool VoyageDataReporter<SentenceT, Capacity>::HasPendingJobs()
    {
        return ( _remainingJobs > 0);
    }

    template<typename SentenceT, uint8_t Capacity>
    void VoyageDataReporter<SentenceT, Capacity>::ClearJobs()
    {
        _remainingJobs = 0;
    }
}