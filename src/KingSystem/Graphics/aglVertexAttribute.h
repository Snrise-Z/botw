#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

// Declaration for an agl type that is used by the game but is missing from the pinned agl
// submodule. Keep it here until agl gains it upstream.

namespace agl {

class VertexBuffer;

class VertexAttribute {
public:
    VertexAttribute();
    virtual ~VertexAttribute();

    /// Declares one vertex stream: the buffer it reads and the byte offset of its first element.
    void setVertexStream(s32 stream_idx, const VertexBuffer* vertex_buffer, u32 offset);
    void setUp();

private:
    u8 _08[0x1e0 - 0x8];
};
KSYS_CHECK_SIZE_NX150(VertexAttribute, 0x1e0);

}  // namespace agl
