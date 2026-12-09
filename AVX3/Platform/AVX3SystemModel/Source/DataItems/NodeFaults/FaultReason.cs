using System;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class FaultReason
    {
    }

    public class FaultReason<T> : FaultReason 
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public FaultReason()
        {
        }

        public FaultReason(T reason)
        {
            Reason = reason;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement("Reason")]
        public T Reason { get; set; }
        
    }
}
