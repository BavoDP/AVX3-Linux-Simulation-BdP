namespace HamJet.Models.Support
{
    // PENDING: In future this enum could be defined in a Static Data file so that
    // it can be updated without a code change. For now, the values are hardcoded and
    // need to align with the ControlSystems table in ProjectLog.

    // The values specified in the comments are the values from ProjectLog
    public enum ControlSystemType
    {
        // None (Boost) = 5
        Mechanical,
        // None (3rd Party) = 10
        ThirdParty,
        // HFRC = 3, CMU = 4, ERS = 6, HYRC = 7, HSRX = 8, HSRC = 9
        Legacy,
        // MECS = 1
        MECS,
        // BlueArrow = 2, BlueArrow JETAnchor = 12
        BlueArrow,
        // AVX = 11, AVX JETAnchor = 13, AVXexpress = 14
        AVX
    }
}

