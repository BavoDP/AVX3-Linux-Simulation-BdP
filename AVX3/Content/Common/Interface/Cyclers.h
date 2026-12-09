#pragma once

#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "ElectricalSystemSubCode.h"

namespace HamJet::Models::SystemModels::AVX3
{
    class PropulsionLine;
    class ElectricalSystem;
    class ElectricalSystemInterface;
}

namespace AVX3
{
    struct ErrorData;
    struct ErrorSubCode;

    /// A ControlStationCycler can be used inside an ErrorMap to automatically cycle an Error check through Control Stations.
    /// It returns ErrorData appropriately based on whether there is more to cycle through, as well as correctly subcoded.
    /// Usage:
    ///   static ControlStationCycler cycler( false );
    ///   return cycler.CreateErrorData( faultCache.IsPresent( faults, cycler.ControlStationIndex() ) );
    /// or:
    /// static ControlStationCycler cycler( true );
    /// const GlobalControlStationIndex index = cycler.ControlStationIndex();
    /// if ( index == GlobalControlStationIndexNone )
    /// {
    ///    return cycler.CreateErrorData( faultCache.IsPresent( controlStationIndependentFaults ) );
    /// }
    /// else
    /// {
    ///    return cycler.CreateErrorData( faultCache.IsPresent( controlStationDependentFaults, index ) );
    /// }
    // PENDING - Change this to work like the Electrical System Cyclers so its use can be shared between
    //           Error  and Notification controllers
    class ControlStationCycler
    {
    public:
        explicit ControlStationCycler( bool errorMayBeControlStationIndependent );

        /// Returns GlobalControlStationIndexNone on the first call when errorMayBeControlStationIndependent is
        /// set to true on construction. Otherwise it cycles through the present Control Stations.
        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex ControlStationIndex() const;

        ErrorData CreateErrorData( bool isPresent );

    private:
        const bool _ErrorMayBeControlStationIndependent;
        HamJet::Models::SystemModels::AVX3::GlobalControlStationIndex _globalControlStationIndex;
    };

    /// A PropulsionLineCycler can be used inside an ErrorMap to automatically cycle an Error check through PropulsionLines.
    /// It returns ErrorData appropriately based on whether there is more to cycle through, as well as correctly subcoded.
    /// Usage:
    /// static PropulsionLineCycler cycler;
    /// return cycler.CreateErrorData( faultCache.SomeCondition( cycler.Location() ) );
    ///
    // PENDING - Change this to work like the Electrical System Cyclers so its use can be shared between
    //           Error  and Notification controllers
    class PropulsionLineCycler
    {
    public:
        PropulsionLineCycler();

        HamJet::Types::HJTypes::PropulsionLineLocation Location() const;

        ErrorData CreateErrorData( bool isPresent );

    private:
        uint32_t _propulsionLineIndex;
    };

    /// A DPICycler can be used inside an ErrorMap to automatically cycle an Error check through DP Interfaces for a Propulsion-Line.
    /// It returns ErrorData appropriately based on whether there is more to cycle through, as well as correctly sub-coded.
    /// Usage:
    /// static DPICycler cycler;
    /// return cycler.CreateErrorData( someCondition( cycler.DPPriority() ) );
    ///
    class DPICycler
    {
    public:
        explicit DPICycler( HamJet::Types::HJTypes::PropulsionLineLocation location );

        HamJet::Types::HJTypes::DirectPropulsionControlPriority DPPriority() const;

        ErrorData CreateErrorData( bool isPresent );

    private:
        const HamJet::Models::SystemModels::AVX3::PropulsionLine* _ppropulsionLine;
        HamJet::Types::HJTypes::DirectPropulsionControlPriority _priority;
    };

    /// An ElectricPropulsionLineCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through Propulsion-Lines.
    ///
    /// The Location, PropulsionLine, ErrorSubCode and NotificationSubCode return values
    /// relevant to the current Propulsion.Line.
    ///
    /// Next() advances to the next Propulsion-Line, or back to the start, and tells you if there
    /// are more Propulsion-Lines to check
    ///
    class ElectricPropulsionLineCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricPropulsionLine;
        static constexpr auto MaximumCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines;
        static constexpr auto MaximumCountPerInterface = MaximumCount;

