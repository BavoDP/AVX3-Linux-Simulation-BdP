using System;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HJTypes = HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;

using HamJet.Diagnostics.System;
using HamJet.Models.SystemModels.AVX3.Diagnostics;
using HamJet.Models.Support;
using HamJet.Data.Utilities;
using System.Linq;
using System.Collections.Generic;

namespace HamJet.Models.SystemModels.AVX3
{
    public class Faults
    {
        private static readonly UInt32 CapacityInFaultFlag = sizeof(UInt64) * 8;
        private UInt64[] _faultFlags = { 0, 0 };
        private bool _isRetrieved;

        protected NodeDiagnostics _diagnostics;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<EventArgs> FaultSetEventHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public Faults()
        {
            Initialise();
        }

        public Faults( NodeDiagnostics diagnostics )
        {
            _diagnostics = diagnostics;
            Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement( "UnitMaturityFault" )]
        public NodeFault UnitMaturityFault { get; set; }

        [XmlElement( "PowerMonitorCalibrationFault" )]
        public NodeFault PowerMonitorCalibrationFault { get; set; }

        [XmlElement( "ApplicationEnvironmentFault" )]
        public NodeFault ApplicationEnvironmentFault { get; set; }

        [XmlElement( "LoadedApplicationFault" )]
        public NodeFault LoadedApplicationFault { get; set; }

        [XmlElement( "NodeRecordVersionFault" )]
        public NodeFault NodeRecordVersionFault { get; set; }

        [XmlElement( "NodeRecordContentFault" )]
        public NodeFault NodeRecordContentFault { get; set; }

        [XmlElement( "NonVolatileFileSystemFault" )]
        public NodeFault NonVolatileFileSystemFault { get; set; }

        [XmlElement( "NonVolatileStorageDeviceFault" )]
        public NodeFault NonVolatileStorageDeviceFault { get; set; }

        [XmlElement( "SystemConstraintsExceededFault" )]
        public NodeFault SystemConstraintsExceededFault { get; set; }

        [XmlElement( "InvalidHardwareTableFault" )]
        public NodeFault InvalidHardwareTableFault { get; set; }

        public bool AreSet => _faultFlags.Any( ( flags ) => flags != 0 );

        public bool IsRetrieved => _isRetrieved;

