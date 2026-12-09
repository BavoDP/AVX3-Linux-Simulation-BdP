using HamJet.Data.Utilities;
using HamJet.Types.HJTypes;

namespace HamJet.Types.AVX3Types
{
    // ATTENTION - This is a bit janky but is the only way currently to make this available in C#
    // If using this in a real product (e.g. AVX3FieldSupport etc) then seek HLDM approval first and
    // explore ways of being able to determine this from the type definitions, or some other approach
    // that didn't require duplicating the bit masks here - TS has a proof of concept that would eliminate the need for this class.
    public class AVX3NotificationSubCodeDecoder
    {
        // This implementation is based off the C++ implementation which lives in
        // "AVX3SystemModel/Layout/Source/ListSource.h" (yes, that is a bit obscure!)
        // If that changes, this will need updating too!
        public static string NotificationSubCodeKeyToString( ulong raw )
        {
            uint key = (uint)raw;

            // Type mask constants from C++ code
            const uint ControlBased = 0x01000000;
            const uint LocationBased = 0x02000000;
            const uint InputTargetBased = 0x04000000;
            const uint ModeAndActionBased = 0x08000000;
            // Defined in the C++ but not actually used:
            // const uint InstanceBased = 0x10000000;
            const uint ElectricalSystemSubCodeBased = 0x20000000;
            const uint TypeMask = 0x3F000000;

            // Bit masks for extracting values
            const uint ControlSetTypeMask = 0x00000007;
            const uint ControlSetMask = 0x00000038;
            const uint OperatingPositionMask = 0x000001C0;
            const uint ControlStationMask = 0x00000E00;
            const uint AreaMask = 0x00007000;
            const uint LocationMask = 0x00078000;
            const uint InputTargetMask = 0x00038000;
            const uint ModeMask = 0x00078000;
            const uint ActionMask = 0x00180000;
            const uint ElectricalSystemSubCodeMask = 0x000007FF;
            const uint SystemAndSubSystemBased = 0x00000800;

            // Combined type constants
            const uint ControlAndLocationBased = ControlBased + LocationBased;
            const uint ControlAndInputTargetBased = ControlBased + InputTargetBased;
            const uint ControlAndModeAndActionBased = ControlBased + ModeAndActionBased;

            if ( key == 0 )
            {
                return "None";
            }

            uint typeFlags = key & TypeMask;

            switch ( typeFlags )
            {
                case ControlAndLocationBased:
                    return DecodeControlAndLocation( key, AreaMask, ControlStationMask, OperatingPositionMask,
                                                     ControlSetMask, ControlSetTypeMask, LocationMask );

                case ControlAndInputTargetBased:
                    return DecodeControlAndInputTarget( key, AreaMask, ControlStationMask, OperatingPositionMask,
                                                        ControlSetMask, ControlSetTypeMask, InputTargetMask );

                case ControlAndModeAndActionBased:
                    return DecodeControlAndModeAction( key, AreaMask, ControlStationMask, OperatingPositionMask,
                                                       ControlSetMask, ControlSetTypeMask, ModeMask, ActionMask );

                case ControlBased:
                    return DecodeControl( key, AreaMask, ControlStationMask, OperatingPositionMask,
                                          ControlSetMask, ControlSetTypeMask );

                case LocationBased:
                    return DecodeLocation( key, LocationMask );

                case InputTargetBased:
                    return DecodeInputTarget( key, InputTargetMask );

                case ModeAndActionBased:
                    return DecodeModeAction( key, ModeMask, ActionMask );

                case ElectricalSystemSubCodeBased:
                    return DecodeElectricalSystemSubCode( key, ElectricalSystemSubCodeMask, SystemAndSubSystemBased );

                default:
                    return $"Unknown SubCode Type: 0x{key:X8}";
            }
        }

        private static string DecodeControlAndLocation( uint key, uint areaMask, uint controlStationMask, uint operatingPositionMask,
                                                      uint controlSetMask, uint controlSetTypeMask, uint locationMask )
        {
            var area = (AreaIndex)ExtractValue( key, areaMask, Macros.BIT_POSN( (int)areaMask ) );
            var controlStation = (ControlStationIndex)ExtractValue( key, controlStationMask, Macros.BIT_POSN( (int)controlStationMask ) );
            var operatingPosition = (OperatingPositionIndex)ExtractValue( key, operatingPositionMask, Macros.BIT_POSN( (int)operatingPositionMask ) );
            var controlSet = (ControlSetIndex)ExtractValue( key, controlSetMask, Macros.BIT_POSN( (int)controlSetMask ) );
            var controlSetType = (ControlSetType)ExtractValue( key, controlSetTypeMask, Macros.BIT_POSN( (int)controlSetTypeMask ) );
            var location = (PropulsionLineLocation)ExtractValue( key, locationMask, Macros.BIT_POSN( (int)locationMask ) );

            return $"Area={area} ControlStation={controlStation} OperatingPosition={operatingPosition} ControlSetType={controlSetType} ControlSet={controlSet} Location={location}";
        }

