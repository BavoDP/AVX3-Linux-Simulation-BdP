/// VesselModel: models vessel thrust. Used to allocate thrusts to individual jets
/// in order to achieve a demanded vessel thrust, and also to calculate
/// the resultant vessel thrust for a given set of jet thrusts.
///
/// Originally ported from algorithms in Control.cpp in CTL JACM, and later extended for 3 and 4 jet support.
///
/// See \\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2017-05 Advanced Controls\Resources\DP0363-01-RequirementSpecV2.3.pdf
/// sections 6.8 & 6.9
///
/// @file   VesselModel.cpp
/// @date   01/02/2018

// Includes

#include "HJThrustModels/VesselModel.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"
#include "HJTypes/Utilities.h"
#include "HamRTime/Macros.h"

#include "HJThrustModels/Matrices.h"

using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

namespace HamJet {
namespace Models {
namespace Control
{
    // Types

    // Helper class for representing a vessel-level vector
    // with components: Surge, Sway, Yaw
    // This is sometimes called T in the documentation
    class VesselVector : public Vector3
    {
    public:
        enum Axis
        {
            Surge = 0,
            Sway,
            Yaw,
            Count
        };

        VesselVector( const float (&values)[Axis::Count] = {0, 0, 0} )
        {
            Init( values );
        }
        VesselVector( const VesselThrustNewtons &vesselThrust)
        {
            Init( { vesselThrust.Surge, vesselThrust.Sway, vesselThrust.Yaw } );
        }
        VesselVector( const VesselThrustNewtons &vesselThrust, const VesselThrustEnvelope envelope )
        {
            Init( { vesselThrust.Surge, vesselThrust.Sway, vesselThrust.Yaw } );
            LimitToEnvelope( envelope );
        }
        VesselVector( const VesselThrustPercent vesselThrust, const VesselThrustEnvelope envelope )
        {
            Init( { Limit( vesselThrust.Surge, -100.0f, 100.0f ) * envelope.SurgeMax( vesselThrust.Surge >= 0 ) / 100.0f,
                    Limit( vesselThrust.Sway, -100.0f, 100.0f ) * envelope.SwayMax() / 100.0f,
                    Limit( vesselThrust.Yaw, -100.0f, 100.0f ) * envelope.YawMax() / 100.0f } );
        }
        VesselVector(const Vector3& vec): Vector3(vec) {}

        void Init( const float (&values)[Axis::Count] )
        {
            const float* pvalues = values;
            for ( uint32_t index = 0; index < Axis::Count; index++ )
            {
                (*this)[index] = *pvalues++;
            }
        }

        void LimitToEnvelope( const VesselThrustEnvelope envelope )
        {
            LimitAxisToEnvelope( (*this)[Axis::Surge], -envelope.SurgeAsternMax(), envelope.SurgeAheadMax() );
            LimitAxisToEnvelope( (*this)[Axis::Sway], envelope.SwayMax() );
            LimitAxisToEnvelope( (*this)[Axis::Yaw], envelope.YawMax() );
        }

        VesselThrustNewtons ToVesselThrust()
        {
            return VesselThrustNewtons( { (*this)[Axis::Surge], (*this)[Axis::Sway], (*this)[Axis::Yaw] });
        }

    private:
        void LimitAxisToEnvelope( float& axis, const float envelope )
        {
            LimitAxisToEnvelope( axis, -envelope, envelope);
        }

        void LimitAxisToEnvelope( float& axis, const float minEnvelope, const float maxEnvelope )
        {
            axis = Limit( axis, minEnvelope, maxEnvelope );
        }
    };

    // Helper class for representing a jet-level vector
    // with components: X, Y
    class JetVector : public Vector2
    {
    public:
        enum Axis
        {
            X = 0,
            Y,
            Count
        };

        JetVector( const float (&values)[Axis::Count] = {0, 0} )
        {
            Init( values );
        }
        JetVector(const Vector2& vec): Vector2(vec) {}
        JetVector(const Matrix21& mtx): Vector2(mtx) {}

        void Init( const float (&values)[Axis::Count] )
        {
            const float* pvalues = values;
            for ( uint32_t index = 0; index < Axis::Count; index++ )
            {
                (*this)[index] = *pvalues++;
            }
        }

        JetThrustNewtons ToJetThrust()
        {
            return JetThrustNewtons( { (*this)[Axis::X], (*this)[Axis::Y] });
        }
    };

