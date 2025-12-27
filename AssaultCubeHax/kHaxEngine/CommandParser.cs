using System;
using System.Collections.Generic;
using System.Collections;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace kHaxEngine
{
    class CommandParser
    {
        public static string ParseCommand(string command)
        {
            string[] tokensRaw = command.ToLower().Split(' ');

            string[] tokens = validateCommand(tokensRaw);

            switch (tokens[0])
            {
                case "clear":
                    Console.Clear();
                    return "";

                case "list":
                    return parseListCommand(tokens);

                case "info":
                    return parseInfoCommand(tokens);

                case "change":
                case "ch":
                    return parseChangeCommand(tokens);

                case "set":
                    return parseSetCommand(tokens);

                case "disable":
                case "d":
                    return parseDisableCommand(tokens);

                case "enable":
                case "e":
                    return parseEnableCommand(tokens);

                case "toggle":
                case "t":
                    return parseToggleCommand(tokens);

                case "recalculate":
                case "rec":
                    return parseRecalculateCommand(tokens);

                case "debug":
                    return parseDebugCommand(tokens);

                case "players":
                    return parsePlayersCommand(tokens);

                case "lookat":
                    return parseLookatCommand(tokens);

                default:
                    return string.Format("error: unknown command: {0}, type help to see availale commands and usages", tokens[0]);
            }
        }

        private static string parseListCommand(string[] tokens)
        {
            if (!(tokens.Length >= 2))
            {
                return "error: too few arguments, expected 1 \nARGUMENTS: [\"hacks\", \"modules\"]";
            }

            if (tokens[1] == "hacks")
            {
                HackManager.List();
                return "";
            }
            else if (tokens[1] == "modules")
            {
                ModuleManager.List();
                return "";
            }
            else
            {
                return "error: Invalid arguments, expected \"hacks\" or \"modules\"";
            }
        }

        private static string parseInfoCommand(string[] tokens)
        {
            if (!(tokens.Length >= 2))
            {
                return "error: too few arguments, expected 1 \nARGUMENTS: [hack_identifier]";
            }

            string identifier = tokens[1];

            if (HackManager.HasHack(identifier))
            {
                return string.Format("error: No hack found with identifier \"{0}\"", identifier);
            }
            HackManager.PrintNumeral(identifier);
            HackManager.PrintAssembly(identifier);

            return "";
        }

        private static string parseChangeCommand(string[] tokens)
        {
            if (!(tokens.Length >= 4))
            {
                return "error: too few arguments, expected 3 \nARGUMENTS: [hack_identifier] [property_identifier] [value]";
            }

            string identifier = tokens[1];
            if (HackManager.GetNumeralHack(identifier) == null)
            {
                return string.Format("error: No numeral hack found with identifier \"{0}\"", identifier);
            }
            
            NumeralHackItem hack = HackManager.GetNumeralHack(identifier);
            if (hack != null)
            {
                switch (tokens[2])
                {
                    case "target-value":
                    case "tv":
                        hack.TargetValue = tokens[3];
                        return "";

                    case "update-interval":
                    case "ui":

                        double value;
                        if (double.TryParse(tokens[3], out value))
                        {
                            hack.SetUpdateInterval(value);
                        }
                        else
                        {
                            return "error: Invalid third argument, expected double\nRead \"manual.txt\" for more information ";
                        }
                        return "";

                    default:
                        return "error: Invalid second argument, expected \"target-value\", \"tv\", \"update-interval\" or \"ui\"";
                }
            }
            return "";
        }

        private static string parseSetCommand(string[] tokens)
        {
            if (!(tokens.Length >= 3))
            {
                return "error: too few arguments, expected 2 \nARGUMENTS: [hack_identifier] [value]";
            }

            string identifier = tokens[1];
            if (HackManager.GetNumeralHack(identifier) == null)
            {
                return string.Format("error: No numeral hack found with identifier \"{0}\"", identifier);
            }

            NumeralHackItem hack = HackManager.GetNumeralHack(identifier);
            if (hack != null)
            {
                hack.CalculateAddress();
                hack.ForceUpdate(tokens[2]);

            }
            return "";
        }

        private static string parseEnableCommand(string[] tokens)
        {
            if (!(tokens.Length >= 2))
            {
                return "error: too few arguments, expected 1 \nARGUMENTS: [hack_identifier]";
            }

            string identifier = tokens[1];

            if (identifier == "all")
            {
                HackManager.EnableAll();
                return "";
            }

            if (HackManager.HasHack(identifier))
            {
                return string.Format("error: No numeral or assembly hack found with identifier \"{0}\"", identifier);
            }

            NumeralHackItem numeralhack = HackManager.GetNumeralHack(identifier);
            if (numeralhack != null)
            {
                numeralhack.Enable();
            }

            AssemblyHackItem assemblyhack = HackManager.GetAssemblyHack(identifier);
            if (assemblyhack != null)
            {
                assemblyhack.Enable();
            }
            return "";
        }

        private static string parseDisableCommand(string[] tokens)
        {
            if (!(tokens.Length >= 2))
            {
                return "error: too few arguments, expected 1 \nARGUMENTS: [hack_identifier]";
            }

            string identifier = tokens[1];

            if (identifier == "all")
            {
                HackManager.DisableAll();
                return "";
            }

            if (HackManager.HasHack(identifier))
            {
                return string.Format("error: No numeral or assembly hack found with identifier \"{0}\"", identifier);
            }
            NumeralHackItem numeralhack = HackManager.GetNumeralHack(identifier);
            if (numeralhack != null)
            {
                numeralhack.Disable();
            }

            AssemblyHackItem assemblyhack = HackManager.GetAssemblyHack(identifier);
            if (assemblyhack != null)
            {
                assemblyhack.Disable();
            }
            return "";
        }

        private static string parseToggleCommand(string[] tokens)
        {
            if (!(tokens.Length >= 2))
            {
                return "error: too few arguments, expected 1 \nARGUMENTS: [hack_identifier]";
            }

            string identifier = tokens[1];

            if (!HackManager.HasHack(identifier))
            {
                return string.Format("error: No numeral or assembly hack found with identifier \"{0}\"", identifier);
            }

            NumeralHackItem numeralhack = HackManager.GetNumeralHack(identifier);
            if (numeralhack != null)
            {
                numeralhack.Toggle();
            }

            AssemblyHackItem assemblyhack = HackManager.GetAssemblyHack(identifier);
            if (assemblyhack != null)
            {
                assemblyhack.Toggle();
            }
            return "";
        }

        private static string parseRecalculateCommand(string[] tokens)
        {
            if (!(tokens.Length >= 2))
            {
                return "error: too few arguments, expected 1 \nARGUMENTS: [hack_identifier, \"all\"]";
            }

            string identifier = tokens[1];

            if (identifier == "all")
            {
                HackManager.RecalculateAll();
                return "";
            }

            if (HackManager.GetNumeralHack(identifier) == null)
            {
                return string.Format("error: No numeral hack found with identifier \"{0}\"", identifier);
            }

            NumeralHackItem hack = HackManager.GetNumeralHack(identifier);
            if (hack != null)
                {
                hack.CalculateAddress();
           }
            return "";
        }

        private static string parseDebugCommand(string[] tokens)
        {
            if (!(tokens.Length >= 2))
            {
                return "error: too few arguments, expected 1 \nARGUMENTS: [debug_identifier]";
            }
            switch (tokens[1])
            {
                case "addres-calc":
                case "ac":
                    if (Program.DebugAddressCalc)
                    {
                        Program.DebugAddressCalc = false;
                        return "";
                    }
                    Program.DebugAddressCalc = true;
                    break;

                default:
                    return "error: Invalid first argument\nRead \"manual.txt\" for more information";
            }
            return "";
        }

        private static string parsePlayersCommand(string[] tokens)
        {
            Aimbot.Print();
            return "";
        }

        private static string parseLookatCommand(string[] tokens)
        {
            Aimbot.Lookat();
            return "";
        }

        private static string[] validateCommand(string[] tokens)
        {
            ArrayList valids = new ArrayList();
            foreach (string token in tokens)
            {
                if (!(token == ""))
                {
                    valids.Add(token);
                }
            }

            string[] output = new string[valids.Count];

            for (int i = 0; i < valids.Count; i++)
            {
                output[i] = (string)valids[i];

            }

            return output;
        }
    }
}
