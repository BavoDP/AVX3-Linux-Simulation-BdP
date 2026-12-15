
namespace HamJet.Models.Support.Vessels
{
    // Enum to describe possible makes of Engine that
    // may be used on vessels using our Jets and Control Systems.
    // The list is taken from the Applications Questionnaire PDF form.
    // PENDING: Could possibly move this to HJTypes in the future
    public enum EngineMake
    {
        Invalid = 0,
        Caterpillar = 1,
        Cummins = 2,
        FPTIveco = 3,
        MAN = 4,
        MarineDiesel = 5,
        Mercruiser = 6,
        MTU = 7,
        Scania = 8,
        Steyr = 9,
        Volvo = 10,
        VWMarine = 11,
        Yanmar = 12,
        Other = 100
    }
}