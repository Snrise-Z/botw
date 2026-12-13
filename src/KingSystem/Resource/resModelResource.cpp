#include "KingSystem/Resource/resModelResource.h"
#include "KingSystem/Resource/resSystem.h"

namespace ksys::res {

/// Whether models should use the second texture archive layout.
static bool sUseTex2 = false;

// NON_MATCHING: register allocation differs throughout and the compiler keeps two extra calls to
// the (empty in release) assureTerminationImpl_ helper in the string-copy path. The size and the
// behaviour are identical.
void copyModelTexName(sead::BufferedSafeString& dst, const sead::SafeString& src) {
    s32 len = src.calcLength();
    const char* str = src.cstr();
    if (len >= 4 && str[len - 3] == '-' && str[len - 2] >= '0' && str[len - 2] <= '9' &&
        str[len - 1] >= '0' && str[len - 1] <= '9')
        len -= 3;

    dst.copy(src, len);
}

void setUseTex2(bool use) {
    if (sUseTex2 == use)
        return;

    sUseTex2 = use;
    clearAllCaches();
    stubbedLogFunction();
}

}  // namespace ksys::res
