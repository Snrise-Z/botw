#include <environment/aglEnvObj.h>
#include <environment/aglEnvObjMgr.h>

namespace agl::env {

void EnvObj::setGroupNameCopy(const sead::SafeString& name) {
    mGroup.ref().copy(name);
    mpMgr->markActiveListDirty();
}

void EnvObj::setEnvObjNameCopy(const sead::SafeString& name) {
    mObjName.ref().copy(name);
    mpMgr->markActiveListDirty();
}

void EnvObj::copyFromImpl_(const EnvObj& other) {
    // Only the parameters after the group belong to the derived object.
    if (auto* first = mGroup.getNext())
        copy(first, getParamListTail(), other.mGroup.getNext(), other.getParamListTail());
}

void EnvObj::update_() {
    update();
    mFlags &= ~0x20;
}

void EnvObj::postRead_() {
    callbackLoadData();
}

void EnvObj::initialize(s32, sead::Heap*) {}

void EnvObj::update() {}

void EnvObj::updateView(const ViewData&, s32) {}

void EnvObj::drawDebug(DrawContext*, const sead::Matrix34f&, const sead::Matrix44f&, s32) const {}

void EnvObj::callbackLoadData() {}

const sead::SafeString& EnvObj::getEnvObjName() const {
    return mObjName.ref();
}

const sead::SafeString& EnvObj::getGroupName() const {
    return mGroup.ref();
}

bool EnvObj::isHostIOEnabled() const {
    return isEditable();
}

}  // namespace agl::env
