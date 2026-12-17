#include "gsys/gsysModelJobQueue.h"

#include "gsys/gsysModel.h"

namespace gsys {

ModelJobQueue::Job::~Job() = default;

void ModelJobQueue::Job::invoke() {
    mQueue->invoke_(mType, mPhase, mBeginIndex, mEndIndex);
}

// NON_MATCHING: only the search loop differs. The original strength-reduces it to a countdown
// loop, while our build keeps an index comparison against the trip count and the resulting
// register allocation/scheduling follows from that. The logic is identical.
void ModelJobQueue::changeRequestFlag(bool update, bool draw, bool set) {
    // Drop the models that are in use or about to be deleted before touching any request flag.
    s32 size;
    do {
        size = mRequestModels.size();
        for (s32 i = 0; i < size; ++i) {
            Model* model = mRequestModels.unsafeAt(i);
            if ((model->mFlags & Model::Flag::DeleteRequested) != 0 ||
                model->mRequestFlags.isOn(Model::RequestFlag::InUse)) {
                mRequestModels.erase(i, 1);
                break;
            }
        }
    } while (size != mRequestModels.size());

    const u8 flag = static_cast<u8>((draw ? Model::RequestFlag::Draw : 0) |
                                    (update ? Model::RequestFlag::Update : 0));
    for (Model& model : mRequestModels)
        model.mRequestFlags.change(flag, set);
}

}  // namespace gsys
