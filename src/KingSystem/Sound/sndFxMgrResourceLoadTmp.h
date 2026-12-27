#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"
#include "aal/FxReverbI3DL2ExpParamSetter.h"

namespace ksys::snd {

/// A single reverb preset loaded from the Fx settings. Stored in the FxMgr's temporary
/// resource list while a stage is being loaded.
class FxMgrResourceLoadTmp {
public:
    sead::SafeString mName = sead::SafeString::cEmptyString;  // 0x00
    aal::FxReverbI3DL2ExpParamSetter mParamSetter;  // 0x10
};
KSYS_CHECK_SIZE_NX150(FxMgrResourceLoadTmp, 0x58);

}  // namespace ksys::snd
