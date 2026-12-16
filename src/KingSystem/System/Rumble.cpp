#include "KingSystem/System/Rumble.h"

namespace ksys {

namespace {
// Vibration patterns (motor on/off sequences) used to build the controller rumble commands.
sead::SafeString sPatterns[9] = {
    "************-------------",
    "*********************-------------------",
    "********************************************------",
    "*-*-*-*------",
    "**-**-*-*-*------",
    "*-***********-*-*--*------",
    "*---*--*---*--*----*--*---*---*--*-----*---*----*------*--*---",
    "*--*--**-----*-*--*--*-",
    "*-**-*-**-**-*-****-",
};
}  // namespace

// Whether the debug information about the current vibration is displayed.
KSYS_VISIBILITY_HIDDEN bool sDebugVibration = false;

sead::FixedSafeString<128> sFixedPattern0;
sead::FixedSafeString<128> sFixedPattern1;
sead::FixedSafeString<128> sFixedPattern2;
sead::FixedSafeString<2048> sFixedPattern6;
sead::FixedSafeString<2048> sFixedPattern7;
sead::FixedSafeString<2048> sFixedPattern8;

void Rumble::init(sead::Heap*) {
    sFixedPattern0 = sPatterns[0];
    sFixedPattern1 = sPatterns[1];
    sFixedPattern2 = sPatterns[2];
    sFixedPattern6 = sPatterns[6];
    sFixedPattern7 = sPatterns[7];
    sFixedPattern8 = sPatterns[8];
}

void Rumble::calc() {
    mPattern.calc();

    if (sDebugVibration)
        printVibrationInfo();
}

void Rumble::stop() {
    mPattern.stop();
}

// The original is an unnamed nullsub at 0x710089b788; this name is inferred from its use.
void Rumble::stopVibration() {}

SEAD_SINGLETON_DISPOSER_IMPL(Rumble)

}  // namespace ksys
