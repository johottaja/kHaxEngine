# kHaxEngine ✨

**About this repositoty**

- This repository contains the source code for 4 legacy projects from over 5 years ago.
- If I remember correctly, I First implemented the C++ versions and later translated to C# to make the CLI implementation more straightforward.
- The AssaultCube versions are a "fork" of the kHaxEngine itself. I made these long before I knew of version control systems.
- These projects highlight my interest and hunger for knowledge for cybersecurity and white hat hacking. 
- Some details are lost to history (like which came first, the C++ or C# version), as these projects and their codes are among my earliest projects. 

Switching computers, I wanted to upload these projects to save them forever as they represent my childhood dreams of becoming a hacker, and the aquired hunger for cybersecurity knowledge that has stayed with me ever since. This is where I also learned assembly and some of the inner workings of a processor.

# Projects 📁

## kHaxEngineCpp 🛠️

The first of them all. The idea was that I would search the pointer paths to stable process memory locations using [CheatEngine](https://www.cheatengine.org/) and then use this engine to easily switch the hacks on and off. You would then add these found memory locations and pointer paths to a JSON config file, which you could then load into the engine and attach the engine to the game.

There would be two types of default hacks:
 - **Patch hacks**: modifying (patching) the actual assembly code to achieve things like immortality or infinite firerate
 - **Freeze hacks**: rapidly modifying the actual numbers in the process memory to keep them as the same number (freezing them) to achieve things like infinite ammo.

### Structure
By the looks of it, I already got the multithreading part working. Also implemented some basic CLI. 
- **HackManager**: responsible for actually managing the different types of hacks just mentioned.
- **MemoryManager**: responsible for acutally writing to the game process memory on RAM.
- **ModuleManager**: responsible for loading and handling base addresses of modules of the process.
- **Parser**: Parsing the JSON files, basically the config files of games which would contain the found addresses.

I managed to find the [json parsing library](https://github.com/nlohmann/json) used in this project, made by nlohman. I pushed it here also just in case it gets removed at some point, or in case it gets breaking changes (most probably has already got)

## AssaultCubeHaxCpp ⚙️

The idea of the engine was, that you could just copy the project and repurpose it to another game. This version of kHaxEngine was purposed to AssaultCube, a simple FPS shooter like CS GO.

- This version contains an aimbot for the game.
- Same structure as kHaxEngine.
- Also contains a complete config file in games/assaultcube. Unfortunately I don't have a documentation for the config files, but an AI would quickly be able infer it.

## kHaxEngine 🛠️

- C# rewrite of the original C++ version (I think)
- Seems to contain a more mature CLI
- Apparently last used for Just Cause 4, but I couldn't find the config file.
- Renamed the PatchHack to AssemblyHack and FreezeHack to NumeralHack, but other than that, the structure is largely same. Only difference is that CLI and actual engine didn't get their own files - they can be found in Program.cs

## AssaultCubeHax ⚙️

- Fork of kHaxEngine, specifically made for AssaultCube.
- Also contains the aimbot code.
- Couldn't find the config file, but I remember that the config file format didn't change?? Don't know.


## Notes📝:
- These programs contain no form of anti-anticheat, and *will* get flagged by any anticheat.
- Even windows defender will probably flag these file when run.