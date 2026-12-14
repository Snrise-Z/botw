#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"

namespace aal {

class AttenuationCullingReader;

/// A culling component: describes the distance at which a sound is culled.
class AttenuationCulling : public FixedNamedObj<32>, public sead::hostio::Node {
public:
    AttenuationCulling(const sead::SafeStringBase<char>& name);

    void setupFromResourceReader(const AttenuationCullingReader& reader);

private:
    u8 _58[0x28];  // 0x58
};
KSYS_CHECK_SIZE_NX150(AttenuationCulling, 0x80);

}  // namespace aal
