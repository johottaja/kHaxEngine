using System;
using System.IO;
using System.Collections.Generic;
using System.Collections;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Threading;
using System.Diagnostics;
using Newtonsoft.Json;

namespace kHaxEngine
{
    class FileParser
    {
        private static string[] MODULE_PROPERTIES = new string[2] { "identifier", "module-name" };
        private static string[] NUMERAL_HACK_PROPERTIES = new string[6] { "identifier", "aliases", "address", "type", "target-value", "update-interval" };
        private static string[] ASSEMBLY_HACK_PROPERTIES = new string[6] { "identifier", "aliases", "address", "original-bytes", "replace-bytes", "auto-activate" };

        public static void ParseConfigFile(string fileName)
        {
            string contents = "";

            try
            {
                contents = File.ReadAllText(fileName);
            } catch (Exception e)
            {
                Console.WriteLine("error: \"{0}\" not found", fileName);
                Program.CloseIn(10000);
            }

            ParseObject obj = JsonConvert.DeserializeObject<ParseObject>(contents);

            if (!MemoryManager.Attach(obj.processName))
            {
                Console.WriteLine("error: Process named \"{0}\" is not running", obj.processName);
                Program.CloseIn(10000);
            }

            if (obj.engineVersion != null)
            {
                if (obj.engineVersion != Program.VERSION)
                {
                    Console.WriteLine("Engine version of the specified config file is different to the current engine running,\nthis might cause problems,\nproceeding to execute program normally\n");
                }
            }
            else
            {
                Console.WriteLine("Engine version of the specified config file is not defined,\nproceeding to execute program normally\n");
            }

            if (obj.mode != null)
            {
                Program.mode = int.Parse(obj.mode);
            }
            else
            {
                Console.WriteLine("error: Mode not specified in config file");
                Program.CloseIn(10000);
            }

            int moduleCount = 1;
            foreach(Dictionary<string, string> module in obj.modules)
            {
                string c = CheckDictionaryIntegritity(module, MODULE_PROPERTIES);
                if (c != "")
                {
                    Console.WriteLine("error: {0} from {1} module", c, Utils.GetOridnalString(moduleCount));
                    Program.CloseIn(10000);
                }

                ModuleManager.DefineModule(module["identifier"], module["module-name"]);
                moduleCount++;
            }

            string moduleIdentifier;
            IntPtr baseOffset;
            int[] path;
            string identifier;
            string[] aliases;
            NumeralHackItem.Type hackType = NumeralHackItem.Type.INT32;
            string targetValue;
            double updateInterval;
            bool active;

            int numeralHackCount = 1;
            if (obj.numeralhacks != null)
            {
                foreach (Dictionary<string, string> hack in obj.numeralhacks)
                {
                    string c = CheckDictionaryIntegritity(hack, NUMERAL_HACK_PROPERTIES);
                    if (c != "")
                    {
                        Console.WriteLine("error: {0} from {1} numeral hack", c, Utils.GetOridnalString(numeralHackCount));
                        Program.CloseIn(10000);
                    }

                    if (hack["address"].Split(' ').Length < 3)
                    {
                        Console.WriteLine("error: Invalid amount of arguments in the \"address\" field: expected over 3");
                        Console.WriteLine("Read \"manual.txt\" for more information");
                        Program.CloseIn(10000);
                    }

                    switch (hack["type"])
                    {
                        case "int8":
                            hackType = NumeralHackItem.Type.BYTE;
                            break;

                        case "int16":
                            hackType = NumeralHackItem.Type.INT16;
                            break;

                        case "int32":
                            hackType = NumeralHackItem.Type.INT32;
                            break;

                        case "int64":
                            hackType = NumeralHackItem.Type.INT64;
                            break;

                        case "float":
                            hackType = NumeralHackItem.Type.FLOAT;
                            break;

                        case "double":
                            hackType = NumeralHackItem.Type.DOUBLE;
                            break;

                    }

                    string[] tokens = hack["address"].Split(' ');
                    moduleIdentifier = tokens[0];
                    baseOffset = new IntPtr(Convert.ToInt64(tokens[1].Substring(2), 16));
                    path = ParsePointerPath(tokens);

                    identifier = hack["identifier"];
                    aliases = hack["aliases"].Split(' ');
                    targetValue = hack["target-value"];
                    updateInterval = Convert.ToDouble(hack["update-interval"]);
                    active = updateInterval >= 0 ? true : false;

                    NumeralHackItem hackItem = new NumeralHackItem(identifier, aliases, moduleIdentifier, baseOffset, path, hackType, targetValue, updateInterval, active);
                    HackManager.AddHack(hackItem);

                    numeralHackCount++;
                }
            }

            byte[] originalBytes;
            byte[] replaceBytes;
            bool autoActivate;

            int assemblyHackCount = 1;
            if (obj.assemblyhacks != null)
            {
                foreach (Dictionary<string, string> hack in obj.assemblyhacks)
                {
                    string c = CheckDictionaryIntegritity(hack, ASSEMBLY_HACK_PROPERTIES);
                    if (c != "")
                    {
                        Console.WriteLine("{0} from {1} assembly hack", c, Utils.GetOridnalString(assemblyHackCount));
                        Program.CloseIn(10000);
                    }

                    if (hack["address"].Split(' ').Length != 2)
                    {
                        Console.WriteLine("error: Invalid amount of arguments in the \"address\" field: expected 2");
                        Console.WriteLine("Read \"manual.txt\" for more information");
                        Program.CloseIn(10000);
                    }

                    identifier = hack["identifier"];
                    aliases = hack["aliases"].Split(' ');
                    moduleIdentifier = hack["address"].Split(' ')[0];
                    baseOffset = new IntPtr(Convert.ToInt64(hack["address"].Split(' ')[1].Substring(2), 16));
                    originalBytes = ParseOffsetList(hack["original-bytes"].Split(' '));
                    replaceBytes = ParseOffsetList(hack["replace-bytes"].Split(' '));
                    autoActivate = bool.Parse(hack["auto-activate"]);

                    AssemblyHackItem hackItem = new AssemblyHackItem(identifier, moduleIdentifier, baseOffset, aliases, originalBytes, replaceBytes, autoActivate);
                    HackManager.AddHack(hackItem);

                    assemblyHackCount++;
                }
            }


        }

        public static int[] ParsePointerPath(string[] tokens)
        {
            int[] path = new int[tokens.Length-2];
            string[] path_raw = new string[tokens.Length-2];
            Array.Copy(tokens, 2, path_raw, 0, tokens.Length - 2);

            for (int i = 0; i < path_raw.Length; i++)
            {
                path[i] = Convert.ToInt32(path_raw[i].Substring(2), 16);
            }

            return path;
        }

        public static byte[] ParseOffsetList(string[] tokens)
        {
            byte[] result = new byte[tokens.Length];

            for (int i = 0; i < result.Length; i++)
            {
                result[i] = Convert.ToByte(tokens[i].Substring(2), 16);
            }

            return result;
        }

        public static string CheckDictionaryIntegritity(Dictionary<string, string> dict, string[] requiredKeys)
        {
            foreach(string requiredKey in requiredKeys)
            {
                if (!dict.ContainsKey(requiredKey)) return string.Format("Missing key \"{0}\"", requiredKey);
            }
            return "";
        }

        private class ParseObject
        {
#pragma warning disable 649
            public string engineVersion;
            public string processName;
            public string garbage;
            public string mode;
            public IList<Dictionary<string, string>> modules;
            public IList<Dictionary<string, string>> numeralhacks;
            public IList<Dictionary<string, string>> assemblyhacks;
#pragma warning restore 649
        }
    }
}
