using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace kHaxEngine
{
    class AssemblyHackItem
    {
        public string Identifier { get; }
        public string Module { get; }
        public IntPtr Address { get; set; }
        public IntPtr BaseOffset { get; }
        public string[] Aliases { get; }
        public int ByteCount { get; }
        public byte[] OriginalBytes { get; }
        public byte[] ReplaceBytes { get; }
        public bool Active { get; set; }

        public AssemblyHackItem(string identifier, string module, IntPtr baseOffset, string[] aliases, byte[] originalBytes, byte[] replaceBytes, bool autoActivate)
        {
            Identifier = identifier;
            Aliases = aliases;
            Module = module;
            BaseOffset = baseOffset;
            OriginalBytes = originalBytes;
            ReplaceBytes = replaceBytes;
            ByteCount = OriginalBytes.Length;
            Active = false;
            CalculateAddress();

            if (autoActivate)
            {
                Enable();
            }
        }

        public void CalculateAddress()
        {
            Address = ModuleManager.GetOffset(Module, BaseOffset);
        }

        public void Enable()
        {
            MemoryManager.WriteByteArray(Address, ReplaceBytes);
            Active = true;
        }

        public void Disable()
        {
            MemoryManager.WriteByteArray(Address, OriginalBytes);
            Active = false;
        }

        public void Toggle()
        {
            if (Active)
            {
                Disable();
            }
            else
            {
                Enable();
            }
        }

        public void Print()
        {
            Console.WriteLine("{0} (assembly hack):", Identifier);
            Console.WriteLine("  Aliases: {0}", string.Join(" ", Aliases));
            Console.WriteLine("  Address: 0x{0}", Address.ToString("X"));
            Console.WriteLine("    Module: {0}", Module);
            Console.WriteLine("    Base Offset: 0x{0}", BaseOffset.ToString("X"));
            Console.WriteLine("  Byte Count: {0}", ByteCount);
            Console.WriteLine("  Original Bytes: {0}", Utils.ByteListToString(OriginalBytes));
            Console.WriteLine("  Replace Bytes: {0}", Utils.ByteListToString(ReplaceBytes));
            Console.WriteLine("  Active: {0}\n", Active);

        }
    }
}
