using System;
using System.ComponentModel;
using System.Collections.Generic;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public interface IParameter : INotifyPropertyChanged
    {
        string SerialisedIntendedValue { get; set; }

        string PGName { get; }

        string FieldName { get; }

        string Identifier { get; }

        // PENDING: suggested renames:
        // Pete (from review 4911): ParameterMaturity->ValueMaturity
        // Rob: ParameterMaturity->Maturity
        ParameterMaturity Maturity { get; set; }

        string LayoutLocation { get; }

        ParameterInstance Instance { get; }

        PropulsionLineLocation? Location { get; }

        bool IsLinkable { get; }

        bool IsLocked { get; set; }

        string LockedReason { get; set; }

        bool IsHidden { get; }

        bool Ignore { get; }

        bool IsDisabled { get; set; }

        List<EnableCondition> EnableConditions { get; }
    }

    public interface IEditableParameter : IParameter
    {
        event EventHandler EditCompletedHandler;

        IParameterValue IntendedValue { get; }

        void SignalEditCompleted();
    }
}
