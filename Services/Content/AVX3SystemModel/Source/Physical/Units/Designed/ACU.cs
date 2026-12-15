using HamJet.Models.Support;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // Advanced Control Unit
    //
    public class ACU : Unit
    {
        private BooleanDataValue _rtcmIsFittedModelItem;
        private Cable _rtcmCable;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ACU()
        {
            this.GPSAntennaCable = new GPSAntennaCable();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "GPSAntennaCable" )]
        public Cable GPSAntennaCable { get; set; }

        [XmlIgnore]
        // This is persisted as a parameter. Note that this should only be used in ProjectDesigner
        // (In FieldSupport you must access the parameter in the system options)
        public bool RTCMIsFitted => ( _rtcmIsFittedModelItem?.Value == true );

        [XmlElement( "RTCMCable" )]
        public Cable RTCMCable
        {
            get
            {
                if ( _rtcmIsFittedModelItem?.Value == true )
                {
                    _rtcmCable ??= new RTCMCable();
                }
                else
                {
                    _rtcmCable = null;
                }
                return _rtcmCable;
            }
            set
            {
                // Used by deserialisation to add the cable, and its properties
                _rtcmCable = value;
            }
        }

        [XmlIgnore()]
        public AdvancedController AdvancedController { get; private set; }

        [XmlIgnore()]
        public GPSInterface GPSInterface { get; private set; }

        [XmlIgnore()]
        public AdvancedAHReference AdvancedAHReference { get; private set; }

        // Time Source Order - this is used in the Node Record, and is assigned in enumeration sequence once everything
        // has been added to the Designed System's buses.
        // SDUs on the Ring Bus are favoured over the Cross-Buses. Maximum value is expected to be limited by System
        // Design limitations and is not checked here.
        [XmlIgnore()]
        public uint TimeSourceOrder { get; set; }


        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is AdvancedController )
            {
                this.AdvancedController = systemFunction as AdvancedController;
            }
            else if ( systemFunction is GPSInterface )
            {
                this.GPSInterface = systemFunction as GPSInterface;
            }
            else if ( systemFunction is AdvancedAHReference )
            {
                this.AdvancedAHReference = systemFunction as AdvancedAHReference;
            }

            base.LinkSystemFunction( systemFunction );
        }

        public void LinkRTCMIsFittedParameter( BooleanDataValue rtcmIsFitted )
        {
            // In FieldSupport, rtcmIsFitted may be null
            _rtcmIsFittedModelItem = rtcmIsFitted;
        }
    }
}
