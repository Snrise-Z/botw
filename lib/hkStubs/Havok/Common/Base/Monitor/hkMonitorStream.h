#pragma once

#include <Havok/Common/Base/Thread/Thread/hkThreadLocalData.h>
#include <Havok/Common/Base/Types/hkBaseTypes.h>

class hkMonitorStream {
public:
    void resize(int size);
    void reset();

    static HK_THREAD_LOCAL(hkMonitorStream*) s_monitorStream;
};