        public int Count => _faultFlags.Sum( ( flags ) => HamJet.Data.Utilities.BitArithmetic.CountSetBits( flags ) );

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        protected virtual UInt32 FaultFlagIdCount
        {
            get
            {
                return (UInt32)( sizeof( UInt64 ) * 8 * _faultFlags.Length );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void AssignPGValue( UInt64 faultFlags )
        {
            UInt32 index = 0;
            _faultFlags[index] = faultFlags;
            AssignFaultPGValue( faultFlags, index );
        }

        public void AssignPGValueExtended( UInt64 faultFlags )
        {
            UInt32 index = 1;
            _faultFlags[index] = faultFlags;
            AssignFaultPGValue( faultFlags, index );
        }

        ///////////////////////////////////////////////////////////////////////
        // Private & Protected Routines
        ///////////////////////////////////////////////////////////////////////

        /// <summary>
        /// assigns the Fault value/state.
        /// </summary>
        /// <param name="faultFlags">This are the flags. This can either be the first 0-63 XXXFaultFlagID or the extended faults 64-127</param>
        /// <param name="faultFlagIndex">provides location of faultsFlags in the _faultFlags[] </param>
        private void AssignFaultPGValue( UInt64 faultFlags, UInt32 faultFlagIndex )
        {
            // In assigning PGValue, it should select the correct range to match the correct fault in _faultFlags[]. The parameter faultFlags is
            // for that specific FaultFlags. The parameter faultFlagIndex is for this purpose.
            //  i.e if parameter faultFlags is for the extendedFaults, it should use the _faultFlags[1] (faultFlagIndex must be 1) of which the
            //  inclusive iteration is from 64 to 127.
            //

            // start of loop is based on the parameter faultFlagIndex.
            UInt32 startFaultFlagID = ( uint )( faultFlagIndex * CapacityInFaultFlag );

            // the end of the loop is either the last value of XXXXFaultFlagID or the max value of faultFlag in the given faultFlagIndex.
            //  i.e CCU CCUControlFaultFlagID::Number = 68. when the index is 0, the loop range should be from 0-63 (inclusive). If the index is
            //  1 then the range is from 64 to 68.
            UInt32 lastFaultFlagID = Math.Min( this.FaultFlagIdCount, ( CapacityInFaultFlag * ( faultFlagIndex + 1 ) ) );

            if ( startFaultFlagID >= lastFaultFlagID )
            {
                // This can happen when ExtendedNodeFault is received yet the Units max FaultFlagIdCount is less than 64.
                return;
            }

            UInt64 faultFlag = 1uL;
            for ( UInt32 faultFlagId = startFaultFlagID; faultFlagId < lastFaultFlagID; faultFlagId++ )
            {
                NodeFault fault = this.GetFaultFromId( faultFlagId );

                if ( fault != null )
                {
                    fault.AssignPGValue( ( ( faultFlags & faultFlag ) != 0 ) );

                    if ( fault.IsSet )
                    {
                        this.SignalFaultSet( fault );
                    }
                }

                faultFlag = faultFlag << 1;
            }

            _isRetrieved = true;
        }

        private void Initialise()
        {
            this.UnitMaturityFault = this.CreateUnitMaturityFault();
            this.PowerMonitorCalibrationFault = this.CreatePowerMonitorCalibrationFault();
            this.ApplicationEnvironmentFault = this.CreateApplicationEnvironmentFault();
            this.LoadedApplicationFault = this.CreateLoadedApplicationFault();
            this.NodeRecordVersionFault = this.CreateNodeRecordVersionFault();
            this.NodeRecordContentFault = this.CreateNodeRecordContentFault();
            this.NonVolatileFileSystemFault = this.CreateNonVolatileFileSystemFault();
            this.NonVolatileStorageDeviceFault = this.CreateNonVolatileStorageDeviceFault();
            this.SystemConstraintsExceededFault = this.CreateDefaultFault();
            this.InvalidHardwareTableFault = this.CreateInvalidHardwareTableFault();
        }

        protected virtual NodeFault GetFaultFromId( UInt32 faultFlag )
        {
            return null;
        }

        protected void SignalFaultSet( NodeFault fault )
        {
            if ( this.FaultSetEventHandler != null )
            {
                this.FaultSetEventHandler( fault, EventArgs.Empty );
            }
        }

        protected NodeFault CreateDefaultFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreateFault( IEnumerable<DiagnosticCode> diagnosticCodes )
        {
            if ( _diagnostics == null )
            {
                return new NodeFault();
            }
            var faultReasons = new Collection<FaultReason>( diagnosticCodes
                .Select( code => new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)code ) ) )
                .Cast<FaultReason>()
                .ToList() );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateUnitMaturityFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.UnitMaturity ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreatePowerMonitorCalibrationFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateApplicationEnvironmentFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateLoadedApplicationFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateNodeRecordVersionFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NodeRecordVersion ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateNodeRecordContentFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.NodeRecordContent ) ) );
            }

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateNonVolatileFileSystemFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateNonVolatileStorageDeviceFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.FileSystemDeviceFailureCount ) ) );
            }

            return new NodeFault( faultReasons );
        }

        private NodeFault CreateInvalidHardwareTableFault()
        {
            var faultReasons = new Collection<FaultReason>();

            return new NodeFault( faultReasons );
        }


        protected NodeFault CreatePowerInput48VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInput48V ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerInput24VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInput24V ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerInternal5VFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5V ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerInternal5VSFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VS ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerInternal5VXFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VX ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerInternal5VBaseFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VBase ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerInternal5VHandleFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VHandle ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerInternal5VSensorFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal5VSensor ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreatePowerInternal3V3Fault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.PowerInternal3V3 ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreateLeaderCommunicationFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.LeaderCommunicationState ) );

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreateCANBusFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.CrossCANTransmitErrorCount ) ) );
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.CrossCANReceiveOverrunCount ) ) );
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.CrossCANDeviceTransmitErrorCount ) ) );
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.CrossCANDeviceReceiveErrorCount ) ) );
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.CrossCANBusOffCount ) ) );
            }

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreateSDUConsole0LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreateSDUConsole1LinkFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreateSourceRedundancyFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.LostRedundancyDiagnostic ) );
            }

            return new NodeFault( faultReasons, true );
        }

        protected NodeFault CreateSourceFunctionalityFault()
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.LostFunctionalityDiagnostic ) );
            }

            return new NodeFault( faultReasons, true );
        }

        protected NodeFault CreateExpectedNodeMissingFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        protected NodeFault CreateUnexpectedUnitSeenFault()
        {
            var faultReasons = new Collection<FaultReason>();

            //faultReasons.Add( _diagnostics.Diagnostic( (UInt16)DiagnosticCode.??? ) );

            return new NodeFault( faultReasons );
        }

        public NodeFault CreateNodeFault( params DiagnosticCode[] reasons )
        {
            var faultReasons = new Collection<FaultReason>();

            if ( _diagnostics != null )
            {
                foreach ( ushort diagnosticCode in reasons )
                {
                    faultReasons.Add( new FaultReason<Diagnostic>( _diagnostics.Diagnostic( diagnosticCode ) ) );
                }
            }

            return new NodeFault( faultReasons );
        }
    }
}
