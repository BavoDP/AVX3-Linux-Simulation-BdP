""" System-wide Identity-related Enum types.

    Used by the Bootloader/HJProgrammer.
    
    PENDING:FIXME:TODO:(WLF:) These should be replaced with Generated
    HJ/AVX3Types for Python AT THE EARLIEST OPPORTUNITY!!!
"""

from enum import Enum

class bA2:
    class UnitType(Enum):
        """ Describes the overall type of a Unit for bA2 System.
            Must fit within 6 bits for use by message protocol.
        """
        # An invalid value
        Invalid = 0
        ## 'System' Class
        # Vessel Control Unit
        VCU = 1
        # External Interface Unit
        XIU = 2
        ## 'Jet' Class
        # Propulsion Control Unit
        PCU = 0x08
        # PCU Interface Unit
        PIU = 0x09
        ## 'Input Device' Class
        CIUHelm             = 0x10
        CIUSteeringJoystick = 0x11
        CIULever            = 0x14
        CIUDualLever        = 0x15
        CIUMouseBoat        = 0x18
        ## 'Display' Class
        # Station Display Unit
        SDU    = 0x20
        ## 'Sensor' Class
        # Sensor Interface Unit
        SIU2x2 = 0x28
        ## 'Other' Class
        # Backup Panel Unit
        BPU  = 0x30
        Tool = 0x38
        # Jet Simulator Unit
        JSU  = 0x39
        # PENDING:(WLF:) Have a 'Number' at the end??? How about 'Maximum'???
        Unknown = 0xFF      # (255d)Probably un-programmed Flash

##============================================================================##
##============================================================================##
##==                BELOW THIS LINE IS DEPRECATED CODE!                     ==##
##==    It is only here for legacy support and should be removed at the     ==##
##==                    earliest opportunity!!!                             ==##

class bA2_NodeType(Enum):
    """ Describes the type of a Node within a Unit for bA2 System.
        Must fit within 6 bits for use by message protocol.
    """
    # An invalid value.
    Invalid = 0
    ## 'System' Class
    # VCU Vessel Control node.
    VCUVesselControl = 1
    # XIU Network Interface node.
    XIUNetworkInterface = 2
    ## 'Jet' Class
    # PCU Primary control node.
    PCUPrimary = 8
    # PCU Backup control node.
    PCUBackup = 10
    # PCU Housekeeper node.
    PCUHousekeeper = 11
    # PIU Throttle Monitor node.
    PIUThrottleMonitor = 12
    ## 'Input Device' Class
    # Control Input Unit User Interface node.
    CIUHumanInterface = 16
    ## 'Display' Class
    # SDU Network Interface node.
    SDUNetworkInterface = 32
    # SDU User Interface node.
    SDUHumanInterface = 34
    # SDU Autopilot Interface node.
    SDUAutopilotInterface = 35
    ## 'Sensor' Class
    # Sensor Interface node 2+ (i.e. 2 redundant inputs)
    SIU2xSensorInterface = 40
    ## 'Other' Class
    # Backup Panel User Interface node.
    BPUHumanInterface = 48
    Tool = 56
    # Jet Simulator node.
    JSUSimulator = 57
    # PENDING:(WLF:) Have a 'Number' at the end??? How about 'Maximum'???

##============================================================================##