    // Helper class for representing an allocation matrix
    // for a single jet.
    class AllocationMatrix : public Matrix23
    {
    public:
        // The default Allocation is empty, ie no thrust
        AllocationMatrix() : AllocationMatrix(
            {
                0.0f,    0.0f,    0.0f,
                0.0f,    0.0f,    0.0f
            } )
        {}

        explicit AllocationMatrix( const float (&values)[6] )
        {
            const float* pvalues = values;
            for ( uint32_t row = 0; row < 2; row++ )
            {
                for ( uint32_t column = 0; column < 3; column++ )
                {
                    (*this)[row][column] = *pvalues++;
                }
            }
        }
    };

    // Class implementation

    ErrorNo VesselModel::Status = ErrorNo::ErrorNotInitialised;

    JetThruster const* VesselModel::_pjetThrusters = nullptr;
    uint32_t VesselModel::_jetCount = 0;
    uint32_t VesselModel::_utilizedJetCount = 0;
    bool VesselModel::_onlyUseOuterJets = false;
    float VesselModel::_portTotalYOffset = 0.0f;
    float VesselModel::_centreYOffset = 0.0f;
    float VesselModel::_starboardTotalYOffset = 0.0f;

    const StaticMap<uint32_t, PropulsionLineLocation> VesselModel::_IndexLocationOneJet[] =
    {
        { 0, PropulsionLineLocation::Centre }
    };

    const bool VesselModel::_utilizationMatriciesTwoJet[] = { true, true };
    const StaticMap<uint32_t, PropulsionLineLocation> VesselModel::_IndexLocationTwoJet[] =
    {
        { 0, PropulsionLineLocation::PortOuter },
        { 1, PropulsionLineLocation::StarboardOuter }
    };

    const bool VesselModel::_utilizationMatriciesThreeJet[] = { true, true, true };
    const bool VesselModel::_utilizationMatriciesThreeJetDisabledCenter[] = { true, false, true };
    const StaticMap<uint32_t, PropulsionLineLocation> VesselModel::_IndexLocationThreeJet[] =
    {
        { 0, PropulsionLineLocation::PortOuter },
        { 1, PropulsionLineLocation::Centre },
        { 2, PropulsionLineLocation::StarboardOuter }
    };

    const bool VesselModel::_utilizationMatriciesFourJet[] = { true, true, true, true };
    const bool VesselModel::_utilizationMatriciesFourJetDisabledInners[] = { true, false, false, true };
    const StaticMap<uint32_t, PropulsionLineLocation> VesselModel::_IndexLocationFourJet[] =
    {
        { 0, PropulsionLineLocation::PortOuter },
        { 1, PropulsionLineLocation::PortInner },
        { 2, PropulsionLineLocation::StarboardInner },
        { 3, PropulsionLineLocation::StarboardOuter }
    };

    VesselThrustEnvelope VesselModel::_vesselThrustAllocationEnvelope[(uint32_t) ControlAllocationMethod::Count];

    ErrorNo VesselModel::Init( const JetThruster* pjetThrusters, uint32_t jetCount, bool onlyUseOuterJets /* = false */ )
    {
        _DEBUG_ASSERT_( JetCountIsSupported( jetCount ) );
        _DEBUG_ASSERT_( pjetThrusters != nullptr );

        _onlyUseOuterJets = onlyUseOuterJets;

        Status = ErrorNotInitialised;

        if ( !JetCountIsSupported( jetCount ) )
        {
            // Non-supported jet count
            Status = ErrorNotSupported;
        }
        else if ( pjetThrusters == nullptr )
        {
            Status = ErrorInvalid;
        }
        else
        {
            // Validate the jet thrusters
            for ( uint32_t jet = 0; ( jet < jetCount ) && ( Status != ErrorInvalid ); jet++ )
            {
                if ( !pjetThrusters[jet].IsValid() )
                {
                    _DEBUG_ASSERT_( false );
                    Status = ErrorInvalid;
                }
            }

            if ( Status != ErrorInvalid )
            {
                _jetCount = jetCount;
                _utilizedJetCount = _onlyUseOuterJets ? 2 : _jetCount;
                _pjetThrusters = pjetThrusters;

                _portTotalYOffset = 0.0f;
                _centreYOffset = 0.0f;
                _starboardTotalYOffset = 0.0f;

                for ( uint32_t jet = 0; jet < _jetCount; jet++ )
                {
                    if ( JetIsUtilized( jet ) )
                    {
                        const auto location = AllocatedThrustLocation( jet );
                        if ( Utilities::IsPortSide( location ) )
                        {
                            _portTotalYOffset += _pjetThrusters[ jet ].YOffset();
                        }
                        else if ( Utilities::IsStarboardSide( location ) )
                        {
                            _starboardTotalYOffset += _pjetThrusters[ jet ].YOffset();
                        }
                        else if ( location == PropulsionLineLocation::Centre )
                        {
                            _centreYOffset = _pjetThrusters[ jet ].YOffset();
                        }
                        else
                        {
                            // Shouldn't get here, unhandled location, do nothing.
                        }
                    }
                }

                Status = SetVesselThrustAllocationEnvelope( _pjetThrusters, _jetCount );
            }
        }

        return Status;
    }

