#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

namespace agl::lyr {

/// A draw method that can be registered with a layer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the layout and interface the decompiled callers need.
class DrawMethod : public sead::IDisposer {
public:
    DrawMethod() {
        mType = 0;
        mPriority = 0;
        mFlags = 1;
    }
    virtual ~DrawMethod();

    static s32 compare(const DrawMethod* a, const DrawMethod* b);

    sead::SafeString mName;  // 0x20
    s32 mType;               // 0x30
    s32 mPriority;           // 0x34
    s32 mFlags;              // 0x38

    /// The callback that is run when this draw method is executed: a sead::Delegate1<Owner, s32>
    /// that the owner of the method creates here. It is only four-byte aligned in the original.
    u8 mCallback[0x20];  // 0x3c
};

}  // namespace agl::lyr
