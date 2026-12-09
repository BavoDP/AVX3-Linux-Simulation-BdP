using HamJet.MVVM.ViewModel;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.HWEmulators.ViewModel
{
    public class JetSensorInterfaceViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Private data
        ///////////////////////////////////////////////////////////////////////

        private const uint _Min = 0;
        private const uint _Max = ADC.FSD;

        private AnalogueInputViewModel _jhpu_lvl;
        private AnalogueInputViewModel _jhpu_temp;
        private AnalogueInputViewModel _mon_flex_12v;
        private AnalogueInputViewModel _mon_sns_5v;
        private AnalogueInputViewModel _brng_lvl;
        private AnalogueInputViewModel _flex_res;
        private AnalogueInputViewModel _flex_4to20ma;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public JetSensorInterfaceViewModel( string name,
                                            ADCChannel jhpu_lvlChannelA, ADCChannel jhpu_lvlChannelB, int jhpu_lvlInitial,
                                            ADCChannel jhpu_tempChannelA, ADCChannel jhpu_tempChannelB, int jhpu_tempInitial,
                                            ADCChannel mon_flex_12vChannelA, ADCChannel mon_flex_12vChannelB, int mon_flex_12vInitial,
                                            ADCChannel mon_sns_5vChannelA, ADCChannel mon_sns_5vChannelB, int mon_sns_5vInitial,
                                            ADCChannel brng_lvlChannelA, ADCChannel brng_lvlChannelB, int brng_lvlInitial,
                                            ADCChannel flex_resChannelA, ADCChannel flex_resChannelB, int flex_resInitial,
                                            ADCChannel flex_4to20maChannelA, ADCChannel flex_4to20maChannelB, int flex_4to20maInitial )
            : base( name )
        {
            _jhpu_lvl = new AnalogueInputViewModel( jhpu_lvlChannelA.Name, ( jhpu_lvlInitial >= 0 ) ? (uint)jhpu_lvlInitial : jhpu_lvlChannelA.DefaultValue,
                                                    _Min, _Max, jhpu_lvlChannelA, jhpu_lvlChannelB );
            _jhpu_temp = new AnalogueInputViewModel( jhpu_tempChannelA.Name, ( jhpu_tempInitial >= 0 ) ? (uint)jhpu_tempInitial : jhpu_tempChannelA.DefaultValue,
                                                    _Min, _Max, jhpu_tempChannelA, jhpu_tempChannelB );
            _mon_flex_12v = new AnalogueInputViewModel( mon_flex_12vChannelA.Name, ( mon_flex_12vInitial >= 0 ) ? (uint)mon_flex_12vInitial : mon_flex_12vChannelA.DefaultValue,
                                                    _Min, _Max, mon_flex_12vChannelA, mon_flex_12vChannelB );
            _mon_sns_5v = new AnalogueInputViewModel( mon_sns_5vChannelA.Name, ( mon_sns_5vInitial >= 0 ) ? (uint)mon_sns_5vInitial : mon_sns_5vChannelA.DefaultValue,
                                                    _Min, _Max, mon_sns_5vChannelA, mon_sns_5vChannelB );
            _brng_lvl = new AnalogueInputViewModel( brng_lvlChannelA.Name, ( brng_lvlInitial >= 0 ) ? (uint)brng_lvlInitial : brng_lvlChannelA.DefaultValue,
                                                    _Min, _Max, brng_lvlChannelA, brng_lvlChannelB );
            _flex_res = new AnalogueInputViewModel( flex_resChannelA.Name, ( flex_resInitial >= 0 ) ? (uint)flex_resInitial : flex_resChannelA.DefaultValue,
                                                    _Min, _Max, flex_resChannelA, flex_resChannelB );
            _flex_4to20ma = new AnalogueInputViewModel( flex_4to20maChannelA.Name, ( flex_4to20maInitial >= 0 ) ? (uint)flex_4to20maInitial : flex_4to20maChannelA.DefaultValue,
                                                    _Min, _Max, flex_4to20maChannelA, flex_4to20maChannelB );
        }


        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////

        // Previously OilLevel
        public AnalogueInputViewModel JHPU_LVL => _jhpu_lvl;

        // Previously OilTemperature
        public AnalogueInputViewModel JHPU_TEMP => _jhpu_temp;

        // Previously OilPressure
        public AnalogueInputViewModel MON_FLEX_12V => _mon_flex_12v;

        public AnalogueInputViewModel MON_SNS_5V => _mon_sns_5v;

        public AnalogueInputViewModel BRNG_LVL => _brng_lvl;

        public AnalogueInputViewModel FLEX_RES => _flex_res;

        public AnalogueInputViewModel FLEX_4TO20MA => _flex_4to20ma;
    }
}
