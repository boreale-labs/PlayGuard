# stb

The headers are not here: they come from
[boreale-labs/stb](https://github.com/boreale-labs/stb), our fork of
[nothings/stb](https://github.com/nothings/stb), a submodule of Aurore's
nanovg (`library/aurore/library/lib/extern/nanovg/extern/stb`; `git submodule
update --init --recursive` fetches it). Public domain, or MIT, their author's
choice (at the end of each header). This folder only builds them.

# stb_image_write

`stb_image_write.c` builds the implementation of `stb_image_write.h`, without
stdio. PlayGuard writes an NRO forwarder's icon with it, when the `.nro`'s own
is not the 256 × 256 JPEG the HOME menu wants
(`source/util/forwarder_icon.cpp`); reading images is `stb_image.h`, whose
implementation nanovg builds.

# pg_stb

`pg_stb.c` builds `stb_truetype.h` and `stb_image.h` (JPEG only) a second
time, static, behind the few functions of `pg_stb.h`: the PIN gate of a
protected forwarder draws its screen with them (`source/core/gate_screen.c`,
in `gate/` and in PlayGuard). nanovg's own build of them uses its allocator,
which this one does not touch.
