#include <utility/aglPrimitiveShape.h>

#include <math/seadMathCalcCommon.h>

namespace agl::utl {

namespace {

using Vertex = PrimitiveShape::Vertex;

void setUpVertexBuffer(VertexBuffer* buffer, const GPUMemAddr<Vertex>& addr, s32 vertex_count) {
    buffer->setUpBuffer(addr.getVoidAddr(), sizeof(Vertex), sizeof(Vertex) * vertex_count);
    buffer->setUpStream(0, VertexStreamFormat::cVertexStreamFormat_R32_G32_B32_float, 0, false);
    buffer->setUpStream(1, VertexStreamFormat::cVertexStreamFormat_R32_G32_B32_float,
                        sizeof(sead::Vector3f), false);
    buffer->setUpStream(2, VertexStreamFormat::cVertexStreamFormat_R32_G32_float,
                        sizeof(sead::Vector3f) * 2, false);
}

void setUpIndexStream(IndexStream* stream, const GPUMemAddr<u16>& addr, u32 count,
                      NVNdrawPrimitive primitive) {
    stream->setUpStream_(addr.getVoidAddr(), cIndexStreamFormat_U16, count);
    stream->setDrawPrimitive(primitive);
}

constexpr u32 getStep(PrimitiveShape::Quality quality) {
    return 1u << (u32(quality) & 0x1f);
}

// Both sphere meshes use rings of latitude. Only the full sphere has a lower pole.
inline u32 countSphereIndices(u32 slices, u32 rings, u32 poles, PrimitiveShape::DrawType draw_type,
                              u32 step) {
    u32 count = 0;
    switch (draw_type) {
    case PrimitiveShape::DrawType::Solid:
        for (u32 i = 0; i < slices; i += step)
            count += 3 * poles;
        for (u32 j = 0; j < rings - 1; j += step) {
            for (u32 i = 0; i < slices; i += step)
                count += 6;
        }
        break;
    case PrimitiveShape::DrawType::Wired:
        // A spoke per pole and the last ring's edge, then two edges per quad.
        for (u32 i = 0; i < slices; i += step)
            count += 2 * (poles + 1);
        for (u32 j = 0; j < rings - 1; j += step) {
            for (u32 i = 0; i < slices; i += step)
                count += 4;
        }
        break;
    case PrimitiveShape::DrawType::Points:
        for (u32 j = 0; j < rings; j += step) {
            for (u32 i = 0; i < slices; i += step)
                count += 2;
        }
        count += poles;
        break;
    }
    return count;
}

}  // namespace

// NON_MATCHING: The compiler pairs position and texture coordinate stores instead of packing
// the normal with the zero Z coordinate, and groups the center vertex constants differently.
void PrimitiveShape::setupVtxBufferCircle(VertexBuffer* buffer, GPUMemAddr<Vertex> addr,
                                          u32 slice_num) {
    auto* vertices = reinterpret_cast<Vertex*>(addr.getAlignmentAddress());
    const s32 vertex_count = s32(slice_num + 1);
    for (u32 i = 0; i < slice_num; ++i) {
        const f32 angle = static_cast<f32>(i) * sead::Mathf::pi2() / static_cast<f32>(slice_num);
        const f32 x = sead::Mathf::cos(angle) * 0.5f;
        const f32 y = sead::Mathf::sin(angle) * 0.5f;
        vertices[i] = {{x, y, 0.0f}, {0.0f, 0.0f, 1.0f}, {x + 0.5f, 0.5f - y}};
    }
    vertices[slice_num] = {{0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.5f, 0.5f}};
    setUpVertexBuffer(buffer, addr, vertex_count);
}

// NON_MATCHING: The masked quality step is computed before the draw mode switch, and each
// branch stores its own primitive type rather than sharing the final store.
template <typename T>
void PrimitiveShape::setupIdxStreamCircle_(IndexStream* stream, GPUMemAddr<T> addr, u32 slice_num,
                                           DrawType draw_type, Quality quality) {
    auto* indices = reinterpret_cast<T*>(addr.getAlignmentAddress());
    const u32 step = getStep(quality);
    s32 count = 0;
    switch (draw_type) {
    case DrawType::Solid:
        for (u32 i = 0; i < slice_num; i += step) {
            indices[count++] = T(slice_num);
            indices[count++] = T(i);
            indices[count++] = T((i + step) % slice_num);
        }
        setUpIndexStream(stream, addr, count, NVN_DRAW_PRIMITIVE_TRIANGLES);
        break;
    case DrawType::Wired:
        for (u32 i = 0; i < slice_num; i += step) {
            indices[count++] = T(slice_num);
            indices[count++] = T(i);
            indices[count++] = T(i);
            indices[count++] = T((i + step) % slice_num);
        }
        setUpIndexStream(stream, addr, count, NVN_DRAW_PRIMITIVE_LINES);
        break;
    case DrawType::Points:
        for (u32 i = 0; i < slice_num; i += step)
            indices[count++] = T(i);
        setUpIndexStream(stream, addr, count, NVN_DRAW_PRIMITIVE_POINTS);
        break;
    }
}

template void PrimitiveShape::setupIdxStreamCircle_<u16>(IndexStream*, GPUMemAddr<u16>, u32,
                                                         DrawType, Quality);

// NON_MATCHING: The compiler reuses the masked step for both caps and all bands and
// moves the zero-slice loops after the regular counting paths.
u32 PrimitiveShape::calcIdxArrayNumSphere_(u32 slice_num, u32 stack_num, DrawType draw_type,
                                           Quality quality) {
    return countSphereIndices(slice_num, stack_num, 2, draw_type, getStep(quality));
}

// NON_MATCHING: The step is masked once before selecting the cap and band counts, and
// the empty-slice paths for the half-stack loops are laid out in a different order.
u32 PrimitiveShape::calcIdxArrayNumHemisphere_(u32 slice_num, u32 stack_num, DrawType draw_type,
                                               Quality quality) {
    return countSphereIndices(slice_num, stack_num / 2 + 1, 1, draw_type, getStep(quality));
}

// NON_MATCHING: The north pole index is saved across the latitude loop. The compiler also
// schedules the sine product, normal and UV stores and the pole constants differently.
void PrimitiveShape::setupVtxBufferSphere(VertexBuffer* buffer, GPUMemAddr<Vertex> addr,
                                          u32 slice_num, u32 stack_num) {
    auto* vertices = reinterpret_cast<Vertex*>(addr.getAlignmentAddress());
    const u32 south = slice_num * stack_num;
    const u32 north = south + 1;
    const s32 vertex_count = s32(north + 1);
    for (u32 j = 0; j < stack_num; ++j) {
        const f32 latitude =
            (static_cast<f32>(j + 1) / (static_cast<f32>(stack_num) + 1.0f) - 0.5f) *
            sead::Mathf::pi();
        const f32 y = 0.5f * sead::Mathf::sin(latitude);
        const f32 radius = 0.5f * sead::Mathf::cos(latitude);
        for (u32 i = 0; i < slice_num; ++i) {
            const f32 angle =
                static_cast<f32>(i) * sead::Mathf::pi2() / static_cast<f32>(slice_num);
            const f32 x = radius * sead::Mathf::cos(angle);
            const f32 z = radius * sead::Mathf::sin(angle);
            const sead::Vector3f position(x, y, z);
            vertices[s32(j * slice_num + i)] = {position, position * 2.0f, {x + 0.5f, z + 0.5f}};
        }
    }
    vertices[s32(south)] = {{0.0f, -0.5f, 0.0f}, {0.0f, -1.0f, 0.0f}, {0.5f, 0.5f}};
    vertices[s32(north)] = {{0.0f, 0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.5f, 0.5f}};
    setUpVertexBuffer(buffer, addr, vertex_count);
}

// NON_MATCHING: The step and pole indices are shared across draw modes. The wireframe
// bands precede the solid bands in the generated code and the primitive stores are split.
template <typename T>
void PrimitiveShape::setupIdxStreamSphere_(IndexStream* stream, GPUMemAddr<T> addr, u32 slice_num,
                                           u32 stack_num, DrawType draw_type, Quality quality) {
    auto* indices = reinterpret_cast<T*>(addr.getAlignmentAddress());
    const u32 step = getStep(quality);
    const u32 south = stack_num * slice_num;
    const u32 north = south + 1;
    const u32 last = (stack_num - 1) * slice_num;
    const auto next_ring = [=](u32 j) {
        return u32(sead::Mathi::min(s32(j + step), s32(stack_num - 1))) * slice_num;
    };
    s32 count = 0;
    switch (draw_type) {
    case DrawType::Solid:
        for (u32 i = 0; i < slice_num; i += step) {
            indices[count++] = T(south);
            indices[count++] = T(i);
            indices[count++] = T((i + step) % slice_num);
        }
        for (u32 j = 0; j < stack_num - 1; j += step) {
            const u32 lower = j * slice_num;
            const u32 upper = next_ring(j);
            for (u32 i = 0; i < slice_num; i += step) {
                const u32 next = (i + step) % slice_num;
                indices[count++] = T(lower + i);
                indices[count++] = T(upper + i);
                indices[count++] = T(lower + next);
                indices[count++] = T(upper + i);
                indices[count++] = T(upper + next);
                indices[count++] = T(lower + next);
            }
        }
        for (u32 i = 0; i < slice_num; i += step) {
            indices[count++] = T(north);
            indices[count++] = T(last + (i + step) % slice_num);
            indices[count++] = T(last + i);
        }
        setUpIndexStream(stream, addr, count, NVN_DRAW_PRIMITIVE_TRIANGLES);
        break;
    case DrawType::Wired:
        for (u32 i = 0; i < slice_num; i += step) {
            const u32 next = (i + step) % slice_num;
            indices[count++] = T(south);
            indices[count++] = T(i);
            indices[count++] = T(north);
            indices[count++] = T(last + next);
            indices[count++] = T(last + next);
            indices[count++] = T(last + i);
        }
        for (u32 j = 0; j < stack_num - 1; j += step) {
            const u32 lower = j * slice_num;
            const u32 upper = next_ring(j);
            for (u32 i = 0; i < slice_num; i += step) {
                indices[count++] = T(lower + i);
                indices[count++] = T(lower + (i + step) % slice_num);
                indices[count++] = T(lower + i);
                indices[count++] = T(upper + i);
            }
        }
        setUpIndexStream(stream, addr, count, NVN_DRAW_PRIMITIVE_LINES);
        break;
    case DrawType::Points:
        for (u32 j = 0; j < stack_num; j += step) {
            const u32 lower = j * slice_num;
            const u32 upper = next_ring(j);
            for (u32 i = 0; i < slice_num; i += step) {
                indices[count++] = T(lower + (i + step) % slice_num);
                indices[count++] = T(upper + i);
            }
        }
        indices[count++] = T(south);
        indices[count++] = T(north);
        setUpIndexStream(stream, addr, count, NVN_DRAW_PRIMITIVE_POINTS);
        break;
    }
}

template void PrimitiveShape::setupIdxStreamSphere_<u16>(IndexStream*, GPUMemAddr<u16>, u32, u32,
                                                         DrawType, Quality);

}  // namespace agl::utl
