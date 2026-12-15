/// A class that provides a System Function, by providing access to one or more Sources (and is
/// therefore bound to a Unit).
///
/// This terminology aligns with the implementation in the LayoutMap, where we have System
/// Functions which are provided by Units in the system (e.g. an 'AdvancedController' is a
/// type of SystemFunction). A SystemFunction contains a reference to the Provider of that
/// function - a ProviderReference. A Provider of a Function is a Unit - hence the use of
/// 'ProviderUnitGUID'.
/// A System Function may only be bound to ONE Unit.
///

#pragma once

// Includes
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "HamRTime/Patterns/Visitor.h"
#include "AVX3Types/Types.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/ISystemFunction.h"

// Types
namespace HamJet::Models::SystemModels::AVX3
{

using IModelItem = HamJet::Models::System::IModelItem;

/// Interface to classes that provide a System Function, by providing access to one or more Sources (and are therefore bound to a Unit).
///  - SystemFunctions may own Sources, OR other SystemFunctions, OR a combination of both.
///  - SystemFunctions that don't own Sources directly only need to implement this interface.
///  - SystemFunctions must host Visitors of IModelItem& for all of the Sources and other SystemFunctions they own.
///
class ISystemFunction : public HamJet::Models::System::ITickingSystemFunction
{
public:
    ISystemFunction() {}

    // System Functions can never be copied or moved.
    // Once exposed outside of the System Model, they should always be taken by reference.
    // Application code should always just have a view to the System Model, and never take ownership.
    // Deleting these here will disable the implicit generation of these functions in all inheriting classes.
    ISystemFunction( const ISystemFunction& systemFunction ) = delete;
    ISystemFunction( ISystemFunction&& systemFunction ) = delete;
    ISystemFunction& operator=( const ISystemFunction& systemFunction ) = delete;
    ISystemFunction& operator=( ISystemFunction&& systemFunction ) = delete;

    /// Return the Unit the System Function is bound to (if any). This may come from the Source
    /// Owner's parent System Function (hence 'virtual').
    /// Abstract System Functions that are never bound to a Unit may return 'nullptr'.
    /// This is const because there is no (current) use case to mutate a Unit or its Nodes based on a System Function,
    /// but there are current use cases where the const interface of the Bound Unit is needed from a System Function.
    ///
    virtual const Unit* BoundUnit() const = 0;
};

/// A class that provides some Function, by providing access to one or more Sources.
/// It contains a reference to its intended Provider - a ProviderReference, which is used to bind each
/// Function to a Unit. Note that one Unit may provide multiple Functions, but each Function is only provided
/// by a single Unit.
/// Generic to the Provider Reference Type to save duplication here, but it is intended to only use the provided aliases.
template<typename ProviderReferenceT>
class GenericSystemFunction : public ISystemFunction
{
public:
    GenericSystemFunction() :
        _punit( nullptr ),
        _providerReference( ProviderReferenceT::None )
    {}

    /// @see ISystemFunction::BoundUnit()
    const Unit* BoundUnit() const final { return _punit; }

    /// Bind this System Function to its Unit
    void Bind( Unit* punit )
    {
        _punit = punit;
    }

    /// Read the Design Reference  of the Unit this System Function is meant to be provided by
    ProviderReferenceT ProviderReference() const { return _providerReference; }
    /// Set the Design Reference of the Unit this System Function is meant to be provided by
    void SetProviderReference( ProviderReferenceT providerReference ) { _providerReference = providerReference; }

protected:
    Unit* _punit;
    ProviderReferenceT _providerReference;
};

/// A class that provides some Function, by providing access to one or more Sources.
/// It has a parent System Function, and inherits its binding from its parent.
template<typename ParentT>
class ChildSystemFunction : public ISystemFunction
{
public:
    ChildSystemFunction() :
        _pparent( nullptr )
    {}

    /// @see ISystemFunction::BoundUnit()
    const Unit* BoundUnit() const final { return _pparent != nullptr ? _pparent->BoundUnit() : nullptr; }

    void SetParent( ParentT& parent ) { _pparent = &(parent); }
    ParentT* Parent() const { return _pparent; }

protected:
    ParentT* _pparent;
};

/// An Unbound System Function is one that figures out its Provider as it goes, for example with a greedy first-in, first-served strategy.
/// It has no Bound Unit, and no Provider Reference.
///
class UnboundSystemFunction : public ISystemFunction
{
public:
    /// @see ISystemFunction::BoundUnit()
    const Unit* BoundUnit() const final { return nullptr; }

    // Tick and Host must still be implemented by the inheritor
};

/// System Functions are provided by Units in the system.
/// A Provider of a SystemFunction is a Designed Unit - hence the use of 'Design Reference' as the Provider reference.
/// Binding a System Function to a Unit therefore requires the Node to have Binding Data.
///
using SystemFunction = GenericSystemFunction<HamJet::Types::AVX3Types::DesignReference>;

/// A Provider of a Local Function is the Local Unit - hence the use of 'Unit GUID' as the Provider Reference.
/// A Local Function may only be bound to ONE Unit: the Local one of course!
/// Local Functions are available even when a Node doesn't have Binding Data, as they are tied to the unit identity.
///
using LocalFunction = GenericSystemFunction<HamJet::Types::HJTypes::GUID28>;

}
// namespace HamJet::Models::SystemModels::AVX3
