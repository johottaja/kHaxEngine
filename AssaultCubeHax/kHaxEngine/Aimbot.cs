using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace kHaxEngine
{
    class Aimbot
    {
        private static IntPtr entityListAddress;
        private static IntPtr entityListbase = new IntPtr(0x10F4F8);

        private static IntPtr localPlayerAddress;
        private static IntPtr localPlayerBase = new IntPtr(0x10F4F4);

        private static int nameOffset = 0x225;
        private static int healthOffset = 0xF8;

        private static int headXOffset = 0x04;
        private static int headYOffset = 0x08;
        private static int headZOffset = 0x0C;

        private static int headXRotOffset = 0x40;
        private static int headYRotOffset = 0x44;

        public static int index = 0;

        public static void Initialize()
        {
            CalcAddress();
        }

        public static void Update(double delta)
        {
            IntPtr lastEntity = new IntPtr(0);

            IntPtr nearestEntityAddress = new IntPtr(0x00000000);
            float smallestLength = 9999;

            for (int i = 0; i < 32; i++)
            {
                IntPtr testEntity = new IntPtr(MemoryManager.ReadInt32(entityListAddress + i * 0x04));
                if (lastEntity == testEntity || i == 32) break;
                int health = MemoryManager.ReadInt32(testEntity + healthOffset);

                if (health <= 0)
                {
                    continue;
                }
                
                float length = DistanceFromPlayer(testEntity);

                if (length < smallestLength)
                {
                    smallestLength = length;
                    nearestEntityAddress = testEntity;
                }

                lastEntity = testEntity;
            }

            Aim(nearestEntityAddress);
        }

        public static float DistanceFromPlayer(IntPtr entity)
        {
            float enemyX = MemoryManager.ReadFloat(entity + headXOffset);
            float enemyY = MemoryManager.ReadFloat(entity + headYOffset);
            float enemyZ = MemoryManager.ReadFloat(entity + headZOffset);

            float localPlayerX = MemoryManager.ReadFloat(localPlayerAddress + headXOffset);
            float localPlayerY = MemoryManager.ReadFloat(localPlayerAddress + headYOffset);
            float localPlayerZ = MemoryManager.ReadFloat(localPlayerAddress + headZOffset);

            float xDiff = enemyX - localPlayerX;
            float yDiff = enemyY - localPlayerY;
            float zDiff = enemyZ - localPlayerZ;

            float length = (float)Math.Sqrt(xDiff * xDiff + yDiff * yDiff + zDiff * zDiff);

            return length;
        }

        public static void Aim(IntPtr entity)
        {
            float enemyX = MemoryManager.ReadFloat(entity + headXOffset);
            float enemyY = MemoryManager.ReadFloat(entity + headYOffset);
            float enemyZ = MemoryManager.ReadFloat(entity + headZOffset);

            float localPlayerX = MemoryManager.ReadFloat(localPlayerAddress + headXOffset);
            float localPlayerY = MemoryManager.ReadFloat(localPlayerAddress + headYOffset);
            float localPlayerZ = MemoryManager.ReadFloat(localPlayerAddress + headZOffset);

            float xDiff = enemyX - localPlayerX;
            float yDiff = enemyY - localPlayerY;
            float zDiff = enemyZ - localPlayerZ;

            float xangle = (float)Math.Atan2(yDiff, xDiff);
            float xangleD = xangle * (180 / (float)Math.PI) + 90;

            //float yangle = (float)Math.Atan2(zDiff, yDiff <= 0 ? -yDiff : yDiff);

            float length = (float)Math.Sqrt(xDiff * xDiff + yDiff * yDiff + zDiff * zDiff);
            float yangle = (float)Math.Asin(zDiff / length);
            float yangleD = yangle * (180 / (float)Math.PI);

            MemoryManager.WriteFloat(localPlayerAddress + headXRotOffset, xangleD);
            MemoryManager.WriteFloat(localPlayerAddress + headYRotOffset, yangleD);
        }

        public static void Print()
        {
            IntPtr lastEntity = new IntPtr(0);
            for (int i = 0; i < 32; i++)
            {
                IntPtr entity = new IntPtr(MemoryManager.ReadInt32(entityListAddress + i * 0x04));
                if (lastEntity == entity ||i == 32) break;
                byte[] name = MemoryManager.ReadByteArray(entity + nameOffset, 16);

                foreach (byte character in name)
                {
                    Console.Write(Convert.ToChar(character));
                }

                int health = MemoryManager.ReadInt32(entity + healthOffset);

                Console.Write(" : " +  health + "\n");

                lastEntity = entity;
            }
        }

        public static void Lookat()
        {
            IntPtr entity = new IntPtr(MemoryManager.ReadInt32(entityListAddress));
            string enemyName = MemoryManager.ReadString(entity + nameOffset, 16);
            Console.WriteLine(enemyName);

            float enemyX = MemoryManager.ReadFloat(entity + headXOffset);
            float enemyY = MemoryManager.ReadFloat(entity + headYOffset);
            float enemyZ = MemoryManager.ReadFloat(entity + headZOffset);

            Console.WriteLine(string.Format("X: {0}, Y: {1}, Z: {2}", enemyX, enemyY, enemyZ));

            string myName = MemoryManager.ReadString(localPlayerAddress + nameOffset, 16);
            Console.WriteLine("\n" + myName);

            float localPlayerX = MemoryManager.ReadFloat(localPlayerAddress + headXOffset);
            float localPlayerY = MemoryManager.ReadFloat(localPlayerAddress + headYOffset);
            float localPlayerZ = MemoryManager.ReadFloat(localPlayerAddress + headZOffset);

            Console.WriteLine(string.Format("X: {0}, Y: {1}, Z: {2}", localPlayerX, localPlayerY, localPlayerZ));

            float localPlayerXRot = MemoryManager.ReadFloat(localPlayerAddress + headXRotOffset);
            float localPlayerYRot = MemoryManager.ReadFloat(localPlayerAddress + headYRotOffset);

            Console.WriteLine(string.Format("X rot: {0}, Y rot: {1}", localPlayerXRot, localPlayerYRot));

            float xDiff = enemyX - localPlayerX;
            float yDiff = enemyY - localPlayerY;

            float angle = (float)Math.Atan2(yDiff, xDiff);
            float angleD = angle * (180 / (float)Math.PI);

            MemoryManager.WriteFloat(localPlayerAddress + headXRotOffset, angleD);

        }

        public static void CalcAddress()
        {
            entityListAddress = new IntPtr(MemoryManager.ReadInt32(ModuleManager.GetOffset("main-module", entityListbase)) + 0x04);
            localPlayerAddress = new IntPtr(MemoryManager.ReadInt32(ModuleManager.GetOffset("main-module", localPlayerBase)));
        }
    }
}
