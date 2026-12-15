using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

namespace HamJet.Models.SystemModels.AVX3
{
    // eXternal Control Interface Unit
    //
    public class XCIU : Unit
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public XCIU()
        {
            this.GearboxInputs = new Collection<PropulsionLineInput>();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlIgnore()]
        public ExternalControlInterface ExternalControlInterface { get; private set; }

        [XmlIgnore()]
        public OperatorHMI OperatorHMI { get; private set; }

        [XmlIgnore()]
        public Collection<PropulsionLineInput> GearboxInputs { get; private set; }

        // XCIUs used for Transfluid Interface ('External Hybrid') provide a Standard Control Set as the interface
        // to the Transfluid system
        [XmlIgnore()]
        public StandardControlSet StandardControlSet { get; private set; }
        [XmlIgnore()]
        public TargetedControlSet TargetedControlSet { get; private set; }
        [XmlIgnore()]
        public ThreeAxisControlSet ThreeAxisControlSet { get; private set; }
        [XmlIgnore()]
        public NavigationControlSet NavigationControlSet { get; private set; }

        [XmlIgnore()]
        public AdvancedControlModeInputs AdvancedControlModeInputs { get; private set; }

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public override void LinkSystemFunction( SystemFunction systemFunction )
        {
            if ( systemFunction is ExternalControlInterface )
            {
                this.ExternalControlInterface = systemFunction as ExternalControlInterface;
            }
            else if ( systemFunction is OperatorHMI )
            {
                this.OperatorHMI = systemFunction as OperatorHMI;
            }
            else if ( systemFunction is PropulsionLineInput gearboxIO )
            {
                if ( gearboxIO.Type == FunctionType.Input )
                {
                    this.GearboxInputs.Add( gearboxIO );
                }
                else
                {
                    // Unknown!!!
                }
            }
            else if ( systemFunction is Helm helm )
            {
                if ( this.StandardControlSet == null )
                {
                    this.StandardControlSet = new StandardControlSet();
                }
                this.StandardControlSet.Helm = helm;
            }
            else if ( systemFunction is TargetedInput targetedInput )
            {
                if ( this.StandardControlSet == null )
                {
                    this.StandardControlSet = new StandardControlSet();
                }
                switch ( targetedInput.Surface.Value )
                {
                    case Types.HJTypes.ControlSurface.Throttle:
                        this.StandardControlSet.ThrottleInputs.Add( targetedInput );
                        break;
                    case Types.HJTypes.ControlSurface.Reverse:
                        this.StandardControlSet.ReverseInputs.Add( targetedInput );
                        break;
                    default:
                        break;
                }
            }
            else if ( systemFunction is ThreeAxisControlSet threeAxisControlSet )
            {
                this.ThreeAxisControlSet = threeAxisControlSet;
            }
            else if ( systemFunction is TargetedControlSet targetedControlSet )
            {
                this.TargetedControlSet = targetedControlSet;
            }
            else if ( systemFunction is NavigationControlSet navigationControlSet )
            {
                this.NavigationControlSet = navigationControlSet;
            }
            else if ( systemFunction is AdvancedControlModeInputs advancedControlModeInputs )
            {
                this.AdvancedControlModeInputs = advancedControlModeInputs;
            }
            else
            {
                // Not used in XCIU
            }

            base.LinkSystemFunction( systemFunction );
        }
    }
}