    ErrorNo VesselModel::SetVesselThrustAllocationEnvelope( const JetThruster* pjetThrusters, const uint32_t jetThrustersCount )
    {
        if ( ( jetThrustersCount != _jetCount ) || ( pjetThrusters == nullptr ) )
        {
            _DEBUG_ASSERT_( false );
            return ErrorInvalid;
        }

        ErrorNo status = ErrorOK;

        // Calculate the thrust envelope

        // Calculate the maximum hypothetical thrust. This is assumed to
        // be the sum of the thrusts in the ahead direction.
        float maximumThrust = 0.0f;
        for ( uint_fast8_t jet = 0; jet < _jetCount; jet++ )
        {
            maximumThrust += pjetThrusters[jet].ThrustEnvelope().XAheadMax();
        }

        // Calculate an upper bound on the maximum moment. This is the maximum total thrust times by the maximum jet offset.
        // In reality this usually isn't achievable, but that is OK because we apply thrust scaling below to scale this
        // upper bound down to what is achievable.
        // _pjetThrusters[0] is always going to be the outer-most port jet
        float maximumMoment = maximumThrust * ( Max( Abs( _pjetThrusters[0].XOffset() ), Abs( _pjetThrusters[0].YOffset() ) ) );

        VesselVector demandsMaxThrustAhead( { maximumThrust, 0.0f, 0.0f } );
        VesselVector demandsMaxThrustAstern( { -maximumThrust, 0.0f, 0.0f } );
        VesselVector demandsMaxThrustPort( { 0.0f, -maximumThrust, 0.0f } );
        VesselVector demandsMaxThrustStbd( { 0.0f, maximumThrust, 0.0f } );
        VesselVector demandsMaxMoment( { 0.0f, 0.0f, maximumMoment } );

        float vesselMaxThrustAhead;
        float vesselMaxThrustAstern;
        float vesselMaxThrustPort;
        float vesselMaxThrustStbd;
        float vesselMaxMoment;

        for ( uint32_t allocationMethod = 0; allocationMethod < (uint32_t) ControlAllocationMethod::Count; allocationMethod++ )
        {
            JetVector jetVectors[MaxJetCount];

            // Apply ThrustScaling to determine the actual maximum thrust available in each direction
            float thrustScalingFactor = NAN;
            status = (status != ErrorOK) ? status : AllocateJetVectors( demandsMaxThrustAhead,
                                                                        (ControlAllocationMethod) allocationMethod,
                                                                        jetVectors,
                                                                        nullptr,
                                                                        _jetCount,
                                                                        thrustScalingFactor );
            vesselMaxThrustAhead = maximumThrust * thrustScalingFactor;

            status = (status != ErrorOK) ? status : AllocateJetVectors( demandsMaxThrustAstern,
                                                                        (ControlAllocationMethod) allocationMethod,
                                                                        jetVectors,
                                                                        nullptr,
                                                                        _jetCount,
                                                                        thrustScalingFactor );
            vesselMaxThrustAstern = maximumThrust * thrustScalingFactor;

            status = (status != ErrorOK) ? status : AllocateJetVectors( demandsMaxThrustPort,
                                                                        (ControlAllocationMethod) allocationMethod,
                                                                        jetVectors,
                                                                        nullptr,
                                                                        _jetCount,
                                                                        thrustScalingFactor );
            vesselMaxThrustPort = maximumThrust * thrustScalingFactor;

            status = (status != ErrorOK) ? status : AllocateJetVectors( demandsMaxThrustStbd,
                                                                        (ControlAllocationMethod) allocationMethod,
                                                                        jetVectors,
                                                                        nullptr,
                                                                        _jetCount,
                                                                        thrustScalingFactor );
            vesselMaxThrustStbd = maximumThrust * thrustScalingFactor;

            status = (status != ErrorOK) ? status : AllocateJetVectors( demandsMaxMoment,
                                                                        (ControlAllocationMethod) allocationMethod,
                                                                        jetVectors,
                                                                        nullptr,
                                                                        _jetCount,
                                                                        thrustScalingFactor );
            vesselMaxMoment = maximumMoment * thrustScalingFactor;

            if ( status == ErrorOK )
            {
                _vesselThrustAllocationEnvelope[allocationMethod].Set( Abs( vesselMaxThrustAhead ), Abs( vesselMaxThrustAstern ),
                                                                       Max( Abs( vesselMaxThrustPort ), Abs( vesselMaxThrustStbd ) ),
                                                                       vesselMaxMoment );
            }
        }
        return status;
    }

