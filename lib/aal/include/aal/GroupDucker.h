#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

namespace sead {
class Heap;
}

namespace aal {

class IDuckingSource;

/// Ducks the sounds of a group based on the state of a ducking source.
class GroupDucker : public sead::hostio::Node {
public:
    explicit GroupDucker(IDuckingSource* source);
    virtual ~GroupDucker();

    void initialize(sead::Heap* heap);
    void finalize();
    void calc();

private:
    // Members are not modelled in full yet; only the size is known from the allocation site.
    u8 _8[0x40];  // 0x08
};
static_assert(sizeof(GroupDucker) == 0x48, "aal::GroupDucker size mismatch");

}  // namespace aal
