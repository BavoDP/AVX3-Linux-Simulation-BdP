using System;
using System.Collections.Generic;
using System.ComponentModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public interface IParameterValue: INotifyPropertyChanged
    {
        string SerialisedValue { get; set; }

        bool ValueIsValid { get; }

        IEnumerable<InputChoice> InputChoices { get; }

        bool EqualsRetrievedValue( string retrievedValue );

        string Units { get; }

        bool FreeFormInputIsSupported { get; }
    }

    // A parameter value that can be represented as an integer value
    public interface IScalarParameterValue
    {
        // Try to get the base value, as represented by the given destination type.
        // Will fail if the type is incorrect: a mismatch with the Parameter type, with no implemented acceptable conversion.
        bool TryGetBaseValue( Type type, out long baseValue );

        Type Type { get; }
    }

    // A parameter that can be represented as a single Parameter Group field
    public interface ISingleFieldParameterValue
    {
        // Gets an object representing the intended parameter value with the same type
        // as specified in the parameter PG for this parameter
        object IntendedPGFieldValue();
    }
}
