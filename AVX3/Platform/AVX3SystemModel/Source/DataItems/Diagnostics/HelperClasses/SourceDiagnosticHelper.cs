using System;
using HamJet.Models.Support;
using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Data.Utilities;

namespace HamJet.Models.SystemModels.AVX3
{
    public class SourceDiagnosticHelper
    {
        public static AspectStatus SourceStatus( FailureCode failureCode, AspectStatus status )
        {
            if (failureCode == FailureCode.LostFunctionalityFailure || failureCode == FailureCode.NeverFunctionalFailure)
            {
                return AspectStatus.Problem;
            }
            else if (failureCode == FailureCode.LostRedundancyFailure || failureCode == FailureCode.NeverRedundantFailure)
            {
                if (status == AspectStatus.Problem)
                {
                    return AspectStatus.Problem;
                }
                else
                {
                    return AspectStatus.Warning;
                }
            }
            else if (failureCode == FailureCode.NotAvailable)
            {
                return AspectStatus.Unknown;
            }
            else
            {
                return status;
            }
        }

        static public InstanceCode MakeLocationCode( int location, int index )
        {
            int code = ( location << Macros.BIT_POSN((int)InstanceCode.LocationMask) & ((int) InstanceCode.LocationMask) ) |
                       ( index << Macros.BIT_POSN((int)InstanceCode.IndexMask) & ((int) InstanceCode.IndexMask) );
            return (InstanceCode) code;
        }

        static public InstanceCode MakeRemoteDemandControllerCode( int remoteDemandController, int index )
        {
            int code = ( remoteDemandController << Macros.BIT_POSN((int)InstanceCode.RemoteControllerMask) & ((int) InstanceCode.RemoteControllerMask) ) |
                       ( index << Macros.BIT_POSN((int)InstanceCode.IndexMask) & ((int) InstanceCode.IndexMask) );
            return (InstanceCode) code;
        }

        static public InstanceCode MakeDisplayControllerCode( int displayController, int index )
        {
            int code = ( displayController << Macros.BIT_POSN((int)InstanceCode.DisplayControllerMask) & ((int) InstanceCode.DisplayControllerMask) ) |
                       ( index << Macros.BIT_POSN((int)InstanceCode.IndexMask) & ((int) InstanceCode.IndexMask) );
            return (InstanceCode) code;
        }

        static public InstanceCode MakeControlStationCode( int area, int controlStation, int index )
        {
            int code = ( area << Macros.BIT_POSN((int)InstanceCode.AreaMask) & ((int) InstanceCode.AreaMask) ) |
                       ( controlStation << Macros.BIT_POSN((int)InstanceCode.ControlStationMask) & ((int) InstanceCode.ControlStationMask) ) |
                       ( index << Macros.BIT_POSN((int)InstanceCode.IndexMask) & ((int) InstanceCode.IndexMask) );
            return (InstanceCode) code;
        }

        static public InstanceCode MakeOperatingPositionCode( int area, int controlStation, int operatingPosition, int index )
        {
            int code = ( area << Macros.BIT_POSN((int)InstanceCode.AreaMask) & ((int) InstanceCode.AreaMask) ) |
                       ( controlStation << Macros.BIT_POSN((int)InstanceCode.ControlStationMask) & ((int) InstanceCode.ControlStationMask) ) |
                       ( operatingPosition << Macros.BIT_POSN((int)InstanceCode.OperatingPositionMask) & ((int) InstanceCode.OperatingPositionMask) ) |
                       ( index << Macros.BIT_POSN((int)InstanceCode.IndexMask) & ((int) InstanceCode.IndexMask) );
            return (InstanceCode) code;
        }

        static public InstanceCode MakeStandardControlSetCode( int area, int controlStation, int operatingPosition, int controlSet, int index )
        {
            int code = ( area << Macros.BIT_POSN((int)InstanceCode.AreaMask) & ((int) InstanceCode.AreaMask) ) |
                       ( controlStation << Macros.BIT_POSN((int)InstanceCode.ControlStationMask) & ((int) InstanceCode.ControlStationMask) ) |
                       ( operatingPosition << Macros.BIT_POSN((int)InstanceCode.OperatingPositionMask) & ((int) InstanceCode.OperatingPositionMask) ) |
                       ( controlSet << Macros.BIT_POSN((int)InstanceCode.ControlSetMask) & ((int) InstanceCode.ControlSetMask) ) |
                       ( index << Macros.BIT_POSN((int)InstanceCode.IndexMask) & ((int) InstanceCode.IndexMask) );
            return (InstanceCode) code;
        }

        static public InstanceCode MakeThreeAxisControlSetCode( int area, int controlStation, int operatingPosition, int threeAxisControlSet )
        {
            int code = ( area << Macros.BIT_POSN( (int)InstanceCode.AreaMask ) & ( (int)InstanceCode.AreaMask ) ) |
                       ( controlStation << Macros.BIT_POSN( (int)InstanceCode.ControlStationMask ) & ( (int)InstanceCode.ControlStationMask ) ) |
                       ( operatingPosition << Macros.BIT_POSN( (int)InstanceCode.OperatingPositionMask ) & ( (int)InstanceCode.OperatingPositionMask ) ) |
                       ( threeAxisControlSet << Macros.BIT_POSN( (int)InstanceCode.ControlSetMask ) & ( (int)InstanceCode.ControlSetMask ) );
            return (InstanceCode)code;
        }

        static public XCPElectricalSystemInstanceCode MakeXCPElectricalSystemInstanceCode( ElectricalSystemFunction function, int systemIndex, int subSystemIndex = 0, int index = 0 )
        {
            int code = ( (int)function << Macros.BIT_POSN( (int)XCPElectricalSystemInstanceCode.SystemFunctionMask ) & ( (int)XCPElectricalSystemInstanceCode.SystemFunctionMask ) ) |
                       ( systemIndex << Macros.BIT_POSN( (int)XCPElectricalSystemInstanceCode.SystemIndexMask ) & ( (int)XCPElectricalSystemInstanceCode.SystemIndexMask ) ) |
                       ( subSystemIndex << Macros.BIT_POSN( (int)XCPElectricalSystemInstanceCode.SubSystemIndexMask ) & ( (int)XCPElectricalSystemInstanceCode.SubSystemIndexMask ) ) |
                       ( index << Macros.BIT_POSN( (int)XCPElectricalSystemInstanceCode.IndexMask ) & ( (int)XCPElectricalSystemInstanceCode.IndexMask ) );
            return (XCPElectricalSystemInstanceCode) code;
        }

        static public ElectricalSystemInstanceCode MakeElectricalSystemInstanceCode( ElectricalSystemModelType model, int globalIndex, int subSection )
        {
            int code = ( (int)model << Macros.BIT_POSN( (int)ElectricalSystemInstanceCode.SystemModelMask ) & ( (int)ElectricalSystemInstanceCode.SystemModelMask ) ) |
                       ( subSection << Macros.BIT_POSN( (int)ElectricalSystemInstanceCode.SubSectionMask ) & ( (int)ElectricalSystemInstanceCode.SubSectionMask ) ) |
                       ( globalIndex << Macros.BIT_POSN( (int)ElectricalSystemInstanceCode.IndexMask ) & ( (int)ElectricalSystemInstanceCode.IndexMask ) );
            return (ElectricalSystemInstanceCode) code;
        }

    }
}
