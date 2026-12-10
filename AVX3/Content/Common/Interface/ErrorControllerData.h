/// Contains classes and interface definitions for the creation and use of Error Controller Data
/// The Error Controller Data is specific to each Error Controller instance, and contains all the typing
/// (and logic dependent on typing), as well as the actual definition of how to check for each Error.
/// This enables there to be a single, type-agnostic Error Controller implementation.
/// The downside is that it results in a fair amount of code being exposed in the header, which is a bit ugly.
/// The upside is that the rest of the code to do with Error Controlling can be made quite nice.
///

#pragma once

#include "ErrorData.h"
#include "ErrorSubCode.h"
#include "HamRTime/Collections/StaticMap.h"
#include "HamRTime/Collections/List.h"
#include "AVX3Types/Types.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJIdentity/NodeIdentity.h"

#include <type_traits>
#include <utility>

namespace AVX3
{
    namespace ErrorControllerInternal
    {
        // Some "nifty" SFINAE to automatically detect whether T::TotalNumberOfErrorsPresent exists:
        template<typename T>
        struct HasTotalNumberOfErrorsPresent
        {
        private:
            template<class U>
            static std::true_type Test( decltype( U::TotalNumberOfErrorsPresent  )* );

            template<class U>
            static std::false_type Test( ... );

        public:
            static constexpr bool value = decltype(Test<T>(0))::value;
        };

        template<typename ErrorControllerListT>
        void RemoveHealedErrors( ErrorControllerListT& removeFrom )
        {
            // Remove last to first as removing moves items up the list
            for ( uint_fast8_t i = removeFrom.Count(); i > 0; i-- )
            {
                auto* perror = removeFrom.Item( i - 1 );

                if ( perror != nullptr )
                {
                    if ( perror->State == HamJet::Types::AVX3Types::ErrorState::Healed )
                    {
                        // Already found this item and nothing else could have removed it
                        ( void )removeFrom.Remove( *perror );
                    }
                    else
                    {
                        // Do nothing, leave it as it is
                    }
                }
                else
                {
                    // Do nothing
                }
            }
        }

        template<typename ErrorIDT, typename ErrorPageT, typename ErrorListT>
        void UpdateErrorPage( uint_fast8_t pageIndex, ErrorPageT& toUpdate, ErrorListT& prevailingErrors )
        {
            using SubCodeKeyT = typename std::remove_all_extents<decltype( ErrorPageT().ErrorSubCodes )>::type;

            // Note that it is expected that the consumer of the ErrorPage will go through the Loopback Port,
            // however they don't know the type. So it's up to us to check here:
            static_assert( HamJet::Comms::Network::NetworkService::LoopbackIsSupported( ErrorPageT::ParameterGroupNumber,
                                                                                        ErrorPageT::MaxEncodedSize ),
                           "Loopback not supported for this Error Page Type" );

            if constexpr ( HasTotalNumberOfErrorsPresent<ErrorPageT>::value )
            {
                // PENDING: NCF: Does TotalNumberOfErrorsPresent include healed errors??
                toUpdate.TotalNumberOfErrorsPresent = prevailingErrors.Count();
            }
            toUpdate.ErrorPage = pageIndex;

            for ( uint_fast8_t i = 0; i < ErrorPageT::ErrorIDsCapacity; i++ )
            {
                auto* perror = prevailingErrors.Item( ( pageIndex * ErrorPageT::ErrorIDsCapacity ) + i );

                if ( perror != nullptr )
                {
                    toUpdate.ErrorIDs[i] = ( ErrorIDT )perror->ID;
                    toUpdate.ErrorSubCodes[i] = perror->SubCode;

                    if ( perror->State == HamJet::Types::AVX3Types::ErrorState::Reactivated )
                    {
                        perror->State = HamJet::Types::AVX3Types::ErrorState::Active;
                    }
                    // Don't remove Healed Errors, that gets done after all of the
                    // pages have been sent otherwise it affects the list
                }
                else
                {
                    toUpdate.ErrorIDs[i] = ErrorIDT::None;
                    toUpdate.ErrorSubCodes[i] = SubCodeKeyT::Invalid;
                }
            }
        }
    }

    class IErrorControllerData
    {
    public:
        virtual bool UpdatePrevailingErrors() = 0;
        virtual uint32_t PrevailingErrorCount() const = 0;
        virtual void ResetPrevailingErrors() = 0;
        virtual uint32_t ErrorsPerPage() const = 0;
        virtual bool ShouldSend() const = 0;
        virtual HamJet::Protocols::BaseProtocol::IParameterGroup& ErrorPage( uint_fast8_t pageIndex ) = 0;
        virtual void RemoveHealedErrors() = 0;
    };

