/// A DUAL-redundant Source of information held by a System Model entity.
///
/// A DUAL-redundant Source has TWO 'Potential Sources' which can become 'Latched' (to be the
/// definitive Source), or can be set as a 'Deputy' if there already is a Latched Source.
/// On failure of the 'Latched Source', a Potential Source that is a Deputy will be promoted to
/// become the 'Latched' and the Source will then provide it's value of the system attribute to
/// external code.
///

#pragma once

// Includes
#include <optional>

#include "AVX3Types/Types.h"
#include "HamRTime/Collections/List.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"

#include "AVX3SystemModel/Layout/SystemFunction.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // These aliases save a lot of typing
    using SourceStatus = HamJet::Models::System::SourceStatus;
    using SourceEvents = HamJet::Models::System::SourceEvents;
    template<typename T>
    using GenericSource = HamJet::Models::System::GenericSource<T>;

    template<typename T, typename TargetT = uint8_t>
    class Source : public GenericSource<T>
    {
    public:
        // The Value( T fallback ) implementation from ValuedModelItem (our base) is used in the implementation of this class.
        // Due to two-phase name lookup, it will not be found unless we either introduce a using for it here (telling the compiler
        // to wait until substituting T into our Base to find it) or use this-> for the same effect. Otherwise the compiler assumes
        // that Value( fallback ) does not depend on the type T, and therefore doesn't look in the base class on the first pass, fails to
        // to find it, and then gives up.
        using HamJet::Models::System::ValuedModelItem<T>::Value;

        SourceStatus Status() const override { return _status; }

        /// This is the Neuralyzer from Man In Black.
        /// Wipe the memory of this Source.
        ///
        void Forget()
        {
            this->SetEnabled( false );
            this->SetEnabled( true );
        }


        uint16_t DiagnosticValue() const override
        {
            // PENDING - Many AVX3 sources are bigger than 16 bits, and in
            // those cases calling this method will cause truncation. Need to
            // come up with a better solution for this.
            // http://hamctl/trac/ticket/9749
            // To quickly check which types are in use that may truncate, you can try compiling with:
            // static_assert( ( sizeof( T ) <= sizeof( uint16_t ) ), __FUNCTION__ );
            return static_cast<uint16_t>( Value( HamJet::Types::Default<T>() ) );
        }

        /// Explicitly get the Latched or Deputy Values of a Source.
        /// If the value is not Functional, the optional will be empty.
        virtual std::optional<T> Latched() const = 0;
        virtual std::optional<T> Deputy() const = 0;

        virtual std::optional<T> LatchedEvenIfInvalid() const = 0;

        virtual TargetT Target() const { return (TargetT)UINT32_MAX; }

    protected:
        // Constructors are 'protected' as these can only be instantiated by an inheriting class

        // Require a DiagnosticCode for ALL Sources.
        // If not known (or not feasible to set) at construction time, construct with
        //  HamJet::Types::AVX3Types::DiagnosticCode::None explicitly.
        Source( HamJet::Types::AVX3Types::DiagnosticCode id ) :
            GenericSource<T>( static_cast<HamJet::Types::HJTypes::DiagnosticCode >( id ) ),
            _status( SourceStatus::NeverFunctional )
        { }

        std::optional<T> Value() const override { return Latched(); }

        SourceStatus _status;
    };

    template<typename T>
    using ListSource = HamJet::Models::System::ListSource<T>;

}
// namespace HamJet::Models::SystemModels::AVX3
