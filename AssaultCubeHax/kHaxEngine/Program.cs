using System;
using System.IO;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Threading;

namespace kHaxEngine
{
    class Program
    {
        public const string VERSION = "1.0";
        private static long startTicks;
        private static long lastTicks;
        private static int updateCounter;
        private static double updateTimeCounter;

        public static Thread hackThread;
        public static Thread terminalThread;

        public static int test { get; }

        public static bool DebugAddressCalc;

        public static int mode;

        static void Main(string[] args)
        {
            DebugAddressCalc = false;
            Console.Title = "0 updates/second";
            Init();
            hackThread = new Thread(new ThreadStart(RunThread));
            terminalThread = new Thread(new ThreadStart(RunTerminal));
            hackThread.Start();
            terminalThread.Start();
            Console.WriteLine("Running\n");
        }

        public static void Init()
        {
            Console.WriteLine("Initializing...\n");
            startTicks = DateTime.Now.Ticks;
            HackManager.Initialize();
            MemoryManager.Initialize();
            ModuleManager.Initialize();
            FileParser.ParseConfigFile("games/assaultcube/assaultcube.json");

            Aimbot.Initialize();

            updateCounter = 0;
            updateTimeCounter = 0;
        }

        public static void RunThread()
        {
            while (true)
            {
                long now = DateTime.Now.Ticks - startTicks;
                double delta = (double)(now - lastTicks) / 10000;
                lastTicks = now;

                HackManager.Update(delta);
                updateCounter++;

                updateTimeCounter += delta;
                if (updateTimeCounter >= 1000)
                {
                    string text = string.Format("{0} updates/second", updateCounter);
                    Console.Title = text;
                    updateTimeCounter = 0;
                    updateCounter = 0;
                }
            }
        }

        public static void CloseIn(int ms)
        {
            Console.WriteLine("This program will be terminated in {0} seconds", (ms / 1000).ToString());
            Thread.Sleep(ms);
            Environment.Exit(1);
        }

        public static void RunTerminal()
        {
            bool running = true;

            while (running)
            {
                Console.Write("$ ");
                string input = Console.ReadLine().ToLower();
                if (input == "")
                {
                    continue;
                }

                string output = CommandParser.ParseCommand(input);

                if (output != "")
                {
                    Console.WriteLine(output);
                }
            }
        }

        public static void Debug()
        {
            string currentDir = Directory.GetCurrentDirectory();
            string gamesDir = currentDir + "\\games";
            string[] games = Directory.GetDirectories(gamesDir);
            foreach(string game in games)
            {
                string gameName = game.Split('\\')[game.Split('\\').Length-1];
                Console.WriteLine(gameName);
            }
            CloseIn(20000);
        }
    }
}