    ErrorNo VesselModel::AllocateJetThrusts( const ControlAllocationMethod allocationMethod,
                                             const VesselThrustNewtons &demandedVesselThrust,
                                             const float* pjetThrustScalingFactors,
                                             JetThrustNewtons* pallocatedJetThrusts,
                                             bool* putilizedJets,
                                             const uint32_t jetCount,
                                             VesselThrustNewtons &scaledVesselThrust )
    {
        if ( Status != ErrorOK )
        {
            return Status;
        }
        if ( ( jetCount != _jetCount ) || ( pallocatedJetThrusts == nullptr ) ||
             ( (uint32_t)allocationMethod >= NUM_ELEMS( _vesselThrustAllocationEnvelope ) ) )
        {
            _DEBUG_ASSERT_( false );
            return ErrorInvalid;
        }

        VesselVector vesselThrust( demandedVesselThrust, _vesselThrustAllocationEnvelope[ (uint32_t)allocationMethod ] );

        // Allocate jet vectors
        JetVector jetVectors[MaxJetCount];
        float thrustScalingFactor;
        ErrorNo status = AllocateJetVectors( vesselThrust, allocationMethod, jetVectors, putilizedJets, _jetCount, thrustScalingFactor );

        // Copy to outputs
        scaledVesselThrust = ( (VesselVector)(vesselThrust * thrustScalingFactor) ).ToVesselThrust();

        for ( uint32_t jet = 0; jet < _jetCount; jet++ )
        {
            pallocatedJetThrusts[jet] = jetVectors[jet].ToJetThrust();
        }
        return status;
    }

    ErrorNo VesselModel::AllocateJetThrusts( const ControlAllocationMethod allocationMethod,
                                             const VesselThrustPercent &demandedVesselThrustPercent,
                                             const float* pjetThrustScalingFactors,
                                             JetThrustPercent* pallocatedJetThrusts,
                                             bool* putilizedJets,
                                             const uint32_t jetCount,
                                             float &thrustScalingFactor )
    {
        if ( Status != ErrorOK )
        {
            return Status;
        }
        if ( ( jetCount != _jetCount ) || ( pallocatedJetThrusts == nullptr ) ||
             ( (uint32_t)allocationMethod >= NUM_ELEMS( _vesselThrustAllocationEnvelope ) ) )
        {
            _DEBUG_ASSERT_( false );
            return ErrorInvalid;
        }

        VesselVector demandedVesselThrust( demandedVesselThrustPercent, _vesselThrustAllocationEnvelope[(uint32_t)allocationMethod] );

        // Allocate jet vectors
        JetVector jetVectors[MaxJetCount];
        ErrorNo status = AllocateJetVectors( demandedVesselThrust, allocationMethod, jetVectors, putilizedJets, _jetCount, thrustScalingFactor, pjetThrustScalingFactors );

        // Copy to outputs
        for ( uint32_t jet = 0; jet < _jetCount; jet++ )
        {
            _pjetThrusters[jet].ScaleToPercent( jetVectors[jet].ToJetThrust(), pallocatedJetThrusts[jet] );
        }
        return status;
    }

