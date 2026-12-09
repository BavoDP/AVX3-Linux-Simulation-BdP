using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Data.Utilities
{
    // PENDING - Despite the name of this file, these are NOT macros (in the C++ sense of the word).
    public class Macros
    {
        static public int SIGN_EXTEND_UINT32(uint x, ushort n)
        {
            return (((int)(x) << (sizeof(int) * 8 - (n))) >> (sizeof(int) * 8 - (n)));
        }

        static public long SIGN_EXTEND_UINT64( ulong x, ushort n )
        {
            return (((long)(x) << (sizeof(long) * 8 - (n))) >> (sizeof(long) * 8 - (n)));
        }

        // Find the position of the FIRST set bit, or -1 if no bits are set
        static public int BIT_POSN(int n)
        {
            if (n == 0)
            {
                return -1;
            }

            int posn = 0;
            while ( (n & 0x1) == 0)
            {
                n = n >> 1;
                posn++;
            }
            return posn;
        }
    }
}
