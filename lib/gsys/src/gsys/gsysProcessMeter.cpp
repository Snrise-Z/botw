#include <gsys/gsysProcessMeter.h>

namespace gsys {

ProcessMeter::ProcessMeter()
    : mSectionsCapacity(0), mSections(nullptr), mEntriesCapacity(0), mEntries(nullptr), mCount(0),
      mBarArray(nullptr), mColor(), mEnabled(false), mVisible(true), mSystemEnabled(false),
      mSelf(this) {}

SEAD_SINGLETON_DISPOSER_IMPL(ProcessMeter)

}  // namespace gsys
