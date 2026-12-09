using System;
using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.HWEmulation.Model;
using AVX3.HWEmulators.ViewModel;

namespace AVX3.HWEmulators.UnitTest
{
    [TestClass]
    public class TestSharedRotationalAxisViewModel
    {
        SharedRotationalAxisViewModel _axis;
        ADCChannel _adcA;
        ADCChannel _adcB;

        [TestInitialize]
        public void TestAxisViewModelInitialize()
        {
            _adcA = new ADCChannel();
            _adcB = new ADCChannel();

            _adcA.DefaultValue = 0;
            _adcB.DefaultValue = 0;

            _axis = new SharedRotationalAxisViewModel( "TestInput", 150, 0, _adcA, _adcB );
        }

        [TestMethod]
        public void TestAxisDisplayName()
        {
            Assert.AreEqual("TestInput",_axis.DisplayName);
        }

        [TestMethod]
        public void TestPositionValue()
        {
            Assert.AreEqual( ( _axis.SensorA.MaximumVoltage / 2.0 ), _axis.SensorA.Voltage );
            Assert.AreEqual( ( _axis.SensorA.MaximumVoltage / 2.0 ), _axis.SensorB.Voltage );

            _axis.Position = 50;
            Assert.AreEqual( (UInt32)46153, _adcA.Value );
            Assert.AreEqual( (UInt32)46153, _adcB.Value );

            _axis.Position = 102;
            Assert.AreEqual( (UInt32)60074, _adcA.Value );
            Assert.AreEqual( (UInt32)60074, _adcB.Value );

            _axis.Position = -102;
            Assert.AreEqual( (UInt32)5461, _adcA.Value );
            Assert.AreEqual( (UInt32)5461, _adcB.Value );

            _axis.Position = 0;
            Assert.AreEqual( (UInt32)32768, _adcA.Value );
            Assert.AreEqual( (UInt32)32768, _adcB.Value );

            _axis.Position = -110;
            Assert.AreEqual( (UInt32)3320, _adcA.Value );
            Assert.AreEqual( (UInt32)3320, _adcB.Value );

            _axis.Position = 110;
            Assert.AreEqual( (UInt32)62215, _adcA.Value );
            Assert.AreEqual( (UInt32)62215, _adcB.Value );
        }

        [TestMethod]
        public void TestChangeSensorVoltageValues()
        {
            double adcFSD = ADC.FSD;
            _axis.SensorA.Voltage = 0.0;
            _axis.SensorB.Voltage = 0.0;

            // Third argument to assert specifies tolerated error
            Assert.AreEqual(0, _adcA.Value / adcFSD * 3.3, 0.00001);
            Assert.AreEqual(0, _adcB.Value / adcFSD * 3.3, 0.00001);

            _axis.SensorA.Voltage = 1.1;
            _axis.SensorB.Voltage = 1.1;

            Assert.AreEqual(1.1, _adcA.Value / adcFSD * 3.3, 0.00001);
            Assert.AreEqual(1.1, _adcB.Value / adcFSD * 3.3, 0.00001);

            _axis.SensorA.Voltage = 3.3;
            _axis.SensorB.Voltage = 3.3;

            Assert.AreEqual(3.3, _adcA.Value / adcFSD * 3.3, 0.00001);
            Assert.AreEqual(3.3, _adcB.Value / adcFSD * 3.3, 0.00001);
        }
    }
}