    ErrorNo VesselModel::AllocateJetVectors( const VesselVector& demandedVesselThrust,
                                             const ControlAllocationMethod allocationMethod,
                                             JetVector* pallocatedJetVectors,
                                             bool* putilizedJets,
                                             const uint32_t jetCount,
                                             float& thrustScalingFactor,
                                             const float* pjetThrustScalingFactors )
    {
        if ( ( jetCount != _jetCount ) || ( pallocatedJetVectors == nullptr ) ||
             ( (uint32_t)allocationMethod >= NUM_ELEMS( _vesselThrustAllocationEnvelope ) ) )
        {
            return ErrorInvalid;
        }

        ErrorNo status = ErrorOK;

        for ( uint32_t jet = 0; jet < _jetCount; jet++ )
        {
            const auto location = AllocatedThrustLocation( jet );
            float sideTotalYOffset = Utilities::IsPortSide( location ) ? _portTotalYOffset :
                                     Utilities::IsStarboardSide( location ) ? _starboardTotalYOffset :
                                     ( location == PropulsionLineLocation::Centre ) ? _centreYOffset
                                                                                    : NAN;

            pallocatedJetVectors[ jet ] = GetAllocationMatrix( allocationMethod, jet, sideTotalYOffset ) * demandedVesselThrust;

            if ( putilizedJets != nullptr )
            {
                putilizedJets[ jet ] = JetIsUtilized( jet );
            }
        }

        // Apply thrust scaling to ensure that all jet thrusts are within their envelope
        // A single thrust scaling factor is applied to all jets to preserve the direction
        // of the resultant vessel thrust
        thrustScalingFactor = CalculateThrustScalingFactor( pallocatedJetVectors, _jetCount );
        // Only need to apply the thrust scaling factor if it is less than 1.0, otherwise
        // the thrust is already within the thrust envelopes
        if ( thrustScalingFactor < 1.0f )
        {
            for ( uint32_t jet = 0; jet < _jetCount; jet++ )
            {
                pallocatedJetVectors[jet] *= thrustScalingFactor;
            }
        }

        if ( pjetThrustScalingFactors != nullptr )
        {
            float averageBalancedJetThrustScalingFactor = 1.0f;

            for ( uint32_t jet = 0; jet < _jetCount; jet++ )
            {
                PropulsionLineLocation jetLocation = AllocatedThrustLocation( jet );
                uint32_t counterJetIndex = AllocatedThrustIndex( Utilities::CounterLocation( jetLocation ) );

                if ( counterJetIndex < _jetCount )
                {
                    // PENDING: NCF: This is only inception balancing, not subsequent balancing.
                    //               Thus if a jet starts limiting even after its being balanced from its counter jet which was already limiting,
                    //               then this is likely to be unconsidered, and even if it is considered its not likely to be correctly balanced.

                    // If the Counter jet has a lower thrust scaling factor (i.e. its more limited) - apply it to keep the thrust balanced
                    if ( pjetThrustScalingFactors[ jet ] > pjetThrustScalingFactors[ counterJetIndex ] )
                    {
                        pallocatedJetVectors[ jet ] *= pjetThrustScalingFactors[ counterJetIndex ];

                        averageBalancedJetThrustScalingFactor = ( ( averageBalancedJetThrustScalingFactor * jet ) + pjetThrustScalingFactors[ counterJetIndex ] ) / ( jet + 1 );
                    }
                    else
                    {
                        averageBalancedJetThrustScalingFactor = ( ( averageBalancedJetThrustScalingFactor * jet ) + pjetThrustScalingFactors[ jet ] ) / ( jet + 1 );
                    }
                }
            }

            thrustScalingFactor *= averageBalancedJetThrustScalingFactor;
        }

        return status;
    }

    float VesselModel::CalculateThrustScalingFactor( JetVector* pjetVectors, uint32_t jetCount )
    {
        if ( pjetVectors == nullptr )
        {
            return 0.0;
        }

        float minThrustScaleFactor = 1.0;
        for ( uint_fast8_t jet = 0; jet < jetCount; jet++ )
        {
            // Thrust scaling factor for this particular jet
            float thrustScaleFactor = _pjetThrusters[jet].ThrustScalingFactor( pjetVectors[jet] );
            // The overall thrust scaling factor is the smallest one.
            // We have to apply this to all jets to preserve the vessel thrust direction.
            // If all the thrust scaling factors are > 1.0 then no scaling is needed, and
            // minThrustScalingFactor will stay at its default of 1.0
            minThrustScaleFactor = Min( thrustScaleFactor, minThrustScaleFactor );
        }
        return minThrustScaleFactor;
    }

    ErrorNo VesselModel::CalculateVesselThrust( const JetThrustNewtons* pjetThrusts,
                                                const uint32_t jetThrustsCount,
                                                VesselThrustNewtons& vesselThrust )
    {
        if ( Status != ErrorOK )
        {
            return Status;
        }
        if ( ( jetThrustsCount != _jetCount ) || ( pjetThrusts == nullptr ) )
        {
            _DEBUG_ASSERT_( false );
            return ErrorInvalid;
        }

        vesselThrust.Surge = 0.0f;
        vesselThrust.Sway = 0.0f;

        // The torque will be the difference in X thrust times the distance to the centre line,
        // minus the sway times the distance to the centre
        // (minus as the + direction of sway is to starboard, and from the back of the boat this results in a rotation to port)
        // (_jetXOffset and _jetYOffset are both NEGATIVE)
        float deltaTorque = 0.0f;
        float swayTorque = 0.0f;

        for ( uint_fast8_t jet = 0; jet < _jetCount; jet++ )
        {
            vesselThrust.Surge += pjetThrusts[jet].XThrust;
            vesselThrust.Sway += pjetThrusts[jet].YThrust;

            const auto jetLocation = AllocatedThrustLocation( jet );
            const int_fast8_t sign = Utilities::IsPortSide( jetLocation ) ? -1 :
                                     Utilities::IsStarboardSide( jetLocation ) ? 1 :
                                     ( jetLocation == PropulsionLineLocation::Centre ) ? 0 : 0;

            deltaTorque += sign * pjetThrusts[jet].XThrust * _pjetThrusters[jet].YOffset();
            swayTorque -= pjetThrusts[jet].YThrust * _pjetThrusters[jet].XOffset();
        }

        vesselThrust.Yaw = ( deltaTorque - swayTorque );

        return ErrorOK;
    }

