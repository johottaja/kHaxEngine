using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace kHaxEngine
{
    class Utils
    {
        public static string ByteListToString(int[] ints)
        {
            string str = "";

            foreach (int value in ints)
            {
                str += "0x" + value.ToString("X") + " ";
            }

            return str;
        }

        public static string ByteListToString(byte[] bytes)
        {
            string str = "";

            foreach (int value in bytes)
            {
                str += "0x" + value.ToString("X") + " ";
            }

            return str;
        }

        public static string GetOridnalString(int num)
        {
            string sNum = num.ToString();

            if (sNum == "1")
            {
                return sNum + "st";
            } else if (sNum == "2")
            {
                return sNum + "nd";
            } else if (sNum == "1")
            {
                return sNum + "rd";
            }
            else
            {
                return sNum + "th";
            }
        }
    }
}
