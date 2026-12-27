#include "KingSystem/Graphics/aglOcclusionQueryBoundBox3f.h"
#include "KingSystem/Graphics/aglOcclusionQuerySphere3f.h"

#include <common/aglDrawContext.h>
#include <common/aglShaderProgram.h>
#include <cull/aglOcclusionQueryDrawer.h>
#include <detail/aglShaderHolder.h>
#include <detail/aglUniformBlock.h>
#include <driver/aglGraphicsDriverMgr.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <utility/aglPrimitiveShape.h>
#include <utility/aglVertexAttributeHolder.h>

namespace agl::cull {

namespace {

constexpr s32 cOcclusionQueryProgramIndex = 112;

ShaderProgram* getQueryProgram() {
    return detail::ShaderHolder::instance()->getShaderProgram(cOcclusionQueryProgramIndex);
}

void bindQueryBlock(DrawContext* context, const UniformBlock& block, s32 index,
                    const UniformBlockLocation& location) {
    const u64 address = nvnBufferGetAddress(block.getBufferObj()) +
                        (block.mViewIndex * block.mViewStride + index) * block.mStride;
    block.setUniform(context, reinterpret_cast<u64>(&address), location, 0, block.mSize);
}

void drawQueryIndices(DrawContext* context, const IndexStream& stream, bool as_points = false) {
    const u32 count = stream.getNumIndices();
    if (count == 0)
        return;
    const auto primitive = as_points ? NVN_DRAW_PRIMITIVE_POINTS : stream.getDrawPrimitive();
    NVNcommandBuffer* command_buffer = context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
    const NVNbufferAddress address = nvnBufferGetAddress(stream.getBufferObj());
    nvnCommandBufferDrawElements(command_buffer, primitive,
                                 static_cast<NVNindexType>(stream.getFormat()), count, address);
}

}  // namespace

s32 OcclusionQueryBoundBox3f::getType() const {
    return 0;
}

void OcclusionQueryBoundBox3f::calcGPU(UniformBlock* block, s32 index) const {
    const auto size = mBounds.getMax() - mBounds.getMin();
    const auto center = (mBounds.getMax() + mBounds.getMin()) * 0.5f;
    sead::Vector4f param(center.x, center.y, center.z, 0.0f);
    block->setData_(block->mGpuAddr + block->mStride * index, 0, &param, 0, 1);
    param.set(size.x, size.y, size.z, 0.0f);
    block->setData_(block->mGpuAddr + block->mStride * index, 1, &param, 0, 1);
}

bool OcclusionQueryBoundBox3f::isInside_(const sead::Vector3f& pos) const {
    return mBounds.isInside(pos);
}

void OcclusionQueryBoundBox3f::drawIndexStream(DrawContext* context, s32, const UniformBlock& block,
                                               s32 index) const {
    const auto* program = getQueryProgram()->getVariation(getType());
    bindQueryBlock(context, block, index, program->getUniformBlockLocation(1));
    const auto& stream =
        utl::PrimitiveShape::instance()->getCubeIdxStream(utl::PrimitiveShape::DrawType::Solid);
    drawQueryIndices(context, stream);
}

s32 OcclusionQuerySphere3f::getType() const {
    return 1;
}

void OcclusionQuerySphere3f::calcGPU(UniformBlock* block, s32 index) const {
    const auto& center = mSphere.getCenter();
    const sead::Vector4f param(center.x, center.y, center.z, 2.0f * mSphere.getRadius());
    block->setData_(block->mGpuAddr + block->mStride * index, 0, &param, 0, 1);
}

bool OcclusionQuerySphere3f::isInside_(const sead::Vector3f& pos) const {
    const auto delta = pos - mSphere.getCenter();
    return delta.squaredLength() < mSphere.getRadius() * mSphere.getRadius();
}

void OcclusionQuerySphere3f::loadTypeData(DrawContext* context, const UniformBlock& block) const {
    const auto* program = getQueryProgram()->getVariation(getType());
    program->activate(context, true);
    bindQueryBlock(context, block, 0, program->getUniformBlockLocation(0));
    utl::VertexAttributeHolder::instance()->getSpherePositionAttribute().activate(context);
}

void OcclusionQuerySphere3f::drawIndexStream(DrawContext* context, s32 quality,
                                             const UniformBlock& block, s32 index) const {
    const auto* program = getQueryProgram()->getVariation(getType());
    bindQueryBlock(context, block, index, program->getUniformBlockLocation(2));
    const auto& stream = utl::PrimitiveShape::instance()->getSphereIdxStream(
        static_cast<utl::PrimitiveShape::Quality>(quality), utl::PrimitiveShape::DrawType::Points);
    drawQueryIndices(context, stream);
}

// NON_MATCHING: The shift count is masked explicitly and the view bit stays in a register.
void OcclusionQueryDrawer::draw_(DrawContext* context, s32 view_index, bool is_counter) const {
    const auto& view = u32(view_index) < mNumViews ? mViewData[view_index] : mViewData[0];
    driver::GraphicsDriverMgr::instance()->setPointSize(context, mPointSize);
    const auto* shape = utl::PrimitiveShape::instance();
    auto commands = context->getCommandBuffer()->ToData();
    s32 last_type = -1;
    s32 index = 0;
    for (auto it = mQueries.begin(), end = mQueries.end(); it != end; ++it, ++index) {
        if (!(it->mValidMask & (1u << (u32(view_index) & 0x1f))))
            continue;
        if (is_counter)
            nvnCommandBufferResetCounter(commands->pNvnCommandBuffer,
                                         NVN_COUNTER_TYPE_SAMPLES_PASSED);

        if (it->isInside_(view.mPosition)) {
            // When the camera is inside, use the dedicated point variation instead of the volume.
            const auto* program = getQueryProgram()->getVariation(3);
            utl::VertexAttributeHolder::instance()->getSpherePositionAttribute().activate(context);
            program->activate(context, true);
            const auto& cube = shape->getCubeIdxStream(utl::PrimitiveShape::DrawType::Solid);
            drawQueryIndices(context, cube, true);
            last_type = -1;
        } else {
            if (last_type != it->getType()) {
                it->loadTypeData(context, view.mBlock);
                last_type = it->getType();
            }
            it->drawIndexStream(context, mQueryStride, mBlock, index);
        }
        if (is_counter) {
            NVNcommandBuffer* command_buffer = commands->pNvnCommandBuffer;
            const auto& query = *it;
            const NVNbufferAddress address =
                nvnBufferGetAddress(&query.getBufferObj()) + query.mCounterIndex * 0x20;
            nvnCommandBufferReportCounter(command_buffer, NVN_COUNTER_TYPE_SAMPLES_PASSED, address);
        }
    }
    nvnCommandBufferBarrier(commands->pNvnCommandBuffer, NVN_BARRIER_ORDER_PRIMITIVES_BIT);
}

}  // namespace agl::cull
