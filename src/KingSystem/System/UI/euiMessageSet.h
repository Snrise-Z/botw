#pragma once

#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadMessageSetBase.h"

namespace eui {

/// A localized message set (.msbt) loaded from an archive.
class MessageSet : public sead::MessageSetBase {
public:
    MessageSet();
    ~MessageSet() override = default;

    MessageString findMessage(const char* key) const;
    MessageString tryFindMessage(const char* key) const;
    bool hasMessage(const char* key) const;
};
KSYS_CHECK_SIZE_NX150(MessageSet, 0x18);

}  // namespace eui
