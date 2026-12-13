#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;

/// Base class of the localized message sets.
///
/// NOTE: lib/sead does not declare sead::MessageSetBase yet, so the layout needed here is
/// declared locally. The methods are not decompiled yet; only the layout is relevant.
class MessageSetBase {
public:
    virtual ~MessageSetBase();

    bool initialize(void* data, sead::Heap* heap);

    void* mMessage;  // 0x08
    s32 mTextNum;    // 0x10
};
KSYS_CHECK_SIZE_NX150(MessageSetBase, 0x18);
}  // namespace sead

namespace eui {

/// A localized message set (.msbt) loaded from an archive.
class MessageSet : public sead::MessageSetBase {
public:
    MessageSet();
    ~MessageSet() override;

    MessageString findMessage(const char* key) const;
    MessageString tryFindMessage(const char* key) const;
    bool hasMessage(const char* key) const;
};
KSYS_CHECK_SIZE_NX150(MessageSet, 0x18);

}  // namespace eui
