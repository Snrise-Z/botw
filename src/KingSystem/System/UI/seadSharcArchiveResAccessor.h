#pragma once

#include <basis/seadTypes.h>
#include <resource/seadSharcArchiveRes.h>

namespace sead {

/// sead exposes the file count of a Sharc archive resource only through a protected member, so it
/// is made accessible here without changing the library.
class SharcArchiveResAccessor : public SharcArchiveRes {
public:
    s32 getFileCount() const { return mFATEntrys.size(); }
};

}  // namespace sead
