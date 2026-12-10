using System;

using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class BackupAvailabilityLampViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public BackupAvailabilityLampViewModel( string name,
                                                PWMLEDViewModel backupOnOffAvailableA,
                                                PWMLEDViewModel backupOnOffAvailableB,
                                                PWMLEDViewModel incrementRPMAvailableA,
                                                PWMLEDViewModel incrementRPMAvailableB,
                                                PWMLEDViewModel decrementRPMAvailableA,
                                                PWMLEDViewModel decrementRPMAvailableB,
                                                PWMLEDViewModel incrementSteeringAvailableA,
                                                PWMLEDViewModel incrementSteeringAvailableB,
                                                PWMLEDViewModel decrementSteeringAvailableA,
                                                PWMLEDViewModel decrementSteeringAvailableB,
                                                PWMLEDViewModel incrementReverseAvailableA,
                                                PWMLEDViewModel incrementReverseAvailableB,
                                                PWMLEDViewModel decrementReverseAvailableA,
                                                PWMLEDViewModel decrementReverseAvailableB,
                                                PWMLEDViewModel changeGearboxStateAvailableA,
                                                PWMLEDViewModel changeGearboxStateAvailableB )
        {
            this.Name = name;

            this.BackupOnOffAvailableA = backupOnOffAvailableA;
            this.BackupOnOffAvailableB = backupOnOffAvailableB;
            this.IncrementRPMAvailableA = incrementRPMAvailableA;
            this.IncrementRPMAvailableB = incrementRPMAvailableB;
            this.DecrementRPMAvailableA = decrementRPMAvailableA;
            this.DecrementRPMAvailableB = decrementRPMAvailableB;
            this.IncrementSteeringAvailableA = incrementSteeringAvailableA;
            this.IncrementSteeringAvailableB = incrementSteeringAvailableB;
            this.DecrementSteeringAvailableA = decrementSteeringAvailableA;
            this.DecrementSteeringAvailableB = decrementSteeringAvailableB;
            this.IncrementReverseAvailableA = incrementReverseAvailableA;
            this.IncrementReverseAvailableB = incrementReverseAvailableB;
            this.DecrementReverseAvailableA = decrementReverseAvailableA;
            this.DecrementReverseAvailableB = decrementReverseAvailableB;
            this.ChangeGearboxStateAvailableA = changeGearboxStateAvailableA;
            this.ChangeGearboxStateAvailableB = changeGearboxStateAvailableB;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public String Name { get; private set; }

        public PWMLEDViewModel BackupOnOffAvailableA { get; private set; }
        public PWMLEDViewModel BackupOnOffAvailableB { get; private set; }
        public PWMLEDViewModel IncrementRPMAvailableA { get; private set; }
        public PWMLEDViewModel IncrementRPMAvailableB { get; private set; }
        public PWMLEDViewModel DecrementRPMAvailableA { get; private set; }
        public PWMLEDViewModel DecrementRPMAvailableB { get; private set; }
        public PWMLEDViewModel IncrementSteeringAvailableA { get; private set; }
        public PWMLEDViewModel IncrementSteeringAvailableB { get; private set; }
        public PWMLEDViewModel DecrementSteeringAvailableA { get; private set; }
        public PWMLEDViewModel DecrementSteeringAvailableB { get; private set; }
        public PWMLEDViewModel IncrementReverseAvailableA { get; private set; }
        public PWMLEDViewModel IncrementReverseAvailableB { get; private set; }
        public PWMLEDViewModel DecrementReverseAvailableA { get; private set; }
        public PWMLEDViewModel DecrementReverseAvailableB { get; private set; }
        public PWMLEDViewModel ChangeGearboxStateAvailableA { get; private set; }
        public PWMLEDViewModel ChangeGearboxStateAvailableB { get; private set; }
    }
}
