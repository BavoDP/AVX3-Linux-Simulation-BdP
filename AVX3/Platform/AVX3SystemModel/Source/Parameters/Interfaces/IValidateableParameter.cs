using System.Collections.Generic;
using System.ComponentModel;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public interface IValidatableParameter : INotifyPropertyChanged
    {
        string PGName { get; }

        string FieldName { get; }

        string SerialisedIntendedValue { get; set; }

        string LayoutLocation { get; }

        string ValidationMethod { get; }

        ParameterInstance Instance { get; }

        List<ParameterValidation> ParameterValidations { get; }

        List<EnableCondition> EnableConditions { get; }

        bool IsValid { get; set; }

        bool IsDisabled { get; set; }

        bool IntendedValueIsValid { get; }
    }
}
