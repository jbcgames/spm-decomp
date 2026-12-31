#!/usr/bin/env python3

# Based on dtk-template b0eff0abd44be06aa857e62368fc9986bcb3a86d

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "EU0",  # 0
    "EU1",  # 1
    "JP0",  # 2
    "JP1",  # 3
    "KR0",  # 4
    "US0",  # 5
    "US1",  # 6
    "US2",  # 7
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-1"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.0"
config.objdiff_tag = "v3.5.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.0"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
    f"--defsym VERSION_{config.version}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")
if args.map:
    config.ldflags.append("-mapunused")

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
DECOMPME_PRESET_DOL = 74
DECOMPME_PRESET_REL = 75
config.scratch_preset_id = DECOMPME_PRESET_DOL

SPM_HEADERS = "spm-headers"

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions on",
    "-W all,error",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-enc SJIS",
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",

    # spm-headers
    "-DDECOMP",
    f"-DSPM_{config.version.upper()}",
    f"-i {SPM_HEADERS}/include",
    f"-i {SPM_HEADERS}/decomp",
]

# Debug flags
if args.debug:
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
]

# SPM dol flags
cflags_dol = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-lang c++",
    "-fp fmadd", # TODO: needed?
    "-str pool,reuse,readonly",
    "-ipa file",
    "-inline all",
    "-sdata 4",
    "-sdata2 4",
    "-sym on", # Enable line numbers in objdiff
]

# REL flags
cflags_rel = [
    *cflags_dol,
    "-sdata 0",
    "-sdata2 0",
    "-pool off",
]

config.linker_version = "GC/3.0a5.2"


# Helper functions for libraries

def Runtime(*objects: Object) -> Dict[str, Any]:
    return {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "objects": objects,
    }



cflags_msl = [
    *[f for f in cflags_runtime if f != "-W all,error"],
    "-W off",
    "-fp_contract off",
    "-lang c",
    "-sdata 8",
    "-sdata2 8",
]

cflags_trk = [
    *[f for f in cflags_runtime if f not in ("-W all,error", "-enc SJIS", "-fp_contract on", "-fp_contract off", "-sdata 8", "-sdata2 8")],
    "-W off",
    "-lang c",
    "-sdata 0",
    "-sdata2 0",
    "-use_lmw_stmw on",
    "-inline auto,deferred",
]

def TRKLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/2.7",
        "cflags": cflags_trk,
        "objects": objects,
    }

def MSLLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/3.0a5",
        "cflags": cflags_msl,
        "objects": objects,
    }

cflags_sdk = [
    *cflags_base,
    "-fp_contract off",
    "-lang c",
    "-ipa file",
    "-sdata 8",
    "-sdata2 8",
]

def SDK(*objects: Object) -> Dict[str, Any]:
    return {
        "lib": "sdk",
        "src_dir": "src",
        "mw_version": config.linker_version,
        "cflags": cflags_sdk,
        "objects": objects,
    }

def Dol(*objects: Object) -> Dict[str, Any]:
    return {
        "lib": "dol",
        "src_dir": "src",
        "mw_version": config.linker_version,
        "cflags": cflags_dol,
        "objects": objects,
    }


def Rel(*objects: Object) -> Dict[str, Any]:
    return {
        "lib": "rel",
        "src_dir": "rel",
        "mw_version": config.linker_version,
        "cflags": cflags_rel,
        "objects": objects,
        "scratch_preset_id": DECOMPME_PRESET_REL,
    }


