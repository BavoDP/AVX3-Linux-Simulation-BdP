using System;
using HamJet.Data.Utilities;
using Microsoft.VisualStudio.TestTools.UnitTesting;

namespace HamJet.Data.Utilities.UnitTest;

// These tests use the environment culture and assume a decimal point separator.
[TestClass]
public sealed class TestNumericParsing
{
    // Base number formats, signs, whitespace, and leading/trailing labels or units.
    [TestMethod]
    [TestCategory("BaseNumericParsing")]
    [DataRow("0", 0.0)]
    [DataRow("123", 123.0)]
    [DataRow("00123", 123.0)]
    [DataRow("+12", 12.0)]
    [DataRow("-12", -12.0)]
    [DataRow("12.5", 12.5)]
    [DataRow(".5", 0.5)]
    [DataRow("12.", 12.0)]
    [DataRow("-.5", -0.5)]
    [DataRow("+.5", 0.5)]
    [DataRow(" 12.5 ", 12.5)]
    [DataRow("\t12.5\r\n", 12.5)]
    [DataRow("12.5 Nm", 12.5)]
    [DataRow("12.5Nm", 12.5)]
    [DataRow("Voltage: 12.5", 12.5)]
    [DataRow("Voltage: -12.5 V", -12.5)]
    [DataRow("position .5 rev", 0.5)]
    [DataRow("temperature -12.5 °C", -12.5)]
    [DataRow("50 %", 50.0)]
    [DataRow("$12.50", 12.5)]
    [DataRow("(12.5)", 12.5)]
    public void BaseAcceptedInputsRetainTheirValues(string input, double expected)
    {
        AssertParsesAs(input, expected);
    }

    // Inputs without a numeric match return false and leave the output as NaN.
    [TestMethod]
    [TestCategory("BaseNumericParsing")]
    [DataRow(null)]
    [DataRow("")]
    [DataRow(" \t\r\n")]
    [DataRow("Voltage")]
    [DataRow("SignalNotAvailable")]
    [DataRow("NaN")]
    [DataRow("Infinity")]
    [DataRow("-Infinity")]
    [DataRow(".")]
    [DataRow("+")]
    [DataRow("-")]
    public void BaseRejectedInputsReturnFalseAndNaN(string input)
    {
        Assert.IsFalse(input.ToDoubleIgnoringAlphas(out double value));
        Assert.IsTrue(double.IsNaN(value));
    }

    // Keep the exponent within the first numeric match, including when labels or units surround it.
    [TestMethod]
    [TestCategory("ScientificNotationRegression")]
    [DataRow("1E3", 1000.0)]
    [DataRow("1e3", 1000.0)]
    [DataRow("1E+3", 1000.0)]
    [DataRow("1e-3", 0.001)]
    [DataRow("-2E3", -2000.0)]
    [DataRow("-2E+3", -2000.0)]
    [DataRow("+2e-3", 0.002)]
    [DataRow("1E0", 1.0)]
    [DataRow("1.25E2", 125.0)]
    [DataRow(".5E2", 50.0)]
    [DataRow(" 1E3 ", 1000.0)]
    [DataRow("1E3 V", 1000.0)]
    [DataRow("1e-3rev", 0.001)]
    [DataRow("Voltage: 1E3", 1000.0)]
    [DataRow("Voltage: -2E+3 V", -2000.0)]
    [DataRow("position 1.5562991206909968E-05 rev", 1.5562991206909968E-05)]
    [DataRow("1.5562991206909968E-05", 1.5562991206909968E-05)]
    [DataRow("1.5562991206909968E-05 rev", 1.5562991206909968E-05)]
    public void ScientificNotationPreservesTheExponent(string input, double expected)
    {
        AssertParsesAs(input, expected);
    }

    // This helper extracts the first numeric fragment; it does not validate a whole input.
    [TestMethod]
    [TestCategory("NumericExtractionContract")]
    [DataRow("1abc2", 1.0)]
    [DataRow("12 V, limit 24 V", 12.0)]
    [DataRow("1.2.3", 1.2)]
    public void SeparateNumericFragmentsAreNotJoined(string input, double expected)
    {
        AssertParsesAs(input, expected);
    }

    private static void AssertParsesAs(string input, double expected)
    {
        Assert.IsTrue(input.ToDoubleIgnoringAlphas(out double value), $"Could not parse '{input}'.");
        Assert.AreEqual(expected, value, Math.Abs(expected) * 1e-12,
            $"Parsed '{input}' as the wrong number.");
    }
}
