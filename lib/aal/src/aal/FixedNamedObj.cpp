#include "aal/FixedNamedObj.h"

namespace aal {

template <s32 L>
void FixedNamedObj<L>::setObjName(const sead::SafeStringBase<char>& name) {
    mFixedName = name;
    mObjName = mFixedName;
}

template class FixedNamedObj<32>;

}  // namespace aal
