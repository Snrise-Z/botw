#include "KingSystem/System/GameToolBase.h"

// The destructor is defined in GameTool.cpp together with the derived class so that the derived
// destructor inlines the vtable pointer store, matching the original binary's translation unit.
