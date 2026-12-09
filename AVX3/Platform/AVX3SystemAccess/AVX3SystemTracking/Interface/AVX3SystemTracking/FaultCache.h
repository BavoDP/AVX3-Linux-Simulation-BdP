/// Base class for Fault Caches.
/// Contains no state or virtual functions, just protected definitions of data structures that are nearly universally
/// useful to Fault Cache implementations, and not envisioned to be useful to anyone else.
///

#pragma once

#include "HamRTime/Collections/Flags.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/SystemConstraints.h"

namespace HamJet::SystemAccess::AVX3
{
    class FaultCache
    {
    protected:
        // All Fault Caches are constructed from a NodeVectorView, which they iterate over to generate the cache.
        using NodeVectorView = HamJet::RTE::Collections::VectorView<HamJet::Models::SystemModels::AVX3::Node>;

        // A class to keep track of Fault Flags per Control Station.
        // This is the most granular level required for Remote and Backup Errors to do with Nodes bound to Control Stations.
        template<typename FaultFlagID>
        class FaultsAtStation
        {
        public:
            FaultsAtStation() = default;

            void Add( HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex,
                      HamJet::RTE::Collections::Flags<FaultFlagID> faults )
            {
                if ( controlStationIndex >= _ControlStationCount )
                {
                    _DEBUG_ASSERT_( false );
                    return;
                }
                _faults[controlStationIndex].Add( faults );
            }

            bool ContainsAny( HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex,
                              HamJet::RTE::Collections::Flags<FaultFlagID> faults ) const
            {
                if ( controlStationIndex >= _ControlStationCount )
                {
                    _DEBUG_ASSERT_( false );
                    return false;
                }
                return _faults[controlStationIndex].ContainsAny( faults );
            }

            bool ContainsAny( HamJet::RTE::Collections::Flags<FaultFlagID> faults ) const
            {
                for ( const auto& activeFaults : _faults )
                {
                    if ( activeFaults.ContainsAny( faults ) )
                    {
                        return true;
                    }
                }
                return false;
            }
        private:
            static constexpr auto _ControlStationCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations;
            HamJet::RTE::Collections::Flags<FaultFlagID> _faults[_ControlStationCount];
        };


        // A class to keep track of whether something (Node, System Function, etc) is present per Control Station.
        // This is the most granular level required for Remote and Backup Errors to do with Nodes bound to Control Stations.
        class IsPresentAtStation
        {
        public:
            IsPresentAtStation() :
                // NOTE that we are relying on C++ zero-initialization to set all the rest to 'false'
                _isPresent{ false }
            { }

            void SetIsPresent( HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex )
            {
                if ( controlStationIndex >= _ControlStationCount )
                {
                    _DEBUG_ASSERT_( false );
                    return;
                }
                _isPresent[controlStationIndex] = true;
            }

            bool IsPresent() const
            {
                for ( auto& isPresent : _isPresent )
                {
                    if ( isPresent )
                    {
                        return true;
                    }
                }
                return false;
            }

            bool IsPresent( HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex controlStationIndex ) const
            {
                if ( controlStationIndex >= _ControlStationCount )
                {
                    _DEBUG_ASSERT_( false );
                    return false;
                }
                return _isPresent[controlStationIndex];
            }
        private:
            static constexpr auto _ControlStationCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumTotalControlStations;
            bool _isPresent[_ControlStationCount];
        };
    };
}