    template<typename ErrorIDT, typename SubCodeKeyT>
    struct Error
    {
        ErrorIDT ID;
        SubCodeKeyT SubCode;
        HamJet::Types::AVX3Types::ErrorState State;

        static bool ErrorMatch( const Error& error, const ErrorIDT& idToMatch, const SubCodeKeyT& subCodeToMatch )
        {
            return ( ( error.ID == idToMatch ) && ( error.SubCode == subCodeToMatch ) );
        }

        static bool ErrorMatch( const Error& error, const ErrorIDT& idToMatch, const uint16_t& subCodeToMatch )
        {
            return ( ( error.ID == idToMatch ) && ( error.SubCode == subCodeToMatch ) );
        }

    };

    /// This takes advantage of the fact that the ErrorID enums and the ErrorPage messages
    /// we have implemented have similar interfaces, so can be templated to work with any of them.
    /// We assume that:
    ///    - The ErrorID enum has None and a TooManyErrors entries
    ///    - The ErrorPageT has fields "Error Page", "Error IDs", "Error Sub-Codes", and optionally "Total Number of Errors  Present"
    ///
    /// This class provides IErrorControllerData so that the Common ErrorController can just get the right
    /// data loaded into it and doesn't need to care about the actual types it's handling.
    ///
    /// Usage: Create a header that contains:
    /// using [Specialisation]ErrorControllerData = ErrorControllerData<...>;
    ///
    /// Then create a cpp file that contains a definition of the Error Data as:
    /// const [Specialisation]ErrorControllerData::ErrorMap [Specialisation]ControllerData::_Data[] { ... };
    /// The compiler will catch it if the number of Errors implemented is too large
    /// (as there is no default constructor for a StaticMap item),
    /// as well as too small (will complain that there are too many items specified).
    ///
    /// Then where the ErrorController is Init'd, create a static instance and pass it in:
    /// static [Specialisation]ErrorControllerData errorControllerData;
    /// ErrorController::Init( errorControllerData );
    ///
    template<typename CacheT, typename ErrorIDT, typename ErrorPageT>
    class ErrorControllerData : public IErrorControllerData
    {
    public:
        using SubCodeKeyT = typename std::remove_all_extents<decltype( ErrorPageT().ErrorSubCodes )>::type;
        using ErrorDataSubCodeT = decltype( ErrorData::SubCode );
        static_assert( sizeof( SubCodeKeyT ) <= sizeof( ErrorDataSubCodeT ), "ErrorData:SubCode is too small!" );

        using IsPresentFunction = ErrorData( const CacheT& );
        using ShouldSendFunction = HamJet::RTE::Patterns::Function<bool>;
        using ErrorMap = HamJet::RTE::Collections::StaticMap<ErrorIDT, IsPresentFunction*>;
        using ErrorListItem = Error<ErrorIDT, SubCodeKeyT>;

        /// Construct with the Group that these Errors correspond to.
        /// E.g.: RemoteErrorID => Group::Vessel
        ///     PropulsionLineErrorID => Group::Propulsion
        /// etc
        explicit ErrorControllerData( ShouldSendFunction shouldSend, CacheT (*pmakeCache)() ) :
            _shouldSend( shouldSend ),
            _pmakeCache( pmakeCache ),
            _tooManyErrorsSubcode( 1 )
        {}

