using HamJet.Models.Support;
using HamJet.Protocols.AVX3Protocol;
using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
        public class LinearRateVesselControllerDetails: ObservableModelItem
        {
            public LinearRateVesselControllerDetails()
            {
                this.RateError = new NumericDataValue<VelocityBipolar, VelocityBipolar.Values>();
                this.RateProportionalTerm = new NumericDataValue<SignalBipolarShortish, SignalBipolarShortish.Values>();
                this.RateIntegralTerm = new NumericDataValue<SignalBipolarShortish, SignalBipolarShortish.Values>();
            }

            public void AssignPGValues( AdvancedControlsLinearRateVesselControllerDetails pg )
            {
                this.RateError.AssignRetrievedValue( pg.RateError );
                this.RateProportionalTerm.AssignRetrievedValue( pg.RateProportionalTerm );
                this.RateIntegralTerm.AssignRetrievedValue( pg.RateIntegralTerm );
            
                this.SignalPropertyChanged( nameof( RateError ) );
                this.SignalPropertyChanged( nameof( RateProportionalTerm ) );
                this.SignalPropertyChanged( nameof( RateIntegralTerm ) );
            }
        
            public NumericDataValue<VelocityBipolar, VelocityBipolar.Values> RateError { get; private set; }

            public NumericDataValue<SignalBipolarShortish, SignalBipolarShortish.Values> RateProportionalTerm { get; private set; }

            public NumericDataValue<SignalBipolarShortish, SignalBipolarShortish.Values> RateIntegralTerm { get; private set; }
        }

}
