using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Threading;
using System.Diagnostics;

namespace kHaxEngine
{
    class MemoryManager
    {
        private static string processName;

        private static VAMemory memory;

        public static void Initialize()
        {

        }

        public static bool Attach(string _processName)
        {/*
            Process[] procs = Process.GetProcesses();
            
            foreach(Process proc in procs)
            {
                String name = proc.ProcessName;
                if (name.StartsWith("a"))
                {
                    Console.WriteLine(name);
                }
            }
            Program.CloseIn(60000);*/

            if (Process.GetProcessesByName(_processName).Length == 0)
            {
                return false;
            }

            memory = new VAMemory(_processName);
            processName = _processName;
            return true;
        }

        public static bool IsAttached()
        {
            return memory.CheckProcess();
        }

        public static int ReadInt8(IntPtr address)
        {
            return memory.ReadInt32(address);
        }

        public static void WriteInt8(IntPtr address, string value)
        {
            memory.WriteByte(address, byte.Parse(value));
        }

        public static short ReadInt16(IntPtr address)
        {
            return memory.ReadInt16(address);
        }

        public static void WriteInt16(IntPtr address, string value)
        {
            memory.WriteInt16(address, Convert.ToInt16(value));
        }

        public static int ReadInt32(IntPtr address)
        {
            return memory.ReadInt32(address);
        }

        public static void WriteInt32(IntPtr address, string value)
        {
            memory.WriteInt32(address, Convert.ToInt32(value));
        }

        public static long ReadInt64(IntPtr address)
        {
            return memory.ReadInt64(address);
        }

        public static void WriteInt64(IntPtr address, string value)
        {
            memory.WriteInt64(address, Convert.ToInt64(value));
        }

        public static float ReadFloat(IntPtr address)
        {
            return memory.ReadFloat(address);
        }

        public static void WriteFloat(IntPtr address, string value)
        {
            memory.WriteFloat(address, float.Parse(value));
        }

        public static void WriteFloat(IntPtr address, float value)
        {
            memory.WriteFloat(address, value);
        }

        public static double ReadDouble(IntPtr address)
        {
            return memory.ReadDouble(address);
        }

        public static void WriteDouble(IntPtr address, string value)
        {
            memory.WriteDouble(address, double.Parse(value));
        }

        public static void WriteByteArray(IntPtr address, byte[] bytes)
        {
            memory.WriteByteArray(address, bytes);
        } 

        public static byte[] ReadByteArray(IntPtr address, int size)
        {
            return memory.ReadByteArray(address, (uint)size);
        }

        public static string ReadString(IntPtr address, int size)
        {
            return memory.ReadStringASCII(address, (uint)size);
        }

        public static string GetProcessName()
        {
            return processName;
        }

        public static IntPtr findFinalAddress(IntPtr address, int[] offsets)
        {
            if (Program.DebugAddressCalc)
            {
                return debugFindFinalAddress(address, offsets);
            }

            for (byte i = 0; i < offsets.Length; ++i)
            {
                int offset = offsets[i];

                if (Program.mode == 64)
                    address = (IntPtr)memory.ReadInt64(address);
                else
                    address = (IntPtr)memory.ReadInt32(address);

                address += offset;
            }
            return address;
        }

        private static IntPtr debugFindFinalAddress(IntPtr address, int[] offsets)
        {
            Console.WriteLine("\nDEBUG ADDRESS CALCULATION:");
            Console.WriteLine("INTPUT ADDRESS: 0x{0} \n", address.ToString("X"));
            for (byte i = 0; i < offsets.Length; ++i)
            {
                int offset = offsets[i];
                Console.WriteLine("ADDRESS BEFORE DEREFRENCE: 0x{0}", address.ToString("X"));
                Console.WriteLine("OFFSET: 0x{0}", offset.ToString("X"));

                if (Program.mode == 64)
                    address = (IntPtr)memory.ReadInt64(address);
                else
                    address = (IntPtr)memory.ReadInt32(address);

                Console.WriteLine("ADDRESS AFTER DEREFRENCE: 0x{0}", address.ToString("X"));

                address += offset;

                Console.WriteLine("ADDRESS AFTER DEREFRENCE AND OFFSET ADDITION: 0x{0}\n", address.ToString("X"));
            }
            Console.WriteLine("DEBUG ADDRESS CALCULATION RESOLUTION: {0}", address.ToString("X"));
            Console.WriteLine("DEBUG ADDRESS CALCULATION END\n");
            return address;
        }
    }
}
