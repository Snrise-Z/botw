#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for an agl type that is used by the game but is missing from the pinned agl
// submodule. Keep it here until agl gains it upstream.

namespace sead {
class Heap;
}

namespace agl {

class DrawContext;
class VertexBuffer;

class VertexAttribute {
public:
    VertexAttribute();
    virtual ~VertexAttribute();

    void create(u32 num_attr, sead::Heap* heap);
    void cleanUp();
    void setVertexStream(s32 index, const VertexBuffer* buffer, u32 offset);
    void setUp();
    void destroy();
    void activate(DrawContext* draw_context) const;

private:
    u8 _08[0x1e0 - 0x8];
};
KSYS_CHECK_SIZE_NX150(VertexAttribute, 0x1e0);

}  // namespace agl
