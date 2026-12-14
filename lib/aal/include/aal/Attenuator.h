#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"

namespace sead {
class Heap;
}

namespace aal {

class Curve;
enum class DistanceParamTarget : s32;

/// An attenuation preset: the curve, directivity and culling components that decide how a sound
/// is attenuated with distance.
class Attenuator : public FixedNamedObj<32>, public sead::hostio::Node {
public:
    Attenuator(const sead::SafeStringBase<char>& name);
    ~Attenuator() override;

    static Attenuator* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    bool initialize(sead::Heap* heap);
    void finalize();
    void destroy();

    void setCurve(DistanceParamTarget target, Curve* curve);

private:
    u8 _58[0x100];  // 0x58
};
KSYS_CHECK_SIZE_NX150(Attenuator, 0x158);

}  // namespace aal
