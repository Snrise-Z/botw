#include "aal/NamedObj.h"

namespace aal {

void NamedObj::setObjName(const sead::SafeStringBase<char>& name) {
    mObjName = name;
}

}  // namespace aal
