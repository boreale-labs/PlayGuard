// PlayGuard — a Switch 2 HOME icon for a homebrew (NRO forwarders, Console ›
// Forwarders), built in memory as an NSP for SeedSwap to install and remove
// (util/forwarders.cpp calls neither yet: WIP, console trial first —
// boreale-probe#37, workbench#2758). Plain C, no service: the host tests
// build one and read it back; forwarder.c on the console reads the loader
// and a donor's main.npdm.
//
// The donor's signed ACID (SeedSwap host, `/switch/seedswap/hosts/<id>/`) is
// kept whole; only ACI0's program ID changes, as hbicon/pack.c in
// boreale-probe (this trial's own code, not SeedSwap's). SeedSwap's own
// signature patch (seedswap-sig) and its own install (ncm, ns,
// code_verification.bin) stay outside PlayGuard: this builds the file,
// nothing installs it yet.
// Copyright (C) 2026 JigSawFr.  GPLv3-or-later (see LICENSE).
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define FWD_NACP_SIZE   0x4000
#define FWD_NCA_HEADER  0xC00
#define SW2ICON_NPDM_MAX 0x4000

// A growing buffer.
typedef struct {
    uint8_t *data;
    size_t size, cap;
} FwdBuf;
void fwd_buf_free(FwdBuf *b);

typedef struct {
    const char *name;   // in the root folder, without its "/"
    const void *data;
    size_t      size;
} FwdFile;
bool fwd_romfs(const FwdFile *files, uint32_t count, FwdBuf *out, uint64_t *data_size);
bool fwd_pfs0(const FwdFile *files, uint32_t count, FwdBuf *out);

// What the NPDM of an installed Switch 2 game says: the icon borrows its
// signed part, so the icon's program ID stays in the range it allows.
typedef struct {
    uint32_t aci;               // where ACI0 starts
    uint64_t own_id;            // the game's
    uint64_t id_min, id_max;    // what its signature allows
} Sw2IconDonor;
// False when `npdm` is not a Switch 2 game's.
bool sw2_icon_npdm_read(const uint8_t *npdm, size_t size, Sw2IconDonor *out);
// The icon's program ID with this donor; 0 when its range holds none.
uint64_t sw2_icon_id(const Sw2IconDonor *d);

typedef struct {
    const void *loader;     // kaiHEN's own loader: it starts /hbmenu.nro
    size_t      loader_size;
    const void *npdm;       // the donor's main.npdm
    size_t      npdm_size;
    const void *icon;       // JPEG, 256 x 256
    size_t      icon_size;
    const char *name;       // the HOME menu's
    const char *author;
} Sw2IconInput;

// SHA-256, provided by the caller (main.c on the console, the host test).
void sw2_icon_sha256(const void *data, size_t size, uint8_t out[32]);

// The NSP into `out` (freed with fwd_buf_free); *id: its program ID, when set.
bool sw2_icon_build(const Sw2IconInput *in, FwdBuf *out, uint64_t *id);
