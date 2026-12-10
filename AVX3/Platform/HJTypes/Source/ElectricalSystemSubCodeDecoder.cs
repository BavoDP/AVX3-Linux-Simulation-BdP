using HamJet.Data.Utilities;
using System;
using System.Linq;

namespace HamJet.Types.HJTypes
{
    // ATTENTION - This is a bit janky but is the only way currently to make this available in C#
    // If using this in a real product (e.g. AVX3FieldSupport etc) then seek HLDM approval first and
    // explore ways of being able to determine this from the type definitions, or some other approach
    // that didn't need duplicating error IDs here.
    public class ElectricalSystemSubCodeDecoder
    {
        // This implementation is based off the C++ implementation which lives in "ElectricalSystemSubCode.h" in AVX3 Common
        // However, to know which variant to use for which error code, you need to look at "ElectricalSystemErrorsAndNotifications.xml"
        // to determine the mapping from error to component, then in AVX3 Cyclers.cpp to see which components use which variant.

        // Electrical System Error codes which have special handling
        private const int _ErrorCodeNone = 0;
        private const int _ErrorCodeTooManyErrors = 1;
        // Electrical System Error codes which use the system-based sub-code format
        private const int _FirstLocalErrorCode = 2;
        private const int _LastLocalErrorCode = 4;
        private const int _FirstGeneratorInverterErrorCode = 148;
        private const int _LastGeneratorInverterErrorCode = 168;
        private const int _FirstHouseInverterErrorCode = 198;
        private const int _LastHouseInverterErrorCode = 218;
        private static readonly int[] _additionalScopeAndSystemAndInstanceErrors = { 318 };
        // Everything else is instanced base

        public static string DecodeElectricalSystemSubcode( int errorCode, int subCode )
        {

            // This is very hacky and very brittle - which errors relate to which subcode variant
            // should be determined from the definitions, however the Types.xml doesn't provide that information
            // - the ElectricalSystemErrorsAndNotifications.xml map components to errors, then in AVX3 it's hardcoded which
            // components use which variant (in Cyclers.cpp).
            // There's probably a nice generic way of describing this in the Types for un-discriminated unions,
            // but implementing that would be a lot of work and this works for now.
            if ( errorCode == _ErrorCodeNone )
            {
                return "N/A";
            }
            else if ( errorCode == _ErrorCodeTooManyErrors )
            {
                // For too many errors the sub-code is just a count of how many unreported errors there are
                return $"{subCode}";
            }
            else if ( ( errorCode >= _FirstLocalErrorCode && errorCode <= _LastLocalErrorCode ) ||
                      ( errorCode >= _FirstGeneratorInverterErrorCode && errorCode <= _LastGeneratorInverterErrorCode ) ||
                      ( errorCode >= _FirstHouseInverterErrorCode && errorCode <= _LastHouseInverterErrorCode ) ||
                      ( _additionalScopeAndSystemAndInstanceErrors.Contains( errorCode ) ) )
            {
                return DecodeElectricalSystemSubCodeSystemBased( subCode );
            }
            else
            {
                return DecodeElectricalSystemSubCodeInstanceBased( subCode );
            }
        }

        public static string DecodeElectricalSystemSubCodeSystemBased( int subCode )
        {
            byte[] subCodeBytes = BitConverter.GetBytes( subCode );
            var subcodeType = new ElectricalSystemSubCodeSystemBased();
            subcodeType.UnpackFrom( new Unpacker( subCodeBytes ) );
            return $"{subcodeType.Scope} {subcodeType.System} {subcodeType.SubSystem}";

        }

        public static string DecodeElectricalSystemSubCodeInstanceBased( int subCode )
        {
            byte[] subCodeBytes = BitConverter.GetBytes( subCode );
            var subcodeType = new ElectricalSystemSubCodeInstanceBased();
            subcodeType.UnpackFrom( new Unpacker( subCodeBytes ) );
            return $"{subcodeType.Scope} {subcodeType.Instance}";
        }
    }

}