        private static string DecodeControlAndInputTarget( uint key, uint areaMask, uint controlStationMask, uint operatingPositionMask,
                                                         uint controlSetMask, uint controlSetTypeMask, uint inputTargetMask )
        {
            var area = (AreaIndex)ExtractValue( key, areaMask, Macros.BIT_POSN( (int)areaMask ) );
            var controlStation = (ControlStationIndex)ExtractValue( key, controlStationMask, Macros.BIT_POSN( (int)controlStationMask ) );
            var operatingPosition = (OperatingPositionIndex)ExtractValue( key, operatingPositionMask, Macros.BIT_POSN( (int)operatingPositionMask ) );
            var controlSet = (ControlSetIndex)ExtractValue( key, controlSetMask, Macros.BIT_POSN( (int)controlSetMask ) );
            var controlSetType = (ControlSetType)ExtractValue( key, controlSetTypeMask, Macros.BIT_POSN( (int)controlSetTypeMask ) );
            var inputTarget = (InputTarget)ExtractValue( key, inputTargetMask, Macros.BIT_POSN( (int)inputTargetMask ) );

            return $"Area={area} ControlStation={controlStation} OperatingPosition={operatingPosition} ControlSetType={controlSetType} ControlSet={controlSet} InputTarget={inputTarget}";
        }

        private static string DecodeControlAndModeAction( uint key, uint areaMask, uint controlStationMask, uint operatingPositionMask,
                                                        uint controlSetMask, uint controlSetTypeMask, uint modeMask, uint actionMask )
        {
            var area = (AreaIndex)ExtractValue( key, areaMask, Macros.BIT_POSN( (int)areaMask ) );
            var controlStation = (ControlStationIndex)ExtractValue( key, controlStationMask, Macros.BIT_POSN( (int)controlStationMask ) );
            var operatingPosition = (OperatingPositionIndex)ExtractValue( key, operatingPositionMask, Macros.BIT_POSN( (int)operatingPositionMask ) );
            var controlSet = (ControlSetIndex)ExtractValue( key, controlSetMask, Macros.BIT_POSN( (int)controlSetMask ) );
            var controlSetType = (ControlSetType)ExtractValue( key, controlSetTypeMask, Macros.BIT_POSN( (int)controlSetTypeMask ) );
            var mode = (ControlMode)ExtractValue( key, modeMask, Macros.BIT_POSN( (int)modeMask ) );
            var action = (ControlAction)ExtractValue( key, actionMask, Macros.BIT_POSN( (int)actionMask ) );

            return $"Area={area} ControlStation={controlStation} OperatingPosition={operatingPosition} ControlSetType={controlSetType} ControlSet={controlSet} Mode={mode} Action={action}";
        }

        private static string DecodeControl( uint key, uint areaMask, uint controlStationMask, uint operatingPositionMask,
                                           uint controlSetMask, uint controlSetTypeMask )
        {
            var area = (AreaIndex)ExtractValue( key, areaMask, Macros.BIT_POSN( (int)areaMask ) );
            var controlStation = (ControlStationIndex)ExtractValue( key, controlStationMask, Macros.BIT_POSN( (int)controlStationMask ) );
            var operatingPosition = (OperatingPositionIndex)ExtractValue( key, operatingPositionMask, Macros.BIT_POSN( (int)operatingPositionMask ) );
            var controlSet = (ControlSetIndex)ExtractValue( key, controlSetMask, Macros.BIT_POSN( (int)controlSetMask ) );
            var controlSetType = (ControlSetType)ExtractValue( key, controlSetTypeMask, Macros.BIT_POSN( (int)controlSetTypeMask ) );

            return $"Area={area} ControlStation={controlStation} OperatingPosition={operatingPosition} ControlSetType={controlSetType} ControlSet={controlSet}";
        }

        private static string DecodeLocation( uint key, uint locationMask )
        {
            var location = (PropulsionLineLocation)ExtractValue( key, locationMask, Macros.BIT_POSN( (int)locationMask ) );
            return $"Location={location}";
        }

        private static string DecodeInputTarget( uint key, uint inputTargetMask )
        {
            var inputTarget = (InputTarget)ExtractValue( key, inputTargetMask, Macros.BIT_POSN( (int)inputTargetMask ) );
            return $"InputTarget={inputTarget}";
        }

        private static string DecodeModeAction( uint key, uint modeMask, uint actionMask )
        {
            var mode = (ControlMode)ExtractValue( key, modeMask, Macros.BIT_POSN( (int)modeMask ) );
            var action = (ControlAction)ExtractValue( key, actionMask, Macros.BIT_POSN( (int)actionMask ) );
            return $"ControlMode={mode} ControlAction={action}";
        }

        private static string DecodeElectricalSystemSubCode( uint key, uint electricalSystemSubCodeMask, uint systemAndSubSystemBased )
        {
            var electricalSystemSubCode = ExtractValue( key, electricalSystemSubCodeMask, Macros.BIT_POSN( (int)electricalSystemSubCodeMask ) );
            var isSystemAndSubSystemBased = (key & systemAndSubSystemBased) != 0;

            string electricalSystemScope = isSystemAndSubSystemBased ? ElectricalSystemSubCodeDecoder.DecodeElectricalSystemSubCodeSystemBased( (int)electricalSystemSubCode ) :
                                                                       ElectricalSystemSubCodeDecoder.DecodeElectricalSystemSubCodeInstanceBased( (int)electricalSystemSubCode );

            return $"ElectricalSystem={electricalSystemScope}";
        }

        private static uint ExtractValue( uint key, uint mask, int bitPosition )
        {
            return (key & mask) >> bitPosition;
        }

    }
}
