#include "KingSystem/Physics/System/physHavokWorkerThreadPool.h"

namespace ksys::phys {

// NON_MATCHING: the compiler keeps the fixed-string vtable and the temporary string terminator in
// a different set of callee-saved registers than the original, so the prologue saves one extra
// register and the string initialisation is scheduled slightly differently. The logic is the same.
HavokWorkerThreadPool::HavokWorkerThreadPool(hkCpuThreadPoolCinfo* cinfo, ContactLayerType layer,
                                             const sead::SafeString& name)
    : hkCpuThreadPool(cinfo, 0) {
    const char* layer_name = layer == ContactLayerType::Entity ? "Entity" : "Sensor";

    {
        const char* core_name = sead::SafeStringBase<char>::cEmptyString.cstr();
        nn::os::ThreadType* thread = getThread(0).getThread();

        s32 core_id;
        u64 affinity_mask;
        nn::os::GetThreadCoreMask(&core_id, &affinity_mask, thread);
        if (core_id == 2)
            core_name = "Core2";
        else if (core_id == 1)
            core_name = "Core1";

        nn::os::SetThreadCoreMask(thread, -1, u64(1) << core_id);
        mEntityName.format("%s:%s%s(%s)", name.cstr(), "HavokWorker", layer_name, core_name);
        nn::os::SetThreadNamePointer(thread, mEntityName.cstr());
        getThread(0).setJobQueue(nullptr);
    }

    {
        const char* core_name = sead::SafeStringBase<char>::cEmptyString.cstr();
        nn::os::ThreadType* thread = getThread(1).getThread();

        s32 core_id;
        u64 affinity_mask;
        nn::os::GetThreadCoreMask(&core_id, &affinity_mask, thread);
        if (core_id == 1)
            core_name = "Core1";
        else if (core_id == 2)
            core_name = "Core2";

        nn::os::SetThreadCoreMask(thread, -1, u64(1) << core_id);
        mSensorName.format("%s:%s%s(%s)", name.cstr(), "HavokWorker", layer_name, core_name);
        nn::os::SetThreadNamePointer(thread, mSensorName.cstr());
        getThread(1).setJobQueue(nullptr);
    }
}

HavokWorkerThreadPool::~HavokWorkerThreadPool() = default;

}  // namespace ksys::phys
