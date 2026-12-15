

namespace HamJet.Models.SystemModels.AVX3
{
    public enum SetterCategory
    {
        None,
        // All the different Classes of Sensor setters
        SteeringPosition,
        ReversePosition,
        ShaftSpeed,
        HydraulicOilTemperature,
        BearingOilTemperature,
        HydraulicOilLevel,
        BearingOilLevel,
        HydraulicOilPressure,
        BearingOilPressure,
        // ...all of the others
        Gearbox,
        Engine,
        Autopilot,
        Jet,
        VRUOrientation
    }
}
