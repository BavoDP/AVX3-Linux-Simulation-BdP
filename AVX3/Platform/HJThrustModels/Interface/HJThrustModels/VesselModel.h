/// VesselModel: models vessel thrust. Used to allocate thrusts to individual jets
/// in order to achieve a demanded vessel thrust, and also to calculate
/// the resultant vessel thrust for a given set of jet thrusts.
///
/// Ported from algorithms in Control.cpp in CTL JACM
///
/// See \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2017-05 Advanced Controls\Resources\DP0363-01-RequirementSpecV2.3.pdf
/// sections 6.8 & 6.9
///
/// @file   VesselModel.h
/// @date   01/02/2018

#pragma once

// Includes

#include "HJThrustModels/VesselThrust.h"
#include "HJThrustModels/VesselThrustEnvelope.h"
#include "HJThrustModels/JetThrust.h"
#include "HJThrustModels/JetThrustEnvelope.h"

#include "HJTypes/Types.h"

#include "HamRTime/Collections/StaticMap.h"
#include "HamRTime/ErrorNo.h"
#include <stdint.h>

// Types

namespace HamJet {
namespace Models {
namespace Control
{
    // Forward declarations for classes used in the implementation of VesselModel.
    // These are NOT intended for public use.
    //
    // These are forward declared here as they are used as private members of
    // the Vessel Model class, but cannot be fully defined here because they
    // depend on the matrix library which we don't want to expose via the header.
    // Ideally they would be private sub-classes of VesselModel, but you can't
    // forward declare private subclasses.
    class JetVector;
    class VesselVector;
    class AllocationMatrix;

    class JetThruster;

    class VesselModel
    {
    public:
        static const uint32_t MaxJetCount = 4;

        /// Is the given jet count supported
        ///
        static bool JetCountIsSupported( uint32_t jetCount );

        /// Is sway control possible? Without Bow Thruster support, only systems with 2 or more Jets can provide
        /// sway control. Note that there will still be a sway component to the envelope, just that it cannot
        /// be controlled independently from yaw. A more sophisticated controller may be able to make it work
        /// in some fashion.
        ///
        static bool SwayControlIsPossible() { return ( _jetCount >= 2 ); }

        static bool JetIsUtilized( uint32_t index, uint32_t jetCount = _jetCount );

        /// Get the allocated thrust index for a propulsion line from a given location
        ///
        static uint32_t AllocatedThrustIndex( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                              uint32_t jetCount = _jetCount );

        /// Get the propulsion line location from the given allocated thrust index
        ///
        static HamJet::Types::HJTypes::PropulsionLineLocation AllocatedThrustLocation( uint32_t index,
                                                                                       uint32_t jetCount = _jetCount );

        /// Initialise the VesselModel
        ///
        /// @param  pjetThrusters     Pointer to an array of JetThruster structures describing the jets used
        ///                           to exert forces on the vessel. Length of the array must match jetCount.
        /// @param  jetCount          The number of jets to be used for allocating thrust.
        /// @param  onlyUseOuterJets  Configure to only use the outer jets (disables center in triple, disables
        ///                           inners in quad)
        ///
        static ErrorNo Init( const JetThruster* pjetThrusters, uint32_t jetCount, bool onlyUseOuterJets = false );

        /// For a given vessel thrust percentage demand, allocate thrusts to each jet in order to produce
        /// the desired vessel thrust. The demand is expressed in terms of percent of the vessel allocation envelope.
        /// Demands outside of +/-100% will be limited to +/-100%.
        /// There are multiple ways of producing a yaw using different combinations of steering and buckets,
        /// so an allocation method must be specified.
        ///
        /// The vessel thrust allocation envelope is calculated from the jet thrust envelopes and is limited to be
        /// fore/aft- & port/starboard- symmetric in order to give the same performance in the forward and aft
        /// directions and the same performance in the port and starboard directions.
        /// The allocated thrust is scaled back to within the thrust envelopes acheivable by each jet.
        /// This thrust scaling is done in such a way as to keep the direction of the resulting vessel thrust the same.
        ///
        /// See \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2017-05 Advanced Controls\Resources\DP0363-01-RequirementSpecV2.3.pdf
        /// sections 6.8 & 6.9
        ///
        /// @param   allocationMethod             Allocation method to use
        /// @param   demandedVesselThrustPercent  The demanded vessel thrust in percent of the vessel thrust allocation envelope.
        ///                                       If the value passed in is outside +/-100%, will be limited to +/-100%.
        /// @param   pallocatedJetThrusts         Pointer to an array of JetThrustPercent structures to store the allocated thrusts.
        ///                                       The thrusts are expressed in percent of the jet thrust envelope for the jet to which
        ///                                       they refer. Array size must match the jetCount passed in Init.
        /// param    putilizedJets                Pointer to an array of booleans identifying which jets have been utilized (actively used).
        /// @param   jetCount                     Length of the array pointed to by pallocatedJetThrusts and putilized jets.
        /// @param   thrustScalingFactor          Thrust scaling factor applied to keep all jet thrusts inside the envelopes.
        ///
        static ErrorNo AllocateJetThrusts( const HamJet::Types::HJTypes::ControlAllocationMethod allocationMethod,
                                           const VesselThrustPercent &demandedVesselThrustPercent,
                                           const float* pjetThrustScalingFactors,
                                           JetThrustPercent* pallocatedJetThrusts,
                                           bool* putilizedJets,
                                           const uint32_t jetCount,
                                           float &thrustScalingFactor );

