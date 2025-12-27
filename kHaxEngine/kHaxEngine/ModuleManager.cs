using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Diagnostics;

namespace kHaxEngine
{
    class ModuleManager
    {
        public static Dictionary<string, IntPtr> modules;

        public static void Initialize()
        {
            modules = new Dictionary<string, IntPtr>();
        }

        public static void DefineModule(string identifier, string moduleName)
        {
            IntPtr address = new IntPtr(0);

            Process process = Process.GetProcessesByName(MemoryManager.GetProcessName())[0];

            foreach(ProcessModule module in process.Modules)
            {
                if (moduleName == module.ModuleName)
                {
                    address = module.BaseAddress;
                    modules.Add(identifier, address);
                }
            }
        }

        public static void List()
        {
            foreach(KeyValuePair<string, IntPtr> module in modules)
            {
                Console.WriteLine("{0}: 0x{1}", module.Key, module.Value.ToString("X"));
            }
        }

        public static bool IsModuleDefined(string identifier)
        {
            foreach(KeyValuePair<string, IntPtr> entry in modules)
            {
                if (entry.Key == identifier)
                {
                    return true;
                }
            }
            return false;
        }

        public static IntPtr GetModuleAddress(string identifier)
        {
            return modules[identifier];
        }

        public static IntPtr GetModuleAddress_S(string identifier)
        {
            if (IsModuleDefined(identifier))
            {
                return modules[identifier];
            }
            return new IntPtr(0);
        }

        public static IntPtr GetOffset(string identifier, IntPtr offset)
        {
            IntPtr address = new IntPtr((long)GetModuleAddress_S(identifier) + (long)offset);
            return address;
        }
    }
}