    ErrorNo VesselModel::CalculateVesselThrust( const ControlAllocationMethod allocationMethod,
                                                const JetThrustPercent* pjetThrusts,
                                                const uint32_t jetThrustsCount,
                                                VesselThrustPercent& vesselThrust )
    {
        if ( Status != ErrorOK )
        {
            return Status;
        }
        if ( ( jetThrustsCount != _jetCount ) || ( pjetThrusts == nullptr ) ||
             ( (uint32_t)allocationMethod >= NUM_ELEMS( _vesselThrustAllocationEnvelope ) ) )
        {
            _DEBUG_ASSERT_( false );
            return ErrorInvalid;
        }

        // Convert jet thrusts to Newtons
        JetThrustNewtons jetThrustsNewtons[MaxJetCount];
        for ( uint_fast8_t jet = 0; jet < _jetCount; jet++ )
        {
            _pjetThrusters[jet].ScaleToNewtons( pjetThrusts[jet], jetThrustsNewtons[jet] );
        }

        // Get the vessel thrust in Newtons
        VesselThrustNewtons vesselThrustNewtons = { 0.0f, 0.0f, 0.0f };
        CalculateVesselThrust( jetThrustsNewtons, _jetCount, vesselThrustNewtons );

        // Convert vessel thrust to percentage
        vesselThrust.Surge = vesselThrustNewtons.Surge / _vesselThrustAllocationEnvelope[ (uint32_t) allocationMethod ].SurgeMax( vesselThrustNewtons.Surge >= 0 ) * 100.0f;
        vesselThrust.Sway = vesselThrustNewtons.Sway / _vesselThrustAllocationEnvelope[ (uint32_t)allocationMethod ].SwayMax() * 100.0f;
        vesselThrust.Yaw = vesselThrustNewtons.Yaw / _vesselThrustAllocationEnvelope[ (uint32_t)allocationMethod ].YawMax() * 100.0f;

        return ErrorOK;
    }

    AllocationMatrix VesselModel::GetAllocationMatrix( const ControlAllocationMethod allocationMethod,
                                                       const uint32_t jetIndex,
                                                       const float sideTotalYOffset )
    {
        const JetThruster* pjet = ( jetIndex < _jetCount ) ? &_pjetThrusters[ jetIndex ] : nullptr;

        // Defensive Action:
        //   For single jet, force the allocationYawYBias to Ty (steering) to ensure Yaw thrust is always available
        //   (otherwise Reverse would not create Yaw thrust, Both would create half thrust and either would create unbalanced Surge thrust).
        const float allocationYawYBias = ( _utilizedJetCount == 1 ) ? 1.0f :
                                         ( allocationMethod == ControlAllocationMethod::Steering ) ? 1.0f :
                                         ( allocationMethod == ControlAllocationMethod::Reverse ) ? 0.0f :
                                         ( allocationMethod == ControlAllocationMethod::Both ) ? 0.85f : NAN;

        const auto jetLocation = AllocatedThrustLocation( jetIndex );
        const float sideScalingFactor = Utilities::IsPortSide( jetLocation ) ? 1.0f :
                                        Utilities::IsStarboardSide( jetLocation ) ? -1.0f :
                                        ( jetLocation == PropulsionLineLocation::Centre ) ? 0.0f : NAN;

        const float jetProportion = 1.0f / float( _utilizedJetCount );
        const float jetSwayYProportion = ( _utilizedJetCount == 1 ) ? 0.0f : jetProportion;
        // Intentionally losing the rounding error for odd _utilizedJetCounts when calculating utilizedJetCountPerSide:
        const float utilizedJetCountPerSide = ( jetLocation == PropulsionLineLocation::Centre ) ? 0.0f : float ( _utilizedJetCount / 2 );
        const float jetProportionPerSide = ( utilizedJetCountPerSide == 0.0f ) ? 0.0f : 0.5f / utilizedJetCountPerSide;

        if ( JetIsUtilized( jetIndex ) &&
             ( pjet != nullptr ) &&
             ( pjet->XOffset() != 0.0f ) &&
             IsFinite( allocationYawYBias ) &&
             IsFinite( sideScalingFactor ) &&
             IsFinite( jetProportion ) &&
             IsFinite( jetSwayYProportion ) &&
             IsFinite( utilizedJetCountPerSide ) &&
             IsFinite( jetProportionPerSide ) &&
             IsFinite( sideTotalYOffset ) )
        {
            if ( ( sideTotalYOffset == 0.0f ) )
            {
                return AllocationMatrix( { jetProportion,        0.0f,                               0.0f,
                                                0.0f,     jetSwayYProportion, jetProportion * allocationYawYBias / pjet->XOffset() } );
            }
            else
            {
                return AllocationMatrix( { jetProportion, sideScalingFactor * jetProportionPerSide * pjet->XOffset() / ( sideTotalYOffset / utilizedJetCountPerSide ), -sideScalingFactor * ( 1.0f - allocationYawYBias ) * jetProportionPerSide / ( sideTotalYOffset / utilizedJetCountPerSide ),
                                                0.0f,                                             jetSwayYProportion,                                                                          jetProportion * allocationYawYBias / pjet->XOffset() } );
            }
        }
        else
        {
            return AllocationMatrix{};
        }
    }

