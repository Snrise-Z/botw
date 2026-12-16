#include "Game/Actor/Damage/actMasterSwordEvilSource.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actMasterSwordEvilSourceList.h"

namespace uking {

MasterSwordEvilSource::MasterSwordEvilSource(ksys::act::BaseProc* proc) : mListNode(this), mLink() {
    mDistance = sead::Mathf::maxNumber();
    mLink.acquire(proc, false);
    mCategory = 0xff;
    mListId = 0xff;
    mBucketId = 0xff;
    mInactive = 0xff;
}

MasterSwordEvilSource::~MasterSwordEvilSource() = default;

void MasterSwordEvilSource::registerSource(s32 category, bool flag) {
    mCategory = static_cast<u8>(category);
    mInactive = flag;
    act::DamageInfoMgr::instance()->getMasterSwordEvilSourceList().add(this);
}

void MasterSwordEvilSource::unregisterSource() {
    act::DamageInfoMgr::instance()->getMasterSwordEvilSourceList().remove(this);
}

void MasterSwordEvilSource::updateDistance(const sead::Vector3f& pos) {
    act::DamageInfoMgr::instance()->getMasterSwordEvilSourceList().updateDistance(pos, this);
}

}  // namespace uking
