#include "KingSystem/Event/evtEventPatroller.h"

#include <basis/seadNew.h>
#include <container/seadBuffer.h>
#include <filedevice/nin/seadNinHostIOFileDevice.h>
#include <filedevice/seadFileDevice.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include <stream/seadBufferStream.h>
#include <stream/seadFileDeviceStream.h>
#include <time/seadDateTime.h>
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/System/Revision.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace ksys::evt {

DebugMessage sDebugMessage{"イベント"};

// The recorded order frames. They are only filled in when the event patroller is recording.
sead::Buffer<Order> sOrders;

// Set by the debug UI to override the script name from the order file.
const char* sScriptNameOverride;

s32 sState;
s32 sState2;
s32 sOrderCount;
bool sIsTimeline;
bool sIsWorstCheck;
bool sSomeFlag;

// The script that is currently being patrolled.
sead::FixedSafeString<64> sScriptName;
// The first few characters of the script name, used to identify the scene.
sead::FixedSafeString<16> sSceneName;
// The directory that the report files are written to.
sead::FixedSafeString<256> sReportDir;

sead::DateTime sPatrolTime;
sead::DateTime sSomethingTime;

// The production format that the order file was generated for.
sead::FixedSafeString<16> sProductionFormat;

s32 sFrameBlank = 10;
f32 sResolution = 0.25f;
s32 sStaffrollFrame = -1;

// Names of the states that the event patroller reports to ChangeStatus.bat.
const char* const sStatusText[] = {
    "",
    "スクリプト実行",
    "シーン切り替え",
    "安定待ち",
    "デモ開始待ち",
    "デモ開始前の撮影",
    "デモ実行中",
    "メニューシーンに戻る",
    "デモが始まらない",
    "デモが終わらない",
    "止まり発生",
};

EventPatroller::EventPatroller() {
    mOrderValid = false;
    mTerrainLevel = 0;
    mTerrainCenter = sead::Vector3f::zero;
    mScriptName.clear();
    mProductionFormat.clear();
}

EventPatroller::~EventPatroller() = default;

// NON_MATCHING: the compiler assigns the local format string objects and the file handle/device
// different stack slots than the original, so every frame-relative offset differs. The instruction
// sequence and the logic are otherwise the same.
void EventPatroller::requestAndLoadOrder(const sead::SafeString& scriptName,
                                         const sead::SafeString& productionFormat) {
    res::clearAllCaches();

    if (!sOrders.isBufferReady())
        sOrders.tryAllocBuffer(20000, util::getDebugHeap(), 8);

    sPatrolTime.setNow();

    Revision* revision = Revision::instance();
    const s32 frame = sead::Mathi::max(revision->getProgramVer(), revision->getResourceVer());

    sead::FormatFixedSafeString<512> make_order(
        "File=%%KSYS_ROOT%%/tools/EventPatroller/MakeOrder.bat , NoWindow = True, WaitEnd = True, "
        "Arg = %d \"%s\" \"%s\"",
        frame, scriptName.cstr(), productionFormat.cstr());

    sead::FileHandle handle;
    sead::NinHostIOFileDevice device;

    if (device.tryOpen(&handle, "%UKING_ROOT%/../workdir/EventPatroller/order.byml",
                       sead::FileDevice::cFileOpenFlag_ReadOnly, 0)) {
        const u32 file_size = handle.getFileSize();
        u8* data = new (util::getDebugHeap(), 0x40) u8[sead::Mathi::roundUpPow2(file_size, 0x20)];
        handle.read(data, handle.getFileSize());

        al::ByamlIter iter(data);

        sProductionFormat.clear();

        const char* script_name;
        if (iter.tryGetStringByKey(&script_name, "script_name") &&
            sead::SafeString(script_name) != "none") {
            sScriptName = script_name;
            if (sScriptNameOverride)
                sScriptName = sScriptNameOverride;
            sSceneName.copy(sScriptName, 9);

            const char* production_format = nullptr;
            iter.tryGetStringByKey(&production_format, "production_format");
            sProductionFormat = production_format;

            iter.tryGetFloatByKey(&sResolution, "resolution");
            iter.tryGetIntByKey(&sFrameBlank, "frame_blank");
            iter.tryGetIntByKey(&sStaffrollFrame, "staffroll_frame");
            iter.tryGetBoolByKey(&sIsWorstCheck, "is_worst_check");

            sState = 1;
            sState2 = -1;

            sead::FormatFixedSafeString<512>("File=%%KSYS_ROOT%%/tools/EventPatroller/"
                                             "ChangeStatus.bat , NoWindow = True, WaitEnd "
                                             "= True, Arg = %s %s",
                                             sScriptName.cstr(), sStatusText[1]);
        }

        handle.close();
        delete[] data;

        al::ByamlIter root;
        sIsTimeline = false;
        if (InfoData::instance()->getEntry(&root, sSceneName, sSceneName))
            root.tryGetBoolByKey(&sIsTimeline, "is_timeline");
        sSomeFlag = false;
    }
}

// NON_MATCHING: the local report strings are assigned different stack slots than in the original
// (which also makes the frame slightly larger), so every frame-relative offset differs. The
// instruction sequence and the logic are otherwise the same.
void EventPatroller::generateReportAndPostProcess() {
    sead::Heap* heap = util::getDebugHeap();

    sead::NinHostIOFileDevice device;
    sead::FileHandle handle;

    {
        device.tryOpen(&handle,
                       sead::FormatFixedSafeString<256>("%s/report.yml", sReportDir.cstr()),
                       sead::FileDevice::cFileOpenFlag_WriteOnly, 0);

        void* buffer = heap->alloc(0x400, 0x40);
        auto* file_stream =
            new (heap, 8) sead::FileDeviceWriteStream(&handle, sead::Stream::Modes::Text);
        auto* buffer_stream = new (heap, 8) sead::BufferWriteStream(file_stream, buffer, 0x400);

        buffer_stream->writeDecorationText("frame: ");
        buffer_stream->writeS32(sOrderCount);
        buffer_stream->writeDecorationText("\n");
        buffer_stream->writeDecorationText("frame_blank: ");
        buffer_stream->writeS32(sFrameBlank);
        buffer_stream->writeDecorationText("\n");
        buffer_stream->writeDecorationText("resolution: ");
        buffer_stream->writeF32(sResolution);
        buffer_stream->writeDecorationText("\n");
        buffer_stream->writeDecorationText("production_format: ");
        buffer_stream->writeDecorationText(sProductionFormat.cstr());
        buffer_stream->writeDecorationText("\n");
        buffer_stream->writeDecorationText("patrol_time: ");
        buffer_stream->writeS64(sPatrolTime.diffToNow().getSpan());
        buffer_stream->writeDecorationText("\n");
        buffer_stream->writeDecorationText("revision: ");
        buffer_stream->writeS32(Revision::instance()->getResourceVer());
        buffer_stream->writeDecorationText("\n");
        buffer_stream->writeDecorationText("is_worst_check: ");
        buffer_stream->writeU8(sIsWorstCheck);
        buffer_stream->writeDecorationText("\n");

        buffer_stream->flush();
        handle.close();
        delete buffer_stream;
        delete file_stream;
        heap->free(buffer);
    }

    {
        device.tryOpen(&handle,
                       sead::FormatFixedSafeString<256>("%s/play_info.yml", sReportDir.cstr()),
                       sead::FileDevice::cFileOpenFlag_WriteOnly, 0);

        void* buffer = heap->alloc(0x400, 0x40);
        auto* file_stream =
            new (heap, 8) sead::FileDeviceWriteStream(&handle, sead::Stream::Modes::Text);
        auto* buffer_stream = new (heap, 8) sead::BufferWriteStream(file_stream, buffer, 0x400);

        buffer_stream->writeDecorationText("frames: ");
        buffer_stream->writeDecorationText("\n");

        for (s32 i = 0; i < sOrderCount; ++i) {
            Order* order = &sOrders[i];
            buffer_stream->writeDecorationText("  - ");
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    camera_pos: ");
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      X: ");
            buffer_stream->writeF32(order->cameraPos.x);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Y: ");
            buffer_stream->writeF32(order->cameraPos.y);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Z: ");
            buffer_stream->writeF32(order->cameraPos.z);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    camera_at: ");
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      X: ");
            buffer_stream->writeF32(order->cameraAt.x);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Y: ");
            buffer_stream->writeF32(order->cameraAt.y);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Z: ");
            buffer_stream->writeF32(order->cameraAt.z);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    player_pos: ");
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      X: ");
            buffer_stream->writeF32(order->playerPos.x);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Y: ");
            buffer_stream->writeF32(order->playerPos.y);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Z: ");
            buffer_stream->writeF32(order->playerPos.z);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    player_dir: ");
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      X: ");
            buffer_stream->writeF32(order->playerDir.x);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Y: ");
            buffer_stream->writeF32(order->playerDir.y);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Z: ");
            buffer_stream->writeF32(order->playerDir.z);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    camera_fov: ");
            buffer_stream->writeF32(order->cameraFov);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    terrain_center: ");
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      X: ");
            buffer_stream->writeF32(order->terrainCenter.x);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Y: ");
            buffer_stream->writeF32(order->terrainCenter.y);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Z: ");
            buffer_stream->writeF32(order->terrainCenter.z);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    terrain_level: ");
            buffer_stream->writeS32(order->terrainLevel);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    special_actor_pos: ");
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      X: ");
            buffer_stream->writeF32(order->specialActorPos.x);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Y: ");
            buffer_stream->writeF32(order->specialActorPos.y);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Z: ");
            buffer_stream->writeF32(order->specialActorPos.z);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    special_actor_dir: ");
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      X: ");
            buffer_stream->writeF32(order->specialActorDir.x);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Y: ");
            buffer_stream->writeF32(order->specialActorDir.y);
            buffer_stream->writeDecorationText("\n");
            buffer_stream->writeDecorationText("      Z: ");
            buffer_stream->writeF32(order->specialActorDir.z);
            buffer_stream->writeDecorationText("\n");

            buffer_stream->writeDecorationText("    special_actor_name: ");
            buffer_stream->writeString(order->specialActorName,
                                       order->specialActorName.getBufferSize() - 1);
            buffer_stream->writeDecorationText("\n");
        }

        buffer_stream->flush();
        handle.close();
        delete buffer_stream;
        delete file_stream;
        heap->free(buffer);
    }

    sead::FormatFixedSafeString<512>(
        "File=%%KSYS_ROOT%%/tools/EventPatroller/PostProcess.bat , NoWindow = False, WaitEnd = "
        "False, Arg = %s",
        sScriptName.cstr());

    sOrders.freeBuffer();
}

}  // namespace ksys::evt
