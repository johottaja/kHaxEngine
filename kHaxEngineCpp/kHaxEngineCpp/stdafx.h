#pragma once

#include <iostream>
#include <thread>
#include <chrono>
#include <string>
#include <map>
#include <vector>
#include <Windows.h>
#include <Psapi.h>
#include <TlHelp32.h>
#include <fstream>
#include <time.h>
#include <iomanip>

#include "json.hpp"

#include <boost/algorithm/string.hpp>

using json = nlohmann::json;