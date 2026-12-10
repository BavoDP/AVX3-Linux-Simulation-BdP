/// Interfaces for system model sources
///

#pragma once

// Includes
#include <optional>
#include <type_traits>

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Discretionary.h"
#include "HamRTime/Collections/List.h"

#include "SystemModelBase/SourceStatus.h"

// Types
namespace HamJet::Models::System
{

// PENDING - Ideally this interface would also be a base class for
// AVX3SystemModel::ISource, which would allow for more common code across all SystemModels
class IModelItem
{
public:
    /// Get the diagnostic code of this item
    ///
    virtual HamJet::Types::HJTypes::DiagnosticCode ID() const = 0;

    /// Read the Source's current status
    virtual SourceStatus Status() const = 0;

    /// A source is dysfunctional if there is something wrong with its functionality.
    /// Errors should be raised off dysfunctional sources rather than just non-functional.
    ///
    virtual bool IsDysfunctional() const = 0;

    virtual bool LostRedundancy() const = 0;

    virtual bool LostFunctionality() const = 0;

    /// Translate the Item's current status into a Failure Code
    virtual HamJet::Types::HJTypes::FailureCode Failure() const = 0;

    /// Get the diagnostic value of this item, cast to uint16_t.
    /// If non-Functional, it will return a well-defined default value,
    /// such as the value given by HamJet::Types::Default<T> for the underlying type.
    ///
    /// PENDING: We may need to extend this in future for larger model items
    ///          What about list sources?
    ///
    virtual uint16_t DiagnosticValue() const = 0;

    // PENDING:(WLF:) Can we move this to IUpdatableSource??? Do we need to???
    // It's the only non-const function in this class...
    /// 'Enable'/'Disable' this Source.
    /// Note: Disabled sources will silently refuse an Update()
    ///
    virtual void SetEnabled( bool enabled ) = 0;
};

// A model item that is really valuable
// ....only joking, a model item that has a value.
// This has been added as it makes sense for ISource and ISink to have a common
// base with a Value (e.g. for diagnostic retrieval), however it is advantageous to keep
// a common non-templated base interface for all ModelItems to use with the visitor.
template<typename T>
class ValuedModelItem : public IModelItem
{
public:
    /// Get the Diagnostic Code of this Source
    ///
    HamJet::Types::HJTypes::DiagnosticCode ID() const override { return static_cast<HamJet::Types::HJTypes::DiagnosticCode>( _ID ); }

    /// Translate the Source's current status into a Failure Code
    ///
    HamJet::Types::HJTypes::FailureCode Failure() const override
    {
        return HamJet::Models::System::ToFailureCode( Status() );
    }

    /// A Source is Dysfunctional if there is something wrong with its Functionality.
    /// Errors should be raised off Dysfunctional Sources rather than just Non-Functional.
    ///
    bool IsDysfunctional() const override
    {
        const auto status = Status();
        return (status == SourceStatus::NeverFunctional) ||
               (status == SourceStatus::LostFunctionality) ||
               (status == SourceStatus::Error);
    }

    bool LostRedundancy() const override { return ( Status() == SourceStatus::LostRedundancy); }

    bool LostFunctionality() const override { return ( Status() == SourceStatus::LostFunctionality); }

    /// Get the Value of the Source, with a fallback if not functional
    ///
    T Value( T fallback ) const { return Value().value_or( fallback ); }

    /// Check whether the Value of the Source is equal to the given value.
    /// If the Source is not Functional, will always return false.
    /// Note that !X.Equals(v) therefore means "the Source is not Functional or is not equal to v".
    /// Also note that for T = bool, Equals( true ) is equivalent to Value( false ).
    /// For natural reading and consistency with other T, prefer Equals( true ) for conditionals,
    /// and Value( false ) for assignment.
    ///
    bool Equals( T value ) const
    {
        _DEBUG_ASSERT_INFO_( HamJet::Types::IsValid( value ),
                             "Calling Equals with an invalid value will ALWAYS return false, so this is likely a bug" );
        // NOTE - We need to store the result of Value() here rather than calling
        //        it twice, as the Source may be updated or expired by events on a different thread
        //        between the two calls (yes, that seems unlikely, but we're pretty sure it causes ProgramAborts on the rig)
        //        See http://hamctl/trac/ticket/9685
        std::optional<T> sourceValue = Value();
        return sourceValue.has_value() ? sourceValue.value() == value : false;
    }

    /// Check whether the (latched) Value of the Source is not equal to the given value.
    /// If the Source is not Functional, will always return false.
    /// Note that !X.NotEquals(v) therefore means "the Source is not Functional or is not equal to v".
    /// This is not the same as !Equals(v) as both will return false in the case of Non-Functional Sources.
    /// So this can be thought of as "Definitely Not Equals" rather than !Equals(v).
    ///
    bool NotEquals( T value ) const
    {
        // NOTE - We need to store the result of Value() here rather than calling
        //        it twice, as the Source may be updated or expired by events on a different thread
        //        between the two calls (yes, that seems unlikely, but we're pretty sure it causes ProgramAborts on the rig)
        //        See http://hamctl/trac/ticket/9685
        std::optional<T> sourceValue = Value();
        return sourceValue.has_value() ? sourceValue.value() != value : false;
    }

protected:
    ValuedModelItem( HamJet::Types::HJTypes::DiagnosticCode id ) :
        _ID( id )
    {}

    virtual std::optional<T> Value() const = 0;

    const HamJet::Types::HJTypes::DiagnosticCode _ID;
};

template<typename T>
class GenericSource : public ValuedModelItem<T>
{
protected:
    using ValuedModelItem<T>::ValuedModelItem;
};

template<typename T>
class ListSource : public IModelItem
{
public:
    /// Note that it is always safe to get the Value.
    /// A Non-Functional (or Disabled) List Source will simply return an empty List.
    ///
    virtual const HamJet::RTE::Collections::List<T>& Value() const = 0;

    virtual uint32_t Capacity() const = 0;

    uint16_t DiagnosticValue() const override
    {
        // PENDING - What to return here?
        return UINT16_MAX;
    }

};

template<typename T>
class GenericSink : public ValuedModelItem<T>
{
    using ValuedModelItem<T>::ValuedModelItem;

public:
    /// Set the value. Will generally trigger a write to a remote entity
    ///
    virtual void Write( T value ) = 0;

    /// Has the write been communicated successfully to the remote entity?
    ///
    virtual bool WriteHasBeenApplied() const = 0;

    /// Clear a pending write operation, preventing it from actually being written.
    ///
    virtual void ClearWriteStatus() = 0;

    virtual bool IsFitted() const = 0;

    /// Write a value to the sink if it doesn't already have that value, or if the sink is dysfunctional.
    ///
    /// @return    true if the register was written, false if it was already correct
    ///
    bool WriteIfNeeded( T value )
    {
        bool wrote = false;
        if ( !this->Equals( value ) )
        {
            wrote = true;
            this->Write( value );
        }
        return wrote;
    }

    /// Write a value to the sink if the value of a source is not equal to that value,
    /// or if the source is dysfunctional.
    ///
    /// @return    true if the register was written, false if it was already correct
    ///
    bool WriteIfNeeded( HamJet::Data::Utilities::Discretionary<T> source, T value )
    {
        bool wrote = false;
        if ( !source.Equals( value ) )
        {
            wrote = true;
            this->Write( value );
        }
        return wrote;
    }

};

}
