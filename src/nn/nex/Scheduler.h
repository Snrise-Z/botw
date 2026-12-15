#pragma once

#include <nn/nex/RefCountedObject.h>
#include <nn/nex/RootObject.h>
#include <nn/nex/SystemError.h>
#include <nn/nex/ThreadVariable.h>
#include <nn/types.h>

namespace nn::nex {

/// Whether the registry keeps a separate entry per thread.
extern bool s_UseThreadInstances;
/// The index of the registry entry that belongs to the calling thread.
extern ThreadVariable<u32>* s_ThreadInstances;

class InstanceHolder;

/// Record of the NEX instance registry that belongs to one class.
class InstanceControl : public RefCountedObject {
public:
    /// Returns the object that owns the instance slots of the class, or nullptr.
    InstanceHolder* getHolder() const { return mHolder; }

private:
    InstanceHolder* mHolder;  // 0x10
};

/// Owns the instances of one NEX class.
class InstanceHolder : public RefCountedObject {
public:
    /// Returns the registered instance of the class, or nullptr.
    RootObject* getInstance() const { return mInstance; }

private:
    RootObject* mInstance;  // 0x10
};

/// Registry of the NEX objects that have an instance per thread.
class InstanceTable {
public:
    /// Entry of the registry that holds the control of one class.
    class Entry {
    private:
        u8 _00[0x20];

    public:
        InstanceControl* mControl;  // 0x20
    };

    /// The per-thread part of the registry.
    class EntryList {
    public:
        Entry* get(u32 index) const {
            if (__builtin_expect(index >= size(), false))
                SystemError::SignalError("D:/home/Cafe/U-King/trunk/Game/Lib/NintendoSDK-NEX/"
                                         "Include\\OnlineCore/src/Core/"
                                         "InstanceTable.h",
                                         0x47, 0xe0000003, 0);
            return mEntries[index];
        }
        size_t size() const { return static_cast<size_t>(mEnd - mEntries); }

    private:
        Entry** mEntries;  // 0x00
        Entry** mEnd;      // 0x08
    };

    /// Returns the instance of type `T` that belongs to the calling thread, or nullptr when the
    /// type has not been registered.
    template <typename T>
    static T* GetInstance() {
        InstanceControl** control = &s_Instance.mDefaultControl;
        if (s_UseThreadInstances) {
            const u32 index = s_ThreadInstances->GetRef();
            if (index != 0)
                control = &s_Instance.mControls->get(index)->mControl;
        }

        InstanceControl* instanceControl = *control;
        if (!instanceControl)
            return nullptr;
        InstanceHolder* holder = instanceControl->getHolder();
        if (!holder)
            return nullptr;
        return static_cast<T*>(holder->getInstance());
    }

    static InstanceTable s_Instance;

private:
    u8 _00[0x28];
    InstanceControl* mDefaultControl;  // 0x28
    u8 _30[0x90 - 0x30];
    EntryList* mControls;  // 0x90
};

/// Dispatches the jobs that are queued on a NEX worker thread.
class Scheduler : public RootObject {
public:
    ~Scheduler() override;

    /// Returns the scheduler that belongs to the calling thread.
    static Scheduler* GetInstance() { return InstanceTable::GetInstance<Scheduler>(); }

    /// Dispatches the jobs that are ready, waiting for the dispatched jobs for up to `timeout`
    /// milli-seconds unless it is -1. `flags` is a bit mask that selects how the call waits.
    bool Dispatch(u32 timeout, u32 flags);
};

}  // namespace nn::nex
