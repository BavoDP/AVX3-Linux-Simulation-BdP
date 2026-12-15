using System.Collections.Generic;
using System.ComponentModel;

namespace HamJet.Models.SystemModels.AVX3
{
    public interface IRetrievalState : INotifyPropertyChanged
    {
        ParameterState ParameterState { get; }

        IEnumerable<IPlacement> Placements { get; }
    }
}
