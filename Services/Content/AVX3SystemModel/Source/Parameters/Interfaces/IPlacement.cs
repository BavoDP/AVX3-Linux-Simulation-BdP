using System.ComponentModel;

using HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3
{
    public interface IPlacement : INotifyPropertyChanged
    {
        DesignReference DesignReference { get; }

        uint NodeNumber { get; }

        string UnitLabel { get; }

        string RetrievedValue { get; }

        void ClearRetrievedValue();
    }
}
