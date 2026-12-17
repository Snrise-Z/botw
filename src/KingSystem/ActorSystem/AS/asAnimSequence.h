#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/System/DebugMessage.h"
#include "KingSystem/System/KingEditor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::as {

class ASList;

// Manages the fixed-size sequence pool used by actors. Singleton.
class AnimSequence : public sead::hostio::Node, public sead::IDisposer, public KingEditorComponent {
    SEAD_SINGLETON_DISPOSER(AnimSequence)

public:
    // Object allocated by init(); holds the sequences assigned to one actor.
    class SequenceHolder {
    public:
        SequenceHolder() = default;

    private:
        // Zero-initialised by AnimSequence::init(); none of them is read by the decompiled code
        // yet, so they keep their offset names.
        void* _0 = nullptr;
        sead::FixedSafeString<64> mName;
        u32 _60 = 0;
        bool _64 = false;
    };

    AnimSequence() = default;
    ~AnimSequence() override;

    const char* getName() const override { return "playskeltalanim"; }
    void syncData(char* data) override;

    void init(sead::Heap* heap);
    void drawScene(void* scene);

private:
    Sequence* mSequences = nullptr;  // 0x60
    /// The model whose animation sequences drawScene() updates; init() allocates a one-byte
    /// placeholder for it. Set together with mASList.
    void* mModel = nullptr;  // 0x68
    /// The AS list whose sequences drawScene() updates.
    ASList* mASList = nullptr;                       // 0x70
    DebugMessage mDebugMessage{"アニメシーケンス"};  // 0x78
    // Zero-initialised by createInstance(); neither is read by the decompiled code yet.
    void* _108 = nullptr;               // 0x108
    void* _110 = nullptr;               // 0x110
    SequenceHolder* mHolder = nullptr;  // 0x118
    /// Bit 0 selects whether drawScene() runs; zero-initialised as a whole word.
    u32 mFlags = 0;  // 0x120
};
KSYS_CHECK_SIZE_NX150(AnimSequence, 0x128);

}  // namespace ksys::as
