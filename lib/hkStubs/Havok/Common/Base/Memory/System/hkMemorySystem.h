#pragma once

#include <Havok/Common/Base/Types/hkBaseTypes.h>

class hkMemoryRouter;

class hkMemorySystem {
public:
    struct InitArgs {
        InitArgs(hkUint32 arg0, hkUint32 arg1);

        hkUint32 m_arg0;
        hkUint32 m_arg1;
    };

    /// Describes a memory router that has been registered with the memory system.
    struct RouterInfo {
        hkMemoryRouter* m_router;
        void* m_reserved;
        hkUint32 m_isMain;
    };

    static hkMemorySystem& getInstance() { return *s_instancePtr; }
    static void replaceInstance(hkMemorySystem* m);

    virtual ~hkMemorySystem();

    /// The router reserved for the main thread.
    hkMemoryRouter* getMainRouter() const { return m_mainRouter; }

private:
    static hkMemorySystem* s_instancePtr;

    hkUint8 m_padding[0x80 - sizeof(void*)];
    hkMemoryRouter* m_mainRouter;  // 0x80
};
