using System.Collections.Generic;
using System.ComponentModel;

using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Protocols.AVX3Protocol;

namespace HamJet.Models.SystemModels.AVX3
{
    public interface IPlaceable : INotifyPropertyChanged
    {
        string PGName { get; }

        string FieldName { get; }

        PGNumber PGN { get; }

        uint FieldNum { get; }

        ParameterScope Scope { get; }

        string LayoutLocation { get; }

        ParameterInstance Instance { get; }

        bool? AutoCapture { get; }

        IEnumerable<IPlacement> Placements { get; }

        IEnumerable<(DesignReference DesignReference, uint NodeNumber)> RetrievalsRequired();

        IEnumerable<(DesignReference DesignReference, uint NodeNumber)> DeliveriesRequired();

        void ClearRetrievedPlacementValues();

        void ClearRetrieval( DesignReference designReference, uint nodeNumber );

        bool CaptureAsRequired();
    }
}
