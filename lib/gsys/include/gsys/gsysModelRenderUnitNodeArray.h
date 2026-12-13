#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace gsys {

/// Array of the render unit nodes of a model.
class ModelRenderUnitNodeArray {
public:
    ModelRenderUnitNodeArray();
    virtual ~ModelRenderUnitNodeArray();

    bool initialize(int num, sead::Heap* heap);

private:
    /// One entry of the array.
    struct Node {
        Node() : _00(0), _08(0), _10(0) {}

        u64 _00;
        u64 _08;
        u64 _10;
    };
    KSYS_CHECK_SIZE_NX150(Node, 0x18);

    s32 mNumNodes;  // 0x08
    Node* mNodes;   // 0x10
};
KSYS_CHECK_SIZE_NX150(ModelRenderUnitNodeArray, 0x18);

}  // namespace gsys
