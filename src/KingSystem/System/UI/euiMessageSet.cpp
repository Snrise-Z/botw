#include "KingSystem/System/UI/euiMessageSet.h"

namespace eui {

MessageSet::MessageSet() = default;

MessageString MessageSet::findMessage(const char* key) const {
    const s32 index = sead::LMS_GetTextIndexByLabel(mMessage, key);
    if (index < 0)
        return MessageString();

    const s32 length = calcTextSizeByIndex(index) >> 1;
    const char16_t* text = nullptr;
    if (static_cast<u32>(mTextNum) > static_cast<u32>(index))
        text = sead::LMS_GetText(mMessage, index);

    return MessageString(length, text);
}

MessageString MessageSet::tryFindMessage(const char* key) const {
    const s32 index = sead::LMS_GetTextIndexByLabel(mMessage, key);
    if (index < 0)
        return MessageString();

    const s32 length = calcTextSizeByIndex(index) >> 1;
    const char16_t* text = nullptr;
    if (static_cast<u32>(mTextNum) > static_cast<u32>(index))
        text = sead::LMS_GetText(mMessage, index);

    return MessageString(length, text);
}

bool MessageSet::hasMessage(const char* key) const {
    return sead::LMS_GetTextIndexByLabel(mMessage, key) >= 0;
}

}  // namespace eui
