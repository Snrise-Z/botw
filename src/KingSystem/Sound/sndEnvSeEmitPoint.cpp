#include "KingSystem/Sound/sndEnvSeEmitPoint.h"

#include <new>

#include "KingSystem/ActorSystem/actBaseProcJob.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/System/StatisticsMgr.h"
#include "KingSystem/XLink/xlinkActorEffects.h"
#include "aal/Listener.h"

namespace ksys::snd {

EnvSeEmitPoint* EnvSeEmitPoint::construct(const CreateArg& arg, sead::Heap* heap) {
    auto* point = new (heap, std::nothrow) EnvSeEmitPoint(arg);
    if (point) {
        point->mJobPriority = 0xf;
        point->mJob1.bind(point, &EnvSeEmitPoint::job1_2);
        point->getJobHandler(act::JobType::Calc2) = nullptr;
    }
    return point;
}

EnvSeEmitPoint::~EnvSeEmitPoint() = default;

// NON_MATCHING: the queried density stays in a floating-point register through the store
// and the XLink property update rather than being transferred from an integer register.
void EnvSeEmitPoint::preCalc() {
    if (mIsInitialized)
        return;

    const auto setDensity = [this](f32 density) {
        mForestDensity = density;
        mIsInitialized = true;
        if (getXLink())
            getXLink()->setPropertyValue(0, mForestDensity, false);
    };

    if (StageInfo::getCurrentMapType() == "AocField") {
        setDensity(0.0f);
        return;
    }

    if (auto* stats = StatisticsMgr::instance()) {
        auto* density = stats->getStatsPointer("forest_density");
        sead::Vector3f position;
        getMtx().getTranslation(position);
        f32 value = 0.0f;
        if (stats->query(&value, 1, density, &position))
            setDensity(value);
    }
}

void EnvSeEmitPoint::setCulled(bool culled) {
    if (auto* effects = getXLink()) {
        if (!culled && mHasSound)
            effects->mFlags |= u32(xlink::ActorEffects::Flag::SoundSystemActor);
        else
            effects->mFlags &= ~u32(xlink::ActorEffects::Flag::SoundSystemActor);
    }
    mIsCulled = culled;
}

void EnvSeEmitPoint::updateListenerDistance() {
    const auto position = getMtx().getTranslation();
    if (auto* listener = SoundMgr::instance()->getListener())
        mListenerDistance = listener->calcLocalDistance(position);
}

}  // namespace ksys::snd
