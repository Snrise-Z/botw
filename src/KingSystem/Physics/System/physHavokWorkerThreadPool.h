#pragma once

#include <Havok/Common/Base/Thread/Pool/hkCpuThreadPool.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace nn::os {

// Missing from the nn::os headers shipped in lib/nnsdk.
/// Returns the core the thread is currently pinned to and its affinity mask.
void GetThreadCoreMask(s32* outCoreId, u64* outAffinityMask, ThreadType* thread);

}  // namespace nn::os

namespace ksys::phys {

/// A Havok thread pool with one worker thread for each contact layer type.
class HavokWorkerThreadPool : public hkCpuThreadPool {
public:
    HavokWorkerThreadPool(hkCpuThreadPoolCinfo* cinfo, ContactLayerType layer,
                          const sead::SafeString& name);
    ~HavokWorkerThreadPool() override;

private:
    sead::FixedSafeString<64> mEntityName;  // 0x1a48
    sead::FixedSafeString<64> mSensorName;  // 0x1aa0
};
KSYS_CHECK_SIZE_NX150(HavokWorkerThreadPool, 0x1af8);

}  // namespace ksys::phys
