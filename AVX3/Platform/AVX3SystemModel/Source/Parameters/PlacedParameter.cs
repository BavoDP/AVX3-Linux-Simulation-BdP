using HamJet.Types.AVX3Types;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public struct PlacedParameterKeyType
    {
        public DesignReference DesignReference;
        public uint NodeNumber;
    }

    public class PlacedParameter : ObservableModelItem, IPlacement
    {
        private string _retrievedValue = null;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PlacedParameter( PlacedParameterKeyType key, string unitLabel ) :
            this( key.DesignReference, key.NodeNumber, unitLabel )
        {
        }

        public PlacedParameter( DesignReference designReference, uint nodeNumber, string unitLabel )
        {
            this.DesignReference = designReference;
            this.NodeNumber = nodeNumber;
            this.UnitLabel = unitLabel;
            this.Key = CreateKey( this.DesignReference, this.NodeNumber );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////


        public DesignReference DesignReference { get; }

        public uint NodeNumber { get; }

        public string RetrievedValue
        {
            get => _retrievedValue;
            set
            {
                _retrievedValue = value;
                this.SignalPropertyChanged();
            }
        }

        public string UnitLabel { get; }

        public PlacedParameterKeyType Key { get; }

        ///////////////////////////////////////////////////////////////////////
        // Public routines
        ///////////////////////////////////////////////////////////////////////
        public static PlacedParameterKeyType CreateKey( DesignReference designReference, uint nodeNumber )
        {
            return new PlacedParameterKeyType()
            {
                DesignReference = designReference,
                NodeNumber = nodeNumber
            };
        }

        public void ClearRetrievedValue()
        {
            this.RetrievedValue = null;
        }
    }
}
