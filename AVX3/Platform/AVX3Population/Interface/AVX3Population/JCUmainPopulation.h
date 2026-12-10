/// Class providing access to population data for the JCUmain device.
/// The data is read from the JCUmainEnvironmentHardwareTable
///
/// @file   JCUmainPopulation.h
/// @date   01/12/2016
///

#ifndef __JCUMAINPOPULATION__
#define __JCUMAINPOPULATION__

// Includes
#include <stdint.h>

#include "AVX3MemoryStructures/JCUmainEnvironmentHardwareTable.h"

#include "HamRTime/Patterns/SmartType.h"
#include "HamRTime/ErrorNo.h"

#include "HJTypes/Types.h"


// Types

namespace HamJet {
namespace Characteristics {
namespace Population
{
    class JCUmainPopulation
    {
    public:

        static void Init();

        /// Accessors to the population data. If accessed before Init() default values are returned.

        /// MON48V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRHigh;
        /// MON48V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON48VRLow;
        /// MON5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRHigh;
        /// MON5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON5VRLow;
        /// MON13V6 High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON13V6RHigh;
        /// MON13V6 Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON13V6RLow;
        /// MON12V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON12VRHigh;
        /// MON12V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MON12VRLow;

        /// MONPOS5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONPOS5VRHigh;
        /// MONPOS5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONPOS5VRLow;
        /// STR High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> STRRHigh;
        /// STR Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> STRRLow;
        /// REV High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> REVRHigh;
        /// REV Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> REVRLow;

        /// MONSNS5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSNS5VRHigh;
        /// MONSNS5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONSNS5VRLow;
        /// MONJHPU5V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONJHPU5VRHigh;
        /// MONJHPU5V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONJHPU5VRLow;
        /// MONFLEX12V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONFLEX12VRHigh;
        /// MONFLEX12V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONFLEX12VRLow;
        /// MONRPM12V High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONRPM12VRHigh;
        /// MONRPM12V Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> MONRPM12VRLow;

        /// FLEX4TO20MA Sense resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceVeryLow::BaseT, HamJet::Types::HJTypes::ResistanceVeryLow::Error> FLEX4TO20MARSense;
        /// FLEX4TO20MA Op-Amp Gain value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> FLEX4TO20MAGain;

        /// JHPUTEMP High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JHPUTEMPRHigh;
        /// JHPUTEMP Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JHPUTEMPRLow;
        /// JHPUTEMP Op-Amp Gain value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> JHPUTEMPGain;
        /// JHPULVL High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JHPULVLRHigh;
        /// JHPULVL Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> JHPULVLRLow;
        /// JHPULVL Op-Amp Gain value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> JHPULVLGain;

        /// BRNGLVL High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> BRNGLVLRHigh;
        /// BRNGLVL Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Error> BRNGLVLRLow;
        /// BRNGLVL Op-Amp Gain value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::Gain::BaseT, HamJet::Types::HJTypes::Gain::Error> BRNGLVLGain;

        /// SNSSTRPORT Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> SNSSTRPORTRShunt;
        /// SNSSTRSTBD Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> SNSSTRSTBDRShunt;
        /// SNSREVUP Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> SNSREVUPRShunt;
        /// SNSREVDN Shunt resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceSuperLow::BaseT, HamJet::Types::HJTypes::ResistanceSuperLow::Error> SNSREVDNRShunt;

        // IMPORTANT: Default values are targeted to 1st production units shipped without extended tables
        /// FLEX4TO20MA High resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, 0> FLEX4TO20MARHigh;
        /// FLEX4TO20MA Low resistor value
        static HamJet::RTE::Patterns::SmartType<HamJet::Types::HJTypes::ResistanceHigh::BaseT, HamJet::Types::HJTypes::ResistanceHigh::Maximum> FLEX4TO20MARLow;

        // Status - is the population data OK?
        static ErrorNo Status;

    private:

        // Private constructor as this is a static class
        JCUmainPopulation() = delete;

        static void UpdateFrom1v0();
        static void UpdateExtendedFrom1v1();

        static void LockInterface();

        // Pointer to the underlying data structure
        static const HamJet::Structures::AVX3MemoryStructures::JCUmainEnvironmentHardwareTable* _pjcumainEnvironmentHardwareTable;
        
    }; // class JCUmainPopulation

} // namespace Population
} // namespace Characteristics
} // namespace HamJet

#endif // __JCUMAINPOPULATION__