Matching = True                   # Object matches and should be linked
NonStarted = False                # Object has no source file created
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    TRKLib(
        "MetroTRK",
        [
            Object(NonMatching, "sdk/trk/mainloop.c"),
            Object(NonMatching, "sdk/trk/nubevent.c"),
            Object(NonMatching, "sdk/trk/nubinit.c"),
            Object(NonMatching, "sdk/trk/msg.c"),
            Object(NonMatching, "sdk/trk/msgbuf.c"),
            Object(NonMatching, "sdk/trk/serpoll.c"),
            Object(NonMatching, "sdk/trk/usr_put.c"),
            Object(NonMatching, "sdk/trk/dispatch.c"),
            Object(NonMatching, "sdk/trk/msghndlr.c"),
            Object(NonMatching, "sdk/trk/support.c"),
            Object(NonMatching, "sdk/trk/mutex_TRK.c"),
            Object(NonMatching, "sdk/trk/notify.c"),
            Object(NonMatching, "sdk/trk/flush_cache.c"),
            Object(NonMatching, "sdk/trk/mem_TRK.c"),
            Object(NonMatching, "sdk/trk/targimpl.c"),
            Object(NonMatching, "sdk/trk/targsupp.c"),
            Object(NonMatching, "sdk/trk/mpc_7xx_603e.c"),
            Object(NonMatching, "sdk/trk/dolphin_trk_console.c"),
            Object(NonMatching, "sdk/trk/dolphin_trk.c"),
            Object(NonMatching, "sdk/trk/dolphin_trk_glue.c"),
            Object(NonMatching, "sdk/trk/targcont.c"),
            Object(NonMatching, "sdk/trk/target_options.c"),
            Object(Matching, "sdk/trk/udp_cc.c"),
            Object(Matching, "sdk/trk/gdev_cc.c", cflags=[*cflags_trk, "-sdata 8", "-sdata2 8"]),
            Object(Matching, "sdk/trk/CircleBuffer.c", cflags=[*cflags_trk, "-use_lmw_stmw off"]),
            Object(Matching, "sdk/trk/MWCriticalSection.c"),
        ],
    ),
    SDK(
        Object(NonMatching, "sdk/trk/DebuggerDriver.c", cflags=[*[f for f in cflags_sdk if f != "-W all,error"], "-W off"]),
        Object(NonMatching, "sdk/trk/OdemuExi2.c", cflags=[*[f for f in cflags_sdk if f != "-W all,error"], "-W off"]),
    ),
    MSLLib(
        "MSL_C",
        [
            Object(NonMatching, "sdk/msl/alloc.c"),
        Object(NonMatching, "sdk/msl/ansi_files.c"),
            Object(NonMatching, "sdk/msl/ansi_fp.c"),
            Object(NonMatching, "sdk/msl/buffer_io.c"),
            Object(NonMatching, "sdk/msl/direct_io.c"),
            Object(NonMatching, "sdk/msl/file_io.c"),
            Object(NonMatching, "sdk/msl/file_pos.c"),
            Object(NonMatching, "sdk/msl/mbstring.c"),
            Object(NonMatching, "sdk/msl/bsearch.c"),
            Object(NonMatching, "sdk/msl/mem.c"),
            Object(NonMatching, "sdk/msl/mem_funcs.c"),
            Object(NonMatching, "sdk/msl/math_api.c"),
            Object(NonMatching, "sdk/msl/misc_io.c"),
            Object(NonMatching, "sdk/msl/printf.c", mw_version="GC/3.0a5.2"),
            Object(NonMatching, "sdk/msl/qsort.c"),
            Object(NonMatching, "sdk/msl/rand.c"),
        Object(NonMatching, "sdk/msl/scanf.c", cflags=[*[f for f in cflags_msl if f != "-sdata2 8"], "-sdata2 0"]),
            Object(NonMatching, "sdk/msl/signal.c"),
            Object(NonMatching, "sdk/msl/string.c"),
        Object(NonMatching, "sdk/msl/strtold.c"),
            Object(NonMatching, "sdk/msl/strtoul.c"),
            Object(NonMatching, "sdk/msl/wstring.c"),
            Object(NonMatching, "sdk/msl/wchar_io.c"),
            Object(NonMatching, "sdk/msl/uart_console_io_gcn.c"),
            Object(NonMatching, "sdk/msl/abort_exit_ppc_eabi.c"),
            Object(NonMatching, "sdk/msl/math_ppc.c"),
            Object(NonMatching, "sdk/msl/extras.c"),
        ],
    ),
    MSLLib(
        "fdlibm",
        [
            Object(Matching, "sdk/fdlibm/e_acos.c"),
            Object(Matching, "sdk/fdlibm/e_atan2.c"),
            Object(Matching, "sdk/fdlibm/e_fmod.c"),
            Object(Matching, "sdk/fdlibm/e_pow.c"),
            Object(Matching, "sdk/fdlibm/e_rem_pio2.c"),
            Object(Matching, "sdk/fdlibm/k_cos.c"),
            Object(Matching, "sdk/fdlibm/k_rem_pio2.c"),
            Object(Matching, "sdk/fdlibm/k_sin.c"),
            Object(Matching, "sdk/fdlibm/k_tan.c"),
            Object(Matching, "sdk/fdlibm/s_atan.c"),
            Object(Matching, "sdk/fdlibm/s_copysign.c"),
            Object(Matching, "sdk/fdlibm/s_cos.c"),
            Object(Matching, "sdk/fdlibm/s_floor.c"),
            Object(Matching, "sdk/fdlibm/s_frexp.c"),
            Object(Matching, "sdk/fdlibm/s_ldexp.c"),
            Object(Matching, "sdk/fdlibm/s_sin.c"),
            Object(Matching, "sdk/fdlibm/s_tan.c"),
            Object(Matching, "sdk/fdlibm/w_wrappers.c"),
            Object(Matching, "sdk/fdlibm/e_sqrt.c"),
            Object(Matching, "sdk/fdlibm/s_nan.c"),
            Object(Matching, "sdk/fdlibm/w_sqrt.c"),
        ],
    ),
    Dol(
        Object(Matching, "main.c"),
        Object(Matching, "ac_shake_timing.c"),
        Object(Matching, "ac_pendulum_crane_timing.c"),
        Object(NonMatching, "ac_scissor.c"),
        Object(Matching, "ac_crane_timing.c"),
        Object(Matching, "ac_signal_timing.c"),
        Object(Matching, "ac_target_row.c"),
        Object(Matching, "ac_timing_button.c"),
        Object(Matching, "ac_timing_hold.c"),
        Object(NonMatching, "item_event_data.c"),
        Object(NonStarted, "map_data.c"),
        Object(Matching, "setup_data.c"),
        Object(NonMatching, "mobjdrv.c"),
        Object(NonStarted, "msgdrv.c"),
        Object(Matching, "offscreen.c"),
        Object(NonMatching, "shadowdrv.c"),
        Object(Matching, "swdrv.c"),
        Object(Matching, "windowdrv.c"),
        Object(NonStarted, "winmgr.c"),
        Object(NonStarted, "acdrv.c"),
        Object(NonStarted, "animdrv.c"),
        Object(Matching, "bgdrv.c"),
        Object(NonStarted, "cam_road.c"),
        Object(Matching, "cam_shift.c"),
        Object(NonStarted, "camdrv.c"),
        Object(NonStarted, "casedrv.c"),
        Object(NonStarted, "dispdrv.c"),
        Object(NonStarted, "eff_sub.c"),
        Object(NonMatching, "effdrv.c"),
        Object(NonStarted, "envdrv.c"),
        Object(Matching, "extdrv.c"),
        Object(Matching, "fadedrv.c"),
        Object(NonMatching, "framedrv.c"),
        Object(NonStarted, "hitdrv.c"),
        Object(NonMatching, "icondrv.c"),
        Object(NonStarted, "imgdrv.c"),
        Object(NonStarted, "itemdrv.c"),
        Object(NonStarted, "lightdrv.c"),
        Object(NonMatching, "mapdrv.c"),
        Object(Matching, "eff_spm_recovery.c"),
        Object(Matching, "eff_zunbaba.c"),
        Object(Matching, "eff_spm_use.c"),
        Object(Matching, "eff_spm_get.c"),
        Object(Matching, "eff_map_water.c"),
        Object(Matching, "eff_pure_heart.c"),
        Object(Matching, "eff_map_bubble.c"),
        Object(Matching, "eff_score.c"),
        Object(Matching, "evt_snd.c"),
        Object(NonStarted, "evt_sub.c"),
        Object(Matching, "evtmgr.c"),
        Object(Matching, "evtmgr_cmd.c"),
        Object(Matching, "evt_ac.c"),
        Object(Matching, "evt_bg.c"),
        Object(Matching, "evt_cam.c"),
        Object(Matching, "evt_case.c"),
        Object(NonStarted, "evt_door.c"),
        Object(NonMatching, "evt_eff.c"),
        Object(NonMatching, "evt_env.c"),
        Object(Matching, "evt_ext.c"),
        Object(Matching, "evt_fade.c"),
        Object(Matching, "evt_fairy.c"),
        Object(Matching, "evt_frame.c"),
        Object(Matching, "evt_guide.c"),
        Object(Matching, "evt_hit.c"),
        Object(Matching, "evt_img.c"),
        Object(Matching, "evt_item.c"),
        Object(Matching, "evt_map.c"),
        Object(NonMatching, "evt_mario.c"),
        Object(NonMatching, "evt_mobj.c"),
        Object(NonStarted, "evt_msg.c"),
        Object(NonMatching, "evt_npc.c"),
        Object(Matching, "evt_offscreen.c"),
        Object(Matching, "evt_paper.c"),
        Object(Matching, "evt_pouch.c"),
        Object(Matching, "evt_seq.c"),
        Object(NonStarted, "evt_shop.c"),
        Object(NonStarted, "mot_stay.c"),
        Object(NonStarted, "mot_swim.c"),
        Object(NonStarted, "mot_mega_star.c"),
        Object(NonStarted, "mot_walk.c"),
        Object(NonStarted, "mot_crouch.c"),
        Object(NonMatching, "mot_spring.c"),
        Object(NonStarted, "mot_ladder.c"),
        Object(NonMatching, "fairy.c"),
        Object(NonStarted, "guide.c"),
        Object(NonMatching, "mario.c"),
        Object(NonStarted, "mario_acrobat.c"),
        Object(Matching, "mario_fairy.c"),
        Object(NonMatching, "mario_hit.c"),
        Object(NonMatching, "mario_motion.c"),
        Object(Matching, "mario_pouch.c"),
        Object(NonMatching, "mario_sbr.c"),
        Object(NonMatching, "mario_status.c"),
        Object(NonStarted, "mot_fairy_other.c"),
        Object(NonStarted, "mot_jabara.c"),
        Object(NonStarted, "mot_jump.c"),
        Object(Matching, "mot_hit.c"),
        Object(Matching, "mot_peach_float.c"),
        Object(NonStarted, "mot_slit.c"),
        Object(Matching, "seq_gameover.c"),
        Object(Matching, "seq_logo.c"),
        Object(Matching, "seq_mapchange.c"),
        Object(Matching, "seq_title.c"),
        Object(Matching, "seqdef.c"),
        Object(Matching, "seqdrv.c"),
        Object(Matching, "seq_load.c"),
        Object(Matching, "seq_game.c"),
        Object(NonMatching, "seq_load_sub.c"),
        Object(Matching, "levelupwindow.c"),
        Object(NonStarted, "charmwindow.c"),
        Object(NonStarted, "nameent.c"),
        Object(NonStarted, "pausewin.c"),
        Object(NonStarted, "charpixlitemwin.c"),
        Object(NonStarted, "hud.c"),
        Object(NonStarted, "treasuremap.c"),
        Object(Matching, "sptexture.c"),
        Object(Matching, "system.c"),
        Object(Matching, "dvdmgr.c"),
        Object(Matching, "debug.c"),
        Object(Matching, "filemgr.c"),
        Object(NonStarted, "fontmgr.c"),
        Object(Matching, "gxsub.c"),
        Object(NonStarted, "himo.c"),
        Object(Matching, "memory.c"),
        Object(Matching, "parse.c"),
        Object(NonStarted, "romfont.c"),
        Object(Matching, "spmario.c"),
        Object(Matching, "DEMOInit.c"),
        Object(NonMatching, "npcdrv.c"),
        Object(Matching, "wpadmgr.c"),
        Object(NonMatching, "spmario_snd.c"),
        Object(Matching, "relmgr.c"),
        Object(Matching, "nandmgr.c"),
        Object(Matching, "ac_shake.c"),
        Object(Matching, "evt_nand.c"),
        Object(Matching, "homebuttondrv.c"),
        Object(NonMatching, "search.c"),
        Object(NonStarted, "evt_search.c"),
        Object(Matching, "eff_cheri_shell.c"),
    ),
    Rel(
        Object(Matching, "dan.c"),
    ),
    SDK(
        Object(Matching, "sdk/mtx/mtx.c"),
        Object(Matching, "sdk/mtx/mtxvec.c"),
        Object(Matching, "sdk/mtx/mtx44.c"),
        Object(Matching, "sdk/mtx/vec.c"),
            Object(Matching, "sdk/mem/mem_heapCommon.c"),
            Object(Matching, "sdk/mem/mem_expHeap.c"),
            Object(Matching, "sdk/mem/mem_frameHeap.c"),
            Object(Matching, "sdk/mem/mem_allocator.c"),
            Object(Matching, "sdk/mem/mem_list.c"),
            Object(Matching, "sdk/gx/GXBump.c"),
            Object(Matching, "sdk/gx/GXTev.c"),
            Object(Matching, "sdk/gx/GXPixel.c"),
            Object(Matching, "sdk/gx/GXDisplayList.c"),
            Object(Matching, "sdk/gx/GXGeometry.c"),
            Object(Matching, "sdk/gx/GXLight.c"),
            Object(Matching, "sdk/gx/GXTransform.c"),
            Object(Matching, "sdk/gx/GXMisc.c"),
            Object(Matching, "sdk/gx/GXFrameBuf.c"),
            Object(Matching, "sdk/gx/GXPerf.c"),
            Object(Matching, "sdk/arc/arc.c"),
            Object(Matching, "sdk/tpl/TPL.c"),
            Object(Matching, "sdk/ai/ai.c"),
            Object(Matching, "sdk/os/OSArena.c"),
            Object(Matching, "sdk/os/OSMessage.c"),
            Object(Matching, "sdk/os/OSMutex.c"),
            Object(Matching, "sdk/os/OSCache.c"),
            Object(Matching, "sdk/os/OSAlarm.c"),
            Object(NonMatching, "sdk/os/OS.c"),
            Object(NonMatching, "sdk/os/OSError.c"),
            Object(NonMatching, "sdk/os/OSExec.c"),
            Object(NonMatching, "sdk/os/OSFatal.c"),
            Object(NonMatching, "sdk/os/OSFont.c"),
            Object(Matching, "sdk/gx/GXDraw.c"),
            Object(Matching, "sdk/dsp/dsp.c"),
            Object(Matching, "sdk/dsp/dsp_debug.c"),
            Object(Matching, "sdk/dsp/dsp_task.c"),
            Object(Matching, "sdk/gx/GXInit.c"),
            Object(Matching, "sdk/gx/GXFifo.c"),
            Object(Matching, "sdk/gx/GXAttr.c"),
            Object(Matching, "sdk/gx/GXTexture.c"),
                        Object(NonMatching, "sdk/exi/EXIBios.c"),
            Object(NonMatching, "sdk/exi/EXIUart.c"),
            Object(NonMatching, "sdk/si/SIBios.c"),
            Object(Matching, "sdk/si/SISamplingRate.c"),
            Object(NonMatching, "sdk/base/PPCArch.c"),
            Object(NonMatching, "sdk/os/OSTime.c"),
            Object(NonMatching, "sdk/os/OSUtf.c"),
            Object(NonMatching, "sdk/ipc/ipcProfile.c"),
            Object(NonMatching, "sdk/sc/scsystem.c"),
            Object(Matching, "sdk/pad/Pad.c"),
            Object(Matching, "sdk/sc/scapi.c"),
            Object(NonMatching, "sdk/sc/scapi_prdinfo.c"),
            Object(NonMatching, "sdk/os/OSAlloc.c"),
            Object(NonMatching, "sdk/os/OSInterrupt.c"),
            Object(NonMatching, "sdk/os/OSLink.c"),
            Object(NonMatching, "sdk/os/OSThread.c"),
            Object(NonMatching, "sdk/os/OSContext.c"),
            Object(NonMatching, "sdk/ipc/ipcMain.c"),
            Object(NonMatching, "sdk/nand/nand.c"),
            Object(NonMatching, "sdk/nand/NANDCore.c"),
            Object(NonMatching, "sdk/db/db.c"),
            Object(NonMatching, "sdk/ax/AX.c"),
            Object(NonMatching, "sdk/ax/AXAlloc.c"),
            Object(NonMatching, "sdk/ipc/memory.c"),
            Object(NonMatching, "sdk/ax/AXAux.c"),
            Object(NonMatching, "sdk/ax/AXSPB.c"),
            Object(NonMatching, "sdk/ax/AXProf.c"),
            Object(NonMatching, "sdk/ax/AXCL.c"),
            Object(NonMatching, "sdk/ax/AXOut.c"),
            Object(NonMatching, "sdk/ax/AXVPB.c"),
            Object(Matching, "sdk/axfx/AXFXReverbHi.c"),
            Object(NonMatching, "sdk/axfx/AXFXReverbHiExp.c"),
            Object(Matching, "sdk/axfx/AXFXHooks.c"),
            Object(NonMatching, "sdk/dvd/dvdfs.c"),
            Object(NonMatching, "sdk/dvd/dvd.c"),
            Object(Matching, "sdk/dvd/dvdqueue.c"),
            Object(Matching, "sdk/dvd/dvderror.c"),
            Object(Matching, "sdk/dvd/dvdidutils.c"),
            Object(NonMatching, "sdk/dvd/dvdFatal.c"),
            Object(Matching, "sdk/dvd/dvdlow.c"),
            Object(NonMatching, "sdk/os/OSReset.c"),
            Object(Matching, "sdk/os/OSIpc.c"),
            Object(Matching, "sdk/os/OSStateTM.c"),
            Object(Matching, "sdk/os/OSRtc.c"),
            Object(Matching, "sdk/os/OSPlayRecord.c"),
            Object(Matching, "sdk/os/OSAudioSystem.c"),
            Object(Matching, "sdk/os/OSMemory.c"),
            Object(NonMatching, "sdk/vi/vi.c"),
            Object(Matching, "sdk/vi/i2c.c"),
            Object(NonMatching, "sdk/vi/vi3in1.c"),
            Object(Matching, "sdk/os/OSStateFlags.c"),
            Object(NonMatching, "sdk/os/OSNet.c"),
            Object(Matching, "sdk/os/OSNandbootInfo.c"),
            Object(NonMatching, "sdk/ipc/isfs.c"),
            Object(NonMatching, "sdk/ipc/ipcclt.c"),
            Object(NonMatching, "sdk/nand/NANDOpenClose.c"),
            Object(NonMatching, "sdk/bte/gki_time.c"),
            Object(NonMatching, "sdk/bte/gki_ppc.c"),
            Object(NonMatching, "sdk/bte/gki_buffer.c"),
            Object(NonMatching, "sdk/bte/hcicmds.c"),
            Object(NonMatching, "sdk/bte/l2c_api.c"),
            Object(NonMatching, "sdk/bte/hcisu_h2.c"),
            Object(NonMatching, "sdk/bte/uusb_ppc.c"),
            Object(NonMatching, "sdk/bte/btm_sec.c"),
            Object(NonMatching, "sdk/usb/usb.c"),
            Object(NonMatching, "sdk/wud/WUD.c"),
            Object(NonMatching, "sdk/wud/WUDHidHost.c"),
            Object(NonMatching, "sdk/wud/debug_msg.c"),
            Object(NonMatching, "sdk/kpad/KPAD.c"),
            Object(NonMatching, "sdk/bte/gap_api.c"),
            Object(NonMatching, "sdk/bte/hidh_api.c"),
            Object(NonMatching, "sdk/bte/l2c_utils.c"),
            Object(NonMatching, "sdk/bte/port_api.c"),
            Object(NonMatching, "sdk/bte/port_utils.c"),
            Object(NonMatching, "sdk/bte/rfc_l2cap_if.c"),
            Object(NonMatching, "sdk/bte/rfc_mx_fsm.c"),
            Object(NonMatching, "sdk/bte/rfc_port_fsm.c"),
            Object(NonMatching, "sdk/bte/rfc_port_if.c"),
            Object(NonMatching, "sdk/bte/rfc_ts_frames.c"),
            Object(NonMatching, "sdk/bte/rfc_utils.c"),
            Object(NonMatching, "sdk/bte/sdp_api.c"),
            Object(NonMatching, "sdk/bte/sdp_db.c"),
            Object(NonMatching, "sdk/bte/sdp_main.c"),
            Object(NonMatching, "sdk/bte/l2c_csm.c"),
            Object(NonMatching, "sdk/bte/l2c_link.c"),
            Object(NonMatching, "sdk/bte/sdp_server.c"),
            Object(NonMatching, "sdk/bte/sdp_utils.c"),
            Object(NonMatching, "sdk/bte/ptim.c"),
            Object(NonMatching, "sdk/bte/utl.c"),
            Object(NonMatching, "sdk/bte/bta_dm_api.c"),
            Object(NonMatching, "sdk/bte/bta_hh_api.c"),
            Object(NonMatching, "sdk/bte/btm_acl.c"),
            Object(NonMatching, "sdk/bte/btm_dev.c"),
            Object(NonMatching, "sdk/bte/btm_devctl.c"),
            Object(NonMatching, "sdk/bte/btm_main.c"),
            Object(NonMatching, "sdk/bte/btm_pm.c"),
            Object(NonMatching, "sdk/bte/btm_sco.c"),
            Object(NonMatching, "sdk/bte/btm_inq.c"),
            Object(NonMatching, "sdk/bte/btu_hcif.c"),
            Object(NonMatching, "sdk/bte/btu_init.c"),
            Object(NonMatching, "sdk/bte/wbt_ext.c"),
            Object(NonMatching, "sdk/bte/hidh_conn.c"),
            Object(NonMatching, "sdk/bte/bte_main.c"),
            Object(NonMatching, "sdk/bte/btu_task1.c"),
            Object(NonMatching, "sdk/bte/bta_sys_conn.c"),
            Object(NonMatching, "sdk/bte/bta_sys_main.c"),
            Object(NonMatching, "sdk/bte/bta_dm_main.c"),
            Object(NonMatching, "sdk/bte/bta_dm_pm.c"),
            Object(NonMatching, "sdk/bte/bta_dm_act.c"),
            Object(NonMatching, "sdk/bte/bta_hh_act.c"),
            Object(NonMatching, "sdk/bte/hidd_api.c"),
            Object(NonMatching, "sdk/bte/hidd_conn.c"),
            Object(NonMatching, "sdk/bte/hidd_pm.c"),
            Object(NonMatching, "sdk/bte/hidh_sdp.c"),
            Object(NonMatching, "sdk/bte/l2c_main.c"),
            Object(NonMatching, "sdk/bte/bta_hh_main.c"),
            Object(NonMatching, "sdk/bte/bta_hh_utils.c"),
            Object(NonMatching, "sdk/bte/gap_utils.c"),
            Object(NonMatching, "sdk/bte/sdp_discovery.c"),
            Object(NonMatching, "sdk/wenc/wenc.c"),
            Object(NonMatching, "sdk/cx/CXUncompression.c"),
    ),
    Runtime(
        Object(NonMatching, "Runtime.PPCEABI.H/__mem.c", cflags=[*[f for f in cflags_runtime if f != "-W all,error"], "-W off"]),
        Object(NonMatching, "Runtime.PPCEABI.H/__va_arg.c", cflags=[*[f for f in cflags_runtime if f != "-W all,error"], "-W off"]),
        Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c", cflags=[*[f for f in cflags_runtime if f != "-W all,error"], "-W off"]),
        Object(NonMatching, "Runtime.PPCEABI.H/NMWException.cp", cflags=[*[f for f in cflags_runtime if f != "-W all,error" and f != "-Cpp_exceptions off"], "-W off", "-Cpp_exceptions on"]),
        Object(NonMatching, "Runtime.PPCEABI.H/ptmf.c", cflags=[*[f for f in cflags_runtime if f != "-W all,error"], "-W off"]),
        Object(NonMatching, "Runtime.PPCEABI.H/runtime.c", cflags=[*[f for f in cflags_runtime if f != "-W all,error"], "-W off"]),
        Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        Object(NonMatching, "Runtime.PPCEABI.H/Gecko_ExceptionPPC.cp", cflags=[*[f for f in cflags_runtime if f != "-W all,error" and f != "-Cpp_exceptions off"], "-W off", "-Cpp_exceptions on"]),
    ),
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects

# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    # Unused since full splits not known
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]

# Custom clangd flags
config.extra_clang_flags = [
    "-fshort-wchar", # 16-bit wchar_t to match CW
    "-Wno-main", # Don't warn for extern C main
]

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    print("Configure for", args.version)
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    config.progress_each_module = args.verbose
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)
