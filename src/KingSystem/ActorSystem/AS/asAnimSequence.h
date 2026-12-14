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
    void* _108 = nullptr;                            // 0x108
    void* _110 = nullptr;                            // 0x110
    SequenceHolder* mHolder = nullptr;               // 0x118
    // Bit 0 selects whether drawScene() runs; zeroed as one 32-bit word in the original.
    u8 mFlags = 0;  // 0x120
    u8 _121 = 0;    // 0x121
    u8 _122 = 0;    // 0x122
    u8 _123 = 0;    // 0x123
};
KSYS_CHECK_SIZE_NX150(AnimSequence, 0x128);

}  // namespace ksys::as
