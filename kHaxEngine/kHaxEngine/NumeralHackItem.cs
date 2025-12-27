using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace kHaxEngine
{
    class NumeralHackItem
    {
        public enum Type
        {
            BYTE,
            INT16,
            INT32,
            INT64,
            FLOAT,
            DOUBLE,
            BOOLEAN
        }

        public IntPtr Address { get; set; }
        public string Module { get; }
        public IntPtr BaseOffset { get; }
        public int[] Path { get; }
        public string Identifier { get; }
        public string[] Aliases { get; }
        public Type HackType { get; }
        public string TargetValue { get; set; }
        public double UpdateInterval { get; set; }
        public bool Active { get; set; } 
        private double Counter { get; set; }

        public delegate void WriteHandler(IntPtr addres, string value);
        public WriteHandler write;

        public NumeralHackItem(string identifier, string[] aliases, string module, IntPtr baseOffset, int[] path, Type hackType, string targetValue, double updateInterval, bool active)
        {
            Identifier = identifier;
            Aliases = aliases;
            Module = module;
            BaseOffset = baseOffset;
            Path = path;
            HackType = hackType;
            TargetValue = targetValue;
            UpdateInterval = updateInterval;
            Active = active;
            CalculateAddress();

            switch (hackType)
            {
                case Type.BYTE:
                    write = MemoryManager.WriteInt8;
                    break;

                case Type.INT16:
                    write = MemoryManager.WriteInt16;
                    break;

                case Type.INT32:
                    write = MemoryManager.WriteInt32;
                    break;

                case Type.INT64:
                    write = MemoryManager.WriteInt64;
                    break;

                case Type.FLOAT:
                    write = MemoryManager.WriteFloat;
                    break;

                case Type.DOUBLE:
                    write = MemoryManager.WriteDouble;
                    break;
            }
        }

        public void Update(double delta)
        {
            if (ShouldUpdate(delta))
            {
                write(Address, TargetValue);
            }
        }

        public void ForceUpdate(string value)
        {
            write(Address, TargetValue);
        }


        private bool ShouldUpdate(double delta)
        {
            if (!Active)
            {
                return false;
            }

            Counter += delta;
            if (Counter >= UpdateInterval)
            {
                Counter = 0;
                return true;
            }

            return false;
        }

        public void CalculateAddress()
        {
            Address = MemoryManager.findFinalAddress(ModuleManager.GetOffset(Module, BaseOffset), Path);
        }

        public double GetUpdateInterval()
        {
            return UpdateInterval;
        }

        public void SetUpdateInterval(double interval)
        {
            UpdateInterval = interval;
            if (UpdateInterval < 0)
            {
                Active = false;
            }
            else
            {
                Active = true;
            }
        }

        public bool IsActive()
        {
            return Active;
        }

        public void Disable()
        {
            Active = false;
        }

        public void Enable()
        {
            Active = true;
        }

        public void Toggle()
        {
            if (Active)
            {
                Disable();
                return;
            }
            Enable();
        }

        public void Print()
        {
            CalculateAddress();
            Console.WriteLine("{0} (numeral hack):", Identifier);
            Console.WriteLine("  Aliases: {0}", string.Join(" ", Aliases));
            Console.WriteLine("  Type: {0}", HackType);
            Console.WriteLine("  Address: 0x{0}", Address.ToString("X"));
            Console.WriteLine("    Pointer path: {0}", Utils.ByteListToString(Path));
            Console.WriteLine("    Module Identifier: {0}", Module);
            Console.WriteLine("    Base Offset: 0x{0}", BaseOffset.ToString("X"));
            Console.WriteLine("  Target Value: {0}", TargetValue);
            Console.WriteLine("  Active: {0}", Active);
            Console.WriteLine("  Update Interval: {0}\n", UpdateInterval);
        }
    }
}
