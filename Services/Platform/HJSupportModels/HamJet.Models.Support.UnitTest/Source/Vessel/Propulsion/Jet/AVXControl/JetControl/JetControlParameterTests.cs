using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.Models.Support.Vessels;
using HamJet.Models.Support.Vessels.AVXControl;
using HamJet.Types.HJTypes;

namespace HamJet.Models.Support.UnitTest;

[TestClass()]
public class JetControlParameterTests
{
    [TestMethod()]
    public void DefaultedParameterUpdatesCoverTrueAndFalseBranches()
    {
        var currentDefaults = new JetAxisCurrentControlParameters();
        currentDefaults.Kp = new NumericDataValue<ValidatedUInt16, ValidatedUInt16.Values>();
        currentDefaults.Ki = new NumericDataValue<ValidatedUInt16, ValidatedUInt16.Values>();
        currentDefaults.PWMFrequency = new NumericDataValue<Frequency, Frequency.Values>();
        currentDefaults.DitherFrequency = new NumericDataValue<Frequency, Frequency.Values>();
        currentDefaults.DitherAmplitude = new NumericDataValue<Current, Current.Values>();
        currentDefaults.UpdateDefaultedParameters();

        var currentValues = new JetAxisCurrentControlParameters();
        currentValues.Kp.Value = 1;
        currentValues.Ki.Value = 1;
        currentValues.PWMFrequency.Value = 1;
        currentValues.DitherFrequency.Value = 1;
        currentValues.DitherAmplitude.Value = 1;
        currentValues.UpdateDefaultedParameters();

        var positionDefaults = new JetAxisPositionControlParameters();
        positionDefaults.Kp = new NumericDataValue<Gain, Gain.Values>();
        positionDefaults.Kd = new NumericDataValue<Gain, Gain.Values>();
        positionDefaults.N = new NumericDataValue<ValidatedUInt8, ValidatedUInt8.Values>();
        positionDefaults.IMax = new NumericDataValue<Current, Current.Values>();
        positionDefaults.IThreshold = new NumericDataValue<Current, Current.Values>();
        positionDefaults.ErrorThreshold = new NumericDataValue<PercentageLowShort, PercentageLowShort.Values>();
        positionDefaults.UpdateDefaultedParameters();

        var positionValues = new JetAxisPositionControlParameters();
        positionValues.Kp.Value = 1;
        positionValues.Kd.Value = 1;
        positionValues.N.Value = 1;
        positionValues.IMax.Value = 1;
        positionValues.IThreshold.Value = 1;
        positionValues.ErrorThreshold.Value = 1;
        positionValues.UpdateDefaultedParameters();

        var jetControl = new JetControlParameters();
        jetControl.UpdateDefaultedParameters();

        var reverseDefaults = new ReverseCalibrationPoint();
        reverseDefaults.OutputSignal = new NumericDataValue<PercentageBipolar, PercentageBipolar.Values>();
        reverseDefaults.Position = new NumericDataValue<LengthLow, LengthLow.Values>();
        reverseDefaults.UpdateDefaultedValues();

        var reverseValues = new ReverseCalibrationPoint();
        reverseValues.OutputSignal.Value = 1;
        reverseValues.Position.Value = 1;
        reverseValues.UpdateDefaultedValues();
    }
}
