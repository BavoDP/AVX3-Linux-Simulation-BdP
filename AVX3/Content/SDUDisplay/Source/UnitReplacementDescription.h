/// A helper class for generating strings for the Unit Replacement submenus
///

#pragma once

#include "stdint.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/String.h"


namespace AVX3
{
    class UnitReplacementDescription
    {
    public:
        UnitReplacementDescription();

        /// It is intended to only take this description by reference and then copy the value out.
        /// Deleting the copy constructor will save us from accidentally copying
        /// all the data in the buffer twice.
        ///
        UnitReplacementDescription( const UnitReplacementDescription& other ) = delete;

        void SetToDefault();

        void ConfigureForMissingUnit( HamJet::Types::AVX3Types::UnitType unitType,
                                      HamJet::Types::AVX3Types::UnitFunction unitFunction,
                                      HamJet::Types::HJTypes::GUID28 unitGUID,
                                      HamJet::Types::AVX3Types::SystemContext systemContext,
                                      HamJet::Types::AVX3Types::NetworkContext networkContext );

        void ConfigureForUnexpectedUnit( HamJet::Types::AVX3Types::UnitType unitType,
                                         HamJet::Types::HJTypes::GUID28 unitGUID,
                                         HamJet::Types::AVX3Types::NetworkContext networkContext );

        void ConfigureForMovedUnit( HamJet::Types::AVX3Types::UnitType unitType,
                                    HamJet::Types::AVX3Types::UnitFunction unitFunction,
                                    HamJet::Types::HJTypes::GUID28 unitGUID,
                                    HamJet::Types::AVX3Types::SystemContext fromSystemContext,
                                    HamJet::Types::AVX3Types::NetworkContext fromNetworkContext,
                                    HamJet::Types::AVX3Types::NetworkContext toNetworkContext );

        void ConfigureForReplacedUnit( HamJet::Types::AVX3Types::UnitType unitType,
                                       HamJet::Types::AVX3Types::UnitFunction unitFunction,
                                       HamJet::Types::HJTypes::GUID28 boundUnitGUID,
                                       HamJet::Types::HJTypes::GUID28 replacementUnitGUID,
                                       HamJet::Types::AVX3Types::SystemContext boundSystemContext,
                                       HamJet::Types::AVX3Types::NetworkContext boundNetworkContext );

        void ConfigureForSwappedUnits( HamJet::Types::AVX3Types::UnitType unitType,
                                       HamJet::Types::AVX3Types::UnitFunction unitFunction,
                                       HamJet::Types::HJTypes::GUID28 boundUnitGUID,
                                       HamJet::Types::HJTypes::GUID28 replacementUnitGUID,
                                       HamJet::Types::AVX3Types::SystemContext boundSystemContext,
                                       HamJet::Types::AVX3Types::SystemContext swappedSystemContext,
                                       HamJet::Types::AVX3Types::NetworkContext boundNetworkContext,
                                       HamJet::Types::AVX3Types::NetworkContext swappedNetworkContext );

        void ConfigureForAddedOrRemovedUnit( HamJet::Types::HJTypes::GUID28 unitGUID );

        const char* Value() const { return _buffer; }

    private:

        static const char* FriendlyControlStationString( HamJet::Types::AVX3Types::SystemContext systemContext );

        static const char* FriendlyEngineeringStationString( HamJet::Types::AVX3Types::SystemContext systemContext );

        static const char* FriendlyPropulsionLineString( HamJet::Types::AVX3Types::SystemContext systemContext );

        static const char* FriendlyPropulsionLineString( HamJet::Types::AVX3Types::NetworkContext networkContext );

        static const char* ShortPropulsionLineString( HamJet::Types::AVX3Types::NetworkContext networkContext );

        static const char* FriendlyUnitFunctionPrefix( HamJet::Types::AVX3Types::UnitType unitType,
                                                      HamJet::Types::AVX3Types::UnitFunction unitFunction );

        // 8 chars for Control Station, 8 for Propulsion-Line Location, 2 for Short Propulsion-Line Location.
        // The most context a unit can have is Control Station System Context + Location Network Context.
        // This can only happen with BIUs, so even though it only has 3 chars it's still the most.
        // The most verbose operation would be a swap of BIUs,
        // except for replacement of "this" SDU, which adds 4 chars to a usual replacement.
        // Actual Unit Serial No. = 1YYDDDPPPNNN (as printed on the Label)
        // Which maps to GUID as  = 0YYDDDNNN
        // These are to be displayed as "1...NNN" or "1..." + {GUID % 1000}
        static constexpr uint32_t _MaximumStringLength = HamJet::Data::Utilities::String::MaximumLength(
                                                            // Missing Units
                                                            "Fore Dck Port Out BIU [1...789]",
                                                            "This Fore Dck SDU [1...789]",
                                                            "Fore Dck T-DLU [1...789]",
                                                            "Port Out JCU [1...789]",
                                                            "VCU [1...789]",
                                                            // Unexpected Units
                                                            "Port Out JCU [1...789]",
                                                            "This SDU [1...789]",
                                                            "HWU [1...789]"
                                                            // Moved Units
                                                            "Fore Dck Port Out BIU->Stbd Out",
                                                            "This Fore Dck Main SDU [1...789]",
                                                            "Fore Dck T-DLU [1...789]",
                                                            "Port Out JCU->Stbd Out",
                                                            "VCU [1...789]",
                                                            // Replaced Units
                                                            "BIU:Fore Dck PO<-[1...789]",
                                                            "This SDU<-[1...789]",
                                                            "T-DLU:Fore Dck<-[1...789]",
                                                            "JCU:Port Out<-[1...789]",
                                                            "VCU<-[1...789]",
                                                            // Swapped Units
                                                            "BIU:Fore Dck PO<->Prt Deck SO",
                                                            "T-DLU:Fore Dck<->Prt Deck",
                                                            "JCU:Port Out<->Stbd Out",
                                                            "VCU<->VCU",
                                                            // Added or Removed Units
                                                            "[11234...789]" );
        static constexpr auto& _DefaultString = "Searching...";
        // +1 for null terminator
        static constexpr uint32_t _BufferSize = _MaximumStringLength + 1;
        char _buffer[_BufferSize];
    };
}