#include "Game/Actor/Action/actionSunMove.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/World/worldManager.h"
#include "KingSystem/World/worldSkyMgr.h"
#include "KingSystem/World/worldTimeMgr.h"

namespace uking::action {

SunMove::SunMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SunMove::~SunMove() = default;

bool SunMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SunMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->registerModel(getActor()->getModel());
    ksys::gfx::UkingModelRenderOptionsMgr::instance()->setUpModel(getActor()->getModel(), false);
}

void SunMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void SunMove::loadParams_() {}

// NON_MATCHING: the code is semantically identical but the emitted instructions differ. The
// shared inline accessors and math helpers produce artefacts the original does not have: the
// bounds check of Manager::getSkyMgr() (PtrArray::operator[]) around every sky access, a full
// Matrix33f construction plus rotate() instead of only the folded matrix column, and a different
// instruction schedule/register allocation. The computed displacement, the matrix and flag
// update and the scale assignment are identical.
void SunMove::calc_() {
    auto* camera = ksys::gfx::System::instance()->getCamera();
    auto* world = ksys::world::Manager::instance();
    auto* sky = world->getSkyMgr();
    const f32 sun_scale = sky->getSunScale();

    sead::Matrix34f mtx = getActor()->getMtx();

    const f32 time = world->getTimeMgr()->getTimeForSkyEnv();
    sead::Vector3f camera_pos;
    camera->getWorldPosByMatrix(&camera_pos);

    sead::Vector3f displacement;
    if (time < 60.0f || time > 315.0f) {
        const f32 angle = (time - 60.0f) / 255.0f * -sead::Mathf::pi();

        sead::Quatf quat;
        quat.setAxisRadian(sky->getMoonOrbitAxis(), angle);
        sead::Matrix33f rot;
        rot.fromQuat(quat);

        displacement.set(-sky->getSunMoonDispDist(), 0.0f, 0.0f);
        displacement.rotate(rot);
    } else {
        displacement = sky->getMoonDir() * sky->getSunMoonDispDist();
    }

    mtx.setTranslation(camera_pos + displacement);
    getActor()->setMtxAndFlag(mtx);

    auto& flags2 = getActor()->getActorFlags2();
    const bool is_night = time < 45.0f || time > 330.0f;
    flags2.setDirect(is_night ? (flags2.getDirect() | 1u) : (flags2.getDirect() & ~1u));

    getActor()->getScale().set(sun_scale, sun_scale, sun_scale);
}

}  // namespace uking::action
