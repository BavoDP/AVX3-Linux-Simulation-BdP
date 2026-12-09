using System;

using HamJet.Types.HJTypes;

namespace HamJet.Models.SystemModels.AVX3
{
    public class UnitButtonPressedArgs : EventArgs
    {
        public UnitButtonPressedArgs( GUID28 unitGUID )
        {
            this.UnitGUID = unitGUID;
        }

        public GUID28 UnitGUID { get; set; }
    }
}
