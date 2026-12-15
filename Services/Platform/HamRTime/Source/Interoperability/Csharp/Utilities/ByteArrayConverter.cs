

namespace HamJet.RTE.Utilities
{
    public class ByteArrayConverter
    {
        public static void ToSwig(uint8_tArray swigBytes, byte[] bytes, uint count)
        {
            if (count > bytes.Length)
            {
                System.Console.WriteLine("Attempted to swig too many bytes in ByteArrayConverter");
            } 
            else 
            {
                for (int i=0; i < count; i++)
                {
                    swigBytes.setitem(i, bytes[i]);
                }
            }
        }

        public static void FromSwig(byte[] bytes, uint8_tArray swigBytes, uint count)
        {
            for (int i=0; i < count; i++)
            {
                bytes[i] = swigBytes.getitem(i);
            }
        }
    }
}
