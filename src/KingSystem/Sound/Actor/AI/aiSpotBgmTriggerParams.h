#pragma once

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace ksys::snd {

inline void addSpotBgmString(act::ai::InlineParamPack& params, const sead::SafeString& key,
                             const sead::SafeString& value) {
    params.addPointer(const_cast<char*>(value.cstr()), key, AIDefParamType::String, -1);
}

}  // namespace ksys::snd
