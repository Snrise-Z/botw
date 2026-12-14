#include "KingSystem/Terrain/teraMapPatcher.h"

#include <time/seadTickSpan.h>
#include "KingSystem/Terrain/tera.h"
#include "KingSystem/Terrain/teraSystem.h"

namespace ksys::tera {

// NON_MATCHING: the patch buffer base and the selected buffer are addressed with swapped
// registers; every instruction and operand is otherwise identical.
bool MapPatcher::create(const MapPatcherParam& param) {
    if (param.target.type != 0) {
        if (Tera* tera = System::sInstance->getTera()) {
            auto buffer = tera->getDebugMessage().log(
                "[MapPatcher::create] Height 以外のターゲットが指定されました");
            // sead's TickSpan::makeFromSeconds(s64) multiplies with integer arithmetic, while
            // the original multiplied the tick frequency by the number of seconds in single
            // precision; spell the multiplication out to get the same code.
            if (buffer.buffer)
                *reinterpret_cast<s64*>(buffer.buffer + 0x38) =
                    (sead::TickSpan::makeFromSeconds(1) * 10.0f).toS64();
        }
        return false;
    }

    if (!createTexture(&mTextureA, param.heap, 0x2000, agl::TextureFormat::cTextureFormat_R16_sNorm,
                       param.widthA, param.heightA, param.depthA, agl::TextureAttribute(), true))
        return false;

    if (!createTexture(&mTextureB, param.heap, 0x2000, chooseTextureFormat(param.target),
                       param.widthB, param.heightB, param.depthB, agl::TextureAttribute(), true)) {
        release();
        return false;
    }

    mTarget = param.target;

    if (!mPatches[0].tryAllocBuffer(param.numPatches, param.heap, 8)) {
        release();
        return false;
    }
    if (!mPatches[1].tryAllocBuffer(param.numPatches, param.heap, 8)) {
        release();
        return false;
    }

    for (u32 i = 0; i < u32(param.numPatches); ++i) {
        if (!mPatches[0][i].tryAllocBuffer(param.maxJobsPerPatch, param.heap, 8) ||
            !mPatches[1][i].tryAllocBuffer(param.maxJobsPerPatch, param.heap, 8)) {
            release();
            return false;
        }
    }

    mFlags.change(0x40000000, !mFlags.isOn(0x40000000));
    const u32 index = (mFlags >> 30) & 1;
    mOtherPatches = &mPatches[index];
    mCurrentPatches = &mPatches[index ^ 1];

    const ObjPool::AllocParam alloc_param{param.heap, 0x200};
    if (!mObjPool.allocBuffer(alloc_param))
        return false;

    mFlags.set(1);
    return true;
}

bool MapPatcher::update(s32 index, const sead::BoundBox2f& bounds, void* data, u64 weight,
                        u64 height, void* owner) {
    Patch* patch = mCurrentPatches->get(index);

    Job* job = patch->allocJob();
    if (!job) {
        if (Tera* tera = System::sInstance->getTera()) {
            auto buffer = tera->getDebugMessage().log(
                "[MapPatcher::update] Job が確保できませんでした (Max = %d)", patch->capacity());
            // sead's TickSpan::makeFromSeconds(s64) multiplies with integer arithmetic, while
            // the original multiplied the tick frequency by the number of seconds in single
            // precision; spell the multiplication out to get the same code.
            if (buffer.buffer)
                *reinterpret_cast<s64*>(buffer.buffer + 0x38) =
                    (sead::TickSpan::makeFromSeconds(1) * 10.0f).toS64();
        }
        return false;
    }

    job->mBounds = bounds;
    job->mData = data;
    job->mWeight = weight;
    job->mHeight = height;
    job->mOwner = owner;
    return true;
}

}  // namespace ksys::tera
