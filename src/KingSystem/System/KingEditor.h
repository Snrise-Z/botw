#pragma once

#include <container/seadOffsetList.h>
#include <heap/seadDisposer.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace act {
class PlayerLink;
}

class KingEditorComponent {
public:
    virtual const char* getName() const = 0;
    virtual void syncData(char* data) = 0;

    void log(const char* message, void* x = {}, int y = {}) const;

    static constexpr size_t getListNodeOffset() { return offsetof(KingEditorComponent, mListNode); }

private:
    sead::ListNode mListNode;
};

// FIXME
class KingEditor {
    SEAD_SINGLETON_DISPOSER(KingEditor)
    KingEditor() = default;

public:
    void init(sead::Heap* heap);
    void calc();
    void registerComponent(KingEditorComponent* component);
    void log(const char* system, const char* message, void* = {}, int = {});

    /// 0 while the editor is inactive; non-zero once debug features such as syncing game data
    /// (gdt::Manager::syncStart) and actor creation failure logging are enabled.
    u32 getState() const { return mState; }

private:
    sead::OffsetList<KingEditorComponent> mComponents;  // 0x20
    sead::ListNode mListNode;                           // 0x38
    sead::CriticalSection mCS;                          // 0x48
    u32 mState = 0;                                     // 0x88
    u32 _8c = 0;                                        // 0x8c
    void* _90 = nullptr;                                // 0x90
    u32 _98 = 0;                                        // 0x98
    void* _a0 = nullptr;                                // 0xa0
    void* _a8 = nullptr;                                // 0xa8
    act::PlayerLink* mPlayerLink = nullptr;             // 0xb0
    bool _b8 = false;                                   // 0xb8
};
KSYS_CHECK_SIZE_NX150(KingEditor, 0xc0);

}  // namespace ksys