        /// Must be called in the CommandTask context (see NodeTracker::Nodes())
        bool UpdatePrevailingErrors() override
        {
            bool changed = false;
            bool alreadyHadTooManyErrors = false;

            // Clear the Too Many Errors error in case the error that was causing it is no longer present (which we have no record of).
            // If that (or any other) error is present then it will be re-added
            ErrorListItem* ptooManyErrors = _prevailingErrors.Find( ErrorListItem::ErrorMatch, ErrorIDT::TooManyErrors, _tooManyErrorsSubcode );
            if ( ptooManyErrors != nullptr )
            {
                // Already found this item and nothing else could have removed it
                ( void )_prevailingErrors.Remove( *ptooManyErrors );
                ptooManyErrors = nullptr;

                // Don't treat removing the TooManyErrors error as a change.
                alreadyHadTooManyErrors = true;
            }

            // Create the Fault Cache ONCE, then re-use it across all Errors in this run.
            const CacheT faultCache = _pmakeCache();
            for ( const auto& errorMap : _Data )
            {
                auto id = errorMap.Key;
                auto* pisPresent = errorMap.Value;
                bool moreToCheck = true;
                while ( moreToCheck )
                {
                    ErrorData errorData = ( *pisPresent )( faultCache );
                    moreToCheck = errorData.MoreToCheck;

                    // Check if the error was already present
                    ErrorListItem* perror = _prevailingErrors.Find( ErrorListItem::ErrorMatch, id, errorData.SubCode );

                    if ( errorData.IsActive )
                    {
                        if ( perror == nullptr )
                        {
                            if ( _prevailingErrors.RemainingCount() == 1 )
                            {
                                // Only have one remaining error, use it for Too Many Errors instead
                                id = ErrorIDT::TooManyErrors;
                                _tooManyErrorsSubcode = 1;
                                errorData.SubCode = _tooManyErrorsSubcode;
                            }

                            if ( !_prevailingErrors.IsFull() )
                            {
                                ErrorListItem newError
                                {
                                    id,
                                    SubCodeKeyT{ static_cast<typename SubCodeKeyT::BaseT>( errorData.SubCode ) },
                                    HamJet::Types::AVX3Types::ErrorState::Active
                                };
                                // Already checked _prevailingErrors is not full
                                ( void )_prevailingErrors.Add( newError );

                                // Filter out re-adding of the TooManyErrors error
                                if ( !( ( newError.ID == ErrorIDT::TooManyErrors ) &&
                                        alreadyHadTooManyErrors ) )
                                {
                                    changed = true;
                                }
                            }
                            else
                            {
                                // Not enough space, increment the TooManyErrors sub-code

                                if ( ptooManyErrors == nullptr )
                                {
                                    ptooManyErrors = _prevailingErrors.Find( ErrorListItem::ErrorMatch, ErrorIDT::TooManyErrors, _tooManyErrorsSubcode );
                                }

                                if ( ptooManyErrors != nullptr )
                                {
                                    if ( ptooManyErrors->SubCode < UINT8_MAX )
                                    {
                                        ++_tooManyErrorsSubcode;
                                        ptooManyErrors->SubCode = SubCodeKeyT{ static_cast<typename SubCodeKeyT::BaseT> ( _tooManyErrorsSubcode ) };
                                    }
                                }
                                else
                                {
                                    // Should never get here, should have added the Too Many Errors error before there was not enough space
                                    _DEBUG_ASSERT_( false );
                                }
                            }
                        }
                        else
                        {
                            if ( perror->State == HamJet::Types::AVX3Types::ErrorState::Healed )
                            {
                                perror->State = HamJet::Types::AVX3Types::ErrorState::Reactivated;
                                changed = true;
                            }
                        }
                    }
                    else
                    {
                        if ( perror != nullptr )
                        {
                            if ( perror->State != HamJet::Types::AVX3Types::ErrorState::Healed )
                            {
                                perror->State = HamJet::Types::AVX3Types::ErrorState::Healed;
                                changed = true;
                            }
                        }
                        else
                        {
                            // Error wasn't present before and isn't present now, do nothing
                        }
                    }
                }
            }

            return changed;
        }

        uint32_t PrevailingErrorCount() const override { return _prevailingErrors.Count(); }

        void ResetPrevailingErrors() override { _prevailingErrors.Clear(); }

        uint32_t ErrorsPerPage() const override { return ErrorPageT::ErrorIDsCapacity; }

        bool ShouldSend() const override { return _shouldSend(); }

        HamJet::Protocols::BaseProtocol::IParameterGroup& ErrorPage( uint_fast8_t pageIndex ) override
        {
            ErrorControllerInternal::UpdateErrorPage<ErrorIDT>( pageIndex, _errorPage, _prevailingErrors );
            return _errorPage;
        }

        void RemoveHealedErrors() override
        {
            ErrorControllerInternal::RemoveHealedErrors( _prevailingErrors );
        }

    private:
        static_assert( static_cast< uint32_t >( ErrorIDT::None ) == 0, "ErrorIDT does not conform to assumptions" );

        // All ErrorIDTs have None and TooManyErrors as the first 2 items, which aren't accounted for by this Data
        static constexpr uint32_t _DataCount = static_cast< uint32_t >( ErrorIDT::Count ) - 2;

        // Note that this is static, so must be provided *somewhere* in a cpp file for the linker to find...
        static const ErrorMap _Data[_DataCount];

        ShouldSendFunction _shouldSend;
        CacheT (*_pmakeCache)();
        ErrorDataSubCodeT _tooManyErrorsSubcode;
        static constexpr uint32_t _MaxErrorCount = ErrorPageT::ErrorIDsCapacity * ( ErrorPageT::MaxErrorPage + 1 );
        HamJet::RTE::Collections::FixedSizeList<ErrorListItem, _MaxErrorCount> _prevailingErrors;
        ErrorPageT _errorPage;
    };





}