    bool VesselModel::JetCountIsSupported( uint32_t jetCount )
    {
        // As single jet is now supported, this can just check the maximum jet count:
        return ( ( jetCount > 0 ) && ( jetCount <= MaxJetCount ) );
    }

    bool VesselModel::JetIsUtilized( uint32_t index, uint32_t jetCount )
    {
        bool isUtilized = false;

        if ( index < _jetCount )
        {
            switch ( jetCount )
            {
                case 1:
                    isUtilized = true;
                    break;

                case 2:
                    isUtilized = _utilizationMatriciesTwoJet[ index ];
                    break;

                case 3:
                    isUtilized = _onlyUseOuterJets ? _utilizationMatriciesThreeJetDisabledCenter[ index ]
                                                   : _utilizationMatriciesThreeJet[ index ];
                    break;

                case 4:
                    isUtilized = _onlyUseOuterJets ? _utilizationMatriciesFourJetDisabledInners[ index ]
                                                   : _utilizationMatriciesFourJet[ index ];
                    break;

                default:
                    // Leave as unknown
                    break;
            }
        }

        return isUtilized;
    }

    uint32_t VesselModel::AllocatedThrustIndex( PropulsionLineLocation location, uint32_t jetCount )
    {
        uint32_t allocatedThrustIndex = UINT32_MAX;

        switch ( jetCount )
        {
        case 1:
            allocatedThrustIndex = StaticMap<uint32_t, PropulsionLineLocation>::FindKey( _IndexLocationOneJet, NUM_ELEMS( _IndexLocationOneJet ), location, UINT32_MAX );
            break;

        case 2:
            allocatedThrustIndex = StaticMap<uint32_t, PropulsionLineLocation>::FindKey( _IndexLocationTwoJet, NUM_ELEMS( _IndexLocationTwoJet ), location, UINT32_MAX );
            break;

        case 3:
            allocatedThrustIndex = StaticMap<uint32_t, PropulsionLineLocation>::FindKey( _IndexLocationThreeJet, NUM_ELEMS( _IndexLocationThreeJet ), location, UINT32_MAX );
            break;

        case 4:
            allocatedThrustIndex = StaticMap<uint32_t, PropulsionLineLocation>::FindKey( _IndexLocationFourJet, NUM_ELEMS( _IndexLocationFourJet ), location, UINT32_MAX );
            break;

        default:
            // Leave as error
            break;
        }

        return allocatedThrustIndex;
    }

