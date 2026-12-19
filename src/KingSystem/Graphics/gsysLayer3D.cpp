#include "KingSystem/Graphics/gsysLayer3D.h"

#include <detail/aglPrivateResource.h>

#include "gsys/gsysModelScene.h"
#include "gsys/gsysORUtil.h"

namespace gsys {

namespace {

/// The names of the render steps of a Layer3D, indexed by RenderStep.
const char* const cRenderStepNames[] = {
    "CalcView",   "CalcGPU",    "BG",        "Opa(Debug)", "Opa",         "Xlu",
    "Xlu(Debug)", "PostEffect", "DebugInfo", "FinalImage", "Text(Debug)",
};

}  // namespace

// NON_MATCHING: the same stores and calls are emitted, but the compiler schedules the stores of
// the draw method's fields and of the callback in a different order, which also assigns them to
// different registers.
Layer3D::Layer3D() {
    mDrawMethod.mPriority = -100;
    // The delegate type stores the member function pointer of the unqualified class, so the const
    // of draw_ has to be cast away first.
    new (&mDrawMethod.mCallback) DrawCallback(
        this, reinterpret_cast<void (Layer3D::*)(const agl::lyr::RenderInfo&)>(&Layer3D::draw_));
    mDrawMethod.mName = "gsys::Layer3D";
    mDrawMethod.mType = 1;
}

Layer3D::~Layer3D() {
    if (mModelScene != nullptr) {
        mModelScene->remove_(this);
        mModelScene = nullptr;
    }
}

s32 Layer3D::getRenderStepNum() const {
    return RenderStep_Num;
}

sead::SafeString Layer3D::getRenderStepName(s32 index) const {
    return sead::SafeString(cRenderStepNames[index]);
}

bool Layer3D::isRenderStepGPUCalc(s32 index) const {
    return index == RenderStep_CalcGPU;
}

bool Layer3D::isRenderStepNoDependency(s32 index) const {
    if (index != RenderStep_BG)
        return false;

    return (mFlags & Flag_BGIndependent) != 0;
}

bool Layer3D::isForceDisableClear() const {
    return mViewIndex != cNoViewIndex;
}

void Layer3D::doInitialize([[maybe_unused]] sead::Heap* heap) {
    mFlags2 |= 2;
    pushBackDrawMethod(&mDrawMethod);

    sead::Heap* const debug_heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    ORUtil::setNodeMeta(this, ORUtil::Category::Renderer, "rndr_3D", debug_heap);
}

s32 Layer3D::setModelScene(ModelScene* scene) {
    if (mModelScene != nullptr) {
        mModelScene->remove_(this);
        mViewIndex = cNoViewIndex;
    }

    if (scene != nullptr)
        mViewIndex = static_cast<u8>(scene->add_(this));

    mModelScene = scene;
    return static_cast<s8>(mViewIndex);
}

}  // namespace gsys
