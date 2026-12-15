using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public class TargetedControlSet : RemoteControlSet
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public TargetedControlSet()
        {
            // These are ALWAYS External
            this.Form = new EnumDataValue<ControlSetForm>( ControlSetForm.External );
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void UpdateTargetedControlSetReferenceKey( Unit designedUnit, int templateReferenceNumber )
        {
            if ( designedUnit != null )
            {
                string referenceKey = Reference.FormatKey( designedUnit.GetType(), templateReferenceNumber );

                if ( this.ProviderReference.Key == referenceKey )
                {
                    this.ProviderReference = new UnitReference( designedUnit );
                }
            }
        }
    }
}