    PropulsionLineLocation VesselModel::AllocatedThrustLocation( uint32_t index, uint32_t jetCount )
    {
        PropulsionLineLocation allocatedThrustLocation = PropulsionLineLocation::Unknown;

        switch ( jetCount )
        {
        case 1:
            allocatedThrustLocation = StaticMap<uint32_t, PropulsionLineLocation>::Find( _IndexLocationOneJet, NUM_ELEMS( _IndexLocationOneJet ), index, PropulsionLineLocation::Unknown );
            break;

        case 2:
            allocatedThrustLocation = StaticMap<uint32_t, PropulsionLineLocation>::Find( _IndexLocationTwoJet, NUM_ELEMS( _IndexLocationTwoJet ), index, PropulsionLineLocation::Unknown );
            break;

        case 3:
            allocatedThrustLocation = StaticMap<uint32_t, PropulsionLineLocation>::Find( _IndexLocationThreeJet, NUM_ELEMS( _IndexLocationThreeJet ), index, PropulsionLineLocation::Unknown );
            break;

        case 4:
            allocatedThrustLocation = StaticMap<uint32_t, PropulsionLineLocation>::Find( _IndexLocationFourJet, NUM_ELEMS( _IndexLocationFourJet ), index, PropulsionLineLocation::Unknown );
            break;

        default:
            // Leave as unknown
            break;
        }

        return allocatedThrustLocation;
    }

    void VesselModel::Reset()
    {
        Status = ErrorNotInitialised;
    }

    VesselThrustEnvelope VesselModel::VesselThrustAllocationEnvelope( ControlAllocationMethod allocationMethod )
    {
        _TRACE_ASSERT_( (uint32_t)allocationMethod < NUM_ELEMS( _vesselThrustAllocationEnvelope ) );

        return _vesselThrustAllocationEnvelope[ (uint32_t) allocationMethod ];
    }

    void JetThruster::Init( float xOffset, float yOffset, const JetThrustEnvelope& thrustEnvelope )
    {
        if ( IsFinite( xOffset ) &&
             IsFinite( yOffset ) &&
             thrustEnvelope.IsFinite() )
        {
            _xOffset = xOffset;
            _yOffset = yOffset;

            _thrustEnvelope = thrustEnvelope;
        }
    }

    float JetThruster::ThrustScalingFactor( const JetVector& jetThrust ) const
    {
        // The thrust scaling factor is maxThrust / demandedThrust, and is the amount we
        // would need to multiply demandedThrust by to keep it within the envelope.
        // A thrust scaling factor of >=1 implies we are already in the envelope, so no scaling is needed

        // Work with inverses here to avoid divides by zero.
        float scalingFactorXInverse = Abs( jetThrust[JetVector::Axis::X] * _thrustEnvelope.XMaxInverse( jetThrust[JetVector::Axis::X] > 0.0f ) );
        float scalingFactorYInverse = Abs( jetThrust[JetVector::Axis::Y] * _thrustEnvelope.YMaxInverse() );
        float scalingFactorInverse = Max( scalingFactorXInverse, scalingFactorYInverse );

        // Divide to get the actual scaling factor
        float scalingFactor = ( scalingFactorInverse != 0.0f ) ? 1.0f / scalingFactorInverse : 1.0f;

        return scalingFactor;
    }

    void JetThruster::ScaleToPercent( const JetThrustNewtons& jetThrustNewtons, JetThrustPercent& jetThrustPercent ) const
    {
        if ( jetThrustNewtons.XThrust > 0.0f )
        {
            jetThrustPercent.XThrust = ( jetThrustNewtons.XThrust * _thrustEnvelope.XAheadMaxInverse() * 100.0f );
        }
        else
        {
            jetThrustPercent.XThrust = ( jetThrustNewtons.XThrust * _thrustEnvelope.XAsternMaxInverse() * 100.0f );
        }
        jetThrustPercent.YThrust = ( jetThrustNewtons.YThrust * _thrustEnvelope.YMaxInverse() * 100.0f );
    }

    void JetThruster::ScaleToNewtons( const JetThrustPercent& jetThrustPercent, JetThrustNewtons& jetThrustNewtons ) const
    {
        if ( jetThrustPercent.XThrust > 0.0f )
        {
            jetThrustNewtons.XThrust = ( _thrustEnvelope.XAheadMaxInverse() == 0.0f ) ? 0.0f : ( jetThrustPercent.XThrust / 100.0f / _thrustEnvelope.XAheadMaxInverse() );
        }
        else
        {
            jetThrustNewtons.XThrust = ( _thrustEnvelope.XAsternMaxInverse() == 0.0f ) ? 0.0f : ( jetThrustPercent.XThrust / 100.0f / _thrustEnvelope.XAsternMaxInverse() );
        }
        jetThrustNewtons.YThrust = ( _thrustEnvelope.YMaxInverse() == 0.0f ) ? 0.0f : ( jetThrustPercent.YThrust / 100.0f / _thrustEnvelope.YMaxInverse() );
    }


} // namespace Control
} // namespace Models
} // namespace HamJet
