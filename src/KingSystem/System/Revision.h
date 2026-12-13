#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

class Revision final : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(Revision)
    Revision() = default;

public:
    void init(sead::Heap* heap);
    void loadInfo();

    void* get28() const { return _28; }
    int getResourceVer() const { return mResourceVer; }
    int getProgramVer() const { return mProgramVer; }
    const sead::SafeString* getBuilderName() const { return mBuilderName; }
    const sead::SafeString* getStageSelectName() const { return mStageSelectName; }
    int get48() const { return _48; }
    /// Returned as an int because it is passed to sead::RegionLanguageID::text_.
    int getRegionLanguageID() const { return mRegionLanguageID; }

private:
    void* _28{};                                 // 0x28
    int mResourceVer = -1;                       // 0x30
    int mProgramVer = -1;                        // 0x34
    const sead::SafeString* mBuilderName{};      // 0x38
    const sead::SafeString* mStageSelectName{};  // 0x40
    int _48 = -1;                                // 0x48
    int mRegionLanguageID = 0;                   // 0x4c
};
KSYS_CHECK_SIZE_NX150(Revision, 0x50);

}  // namespace ksys
