#pragma once

#include <Havok/Common/Base/Types/hkBaseTypes.h>

class hkMemoryRouter;

class hkBaseSystem {
public:
    static hkResult init(hkMemoryRouter* memoryRouter, void (*initCallback)(),
                         void* initCallbackParam);
};
