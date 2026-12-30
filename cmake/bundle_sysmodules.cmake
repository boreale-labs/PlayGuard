# Copies the optional sysmodules made beside the app into the romfs, as
# sysmodules/<name>/exefs.nsp and version.txt, for Connections › Components (what the
# kit's screen installs from: boreale-kit's util/sysmodule):
# - rescue: sysmodule/rescue/out/playguard-rescue.nsp, with its own version
#   (sysmodule/rescue/version.json, source=playguard-rescue) and the format of
#   the proof it writes (protocol=, RESCUE_PROOF_FORMAT);
# - agent: the shared one as `make agent` prepared it (tools/carry_agent.py), with
#   the version.txt that says which boreale-link it is.
# A module not made (the desktop build, a checkout without devkitPro) is left
# out: the screen then says so.
# SKIP_SYSMODULES (a Switch 2 build) leaves both out, whatever was built before,
# and takes the agent's kaiHEN plugin instead (`make switch2`:
# tools/carry_agent.py --switch2), as sysmodules/agent-switch2/.
#   cmake -DSOURCE_DIR=… -DDEST=… -DAPP_VERSION=… -DAPP_COMMIT=… -P bundle_sysmodules.cmake
if (SKIP_SYSMODULES)
    message(STATUS "romfs: no sysmodule in this build")
    set(plugin "${SOURCE_DIR}/build-agent-switch2")
    if (EXISTS "${plugin}/boreale-link.nso" AND EXISTS "${plugin}/version.txt")
        file(COPY "${plugin}/boreale-link.nso" "${plugin}/toolbox.json" "${plugin}/version.txt" DESTINATION "${DEST}/agent-switch2")
        message(STATUS "romfs: the agent's kaiHEN plugin")
    endif ()
    return()
endif ()
set(rescue "${SOURCE_DIR}/sysmodule/rescue/out/playguard-rescue.nsp")
if (EXISTS "${rescue}")
    file(MAKE_DIRECTORY "${DEST}/rescue")
    configure_file("${rescue}" "${DEST}/rescue/exefs.nsp" COPYONLY)
    file(SHA256 "${rescue}" hash)
    file(READ "${SOURCE_DIR}/sysmodule/rescue/version.json" module_json)
    string(REGEX MATCH "\"version\": *\"([0-9]+\\.[0-9]+\\.[0-9]+)\"" found "${module_json}")
    set(module_version "${CMAKE_MATCH_1}")
    file(STRINGS "${SOURCE_DIR}/library/boreale-link/modules/playguard/core/rescue.h" proof REGEX "^#define RESCUE_PROOF_FORMAT +[0-9]+")
    string(REGEX MATCH "[0-9]+$" protocol "${proof}")
    if (NOT module_version OR NOT protocol)
        message(FATAL_ERROR "romfs: the rescue module's version or proof format cannot be read")
    endif ()
    file(WRITE "${DEST}/rescue/version.txt" "version=${module_version}\ncommit=${APP_COMMIT}\nsha256=${hash}\nsource=playguard-rescue\nchannel=release\nprotocol=${protocol}\ntakes_over=playguard\n")
    message(STATUS "romfs: sysmodule rescue ${hash}")
endif ()
set(agent "${SOURCE_DIR}/build-agent")
if (EXISTS "${agent}/exefs.nsp" AND EXISTS "${agent}/version.txt")
    file(COPY "${agent}/exefs.nsp" "${agent}/version.txt" DESTINATION "${DEST}/agent")
    message(STATUS "romfs: sysmodule agent")
endif ()
