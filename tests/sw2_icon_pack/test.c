// The Switch 2 HOME icon's package (core/sw2_icon_pack.c), built and read back.
#include "check.h"

#include <stdint.h>
#include <string.h>

#include "sw2_icon_pack.h"

// Not SHA-256: enough for the layout, which only copies the hashes. Used by
// both sw2_icon_pack.c and forwarder_pack.c (linked in for
// fwd_pfs0/fwd_romfs/fwd_buf_free), which share this one hash symbol.
void forwarder_sha256(const void *data, size_t size, uint8_t out[32])
{
    uint64_t h = 1469598103934665603ull;
    for (size_t i = 0; i < size; i++) h = (h ^ ((const uint8_t *)data)[i]) * 1099511628211ull;
    for (int i = 0; i < 32; i++) out[i] = (uint8_t)(h >> (8 * (i % 8))) ^ (uint8_t)i;
}

static void le(uint8_t *p, uint64_t v, int n)
{
    for (int i = 0; i < n; i++) p[i] = (uint8_t)(v >> (8 * i));
}

static uint64_t rd(const uint8_t *p, int n)
{
    uint64_t v = 0;
    for (int i = n - 1; i >= 0; i--) v = v << 8 | p[i];
    return v;
}

// A Switch 2 game's main.npdm, reduced to what is read.
static size_t npdm(uint8_t *p, uint64_t own, uint64_t lo, uint64_t hi)
{
    memset(p, 0, 0x500);
    memcpy(p, "META", 4);
    le(p + 0x70, 0x80, 4);
    le(p + 0x74, 0x40, 4);
    le(p + 0x78, 0xC0, 4);
    le(p + 0x7C, 0x400, 4);
    memcpy(p + 0x80, "ACI0", 4);
    le(p + 0x90, own, 8);
    memcpy(p + 0xC0 + 0x300, "ACID", 4);
    le(p + 0xC0 + 0x310, lo, 8);
    le(p + 0xC0 + 0x318, hi, 8);
    return 0x500;
}

static const uint8_t *find(const uint8_t *data, size_t size, const void *what, size_t n)
{
    for (size_t i = 0; i + n <= size; i++)
        if (!memcmp(data + i, what, n)) return data + i;
    return NULL;
}

int main(void)
{
    uint8_t meta[0x500];
    const size_t size = npdm(meta, 0x0400AAAA00000000ull, 0x0400000000010000ull, 0x04FFFFFFFFFFFFFFull);
    Sw2IconDonor d;
    REQUIRE(sw2_icon_npdm_read(meta, size, &d));
    CHECK(d.own_id == 0x0400AAAA00000000ull);
    CHECK(sw2_icon_id(&d) == 0x0400F00000B0E000ull);
    // A range without the trial's ID: its first one, never the game's own.
    d = (Sw2IconDonor){ .own_id = 0x0400000001000000ull, .id_min = 0x0400000001000000ull, .id_max = 0x0400000001FFFFFFull };
    CHECK(sw2_icon_id(&d) == 0x0400000001001000ull);
    d.id_min = d.id_max = d.own_id;
    CHECK(sw2_icon_id(&d) == 0);
    CHECK(!sw2_icon_npdm_read(meta, 0x40, &d));
    meta[0xC0 + 0x300] = 'x';   // a Switch 1 game's signature is shorter
    CHECK(!sw2_icon_npdm_read(meta, size, &d));
    meta[0xC0 + 0x300] = 'A';

    const Sw2IconInput in = { .loader = "NSO0loader", .loader_size = 10, .npdm = meta, .npdm_size = size,
                             .icon = "jpeg", .icon_size = 4, .name = "Trial", .author = "me" };
    FwdBuf nsp;
    uint64_t id = 0;
    REQUIRE(sw2_icon_build(&in, &nsp, &id));
    CHECK(id == 0x0400F00000B0E000ull);
    REQUIRE(!memcmp(nsp.data, "PFS0", 4));
    CHECK(rd(nsp.data + 4, 4) == 3);
    const size_t data = 0x10 + 3 * 0x18 + rd(nsp.data + 8, 4);
    for (int i = 0; i < 3; i++) {
        const uint8_t *nca = nsp.data + data + rd(nsp.data + 0x10 + i * 0x18, 8);
        CHECK(!memcmp(nca + 0x200, "NCA3", 4));
        CHECK(nca[0x206] == 1);
        CHECK(rd(nca + 0x208, 8) == rd(nsp.data + 0x10 + i * 0x18 + 8, 8));
        CHECK(rd(nca + 0x210, 8) == id);
        const size_t nca_size = rd(nca + 0x208, 8);
        if (i == 1) {   // the control data: a NACP that says "Switch 2"
            const uint8_t *nacp = find(nca + 0xC00, nca_size - 0xC00, "Trial", 6);
            REQUIRE(nacp != NULL);
            CHECK(nacp[0x3214] == 3);
            CHECK(nacp[0x3217] == 1);
        }
        if (i == 2) {   // the content meta: an application of the Switch 2
            uint8_t head[8];
            le(head, id, 8);
            const uint8_t *cnmt = find(nca + 0xC00, nca_size - 0xC00, head, 8);
            REQUIRE(cnmt != NULL);
            CHECK(cnmt[0x0C] == 0x80);
            CHECK(cnmt[0x0D] == 1);
        }
    }
    fwd_buf_free(&nsp);
    Sw2IconInput none = in;
    none.npdm_size = 0x40;
    CHECK(!sw2_icon_build(&none, &nsp, &id));
    return CHECK_DONE("sw2_icon_pack: ok");
}
