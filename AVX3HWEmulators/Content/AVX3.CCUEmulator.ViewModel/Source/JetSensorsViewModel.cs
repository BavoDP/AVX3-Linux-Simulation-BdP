using System;
using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.CCUEmulator.ViewModel
{
    public class JetSensorsViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Private data
        ///////////////////////////////////////////////////////////////////////

        private const uint _Min = 0;
        private const uint _Max = ADC.FSD;

        private AnalogueInputViewModel _filtA;
        private AnalogueInputViewModel _powerA;
        private AnalogueInputViewModel _filtB;
        private AnalogueInputViewModel _powerB;
        private AnalogueInputViewModel _filtC;
        private AnalogueInputViewModel _powerC;
        private AnalogueInputViewModel _filtD;
        private AnalogueInputViewModel _powerD;
        private AnalogueInputViewModel _pt100A;
        private AnalogueInputViewModel _pt100B;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public JetSensorsViewModel( string name,
                                    ADCChannel filtAChannelA, ADCChannel filtAChannelB, UInt16? filtAInitial,
                                    ADCChannel powerAChannelA, ADCChannel powerAChannelB, UInt16? powerAInitial,
                                    ADCChannel filtBChannelA, ADCChannel filtBChannelB, UInt16? filtBInitial,
                                    ADCChannel powerBChannelA, ADCChannel powerBChannelB, UInt16? powerBInitial,
                                    ADCChannel filtCChannelA, ADCChannel filtCChannelB, UInt16? filtCInitial,
                                    ADCChannel powerCChannelA, ADCChannel powerCChannelB, UInt16? powerCInitial,
                                    ADCChannel filtDChannelA, ADCChannel filtDChannelB, UInt16? filtDInitial,
                                    ADCChannel powerDChannelA, ADCChannel powerDChannelB, UInt16? powerDInitial,
                                    ADCChannel pt100AChannelA, ADCChannel pt100AChannelB, UInt16? pt100AInitial,
                                    ADCChannel pt100BChannelA, ADCChannel pt100BChannelB, UInt16? pt100BInitial)
            : base( name )
        {
            _filtA = new AnalogueInputViewModel( "FILT__A", filtAInitial ?? filtAChannelA.DefaultValue, _Min, _Max, filtAChannelA, filtAChannelB );
            _powerA = new AnalogueInputViewModel( "PWR__MON__A", powerAInitial ?? powerAChannelA.DefaultValue, _Min, _Max, powerAChannelA, powerAChannelB );
            _filtB = new AnalogueInputViewModel( "FILT__B", filtBInitial ?? filtBChannelA.DefaultValue, _Min, _Max, filtBChannelA, filtBChannelB );
            _powerB = new AnalogueInputViewModel( "PWR__MON__B", powerBInitial ?? powerBChannelA.DefaultValue, _Min, _Max, powerBChannelA, powerBChannelB );
            _filtC = new AnalogueInputViewModel( "FILT__C", filtCInitial ?? filtCChannelA.DefaultValue, _Min, _Max, filtCChannelA, filtCChannelB );
            _powerC = new AnalogueInputViewModel( "PWR__MON__C", powerCInitial ?? powerCChannelA.DefaultValue, _Min, _Max, powerCChannelA, powerCChannelB );
            _filtD = new AnalogueInputViewModel( "FILT__D", filtDInitial ?? filtDChannelA.DefaultValue, _Min, _Max, filtDChannelA, filtDChannelB );
            _powerD = new AnalogueInputViewModel( "PWR__MON__D", powerDInitial ?? powerDChannelA.DefaultValue, _Min, _Max, powerDChannelA, powerDChannelB );
            _pt100A = new AnalogueInputViewModel( "PT100__A", pt100AInitial ?? pt100AChannelA.DefaultValue, _Min, _Max, pt100AChannelA, pt100AChannelB );
            _pt100B = new AnalogueInputViewModel( "PT100__B", pt100BInitial ?? pt100BChannelA.DefaultValue, _Min, _Max, pt100BChannelA, pt100BChannelB );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public AnalogueInputViewModel FILT_A => _filtA;
        public AnalogueInputViewModel PWR_A => _powerA;
        public AnalogueInputViewModel FILT_B => _filtB;
        public AnalogueInputViewModel PWR_B => _powerB;
        public AnalogueInputViewModel FILT_C => _filtC;
        public AnalogueInputViewModel PWR_C => _powerC;
        public AnalogueInputViewModel FILT_D => _filtD;
        public AnalogueInputViewModel PWR_D => _powerD;
        public AnalogueInputViewModel PT100_A => _pt100A;
        public AnalogueInputViewModel PT100_B => _pt100B;
    }
}
