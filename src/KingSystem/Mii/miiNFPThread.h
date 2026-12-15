#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <nn/nfp/nfp_types.h>
#include <nn/os.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadThread.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::mii {

/// Worker thread that drives the NFC/amiibo ("NFP") reader and keeps its result buffers.
class NFPThread : public sead::Thread {
public:
    NFPThread(sead::Heap* heap, s32 stack_size, s32 priority);
    ~NFPThread() override;

    void waitDone() override;

    /// State of one NFC reader device the thread has enumerated.
    struct Device {
        Device() {
            mActivationEvent.state = nn::os::SystemEventType::State_NotInitialized;
            mDeactivationEvent.state = nn::os::SystemEventType::State_NotInitialized;
            mActivationEventAttached = false;
            mDeactivationEventAttached = false;
        }

        nn::os::SystemEventType mActivationEvent;               // 0x00
        nn::os::SystemEventType mDeactivationEvent;             // 0x30
        bool mActivationEventAttached;                          // 0x60
        bool mDeactivationEventAttached;                        // 0x61
        u16 _62;                                                // 0x62
        nn::nfp::DeviceHandle mHandle __attribute__((packed));  // 0x64
        s32 mNpadId;                                            // 0x6c
    };

    /// The four devices the thread tracks. The destructor releases the events.
    class Devices {
    public:
        ~Devices() __attribute__((noinline));

        Device mDevices[4];  // 0x00
    };

private:
    /// Raw application area read from the amiibo.
    struct ApplicationArea {
        u8 mData[0x100];  // 0x00
        u32 mSize;        // 0x100
    };

    /// Data of the amiibo tag currently being scanned.
    struct TagData {
        sead::FixedSafeString<48> mName;  // 0x00
        u64 mValue;                       // 0x48
        u8 mMiiData[0x30];                // 0x50
        u8 mReserved[0x10];               // 0x80
    };

    /// Model information of the amiibo currently being scanned.
    struct AmiiboInfo {
        u32 mCharacterIdEnumIndex;  // 0x00
        u8 mAmiiboType;             // 0x04
        u8 _5[3];                   // 0x05
        u32 mAmiiboIdEnumIndex;     // 0x08
        u8 mSeries;                 // 0x0c
        u8 mModelInfo[0x39];        // 0x0d
        u32 _46;                    // 0x46
        u16 _4a;                    // 0x4a
        u8 _4c;                     // 0x4c
    };

    /// Buffer of queued commands, consumed by the message loop.
    struct CommandQueue {
        CommandQueue() : mCommands{}, mCount(0), mIndex(0) {}

        u32 mCommands[16];  // 0x00
        u32 mCount;         // 0x40
        u32 mIndex;         // 0x44
    };

    class Listener;
    class Observer;

    void calc_(sead::MessageQueue::Element msg) override;
    bool quit();

    s32 mCurrentDeviceId;                     // 0xfc
    u32 mLastError;                           // 0x100
    sead::CriticalSection mCommandQueueLock;  // 0x108
    CommandQueue mCommandQueue;               // 0x148
    u32 mState = 0;                           // 0x190
    u16 mFlags = 0;                           // 0x194
    TagData* mTagData;                        // 0x198
    AmiiboInfo* mAmiiboInfo;                  // 0x1a0
    ApplicationArea* mApplicationArea;        // 0x1a8
    u32* mSinTable;                           // 0x1b0
    sead::FixedSafeString<48> mTagName;       // 0x1b8
    sead::OffsetList<Listener> mListeners;    // 0x200
    sead::OffsetList<Observer> mObservers;    // 0x218
    sead::CriticalSection mDeviceLock;        // 0x230
    s32 mSelectedDeviceIndex;                 // 0x270
    Devices mDevices;                         // 0x278
    u32 mPadAmiiboIdEnumIndex[3];             // 0x438

    /// Read by the message loop to know whether the device list was already refreshed.
    static bool sDevicesListed;
};
KSYS_CHECK_SIZE_NX150(NFPThread, 0x448);

}  // namespace ksys::mii
