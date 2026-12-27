#include "KingSystem/Graphics/aglFxOccludedEffectMgr.h"

#include "KingSystem/Graphics/aglVertexAttribute.h"

namespace agl::fx {

// NON_MATCHING: the compiler delays clamping the preset type index until after it rejects
// a negative object index, just as in the effect lookup.
const OfxBase::PresetBase* OccludedEffectMgr::getPresetByIndex(int type_index, int index) const {
    const s32& type = mPresetType[type_index];
    auto* obj = index < 0 ? nullptr : mpEnvObjBuffer->getObject(type, index);
    return sead::DynamicCast<OfxBase::PresetBase>(obj);
}

namespace {

void setVertexStreams(VertexAttribute* attr, const VertexBuffer& buffer) {
    attr->setVertexStream(0, &buffer, 0);
    attr->setVertexStream(1, &buffer, 1);
    attr->setUp();
}

}  // namespace

void OccludedEffectMgr::getVertexAttrQuad(VertexAttribute* attr, sead::Heap* heap) const {
    attr->create(2, heap);
    setVertexStreams(attr, mQuadVertexBuffer);
}

void OccludedEffectMgr::getVertexAttrQuadDouble(VertexAttribute* attr, sead::Heap* heap) const {
    attr->create(2, heap);
    setVertexStreams(attr, mQuadVertexBufferDouble);
}

void OccludedEffectMgr::getVertexAttrOctagon(VertexAttribute* attr, sead::Heap* heap) const {
    attr->create(2, heap);
    setVertexStreams(attr, mOctagonVertexBuffer);
}

void OccludedEffectMgr::getVertexAttrOctagonDouble(VertexAttribute* attr, sead::Heap* heap) const {
    attr->create(2, heap);
    setVertexStreams(attr, mOctagonVertexBufferDouble);
}

}  // namespace agl::fx
