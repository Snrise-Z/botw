#include "gsys/gsysIModelProcedural.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <new>
#include <prim/seadSafeString.h>

namespace gsys {

IModelProcedural::IModelProcedural() : mViewNum(1), mRenderUnitNum(0), mRenderUnits(nullptr) {}

IModelProcedural::~IModelProcedural() {
    if (mRenderUnits) {
        delete[] mRenderUnits;
        mRenderUnits = nullptr;
        mRenderUnitNum = 0;
    }
}

sead::SafeString IModelProcedural::getName() const {
    return sead::SafeString("gsys::IModelProcedural");
}

int IModelProcedural::getMaterialNum() const {
    return mRenderUnitNum;
}

int IModelProcedural::getShapeNum() const {
    return mRenderUnitNum;
}

int IModelProcedural::getViewNum() const {
    return mViewNum;
}

// NON_MATCHING: the register allocation of the render unit array construction differs (the
// original keeps more values live across the construction loop); the logic and the constructed
// render units are identical.
void IModelProcedural::initializeModelProcedural(int render_unit_num, int view_num,
                                                 sead::Heap* heap) {
    if (render_unit_num >= 1) {
        ModelRenderUnitProcedural* units =
            new (heap, 8, std::nothrow) ModelRenderUnitProcedural[render_unit_num];
        if (units) {
            mRenderUnitNum = render_unit_num;
            mRenderUnits = units;
        }
    }

    mViewNum = view_num;

    const u64 count = mRenderUnitNum;
    ModelRenderUnitProcedural* unit = mRenderUnits;
    for (u64 i = 0; i < count; ++i, ++unit)
        unit->initialize(this, i, heap);

    setUpModelUnit(heap);
    setLodThreshold(-1.0f, -1, mNumLods - 1);
    mShapeNum = 1000;
}

void IModelProcedural::setProcedualPassName(int index, const sead::SafeStringBase<char>& name) {
    getRenderUnit(index)->mName = name;
}

void IModelProcedural::setProcedualPassPriority(int index, int priority_a, int priority_b) {
    ModelRenderUnit* unit = getModelRenderUnit(index);
    unit->setPassPriority((unit->getPassPriority() & 0xc3ffffff) |
                          ((static_cast<u32>(priority_a) + 8) << 26));

    unit = getModelRenderUnit(index);
    unit->setPassPriority((unit->getPassPriority() & 0xffc0ffff) |
                          ((static_cast<u32>(priority_b) + 0x20) << 16));
}

void IModelProcedural::setMaterialVisible(int material_idx, bool visible) {
    ModelRenderUnitProcedural* unit = getRenderUnit(material_idx);
    unit->mVisible = visible ? (unit->mVisible | 1) : (unit->mVisible & ~1u);

    gatherVisibleModelRenderUnit();
}

bool IModelProcedural::isMaterialVisible(int material_idx) const {
    return (getRenderUnit(material_idx)->mVisible & 1) != 0;
}

ModelRenderUnit* IModelProcedural::getModelRenderUnit(int idx) {
    return getRenderUnit(idx);
}

const ModelRenderUnit* IModelProcedural::getModelRenderUnit(int idx) const {
    return getRenderUnit(idx);
}

}  // namespace gsys