        /// For a given vessel thrust demand, allocate thrusts to each jet in order to produce
        /// the desired vessel thrust. The thrust demand is expressed in Newtons.
        /// There are multiple ways of producing a yaw using different
        /// combinations of steering and buckets, so an allocation method must be specified.
        ///
        /// The demanded vessel thrust is scaled back to within a fore/aft- & port/starboard- symmetrical
        /// vessel thrust allocation envelope in order to give the same performance in the forward and aft directions,
        /// and the same performance in the port and starboard directions.
        /// Additionally the allocated thrust is scaled back to within the thrust envelopes acheivable by each jet.
        /// This thrust scaling is done in such a way as to keep the direction of the resulting vessel thrust the same.
        ///
        /// See \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2017-05 Advanced Controls\Resources\DP0363-01-RequirementSpecV2.3.pdf
        /// sections 6.8 & 6.9
        ///
        /// @param   allocationMethod           Allocation method to use
        /// @param   demandedVesselThrust       The demanded vessel thrust in Newtons
        /// @param   pallocatedJetThrusts       Pointer to an array of JetThrustNewton structures to store the allocated thrusts.
        ///                                     Thrusts expressed in Newtons. Array size must match the jetCount passed in Init.
        /// @param   jetCount                   Length of the array pointed to by pallocatedJetThrusts and putilizedJets
        /// @param   scaledVesselThrust         The achieved vessel thrust (in Newtons) after clipping to the vessel thrust allocation envelope
        ///                                     and applying the thrust scaling factor. Note that as the vessel thrust allocation envelope
        ///                                     is applied as a limit on each axis separatly, the scaled vessel thrust vector may be in a different
        ///                                     direction to the demanded thrust, and the scaling cannot be expressed as a sigle scalar.
        ///
        static ErrorNo AllocateJetThrusts( const HamJet::Types::HJTypes::ControlAllocationMethod allocationMethod,
                                           const VesselThrustNewtons &demandedVesselThrustNewtons,
                                           const float* pjetThrustScalingFactors,
                                           JetThrustNewtons* pallocatedJetThrusts,
                                           bool* putilizedJets,
                                           const uint32_t jetCount,
                                           VesselThrustNewtons &scaledVesselThrust );

        /// Calculate the resultant vessel thrust for a given set of jet thrusts expressed in Newtons.
        /// The resultant vessel thrust is expressed in Newtons.
        ///
        /// @param   pjetThrusts      Pointer to an array of jet thrusts in Netwons. Must be the same length as jetCount set in Init.
        /// @param   jetThrustsCount  Length of the array pointed to by pjetThrusts
        /// @param   vesselThrust     Reference to a VesselThrustNewtons struct to store the calculated vessel thrust.
        ///
        static ErrorNo CalculateVesselThrust( const JetThrustNewtons* pjetThrusts,
                                              const uint32_t jetThrustsCount,
                                              VesselThrustNewtons& vesselThrust );

        /// Calculate the resultant vessel thrust for a given set of jet thrusts expressed as percentages of the
        /// jet thrust envelopes for each jet. The resultant vessel thrust is expressed as a percentage of the
        /// vessel allocation envelope. The vessel thrust allocation envelope depends on the allocation method,
        /// so this must be specified.
        ///
        /// @param   allocationMethod  Defines the allocation method used in calculating the vessel thrust allocation envelope
        ///                            that the resulting vessel thrust percentages are relative to.
        /// @param   pjetThrusts       Pointer to an array of jet thrusts. Must be the same length as jetCount set in Init.
        /// @param   jetThrustsCount   Length of the array pointed to by pjetThrusts
        /// @param   vesselThrust      Reference to a VesselThrustPercentage struct to store the calculated vessel thrust.
        ///
        static ErrorNo CalculateVesselThrust( const HamJet::Types::HJTypes::ControlAllocationMethod allocationMethod,
                                              const JetThrustPercent* pjetThrusts,
                                              const uint32_t jetThrustsCount,
                                              VesselThrustPercent& vesselThrust );

        static VesselThrustEnvelope VesselThrustAllocationEnvelope( HamJet::Types::HJTypes::ControlAllocationMethod allocationMethod );

        /// Reset the VesselModel to an uninitialised state.
        /// After calling this method, must call Init again before using the VesselModel
        ///
        static void Reset();

        static ErrorNo Status;

    private:

        /// Delete constructor as this is a static class
        VesselModel() = delete;

