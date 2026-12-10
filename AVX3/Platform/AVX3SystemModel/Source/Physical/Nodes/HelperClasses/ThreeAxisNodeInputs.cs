using System.Xml.Serialization;
using HamJet.Types.HJTypes;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Models.Support;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ThreeAxisNodeInputs : ObservableModelItem
    {
        // See ParameterDefinitions2.xml for the source of this default ( at least correct at time of writing )
        public const double DefaultThreeAxisDeadbandPercent = 10.0;

        public ThreeAxisNodeInputs()
        {
            // Sources
            this.TakeControlButton = new EnumDataValue<ButtonState>();
            this.VirtualAnchorButton = new EnumDataValue<ButtonState>();
            this.StationKeepingButton = new EnumDataValue<ButtonState>();
            this.SurgePosition = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.SwayPosition = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
            this.YawPosition = new NumericDataValue<SignalBipolar, SignalBipolar.Values>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Sources
        [XmlIgnore()]
        public EnumDataValue<ButtonState> TakeControlButton { get; set; }

        [XmlIgnore()]
        public EnumDataValue<ButtonState> VirtualAnchorButton { get; set; }

        [XmlIgnore()]
        public EnumDataValue<ButtonState> StationKeepingButton { get; set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> SurgePosition { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> SwayPosition { get; private set; }

        [XmlIgnore()]
        public NumericDataValue<SignalBipolar, SignalBipolar.Values> YawPosition { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public static bool AreCentred( ThreeAxisNodeInputs aInputs, ThreeAxisNodeInputs bInputs, double threeAxisDeadbandPercent )
        {
            bool bCentred = bInputs.AreCentred( threeAxisDeadbandPercent );

            if ( aInputs.AreCentred( threeAxisDeadbandPercent ) )
            {

                // Both nodes are in-range and centred
                return ( bCentred ||
                         !bInputs.AreInRange() );
            }

            if ( !aInputs.AreInRange() )
            {
                // A is out of range but B may be centred
                return bCentred;
            }

            return false;
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////

        private bool AreCentred( double threeAxisDeadbandPercent )
        {
            return ( NumberHelpers.IsWithinTolerance( this.SurgePosition.Value, 0, threeAxisDeadbandPercent ) &&
                     NumberHelpers.IsWithinTolerance( this.SwayPosition.Value, 0, threeAxisDeadbandPercent ) &&
                     NumberHelpers.IsWithinTolerance( this.YawPosition.Value, 0, threeAxisDeadbandPercent ) );
        }

        private bool AreInRange() => ( this.SurgePosition.IsInRange && this.SwayPosition.IsInRange && this.YawPosition.IsInRange );

        public void ProcessControlInput( ControlInput controlInput )
        {
            if ( this.TakeControlButton.Value != controlInput.TakeControl )
            {
                this.TakeControlButton.AssignRetrievedValue( controlInput.TakeControl );

                this.SignalPropertyChanged( nameof( this.TakeControlButton ) );
            }

            this.SurgePosition.AssignRetrievedValue( controlInput.Position[0] );
            this.SwayPosition.AssignRetrievedValue( controlInput.Position[1] );
            this.YawPosition.AssignRetrievedValue( controlInput.Position[2] );

            base.SignalPropertyChanged( nameof( this.SurgePosition ) );
            base.SignalPropertyChanged( nameof( this.SwayPosition ) );
            base.SignalPropertyChanged( nameof( this.YawPosition ) );
        }
    }
}