        ElectricPropulsionLineCycler();

        /// Accessor for the location of the current Electric Propulsion.Line
        /// If the vessel doesn't have any Electric Propulsion-Lines, will return
        /// PropulsionLineLocation::Unknown
        ///
        HamJet::Types::HJTypes::PropulsionLineLocation Location() const;
        const HamJet::Models::SystemModels::AVX3::PropulsionLine* PropulsionLine() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Electric Propulsion-Line
        /// If the vessel doesn't have any Electric Propulsion-Lines, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        // Actually Scope only, with the Propulsion-Line Location represented as an Electrical System Scope
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Electric Propulsion-Line.
        /// This is an Electrical System based SubCode, matching the Component.
        /// If the vessel doesn't have any Electric Propulsion-Lines, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Accessor for the NotificationSubCode of the current Electric Propulsion-Line.
        /// This is a special function that returns a Propulsion-Line Location based SubCode.
        /// The standard NotificationSubCode() function is appropriate for most usage.
        ///
        /// This is intended for scenarios where a Notification Sub Code needs to be Propulsion-Line Location based,
        /// but the NotificationData still wants to use this cycler to skip non-Electric Propulsion-Lines.
        /// This is equivalent to manually creating the SubCode from Location(), but easier to keep track of.
        ///
        /// If the vessel doesn't have any Electric Propulsion-Lines, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key PropulsionLineLocationBasedNotificationSubCode() const;

        /// Advance to the next Electric Propulsion-Line, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Electric Propulsion.Line to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    protected:
        bool IsElectric( uint32_t index );

        void First();

