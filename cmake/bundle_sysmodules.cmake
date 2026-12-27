# Copies the optional sysmodules made beside the app into the romfs, as
# sysmodules/<name>/exefs.nsp and version.txt, for Connections › Components (what the
# kit's screen installs from: boreale-kit's util/sysmodule):
# - rescue: sysmodule/rescue/out/playguard-rescue.nsp, with the app's version,
#   whose number it follows (source=playguard);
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
    file(WRITE "${DEST}/rescue/version.txt" "version=${APP_VERSION}\ncommit=${APP_COMMIT}\nsha256=${hash}\nsource=playguard\nchannel=release\n")
    message(STATUS "romfs: sysmodule rescue ${hash}")
endif ()
set(agent "${SOURCE_DIR}/build-agent")
if (EXISTS "${agent}/exefs.nsp" AND EXISTS "${agent}/version.txt")
    file(COPY "${agent}/exefs.nsp" "${agent}/version.txt" DESTINATION "${DEST}/agent")
    message(STATUS "romfs: sysmodule agent")
endif ()