        /// Allocate JetVectors by multiplying the VesselVector by the appropriate allocation matrix
        /// and applying thrust scaling. The passed in vesselThrust is scaled down by the thrust scaling factor,
        /// and the scaling factor is returned in thrustScalingFactor
        ///
        static ErrorNo AllocateJetVectors( const VesselVector& demandedVesselThrust,
                                           const HamJet::Types::HJTypes::ControlAllocationMethod allocationMethod,
                                           JetVector* pallocatedJetVectors,
                                           bool* putilizedJets,
                                           const uint32_t jetCount,
                                           float& thrustScalingFactor,
                                           const float* pjetThrustScalingFactors = nullptr );

        /// Calculate the thrust scaling factor to keep all jet thrusts within their thrust envelope
        ///
        static float CalculateThrustScalingFactor( JetVector* pjetVectors, uint32_t jetCount );

        /// Determine the vessel thrust allocation envelope
        ///
        static ErrorNo SetVesselThrustAllocationEnvelope( const JetThruster* pjetThrusters, const uint32_t jetThrustersCount );

        static AllocationMatrix GetAllocationMatrix( const HamJet::Types::HJTypes::ControlAllocationMethod allocationMethod,
                                                     const uint32_t jetIndex,
                                                     const float sideTotalYOffset );

        /// The jets the VesselModel has been initialised with
        ///
        static JetThruster const* _pjetThrusters;
        static uint32_t _jetCount;
        static uint32_t _utilizedJetCount;
        static bool _onlyUseOuterJets;
        static float _portTotalYOffset;
        static float _centreYOffset;
        static float _starboardTotalYOffset;

        static const HamJet::RTE::Collections::StaticMap<uint32_t, HamJet::Types::HJTypes::PropulsionLineLocation> _IndexLocationOneJet[];

        static const bool _utilizationMatriciesTwoJet[2];
        static const HamJet::RTE::Collections::StaticMap<uint32_t, HamJet::Types::HJTypes::PropulsionLineLocation> _IndexLocationTwoJet[];

        static const bool _utilizationMatriciesThreeJet[3];
        static const bool _utilizationMatriciesThreeJetDisabledCenter[3];
        static const HamJet::RTE::Collections::StaticMap<uint32_t, HamJet::Types::HJTypes::PropulsionLineLocation> _IndexLocationThreeJet[];

        static const bool _utilizationMatriciesFourJet[4];
        static const bool _utilizationMatriciesFourJetDisabledInners[4];
        static const HamJet::RTE::Collections::StaticMap<uint32_t, HamJet::Types::HJTypes::PropulsionLineLocation> _IndexLocationFourJet[];

        static VesselThrustEnvelope _vesselThrustAllocationEnvelope[(uint32_t) HamJet::Types::HJTypes::ControlAllocationMethod::Count];

    };

    class JetThruster
    {
    public:
        JetThruster() { Reset(); };

        void Init( float xOffset, float yOffset, const JetThrustEnvelope& thrustEnvelope );

        float XOffset() const { return _xOffset; }
        float YOffset() const { return _yOffset; }

        JetThrustEnvelope ThrustEnvelope() const { return _thrustEnvelope; }

        /// Calculate the scaling factor required to keep the given
        /// JetVector within the thrust envelope
        ///
        float ThrustScalingFactor( const JetVector& jetThrust ) const;

        /// Scale the given jet thrust from newtons to percentages,
        /// where the percentages are relative to the jet thrust envelope.
        ///
        void ScaleToPercent( const JetThrustNewtons& jetThrustNewtons, JetThrustPercent& jetThrustPercent ) const;

        /// Scale the given jet thrust from percentages to newtrons,
        /// where the percentages are relative to the jet thrust envelope.
        ///
        void ScaleToNewtons( const JetThrustPercent& jetThrustPercent, JetThrustNewtons& jetThrustNewtons ) const;

        bool IsValid() const
        {
            // X Offset must be negative,
            // Y Offset must be either negative or zero (for centre jet)

            return HamJet::RTE::Math::IsFinite( _xOffset ) &&
                   ( HamJet::RTE::Math::Sign( _xOffset ) == -1 ) &&
                   HamJet::RTE::Math::IsFinite( _yOffset ) &&
                   ( HamJet::RTE::Math::Sign( _yOffset ) != 1 ) &&
                   _thrustEnvelope.IsFinite();
        }

        void Reset()
        {
            _xOffset = NAN;
            _yOffset = NAN;
            _thrustEnvelope.Reset();
        }

    private:
        /// Fore/aft offset of the jets from the vessel origin.
        /// This is NEGATIVE because positive X corresponds to forward of
        /// the origin and the jets are always aft
        float _xOffset;

        /// Offset of the jet thrust points from the vessel centre line/
        /// This is also NEGATIVE because that's how it is in the documentation
        /// and the allocation matrices assume it is negative.
        float _yOffset;

        JetThrustEnvelope _thrustEnvelope;
    };

}
}
}
// namespace Control
// namespace Models
// namespace HamJet
