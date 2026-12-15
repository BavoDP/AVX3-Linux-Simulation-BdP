using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Xml.Serialization;

using HamJet.Types.AVX3Types;
using HamJet.Diagnostics.System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class ESIUControlInterfaceFaults : Faults
    {
        private Dictionary<ESIUControlInterfaceFaultFlagID, NodeFault> _faults = [];

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ESIUControlInterfaceFaults()
            : base()
        {
            _node = new ESIUControlInterfaceNode();
            _diagnostics = _node.Diagnostics;
            this.Initialise();
        }

        public ESIUControlInterfaceFaults( ESIUControlInterfaceNode node )
            : base( node.Diagnostics )
        {
            _node = node;
            this.Initialise();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        [XmlElement]
        public NodeFault PowerInternal5VFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.PowerInternal5V );
            set => _faults[ESIUControlInterfaceFaultFlagID.PowerInternal5V] = value;
        }

        [XmlElement]
        public NodeFault PowerInternal3V3Fault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.PowerInternal3V3 );
            set => _faults[ESIUControlInterfaceFaultFlagID.PowerInternal3V3] = value;
        }

        [XmlElement]
        public NodeFault LeaderCommunicationFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.LeaderCommunication );
            set => _faults[ESIUControlInterfaceFaultFlagID.LeaderCommunication] = value;
        }

        [XmlElement]
        public NodeFault ControlInterfacePeerFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ControlInterfacePeer );
            set => _faults[ESIUControlInterfaceFaultFlagID.ControlInterfacePeer] = value;
        }

        [XmlElement]
        public NodeFault CANNMEAABusFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.CANNMEAABus );
            set => _faults[ESIUControlInterfaceFaultFlagID.CANNMEAABus] = value;
        }

        [XmlElement]
        public NodeFault CANNMEABBusFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.CANNMEABBus );
            set => _faults[ESIUControlInterfaceFaultFlagID.CANNMEABBus] = value;
        }

        [XmlElement]
        public NodeFault ESIUBusGuardian0LinkFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ESIUBusGuardian0Link );
            set => _faults[ESIUControlInterfaceFaultFlagID.ESIUBusGuardian0Link] = value;
        }

        [XmlElement]
        public NodeFault ESIUBusGuardian1LinkFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ESIUBusGuardian1Link );
            set => _faults[ESIUControlInterfaceFaultFlagID.ESIUBusGuardian1Link] = value;
        }

        [XmlElement]
        public NodeFault SourceRedundancyFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.SourceRedundancy );
            set => _faults[ESIUControlInterfaceFaultFlagID.SourceRedundancy] = value;
        }

        [XmlElement]
        public NodeFault SourceFunctionalityFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.SourceFunctionality );
            set => _faults[ESIUControlInterfaceFaultFlagID.SourceFunctionality] = value;
        }

        [XmlElement]
        public NodeFault EthernetDeviceFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.EthernetDevice );
            set => _faults[ESIUControlInterfaceFaultFlagID.EthernetDevice] = value;
        }

        [XmlElement]
        public NodeFault EthernetLinkFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.EthernetLink );
            set => _faults[ESIUControlInterfaceFaultFlagID.EthernetLink] = value;
        }

        [XmlElement]
        public NodeFault EthernetCommunicationFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.EthernetCommunication );
            set => _faults[ESIUControlInterfaceFaultFlagID.EthernetCommunication] = value;
        }

        [XmlElement]
        public NodeFault ECSModbusConnectionFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ECSModbusConnection );
            set => _faults[ESIUControlInterfaceFaultFlagID.ECSModbusConnection] = value;
        }

        [XmlElement]
        public NodeFault ECSModbusConnectionIntermittentFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ECSModbusConnectionIntermittent );
            set => _faults[ESIUControlInterfaceFaultFlagID.ECSModbusConnectionIntermittent] = value;
        }

        [XmlElement]
        public NodeFault ECSModbusCommunicationFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ECSModbusCommunication );
            set => _faults[ESIUControlInterfaceFaultFlagID.ECSModbusCommunication] = value;
        }

        [XmlElement]
        public NodeFault ECSTimeoutFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ECSTimeout );
            set => _faults[ESIUControlInterfaceFaultFlagID.ECSTimeout] = value;
        }

        [XmlElement]
        public NodeFault BSCModbusConnectionFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCModbusConnection );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCModbusConnection] = value;
        }

        [XmlElement]
        public NodeFault BSCModbusConnectionIntermittentFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCModbusConnectionIntermittent );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCModbusConnectionIntermittent] = value;
        }

        [XmlElement]
        public NodeFault BSCModbusCommunicationFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCModbusCommunication );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCModbusCommunication] = value;
        }

        [XmlElement]
        public NodeFault DCLinkVoltageMeasurementFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.DCLinkVoltageMeasurement );
            set => _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageMeasurement] = value;
        }

        [XmlElement]
        public NodeFault DCLinkVoltageLowWarningFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.DCLinkVoltageLowWarning );
            set => _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageLowWarning] = value;
        }

        [XmlElement]
        public NodeFault DCLinkVoltageLowFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.DCLinkVoltageLow );
            set => _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageLow] = value;
        }

        [XmlElement]
        public NodeFault DCLinkVoltageHighWarningFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.DCLinkVoltageHighWarning );
            set => _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageHighWarning] = value;
        }

        [XmlElement]
        public NodeFault DCLinkVoltageHighFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.DCLinkVoltageHigh );
            set => _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageHigh] = value;
        }

        [XmlElement]
        public NodeFault ECSDataConnectionFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ECSDataConnection );
            set => _faults[ESIUControlInterfaceFaultFlagID.ECSDataConnection] = value;
        }

        [XmlElement]
        public NodeFault BSCDataConnectionFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCDataConnection );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCDataConnection] = value;
        }

        [XmlElement]
        public NodeFault ECSEthernetCommunicationFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.ECSEthernetCommunication );
            set => _faults[ESIUControlInterfaceFaultFlagID.ECSEthernetCommunication] = value;
        }

        [XmlElement]
        public NodeFault BSCEthernetCommunicationFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCEthernetCommunication );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCEthernetCommunication] = value;
        }

        [XmlElement]
        public NodeFault BSCTimeoutFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCTimeout );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCTimeout] = value;
        }


        [XmlElement]
        public NodeFault BSCModbusConnectionRedundancyFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCModbusConnectionRedundancy );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCModbusConnectionRedundancy] = value;
        }

        [XmlElement]
        public NodeFault BSCModbusConnectionRedundancyIntermittentFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCModbusConnectionRedundancyIntermittent );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCModbusConnectionRedundancyIntermittent] = value;
        }

        [XmlElement]
        public NodeFault BSCModbusCommunicationRedundancyFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCModbusCommunicationRedundancy );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCModbusCommunicationRedundancy] = value;
        }

        [XmlElement]
        public NodeFault BSCRedundancyTimeoutFault
        {
            get => GetFaultFromId( ESIUControlInterfaceFaultFlagID.BSCRedundancyTimeout );
            set => _faults[ESIUControlInterfaceFaultFlagID.BSCRedundancyTimeout] = value;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private ESIUControlInterfaceNode _node;

        protected override UInt32 FaultFlagIdCount => (UInt32)ESIUControlInterfaceFaultFlagID.Number;

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override NodeFault GetFaultFromId( UInt32 faultFlagId ) => GetFaultFromId( (ESIUControlInterfaceFaultFlagID)faultFlagId );

        protected NodeFault GetFaultFromId( ESIUControlInterfaceFaultFlagID faultFlagId )
        {
            _faults.TryGetValue( faultFlagId, out var fault );
            return fault;
        }

        private void Initialise()
        {
            _faults[ESIUControlInterfaceFaultFlagID.UnitMaturity] = base.UnitMaturityFault;
            _faults[ESIUControlInterfaceFaultFlagID.PowerInternal5V] = base.CreatePowerInternal5VFault();
            _faults[ESIUControlInterfaceFaultFlagID.PowerInternal3V3] = base.CreatePowerInternal3V3Fault();
            _faults[ESIUControlInterfaceFaultFlagID.PowerMonitorCalibration] = base.PowerMonitorCalibrationFault;
            _faults[ESIUControlInterfaceFaultFlagID.LeaderCommunication] = base.CreateLeaderCommunicationFault();
            _faults[ESIUControlInterfaceFaultFlagID.NonVolatileFileSystem] = base.NonVolatileFileSystemFault;
            _faults[ESIUControlInterfaceFaultFlagID.NonVolatileStorageDevice] = base.NonVolatileStorageDeviceFault;

            _faults[ESIUControlInterfaceFaultFlagID.ControlInterfacePeer] = new NodeFault( [] );

            _faults[ESIUControlInterfaceFaultFlagID.CANNMEAABus] = new NodeFault(
            [
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000ACANTransmitErrorCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000ACANReceiveOverrunCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000ACANDeviceTransmitErrorCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000ACANDeviceReceiveErrorCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000ACANBusOffCount))
            ] );

            _faults[ESIUControlInterfaceFaultFlagID.CANNMEABBus] = new NodeFault(
            [
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000BCANTransmitErrorCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000BCANReceiveOverrunCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000BCANDeviceTransmitErrorCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000BCANDeviceReceiveErrorCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.NMEA2000BCANBusOffCount))
            ] );

            _faults[ESIUControlInterfaceFaultFlagID.ESIUBusGuardian0Link] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.ESIUBusGuardian1Link] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.ApplicationEnvironment] = base.ApplicationEnvironmentFault;
            _faults[ESIUControlInterfaceFaultFlagID.LoadedApplication] = base.LoadedApplicationFault;
            _faults[ESIUControlInterfaceFaultFlagID.NodeRecordVersion] = base.NodeRecordVersionFault;
            _faults[ESIUControlInterfaceFaultFlagID.NodeRecordContent] = base.NodeRecordContentFault;
            _faults[ESIUControlInterfaceFaultFlagID.SourceRedundancy] = base.CreateSourceRedundancyFault();
            _faults[ESIUControlInterfaceFaultFlagID.SourceFunctionality] = base.CreateSourceFunctionalityFault();
            _faults[ESIUControlInterfaceFaultFlagID.InvalidHardwareTable] = base.InvalidHardwareTableFault;

            _faults[ESIUControlInterfaceFaultFlagID.EthernetDevice] = new NodeFault(
            [
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ETHReceiveOverrunCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ETHPHYCommsErrors)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ETHBusErrors)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ETHRemoteFaults)),
            ] );

            _faults[ESIUControlInterfaceFaultFlagID.EthernetLink] = new NodeFault(
            [
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ETHAutoNegotiationAdvertismentRegister)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ETHAutoNegotiationLinkPartnerAbilityRegister)),
            ] );

            _faults[ESIUControlInterfaceFaultFlagID.EthernetCommunication] = new NodeFault(
            [
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ETHReceivedWithErrors)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ETHTransmitErrorCount)),
            ] );

            _faults[ESIUControlInterfaceFaultFlagID.ECSModbusConnection] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.ECSModbusConnectionIntermittent] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.ECSModbusCommunication] = new NodeFault(
            [
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ECSModbusTCPClientLastCycleRequestErrors)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ECSModbusTCPClientUnexpectedADUs)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ECSModbusTCPClientExceptionCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.ECSModbusTCPClientLastException)),
            ] );

            _faults[ESIUControlInterfaceFaultFlagID.ECSTimeout] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCModbusConnection] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCModbusConnectionIntermittent ] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCModbusCommunication] = new NodeFault(
            [
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BSCModbusTCPClientLastCycleRequestErrors)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BSCModbusTCPClientUnexpectedADUs)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BSCModbusTCPClientExceptionCount)),
                new FaultReason<Diagnostic>(_diagnostics.Diagnostic((UInt16)DiagnosticCode.BSCModbusTCPClientLastException)),
            ] );
            _faults[ESIUControlInterfaceFaultFlagID.SystemConstraintsExceeded] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageMeasurement] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageLowWarning] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageLow] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageHighWarning] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.DCLinkVoltageHigh] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.ECSDataConnection] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCDataConnection] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.ECSEthernetCommunication] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCEthernetCommunication] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCTimeout] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCModbusConnectionRedundancy] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCModbusConnectionRedundancyIntermittent] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCModbusCommunicationRedundancy] = new NodeFault( [] );
            _faults[ESIUControlInterfaceFaultFlagID.BSCRedundancyTimeout] = new NodeFault( [] );
        }
    }
}

