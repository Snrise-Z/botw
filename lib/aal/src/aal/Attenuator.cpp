#include "aal/Attenuator.h"

#include <new>

#include "aal/AttenuationCulling.h"
#include "aal/AttenuationDirectivity.h"
#include "aal/AttenuationMgr.h"
#include "aal/AttenuatorReader.h"
#include "aal/Curve.h"
#include "aal/SystemAccessor.h"

namespace aal {

Attenuator* Attenuator::create(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    Attenuator* attenuator = new (heap, std::nothrow) Attenuator(name);
    if (attenuator == nullptr)
        return nullptr;

    if (!attenuator->initialize(heap))
        return nullptr;

    return attenuator;
}

// NON_MATCHING: the compiler materialises the graph colour constants with immediate moves instead
// of copying them from the constant pool, and schedules the member stores in a different order;
// every field is still initialised to the same value.
Attenuator::Attenuator(const sead::SafeStringBase<char>& name)
    : _58(0), _60(0), mAttenuationDirectivity(nullptr), mAttenuationCulling(nullptr),
      mListenerDirectivityEnabled(false), mOcclusionEnabled(false), mDirectivityName(nullptr),
      mCullingName(nullptr), mDirectivityIndex(-1), mCullingIndex(-1), _fc(0), mGraphRange(200.0f),
      mGraphPosX(300.0f), mGraphPosY(100.0f), mGraphWidth(800.0f), mGraphHeight(400.0f),
      mGraphGridX(10.0f), mGraphGridY(0.1f), mGraphSampleCount(128), mGraphMarkerRadius(5.0f),
      mGraphTextColor(1.0f, 1.0f, 1.0f, 1.0f), mGraphBackgroundColor(0.1f, 0.1f, 0.1f, 0.5f),
      mGraphMarkerDistance(0.0f), mGraphCullingDistance(0.0f), mGraphCullingMargin(0.0f),
      mGraphDrawBackground(true), mGraphDrawCurve(true), mGraphDrawText(true) {
    setObjName(name);
}

Attenuator::~Attenuator() {
    finalize();
}

bool Attenuator::initialize(sead::Heap* heap) {
    mDirectivityName = new (heap, std::nothrow) sead::FixedSafeString<32>();
    if (mDirectivityName == nullptr)
        return false;

    mCullingName = new (heap, std::nothrow) sead::FixedSafeString<32>();
    if (mCullingName == nullptr) {
        delete mDirectivityName;
        return false;
    }

    for (s32 i = 0; i < 5; i++) {
        mCurves[i] = nullptr;
        mCurveNames[i] = new (heap, std::nothrow) sead::FixedSafeString<32>();
        if (mCurveNames[i] == nullptr) {
            delete mDirectivityName;
            delete mCullingName;
            if (i >= 1) {
                delete mCurveNames[0];
                return false;
            }
        }
        mCurveIndices[i] = -1;
    }

    return true;
}

void Attenuator::destroy() {
    finalize();
    delete this;
}

void Attenuator::finalize() {
    AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
    if (mgr != nullptr && mgr->mDefaultAttenuator == this)
        mgr->mDefaultAttenuator = nullptr;

    for (s32 i = 0; i < 5; i++) {
        if (mCurveNames[i] != nullptr) {
            delete mCurveNames[i];
            mCurveNames[i] = nullptr;
        }
    }

    if (mDirectivityName != nullptr) {
        delete mDirectivityName;
        mDirectivityName = nullptr;
    }

    if (mCullingName != nullptr) {
        delete mCullingName;
        mCullingName = nullptr;
    }
}

void Attenuator::setCurve(DistanceParamTarget target, Curve* curve) {
    // Read the index from memory on every use so the original's repeated bounds checks are
    // reproduced.
    volatile s32 index = static_cast<s32>(target);

    mCurves[clampIndex_(index)] = curve;
    if (mCurveNames[clampIndex_(index)] != nullptr) {
        if (curve != nullptr)
            mCurveNames[clampIndex_(index)]->copy(curve->getObjName());
        else
            mCurveNames[clampIndex_(index)]->copy(sead::SafeStringBase<char>::cEmptyString);
    }

    if (curve != nullptr)
        mCurveIndices[clampIndex_(index)] =
            SystemAccessor::getAttenuationMgr()->getCurveList().indexOf(curve);
    else
        mCurveIndices[clampIndex_(index)] = -1;
}

void Attenuator::setAttenuationDirectivity(AttenuationDirectivity* directivity) {
    mAttenuationDirectivity = directivity;

    if (mDirectivityName != nullptr) {
        if (directivity != nullptr)
            mDirectivityName->copy(directivity->getObjName());
        else
            mDirectivityName->copy(sead::SafeStringBase<char>::cEmptyString);
    }

    if (directivity != nullptr)
        mDirectivityIndex =
            SystemAccessor::getAttenuationMgr()->getDirectivityList().indexOf(directivity);
    else
        mDirectivityIndex = -1;
}

void Attenuator::setAttenuationCulling(AttenuationCulling* culling) {
    mAttenuationCulling = culling;

    if (mCullingName != nullptr) {
        if (culling != nullptr)
            mCullingName->copy(culling->getObjName());
        else
            mCullingName->copy(sead::SafeStringBase<char>::cEmptyString);
    }

    if (culling != nullptr)
        mCullingIndex = SystemAccessor::getAttenuationMgr()->getCullingList().indexOf(culling);
    else
        mCullingIndex = -1;
}

// NON_MATCHING: the two empty-name checks for the distance and env-fx curves use a different
// branch layout, and the zero distance target is materialised with a narrower move; the logic and
// the computed values are identical.
void Attenuator::setupFromResourceReader(const AttenuatorReader& reader) {
    if (!reader.isValid())
        return;

    for (s32 i = 0; i < 5; i++) {
        const DistanceParamTarget target = static_cast<DistanceParamTarget>(i);
        const sead::SafeString name = reader.getCurveName(target);

        Curve* curve = nullptr;
        if (!name.isEmpty())
            curve = SystemAccessor::getAttenuationMgr()->findCurve(name);

        setCurve(target, curve);
    }

    {
        const sead::SafeString name = reader.getDirectivityName();
        AttenuationDirectivity* directivity = nullptr;
        if (!name.isEmpty())
            directivity = SystemAccessor::getAttenuationMgr()->findAttenuationDirectivity(name);

        setAttenuationDirectivity(directivity);
    }

    {
        const sead::SafeString name = reader.getCullingName();
        AttenuationCulling* culling = nullptr;
        if (!name.isEmpty())
            culling = SystemAccessor::getAttenuationMgr()->findAttenuationCulling(name);

        setAttenuationCulling(culling);
    }

    mListenerDirectivityEnabled = reader.isListenerDirectivityEnabled();
    mOcclusionEnabled = reader.isOcclusionEnabled();
}

// NON_MATCHING: only the zero distance target constant is materialised with a narrower move; the
// logic is identical.
void Attenuator::solveNameToInstance() {
    solveCurveNameToInstance_(static_cast<DistanceParamTarget>(0));
    solveCurveNameToInstance_(DistanceParamTarget::EnvFx);
    solveCurveNameToInstance_(DistanceParamTarget::Filter);
    solveCurveNameToInstance_(DistanceParamTarget::Spread);
    solveCurveNameToInstance_(DistanceParamTarget::Priority);

    if (mDirectivityName != nullptr) {
        AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
        AttenuationDirectivity* directivity = mgr->findAttenuationDirectivity(*mDirectivityName);
        mAttenuationDirectivity = directivity;

        s32 result;
        if (directivity != nullptr)
            result = mgr->getDirectivityList().indexOf(directivity);
        else {
            mDirectivityName->clear();
            result = -1;
        }
        mDirectivityIndex = result;
    }

    if (mCullingName != nullptr) {
        AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
        AttenuationCulling* culling = mgr->findAttenuationCulling(*mCullingName);
        mAttenuationCulling = culling;

        s32 result;
        if (culling != nullptr)
            result = mgr->getCullingList().indexOf(culling);
        else {
            mCullingName->clear();
            result = -1;
        }
        mCullingIndex = result;
    }
}

void Attenuator::solveCurveNameToInstance_(DistanceParamTarget target) {
    // See setCurve().
    volatile s32 index = static_cast<s32>(target);

    if (mCurveNames[clampIndex_(index)] == nullptr)
        return;

    AttenuationMgr* mgr = SystemAccessor::getAttenuationMgr();
    Curve* curve = mgr->findCurve(*mCurveNames[clampIndex_(index)]);
    mCurves[clampIndex_(index)] = curve;

    s32 result;
    if (curve != nullptr)
        result = mgr->getCurveList().indexOf(curve);
    else {
        mCurveNames[clampIndex_(index)]->clear();
        result = -1;
    }
    mCurveIndices[clampIndex_(index)] = result;
}

const sead::SafeStringBase<char>& Attenuator::getCurveName(DistanceParamTarget target) const {
    // See setCurve().
    volatile s32 index = static_cast<s32>(target);

    if (mCurveNames[clampIndex_(index)] == nullptr)
        return sead::SafeStringBase<char>::cEmptyString;

    return *mCurveNames[clampIndex_(index)];
}

}  // namespace aal
