#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/SpeakerBalanceUnifier.h"

namespace sead {
class Heap;
}

namespace aal {

class UnifierSpeakerBalanceTable;

/// Owns the speaker balance unifiers used by both the final mix and spatial sources.
class SpeakerBalanceUnifierMgr : public sead::hostio::Node {
public:
    struct InitializeArg {
        s32 mUnifierNum;  // 0x00
    };

    SpeakerBalanceUnifierMgr();
    ~SpeakerBalanceUnifierMgr();

    void initialize(const InitializeArg& arg, sead::Heap* heap);
    void finalize();

    /// Recomputes the speaker balance from the currently selected interiors.
    void setupInteriorSize();
    void calc();

    void setupUnifierSpeakerBalanceTable();
    void setRegisterCullingDistance(f32 distance);

    SpeakerBalanceUnifier* allocSpeakerBalanceUnifier(const sead::SafeStringBase<char>& name,
                                                      sead::Heap* heap);
    void freeSpeakerBalanceUnifier(SpeakerBalanceUnifier* unifier);

private:
    friend class SpeakerBalanceUnifier;
    friend class SpeakerBalanceUnifierArea;

    bool mInitialized;                                     // 0x08
    sead::PtrArray<SpeakerBalanceUnifier> mUnifiers;       // 0x10
    sead::OffsetList<SpeakerBalanceUnifier> mUnifierList;  // 0x20
    UnifierSpeakerBalanceTable* mTable;                    // 0x38
    f32* mInteriorSizeTable;                               // 0x40
    s32 mNumInteriorMax;                                   // 0x48
    f32 mRegisterCullingDistance;                          // 0x4c
    s8 mInteriorNum;                                       // 0x50
    u8 _51[3];                                             // 0x51
    sead::CriticalSection mCriticalSection;                // 0x58
    bool mListenerDirectivityEnabled;                      // 0x98
    u8 _99[3];                                             // 0x99
    f32 mCullingDistanceNear;                              // 0x9c
    f32 mCullingDistanceFar;                               // 0xa0
    f32 mSpeakerBalanceMoveStep;                           // 0xa4
    f32 mEnvFxMoveStep;                                    // 0xa8
    f32 mDistFilterMoveStep;                               // 0xac
    f32 mSpread;                                           // 0xb0
    sead::BitFlag8 mFlags;                                 // 0xb4
    u8 _b5[3];                                             // 0xb5
    sead::FixedSafeString<32> mName;                       // 0xb8
    u64 mCalcStartTick;                                    // 0xf0
    u64 mCalcElapsedTicks;                                 // 0xf8
    u32 mCalcTicksMax;                                     // 0x100
    u8 _104[4];                                            // 0x104
};
KSYS_CHECK_SIZE_NX150(SpeakerBalanceUnifierMgr, 0x108);

}  // namespace aal
