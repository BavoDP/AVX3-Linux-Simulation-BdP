using System;
using System.Windows.Input;
using Microsoft.VisualStudio.TestTools.UnitTesting;
using HamJet.MVVM.ViewModel;
using System.Windows.Documents;
using System.Collections;
using System.Collections.Generic;

namespace HamJet.MVVM.UnitTest
{
    [TestClass]
    public class TestMakeAutoID
    {
        [TestMethod]
        public void TestSingleStringInput()
        {
            List<string> inputs = new List<string>() { "", "test", "1test", "test1", "11111", "_/test\n.)(    ][h{e}/ll/o|" };

            List<string> expectedOutputs = new List<string>() { "", "Test", "1test", "Test1", "11111", "Test.Hello" };

            for ( int i = 0; i < inputs.Count; i++ )
            {
                string expected = expectedOutputs[i];
                string actual = BaseViewModel.MakeAutoID( inputs[i] );
                Assert.AreEqual( expected, actual );
            }
        }

        [TestMethod]
        public void TestMultipleStringInput()
        {
            List<string[]> inputSets = new List<string[]>();
            inputSets.Add( new string[] { "PortOut", "Converter", "Faults1" } );
            inputSets.Add( new string[] { "port out", "converter (vessel.0)", "" } );
            inputSets.Add( new string[] { "", "stbd out", "converter| \n{vessel.1}" } );
            inputSets.Add( new string[] { "port out", "Conv(ert)er", "hotel load", "ESS.1", "faults1" } );

            List<string> expectedOutputs = new List<string>()
            {
                "PortOut.Converter.Faults1",
                "PortOut.ConverterVessel.0",
                "StbdOut.ConverterVessel.1",
                "PortOut.Converter.HotelLoad.ESS.1.Faults1"
            };

            for ( int i = 0; i < inputSets.Count; i++ )
            {
                string expected = expectedOutputs[i];
                string actual = BaseViewModel.MakeAutoID( inputSets[i] );
                Assert.AreEqual( expected, actual );
            }


        }
    }
}
