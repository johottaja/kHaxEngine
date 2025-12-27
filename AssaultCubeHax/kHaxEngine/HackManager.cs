using System;
using System.Collections.Generic;
using System.Collections;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace kHaxEngine
{
    class HackManager
    {
        public static ArrayList numeralhacks;
        public static ArrayList assemblyhacks;

        public static void Update(double delta)
        {
            foreach(NumeralHackItem hack in numeralhacks)
            {
                hack.Update(delta);
            }
            Aimbot.Update(delta);
        }

        public static NumeralHackItem GetNumeralHack(string identifier)
        {
            foreach (NumeralHackItem hack in numeralhacks)
            {

                if (hack.Identifier == identifier)
                {
                    return hack;
                }
                foreach(string alias in hack.Aliases)
                {
                    if (alias == identifier)
                    {
                        return hack;
                    }
                }
            }
            return null;
        }

        public static AssemblyHackItem GetAssemblyHack(string identifier)
        {
            foreach (AssemblyHackItem hack in assemblyhacks)
            {

                if (hack.Identifier == identifier)
                {
                    return hack;
                }
                foreach (string alias in hack.Aliases)
                {
                    if (alias == identifier)
                    {
                        return hack;
                    }
                }
            }
            return null;
        }

        public static void AddHack(NumeralHackItem hack)
        {
            numeralhacks.Add(hack);
        }

        public static void AddHack(AssemblyHackItem hack)
        {
            assemblyhacks.Add(hack);
        }

        public static bool HasHack(string identifier)
        {
            return (GetNumeralHack(identifier) == null && GetAssemblyHack(identifier) == null);
        }

        public static void List()
        {
            foreach(NumeralHackItem hack in numeralhacks)
            {
                PrintNumeral(hack.Identifier);
            }
            
            foreach(AssemblyHackItem hack in assemblyhacks)
            {
                PrintAssembly(hack.Identifier);
            }
        }

        public static void PrintNumeral(string identifier)
        {
            NumeralHackItem hack = GetNumeralHack(identifier);
            if (hack != null)
            {
                hack.Print();
            }
        }

        public static void PrintAssembly(string identifier)
        {
            AssemblyHackItem hack = GetAssemblyHack(identifier);
            if (hack != null)
            {
                hack.Print();
            }
        }

        public static void RecalculateAll()
        {
            foreach(NumeralHackItem hack in numeralhacks)
            {
                hack.CalculateAddress();
            }
        }

        public static void EnableAll()
        {
            foreach (NumeralHackItem numeralhack in numeralhacks)
            {
                numeralhack.Enable();
            }

            foreach (AssemblyHackItem assemblyhack in assemblyhacks)
            {
                assemblyhack.Enable();
            }
        }

        public static void DisableAll()
        {
            foreach (NumeralHackItem numeralhack in numeralhacks)
            {
                numeralhack.Disable();
            }

            foreach (AssemblyHackItem assemblyhack in assemblyhacks)
            {
                assemblyhack.Disable();
            }
        }

        public static void Initialize()
        {
            numeralhacks = new ArrayList();
            assemblyhacks = new ArrayList();
        }
    }
}
