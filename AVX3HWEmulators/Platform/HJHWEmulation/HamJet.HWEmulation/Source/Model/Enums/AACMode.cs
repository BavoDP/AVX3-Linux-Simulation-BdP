
namespace HamJet.HWEmulation.Model
{
    public enum AACMode
    {
        Output4to20mA = 0x0000,
        Output0to20mA = 0x0001,
        Output0to24mA = 0x0002,
        // Not supporting current overrange nor internal current sense resistor
        Output0to5V = 0x0005,
        Output0to10V = 0x0006,
        OutputPlusMinus5V = 0x0007,
        OutputPlusMinus10V = 0x0008,
        Output0to6V = 0x0009,
        Output0to12V = 0x000A,
        OutputPlusMinus6V = 0x000B,
        OutputPlusMinus12V = 0x000C,
        OutputPlusMinus2V5 = 0x000D,
        Output0to40V = 0x000E,
        Output0to44V = 0x000F,

        Unconfigured = 0xFFFF
    }
}