        uint32_t _propulsionLineIndex;
    };

    /// A PropulsionInverterCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through Propulsion Inverters
    ///
    /// Next() advances to the next Propulsion Inverter, or back to the start, and tells you if there
    /// are more Propulsion-Lines to check
    ///
    class PropulsionInverterCycler : public ElectricPropulsionLineCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::PropulsionInverter;
        static constexpr auto MaximumCount = ElectricPropulsionLineCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumInvertersPerPropulsionLine;
        static constexpr auto MaximumCountPerInterface = ElectricPropulsionLineCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumInvertersPerPropulsionLine;

        PropulsionInverterCycler();

        /// Accessor for the Instance of the current Propulsion Inverter
        /// If the vessel doesn't have any Electric Propulsion Lines, will return
        /// Instance::None
        ///
        HamJet::Types::HJTypes::InstanceLonger Instance() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Propulsion Inverter
        /// If the vessel doesn't have any Electric Propulsion Lines, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Propulsion Inverter
        /// If the vessel doesn't have any Electric Propulsion Lines, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Propulsion Inverter, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Propulsion Inverter to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        HamJet::Types::HJTypes::InstanceLonger _inverterIndex;
    };

    /// An ElectricalSystemInterfaceCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through Electrical System Interfaces
    ///
    /// Next() advances to the next interface, or back to the start, and tells you if there
    /// are more interfaces to check
    ///
    class ElectricalSystemInterfaceCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricalSystemInterface;
        static constexpr auto MaximumCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemInterfaces;
        static constexpr auto MaximumCountPerInterface = 1;

        ElectricalSystemInterfaceCycler();

        /// Accessor for the position of the current Electrical System Interface
        /// If the vessel doesn't have an Electrical System Interface, will return
        /// ElectricalSystemScope::Unknown
        ///
        HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier Identifier() const;

        /// Accessor for the current Electrical System Interface
        /// If the vessel doesn't have an Electrical System Interface, will return
        /// nullptr
        ///
        const HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface* ElectricalSystemInterface() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Electrical System Interface
        /// If the vessel doesn't have any Electrical System Interfacse, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Electrical System Interface
        /// If the vessel doesn't have any Electrical System Interfaces, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Electrical System Interface, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Electrical System to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _interfaceIndex;
    };

    // The Electrical System cyclers below cycle over the aspects of the vessel's Electrical System,
    // but NOT over Electrical System Interfaces. An Electrical System may be
    // interfaced by multiple Electrical System Interfaces, but these cyclers only loop
    // over each Electrical System once. This is what is required when reporting errors
    // associated with the external system.
    //
    // Some classes of error *do* need to be reported for each Electrical System Interface
    // (i.e. those that relate to problems with the interface itself;
    // for those cases, use the ElectricalSystemInterfaceCycler above.

    /// An ElectricalSystemCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through Electrical Systems
    ///
    /// Next() advances to the next system, or back to the start, and tells you if there
    /// are more systems to check
    ///
    class ElectricalSystemCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricalSystem;
        static constexpr auto MaximumCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystems;
        static constexpr auto MaximumCountPerInterface = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface;

        ElectricalSystemCycler();

        /// Accessor for the scope of the current Electrical System
        /// If the vessel doesn't have an Electrical System, will return
        /// ElectricalSystemScope::Unknown
        ///
        HamJet::Types::HJTypes::ElectricalSystemScope Scope() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Electrical System
        /// If the vessel doesn't have an Electrical System, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Electrical System
        /// If the vessel doesn't have an Electrical System, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Electrical System, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Electrical System to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _scopeIndex;
    };

    /// An ElectricalControlSystemCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through Electrical Control Systems
    ///
    /// Next() advances to the next ECS, or back to the start, and tells you if there
    /// are more ECSes to check
    ///
    class ElectricalControlSystemCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::ElectricalControlSystem;
        static constexpr auto MaximumCount = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalControlSystems;
        static constexpr auto MaximumCountPerInterface = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumElectricalControlSystemsPerElectricalSystemInterface;

        ElectricalControlSystemCycler();

        /// Accessor for the scope of the current Electrical Control System
        /// If the vessel doesn't have an Electrical System, will return
        /// ElectricalSystemScope::Unknown
        ///
        HamJet::Types::HJTypes::ElectricalSystemScope Scope() const;

        /// Accessor for the Instance of the current Electrical Control System
        /// If the vessel doesn't have an Electrical Control System, will return
        /// Instance::None
        ///
        HamJet::Types::HJTypes::InstanceLonger Instance() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Electrical Control System
        /// If the vessel doesn't have an Electrical Control System, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Electrical Control System
        /// If the vessel doesn't have an Electrical System, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Electrical Control System, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Electrical Control System to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        void First();
        uint8_t _scopeIndex;
        uint_fast8_t _instance;
    };

    /// A BatteryStringGroupCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through Battery String Groups
    ///
    /// Next() advances to the next group, or back to the start, and tells you if there
    /// are more groups to check
    ///
    class BatteryStringGroupCycler : public ElectricalSystemCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryStringGroup;
        static constexpr auto MaximumCount = ElectricalSystemCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBatteryStringGroupsPerElectricalSystem;
        static constexpr auto MaximumCountPerInterface = ElectricalSystemCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBatteryStringGroupsPerElectricalSystem;

        BatteryStringGroupCycler();

        /// Accessor for the Instance of the current String Group
        /// If the vessel doesn't have an Energy Storage System, will return
        /// Instance::None
        ///
        HamJet::Types::HJTypes::InstanceLonger StringGroup() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Battery String
        /// If the vessel doesn't have an Energy Storage System, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Battery String
        /// If the vessel doesn't have an Energy Storage System, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Battery String, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Battery String to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _stringGroupIndex;
    };

    /// A BatteryStackCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through Battery Stacks
    ///
    /// Next() advances to the next Stack, or back to the start, and tells you if there
    /// are more Stacks to check
    ///
    class BatteryStackCycler : public ElectricalSystemCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryStack;
        static constexpr auto MaximumCount = ElectricalSystemCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBatteryStacksPerElectricalSystem;
        static constexpr auto MaximumCountPerInterface = ElectricalSystemCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBatteryStacksPerElectricalSystem;

        BatteryStackCycler();

        /// Accessor for the Instance of the current Battery Stack
        /// If the vessel doesn't have an Energy Storage System, will return
        /// Instance::None
        ///
        HamJet::Types::HJTypes::InstanceLonger Stack() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Battery Stack
        /// If the vessel doesn't have an Energy Storage System, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Battery Stack
        /// If the vessel doesn't have an Energy Storage System, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Battery Stack, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Battery Stack to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _stackIndex;
    };

    /// A BatteryStringCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through Battery Strings
    ///
    /// Next() advances to the next string, or back to the start, and tells you if there
    /// are more strings to check
    ///
    /// NOTE: This does not inherit from BatteryStringGroupCycler, even though Battery Strings do belong to Battery String Groups.
    /// The String Instance is per Electrical System Scope, not per Battery String Group.
    /// This is an implementation choice: encoding the Battery String as Scope, System (String Group) and Subsystem (String) is
    /// conceptually also a valid implementation, and one that lines up better with Genset/Genset Inverters, Hotel/Hotel Inverters, etc.
    /// However, that alternative approach constrains the number of Battery String Groups per Electrical System to an unrealistically small number,
    /// and limits the number of Strings per Group. With a flat Instance scheme as here, we can support a larger range of configurations,
    /// from 127 String Groups with 1 String each, to 1 String with 127 Strings, and anywhere between.
    /// The trade-off is that the consumer of this SubCode needs to know the number of strings in each Battery String Group,
    /// if they need to map a String Instance to a String Group Instance, and maintainers need to take care to not accidentally confuse
    /// the two related yet distinct Instances (hence this comment).
    ///
    class BatteryStringCycler : public ElectricalSystemCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::BatteryString;
        static constexpr auto MaximumCount = ElectricalSystemCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBatteryStringsPerElectricalSystem;
        static constexpr auto MaximumCountPerInterface = ElectricalSystemCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumBatteryStringsPerElectricalSystem;

        BatteryStringCycler();

        /// Accessor for the Instance of the current String
        /// Note that the instance is relative to the string's Scope, not to the string group
        /// (e.g. if there are 12 strings on Port arranged in to 6 groups, Instance will be 0-12 not 0-1)
        /// If the vessel doesn't have an Energy Storage System, or report on string-level information,
        /// will return Instance::None
        //
        HamJet::Types::HJTypes::InstanceLonger String() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Battery String
        /// If the vessel doesn't have an Energy Storage System, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Battery String
        /// If the vessel doesn't have an Energy Storage System, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Battery String, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Battery String to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _stringIndex;
    };

    /// A GensetCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through the Gensets in each Electrical System.
    ///
    /// Next() advances to the next Genset, or back to the start, and tells you if there
    /// are more Gensets to check
    ///
    class GensetCycler : public ElectricalSystemCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::Genset;
        static constexpr auto MaximumCount = ElectricalSystemCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumGensetsPerElectricalSystem;
        static constexpr auto MaximumCountPerInterface = ElectricalSystemCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumGensetsPerElectricalSystem;

        GensetCycler();

        /// Accessor for the System Instance of the current Genset
        /// If the Electrical System doesn't have a Genset, will return
        /// Instance::None
        ///
        HamJet::Types::HJTypes::SystemInstance Genset() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Genset
        /// If the Electrical System doesn't have a Genset, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Genset
        /// If the Electrical System doesn't have a Genset, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Genset, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Genset to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _gensetIndex = 0;
    };

    /// A GensetInverterCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through the Inverters in a Genset
    ///
    /// Next() advances to the next group, or back to the start, and tells you if there
    /// are more groups to check
    ///
    class GensetInverterCycler : public GensetCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::GensetInverter;
        static constexpr auto MaximumCount = GensetCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumInvertersPerGenset;
        static constexpr auto MaximumCountPerInterface = GensetCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumInvertersPerGenset;

        GensetInverterCycler();

        /// Accessor for the Instance of the current Genset Inverter
        /// If the Electrical System doesn't have a Genset, will return
        /// Instance::None
        ///
        HamJet::Types::HJTypes::SubSystemInstance Inverter() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Genset Inverter
        /// If the Electrical System doesn't have a Genset, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Genset Inverter
        /// If the Electrical System doesn't have a Genset, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Genset Inverter, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Genset Inverter to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _inverterIndex;
    };

    /// A HouseLoadCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through the House Load in each Electrical System.
    ///
    /// Next() advances to the next House Load, or back to the start, and tells you if there
    /// are more House Load to check
    ///
    class HouseLoadCycler : public ElectricalSystemCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::ACHouseLoad;
        static constexpr auto MaximumCount = ElectricalSystemCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumHouseLoadsPerElectricalSystem;
        static constexpr auto MaximumCountPerInterface = ElectricalSystemCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumHouseLoadsPerElectricalSystem;

        HouseLoadCycler();

        /// Accessor for the System Instance of the current House Load
        /// If the Electrical System doesn't have a House Load, will return
        /// Instance::None
        ///
        HamJet::Types::HJTypes::SystemInstance HouseLoad() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current House Load
        /// If the Electrical System doesn't have a House Load, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current House Load
        /// If the Electrical System doesn't have a House Load, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next House Load, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another House Load to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _houseLoadIndex = 0;
    };

    /// A HouseLoadInverterCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through the Inverters in a House Load
    ///
    /// Next() advances to the next group, or back to the start, and tells you if there
    /// are more groups to check
    ///
    class HouseLoadInverterCycler : public HouseLoadCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::ACHouseLoadInverter;
        static constexpr auto MaximumCount = HouseLoadCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumInvertersPerHouseLoad;
        static constexpr auto MaximumCountPerInterface = HouseLoadCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumInvertersPerHouseLoad;

        HouseLoadInverterCycler();

        /// Accessor for the Instance of the current House Load Inverter
        /// If the Electrical System doesn't have a House Load, will return
        /// Instance::None
        ///
        HamJet::Types::HJTypes::SubSystemInstance Inverter() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current House Load Inverter
        /// If the Electrical System doesn't have a House Load, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current House Load Inverter
        /// If the Electrical System doesn't have a House Load, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next House Load Inverter, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another House Load Inverter to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _inverterIndex;
    };

    class ShoreChargingSystemCycler : public ElectricalSystemCycler
    {
    public:
        /// There is no actual implementation logic associated with a Shore Charging System Cycler,
        /// Shore Charging Systems are always 1:1 with Electrical Systems.
        /// We still need this here to map the Scope to the Component, for Errors that are based off the Shore Charging System as a whole.
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::ShoreChargingSystem;
        static constexpr auto MaximumCount = ElectricalSystemCycler::MaximumCount;
        static constexpr auto MaximumCountPerInterface = ElectricalSystemCycler::MaximumCountPerInterface;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );
    };

    /// A ShoreChargingInletCycler can be used where some check (e.g. Errors, Notifications)
    /// needs to be cycled through the Shore Charging Inlet(s) in each Electrical System.
    ///
    /// Next() advances to the next Inlet, or back to the start, and tells you if there
    /// are more Inlets to check.
    ///
    class ShoreChargingInletCycler : public ShoreChargingSystemCycler
    {
    public:
        static constexpr auto Component = HamJet::Types::HJTypes::ElectricalSystemComponent::ShoreChargingInlet;
        static constexpr auto MaximumCount = ShoreChargingSystemCycler::MaximumCount *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem;
        static constexpr auto MaximumCountPerInterface = ShoreChargingSystemCycler::MaximumCountPerInterface *
            HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem;

        ShoreChargingInletCycler();

        /// Accessor for the Instance of the current Shore Charging Inlet
        /// If the Electrical System doesn't have any Shore Charging Inlets, will return
        /// InstanceLonger::None
        ///
        HamJet::Types::HJTypes::InstanceLonger Inlet() const;

        /// Accessor for the ElectricalSystemErrorSubCode of the current Shore Charging Inlet
        /// If the Electrical System doesn't have any Shore Charging Inlets, will return
        /// ElectricalSystemErrorSubCode::InvalidValue
        ///
        ElectricalSystemSubCode ErrorSubCode() const;
        static constexpr auto SubCodeVariant = ElectricalSystemSubCode::VariantFromComponent( Component );

        /// Accessor for the NotificationSubCode of the current Shore Charging Inlet
        /// If the Electrical System doesn't have any Shore Charging Inlets, will return
        /// an invalid NotificationSubCode::Key
        ///
        HamJet::Models::SystemModels::AVX3::NotificationSubCode::Key NotificationSubCode() const;

        /// Advance to the next Shore Charging Inlet, or back to the first if there aren't any more.
        ///
        /// @return 'moreToDo', i.e. true if there is another Shore Charging Inlet to cycle through,
        ///         false if we've cycled through them all and are back to the first
        ///
        bool Next();

    private:
        uint8_t _inletIndex = 0;
    };

}
