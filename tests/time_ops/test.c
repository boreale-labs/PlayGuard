#include "check.h"
#include <stdio.h>
#include <string.h>
#include "time_ops.h"
#include "core/write_guard.h"

enum { MOCK_ERROR = 0x701, ROOT_KIND = 99, MAX_HANDLES = 64 };
typedef struct { bool active; unsigned root_call; u32 kind; } Handle;
static struct {
    Handle handles[MAX_HANDLES];
    unsigned next_handle, active, opened, closed, root_calls, writes;
    unsigned fail_root_call, fail_root_call2, fail_child_root, fail_read_root, fail_flag_root;
    char last_root[8];        /* the service the last root asked for */
    u32 fail_child_kind, fail_read_kind, fail_flag_command;
    bool fail_write, automatic, accuracy, use_readback;
    u64 clock_value, written, readback;
    u64 user_live;            /* nonzero: the user clock read in the write session */
    bool fail_now;            /* timeGetCurrentTime fails */
    bool fail_steady;         /* timeGetStandardSteadyClockTimePoint fails */
    s64 steady;               /* what it returns */
    u64 now;                  /* what it returns */
    int posix_count;          /* timeToPosixTimeWithMyRule: how many candidates */
    u64 posix0;               /* the first one (the next is an hour later) */
    int zone;                 /* nonzero: a real time zone (Zone_*), not the fixed answer */
} model;

/* Time zones the console's rule can be given: the offset (seconds) before
 * change[0], after it, and so on. Instants are UTC. */
enum { Zone_None, Zone_Paris, Zone_NewYork, Zone_Kathmandu, Zone_Utc };
typedef struct { u64 change[2]; s64 offset[3]; int changes; } Zone;

static u64 utc_at(int y, unsigned m, unsigned d, unsigned h, unsigned mi)
{
    return (u64)(calendar_days_from_civil(y, m, d) * 86400 + h * 3600 + mi * 60);
}

static Zone zone_of(int id)
{
    Zone z;
    memset(&z, 0, sizeof(z));
    switch (id) {
    case Zone_Paris:      /* 2026: 29 March 01:00 UTC forward, 25 October 01:00 UTC back */
        z.change[0] = utc_at(2026, 3, 29, 1, 0); z.change[1] = utc_at(2026, 10, 25, 1, 0);
        z.offset[0] = 3600; z.offset[1] = 7200; z.offset[2] = 3600; z.changes = 2; break;
    case Zone_NewYork:    /* 2026: 8 March 07:00 UTC forward, 1 November 06:00 UTC back */
        z.change[0] = utc_at(2026, 3, 8, 7, 0); z.change[1] = utc_at(2026, 11, 1, 6, 0);
        z.offset[0] = -5 * 3600; z.offset[1] = -4 * 3600; z.offset[2] = -5 * 3600; z.changes = 2; break;
    case Zone_Kathmandu:  /* UTC+5:45, no change */
        z.offset[0] = 5 * 3600 + 45 * 60; break;
    default: break;       /* Zone_Utc */
    }
    return z;
}

static s64 zone_offset(const Zone *z, u64 posix)
{
    int i = 0;
    while (i < z->changes && posix >= z->change[i]) i++;
    return z->offset[i];
}

static void reset(void)
{
    CHECK(model.active == 0);
    memset(&model, 0, sizeof(model));
    model.automatic = true;
    model.accuracy = true;
    model.clock_value = 1000;
}

static void assert_released(void)
{
    CHECK(model.active == 0);
    CHECK(model.opened == model.closed);
}

static void open_handle(Service *service, unsigned root_call, u32 kind)
{
    CHECK(service->handle == 0);
    CHECK(model.next_handle + 1 < MAX_HANDLES);
    service->handle = ++model.next_handle;
    model.handles[service->handle] = (Handle){ true, root_call, kind };
    model.active++;
    model.opened++;
    /* Only one root and its current child may be open at once. */
    CHECK(model.active <= 2);
}

Result smGetService(Service *service, const char *name)
{
    CHECK(strcmp(name, "time:s") == 0 || strcmp(name, "time:u") == 0);
    CHECK(model.active == 0); /* A prior operation must have released its root. */
    snprintf(model.last_root, sizeof(model.last_root), "%s", name);
    model.root_calls++;
    if (model.root_calls == model.fail_root_call || model.root_calls == model.fail_root_call2) return MOCK_ERROR;
    open_handle(service, model.root_calls, ROOT_KIND);
    return 0;
}

void serviceClose(Service *service)
{
    if (service->handle == 0) return; /* libnx accepts an inactive service. */
    CHECK(service->handle < MAX_HANDLES);
    Handle *handle = &model.handles[service->handle];
    CHECK(handle->active);
    if (handle->kind == ROOT_KIND) CHECK(model.active == 1);
    handle->active = false;
    model.active--;
    model.closed++;
    service->handle = 0;
}

Result mock_dispatch(Service *service, u32 command, void *out, size_t out_size,
                     const void *in, size_t in_size, SfDispatchParams params)
{
    REQUIRE(service->handle > 0 && service->handle < MAX_HANDLES);
    Handle *handle = &model.handles[service->handle];
    CHECK(handle->active); /* No IPC may use a released handle. */
    if (handle->kind == ROOT_KIND) {
        CHECK(in == NULL && in_size == 0);
        if (params.out_num_objects != 0) {
            REQUIRE(params.out_num_objects == 1 && params.out_objects != NULL);
            CHECK(out == NULL && out_size == 0);
            CHECK(command == 0 || command == 1 || command == 3 || command == 4);
            if (handle->root_call == model.fail_child_root && command == model.fail_child_kind)
                return MOCK_ERROR;
            open_handle(params.out_objects, handle->root_call, command);
            return 0;
        }
        CHECK(command == 100 || command == 200);
        REQUIRE(out != NULL && out_size == 1);
        if (handle->root_call == model.fail_flag_root && command == model.fail_flag_command)
            return MOCK_ERROR;
        bool value = command == 100 ? model.automatic : model.accuracy;
        memcpy(out, &value, sizeof(value));
        return 0;
    }
    CHECK(params.out_num_objects == 0);
    if (in != NULL) {
        CHECK(handle->kind == 1 && command == 1);
        REQUIRE(in_size == sizeof(u64) && out == NULL);
        model.writes++;
        memcpy(&model.written, in, sizeof(model.written));
        if (model.fail_write) return MOCK_ERROR;
        model.clock_value = model.written;
        return 0;
    }
    if (handle->kind == 3) { /* ITimeZoneService::GetDeviceLocationName */
        REQUIRE(command == 0 && out != NULL && out_size == 0x24);
        memset(out, 0, out_size);
        memcpy(out, "Europe/Paris", 12);
        return 0;
    }
    REQUIRE(command == 0 && out != NULL && out_size == sizeof(u64));
    if (handle->root_call == model.fail_read_root && handle->kind == model.fail_read_kind)
        return MOCK_ERROR;
    u64 value = model.clock_value;
    if (model.use_readback && handle->root_call == 2 && handle->kind == 1)
        value = model.readback;
    if (model.user_live && handle->root_call == 2 && handle->kind == 0)
        value = model.user_live;
    memcpy(out, &value, sizeof(value));
    return 0;
}

static void test_network_accuracy(void)
{
    bool accurate = true;
    reset();
    model.accuracy = false;
    CHECK(time_network_accuracy(&accurate) == 0 && !accurate);
    CHECK(model.root_calls == 1 && model.opened == 1);   /* no clock sub-session */
    assert_released();

    reset();
    CHECK(time_network_accuracy(&accurate) == 0 && accurate);
    assert_released();

    /* time:s refused (the agent has time:u only): time:u answers. */
    reset();
    model.fail_root_call = 1;
    CHECK(time_network_accuracy(&accurate) == 0 && accurate);
    CHECK(model.root_calls == 2 && !strcmp(model.last_root, "time:u"));
    assert_released();

    reset();
    model.fail_root_call = 1;
    model.fail_root_call2 = 2;
    CHECK(time_network_accuracy(&accurate) == MOCK_ERROR && !accurate);
    assert_released();

    reset();
    model.fail_flag_root = 1;
    model.fail_flag_command = 200;
    CHECK(time_network_accuracy(&accurate) == MOCK_ERROR && !accurate);
    assert_released();
}

static void test_snapshot_failures(void)
{
    TimeSnapshot snapshot;
    reset();
    time_clock_snapshot(&snapshot);
    CHECK(snapshot.service_rc == 0 && snapshot.user_rc == 0 && snapshot.network_rc == 0);
    CHECK(snapshot.local_rc == 0 && snapshot.automatic_rc == 0 && snapshot.accuracy_rc == 0);
    CHECK(snapshot.user_time == 1000 && snapshot.network_time == 1000 && snapshot.local_time == 1000);
    CHECK(snapshot.automatic && snapshot.accuracy);
    CHECK(snapshot.location_rc == 0 && strcmp(snapshot.location, "Europe/Paris") == 0);
    assert_released();

    /* time:s refused, as to the agent: read through time:u. */
    reset();
    model.fail_root_call = 1;
    time_clock_snapshot(&snapshot);
    CHECK(model.root_calls == 2 && !strcmp(model.last_root, "time:u"));
    CHECK(snapshot.service_rc == 0 && snapshot.network_rc == 0 && snapshot.network_time == 1000);
    assert_released();

    /* Both refused. */
    reset();
    model.fail_root_call = 1;
    model.fail_root_call2 = 2;
    time_clock_snapshot(&snapshot);
    CHECK(snapshot.service_rc == MOCK_ERROR && snapshot.user_rc == MOCK_ERROR);
    CHECK(snapshot.network_rc == MOCK_ERROR && snapshot.local_rc == MOCK_ERROR);
    CHECK(snapshot.automatic_rc == MOCK_ERROR && snapshot.accuracy_rc == MOCK_ERROR);
    CHECK(!snapshot.automatic && !snapshot.accuracy);
    CHECK(model.opened == 0);
    assert_released();

    const u32 clock_commands[] = { 0, 1, 4 };
    for (unsigned i = 0; i < 3; i++) {
        for (unsigned read_failure = 0; read_failure < 2; read_failure++) {
            reset();
            if (read_failure) {
                model.fail_read_root = 1;
                model.fail_read_kind = clock_commands[i];
            } else {
                model.fail_child_root = 1;
                model.fail_child_kind = clock_commands[i];
            }
            time_clock_snapshot(&snapshot);
            Result results[] = { snapshot.user_rc, snapshot.network_rc, snapshot.local_rc };
            u64 values[] = { snapshot.user_time, snapshot.network_time, snapshot.local_time };
            for (unsigned j = 0; j < 3; j++) {
                CHECK(results[j] == (i == j ? MOCK_ERROR : 0));
                CHECK(values[j] == (i == j ? 0 : 1000));
            }
            assert_released();
        }
    }
    for (unsigned i = 0; i < 2; i++) {
        reset();
        model.fail_flag_root = 1;
        model.fail_flag_command = i ? 200 : 100;
        time_clock_snapshot(&snapshot);
        CHECK((i ? snapshot.accuracy_rc : snapshot.automatic_rc) == MOCK_ERROR);
        CHECK(!(i ? snapshot.accuracy : snapshot.automatic));
        assert_released();
    }
}

static void test_automatic_gate(bool read_only)
{
    TimeApply apply;
    core_set_read_only(read_only);
    for (unsigned scenario = 0; scenario < 3; scenario++) {
        reset();
        if (scenario == 0) model.automatic = false;
        if (scenario == 1) {
            model.fail_flag_root = 1;
            model.fail_flag_command = 100;
        }
        if (scenario == 2) { model.fail_root_call = 1; model.fail_root_call2 = 2; }   /* time:s, then time:u */
        time_clock_apply(2000, &apply);
        CHECK(!apply.write_attempted && !apply.verify_attempted && !apply.verified);
        CHECK(model.writes == 0);
        if (read_only) {
            CHECK(apply.open_rc == NXM_RC_READ_ONLY);   /* read-only is checked first */
        } else {
            CHECK(apply.refused_automatic);
            CHECK(model.root_calls == (scenario == 2 ? 2 : 1));
        }
        assert_released();
    }
    core_set_read_only(false);
}

static void test_apply_failures(void)
{
    TimeApply apply;
    for (unsigned scenario = 0; scenario < 4; scenario++) {
        reset();
        if (scenario == 0) model.fail_root_call = 2;
        if (scenario == 1) { model.fail_child_root = 2; model.fail_child_kind = 1; }
        if (scenario == 2) model.fail_write = true;
        if (scenario == 3) { model.fail_read_root = 2; model.fail_read_kind = 1; }
        time_clock_apply(2000, &apply);
        CHECK(!apply.verified);
        if (scenario < 2) {
            CHECK(apply.open_rc == MOCK_ERROR && !apply.write_attempted);
            CHECK(model.writes == 0);
        } else {
            CHECK(apply.open_rc == 0 && apply.write_attempted && model.writes == 1);
            CHECK(apply.write_rc == (scenario == 2 ? MOCK_ERROR : 0));
            CHECK(apply.verify_attempted == (scenario == 3));
            if (scenario == 3) CHECK(apply.verify_rc == MOCK_ERROR);
        }
        CHECK(apply.after.service_rc == 0);
        assert_released();
    }
}

static void test_readback_and_accuracy(void)
{
    const u64 readbacks[] = { 1999, 2000, 2005, 2006 };
    for (unsigned i = 0; i < 4; i++) {
        TimeApply apply;
        reset();
        model.use_readback = true;
        model.readback = readbacks[i];
        time_clock_apply(2000, &apply);
        CHECK(apply.write_attempted && apply.verify_attempted);
        CHECK(apply.write_rc == 0 && apply.verify_rc == 0);
        CHECK(apply.verified == (i == 1 || i == 2));
        CHECK(apply.readback == readbacks[i]);
        CHECK(model.writes == 1 && model.written == 2000);
        assert_released();
    }
    for (unsigned failed_accuracy = 0; failed_accuracy < 2; failed_accuracy++) {
        TimeApply apply;
        reset();
        model.accuracy = false;
        if (failed_accuracy) { model.fail_flag_root = 3; model.fail_flag_command = 200; }
        time_clock_apply(2000, &apply);
        CHECK(apply.verified); /* Readback success cannot manufacture accuracy. */
        CHECK(!apply.before.accuracy && !apply.after.accuracy);
        CHECK(apply.after.accuracy_rc == (failed_accuracy ? MOCK_ERROR : 0));
        assert_released();
    }
    /* Overflow boundary: readback subtraction must never wrap into success. */
    TimeApply apply;
    reset();
    model.use_readback = true;
    model.readback = 0;
    time_clock_apply(UINT64_MAX, &apply);
    CHECK(!apply.verified);
    assert_released();
}

static void test_read_only(void)
{
    TimeApply apply;
    reset();
    core_set_read_only(true);
    time_clock_apply(2000, &apply);
    CHECK(apply.open_rc == NXM_RC_READ_ONLY);
    CHECK(!apply.write_attempted && !apply.verify_attempted && !apply.verified);
    CHECK(model.writes == 0 && model.clock_value == 1000);
    CHECK(model.root_calls == 2); /* Both snapshots release their own handles. */
    assert_released();

    /* Leaving read-only mode makes the clock writable again. */
    reset();
    core_set_read_only(false);
    time_clock_apply(2000, &apply);
    CHECK(apply.write_attempted && model.writes == 1);
    assert_released();
}

/* No time server answered: the network clock is set to the user clock, read
 * in the write session itself, whatever automatic correction says. */
static void test_set_to_user(void)
{
    TimeApply apply;
    for (unsigned automatic = 0; automatic < 2; automatic++) {
        reset();
        model.automatic = automatic != 0;
        model.user_live = 1500;   /* the user clock went on during the confirmation */
        time_clock_set_to_user(&apply);
        CHECK(!apply.refused_automatic && apply.open_rc == 0);
        CHECK(apply.write_attempted && apply.write_rc == 0 && apply.verified);
        CHECK(model.writes == 1 && model.written == 1500 && apply.target == 1500);
        CHECK(apply.before.user_time == 1000 && apply.after.network_time == 1500);
        CHECK(model.root_calls == 3);   /* snapshot, write, snapshot */
        assert_released();
    }

    /* Read-only, or the PIN refused: nothing opened beyond both snapshots. */
    reset();
    core_set_read_only(true);
    time_clock_set_to_user(&apply);
    CHECK(apply.open_rc == NXM_RC_READ_ONLY && !apply.write_attempted);
    CHECK(model.writes == 0 && model.root_calls == 2);
    assert_released();
    core_set_read_only(false);

    /* The user clock cannot be read: nothing written. */
    reset();
    model.fail_read_root = 2;
    model.fail_read_kind = 0;
    time_clock_set_to_user(&apply);
    CHECK(apply.open_rc == MOCK_ERROR && !apply.write_attempted && model.writes == 0);
    assert_released();

    /* The write or its readback fails. */
    for (unsigned scenario = 0; scenario < 3; scenario++) {
        reset();
        if (scenario == 0) model.fail_write = true;
        if (scenario == 1) { model.fail_read_root = 2; model.fail_read_kind = 1; }
        if (scenario == 2) { model.use_readback = true; model.readback = 994; }
        time_clock_set_to_user(&apply);
        CHECK(apply.write_attempted && model.writes == 1 && !apply.verified);
        CHECK(apply.write_rc == (scenario == 0 ? MOCK_ERROR : 0));
        CHECK(apply.verify_attempted == (scenario != 0));
        assert_released();
    }
}

Result timeToCalendarTimeWithMyRule(u64 timestamp, TimeCalendarTime *caltime, TimeCalendarAdditionalInfo *info)
{
    if (timestamp == 0) return MOCK_ERROR;
    memset(caltime, 0, sizeof(*caltime));
    if (model.zone) {
        const Zone z = zone_of(model.zone);
        const s64 off = zone_offset(&z, timestamp);
        const s64 wall = (s64)timestamp + off, days = wall / 86400 - (wall % 86400 < 0);
        int y;
        unsigned m, d;
        calendar_civil_from_days(days, &y, &m, &d);
        const s64 rest = wall - days * 86400;
        caltime->year = (u16)y; caltime->month = (u8)m; caltime->day = (u8)d;
        caltime->hour = (u8)(rest / 3600); caltime->minute = (u8)(rest / 60 % 60); caltime->second = (u8)(rest % 60);
        if (info) { memset(info, 0, sizeof(*info)); info->wday = (u32)calendar_weekday(days); info->offset = (int32_t)off; }
        return 0;
    }
    caltime->year = 2026; caltime->month = 10; caltime->day = 7;
    caltime->hour = 14; caltime->minute = 3; caltime->second = 12;
    if (info) { memset(info, 0, sizeof(*info)); info->wday = 3; info->offset = 7200; }
    return 0;
}

Result timeToPosixTimeWithMyRule(const TimeCalendarTime *caltime, u64 *list, s32 list_count, s32 *count)
{
    REQUIRE(caltime && list && count && list_count >= 2);
    if (model.posix_count < 0) return MOCK_ERROR;
    if (model.zone) {
        const Zone z = zone_of(model.zone);
        const s64 wall = calendar_days_from_civil(caltime->year, caltime->month, caltime->day) * 86400 +
                         caltime->hour * 3600 + caltime->minute * 60 + caltime->second;
        s32 n = 0;
        for (int i = 0; i <= z.changes && n < 2; i++) {
            const u64 p = (u64)(wall - z.offset[i]);
            if (zone_offset(&z, p) == z.offset[i] && (n == 0 || list[0] != p)) list[n++] = p;
        }
        if (n == 2 && list[1] < list[0]) { u64 t = list[0]; list[0] = list[1]; list[1] = t; }
        *count = n;
        return 0;
    }
    for (int i = 0; i < model.posix_count && i < list_count; i++) list[i] = model.posix0 + 3600u * (u64)i;
    *count = model.posix_count;
    return 0;
}

Result timeGetCurrentTime(TimeType type, u64 *timestamp)
{
    CHECK(type == TimeType_UserSystemClock);   /* what the HOME menu shows */
    if (model.fail_now) return MOCK_ERROR;
    *timestamp = model.now;
    return 0;
}

Result timeGetStandardSteadyClockTimePoint(TimeSteadyClockTimePoint *out)
{
    if (model.fail_steady) return MOCK_ERROR;
    out->time_point = model.steady;
    for (int i = 0; i < 16; i++) out->source_id.uuid[i] = (u8)(0xA0 + i);
    return 0;
}

static void test_steady(void)
{
    /* Seconds and the source, read through libnx's own session (no handle). */
    reset();
    model.steady = 123456;
    u64 s = 0;
    u8 id[16];
    memset(id, 0, sizeof(id));
    CHECK(time_steady_now(&s, id) == 0);
    CHECK(s == 123456 && id[0] == 0xA0 && id[15] == 0xAF);
    CHECK(time_steady_now(NULL, NULL) == 0);
    model.steady = -5;                 /* never a huge unsigned value */
    CHECK(time_steady_now(&s, NULL) == 0 && s == 0);
    model.fail_steady = true;
    s = 7;
    CHECK(time_steady_now(&s, id) == MOCK_ERROR && s == 7);
    assert_released();
}

static bool refuse(void) { return false; }

static void test_change_check(void)
{
    /* Setting the network clock is a change: the PIN check can refuse it. */
    reset();
    model.automatic = true;
    core_set_change_check(refuse);
    TimeApply apply;
    time_clock_apply(2000, &apply);
    CHECK(apply.open_rc == NXM_RC_NOT_CONFIRMED && !apply.write_attempted && model.writes == 0);
    core_set_change_check(NULL);
    assert_released();
}

static void test_local_time(void)
{
    reset();
    model.now = 1791374592;
    u64 posix = 0;
    LocalTime l;
    CHECK(time_local_now(&posix, &l));
    CHECK(posix == model.now);
    CHECK(l.year == 2026 && l.month == 10 && l.day == 7 && l.hour == 14 && l.minute == 3 && l.second == 12);
    CHECK(l.wday == 3);
    CHECK(time_local_now(&posix, NULL) && posix == model.now);

    /* The live clock unreadable: the C library's clock instead. */
    model.fail_now = true;
    CHECK(time_local_now(&posix, &l) && posix > 1700000000u);
    /* No local time for it (the rule refuses 0): false, POSIX time still set. */
    model.fail_now = false;
    model.now = 0;
    CHECK(!time_local_now(&posix, &l) && posix == 0);

    /* The rule's wall-time lookup: 0, 1 or 2 answers, never more. */
    const TimeRule *rule = time_console_rule();
    const LocalTime wall = { 2026, 10, 25, 2, 30, 0, 0 };
    u64 c[2] = { 0, 0 };
    model.posix_count = 2; model.posix0 = 5000;
    CHECK(rule->to_posix(rule->ctx, &wall, c) == 2 && c[0] == 5000 && c[1] == 8600);
    model.posix_count = 1;
    CHECK(rule->to_posix(rule->ctx, &wall, c) == 1);
    model.posix_count = 0;
    CHECK(rule->to_posix(rule->ctx, &wall, c) == 0);
    model.posix_count = -1;   /* the service fails */
    CHECK(rule->to_posix(rule->ctx, &wall, c) == 0);
    CHECK(model.active == 0);   /* no time:s handle involved */
}

static LocalTime local_of(u64 posix)
{
    LocalTime l;
    memset(&l, 0, sizeof(l));
    CHECK(time_console_rule()->to_local(NULL, posix, &l));
    return l;
}

/* The console's time zone, not UTC: the wall clock, the day of the week and
 * the date follow the offset (a Switch whose zone is not UTC must not show
 * or file anything under the UTC day). */
static void test_zone_offsets(void)
{
    char text[64];
    reset();
    model.zone = Zone_Paris;
    LocalTime l = local_of(utc_at(2026, 1, 15, 23, 30));   /* winter: UTC+1, next day */
    CHECK(l.year == 2026 && l.month == 1 && l.day == 16 && l.hour == 0 && l.minute == 30 && l.wday == 5);
    l = local_of(utc_at(2026, 7, 15, 22, 30));             /* summer: UTC+2 */
    CHECK(l.day == 16 && l.hour == 0 && l.minute == 30 && l.wday == 4);
    l = local_of(utc_at(2026, 7, 15, 12, 0));               /* same UTC hour, other offset than winter */
    CHECK(l.day == 15 && l.hour == 14);
    time_format_local(utc_at(2026, 7, 15, 12, 0), text, sizeof(text));
    CHECK(strcmp(text, "2026-07-15 14:00:00") == 0);
    time_format_local(utc_at(2026, 12, 31, 23, 59), text, sizeof(text));   /* the year changes locally */
    CHECK(strcmp(text, "2027-01-01 00:59:00") == 0);

    model.zone = Zone_NewYork;   /* behind UTC: the date goes back */
    l = local_of(utc_at(2026, 1, 1, 3, 0));
    CHECK(l.year == 2025 && l.month == 12 && l.day == 31 && l.hour == 22 && l.wday == 3);
    l = local_of(utc_at(2026, 7, 4, 3, 30));
    CHECK(l.month == 7 && l.day == 3 && l.hour == 23 && l.minute == 30 && l.wday == 5);

    model.zone = Zone_Kathmandu;   /* an offset that is not a whole hour */
    l = local_of(utc_at(2026, 3, 1, 18, 15));
    CHECK(l.month == 3 && l.day == 2 && l.hour == 0 && l.minute == 0 && l.wday == 1);

    /* time_local_now: the POSIX time is the user clock whatever the zone. */
    model.zone = Zone_Paris;
    model.now = utc_at(2026, 7, 15, 22, 30);
    u64 posix = 0;
    CHECK(time_local_now(&posix, &l) && posix == model.now);
    CHECK(l.day == 16 && l.hour == 0 && l.wday == 4);
    model.zone = Zone_Utc;
    CHECK(time_local_now(&posix, &l) && posix == model.now && l.day == 15 && l.hour == 22);
}

/* Day windows (history, limits) through the console's rule: a day is a
 * calendar day, 23 or 25 hours long around a change, and its start is local
 * midnight, not UTC midnight. */
static void test_zone_days(void)
{
    const TimeRule *rule = time_console_rule();
    reset();
    model.zone = Zone_Paris;

    /* An ordinary evening: today began 22:00 UTC the day before (summer). */
    u64 now = utc_at(2026, 7, 15, 10, 0);
    CHECK(local_midnight(rule, now, 0) == utc_at(2026, 7, 14, 22, 0));
    CHECK(local_midnight(rule, now, 1) == utc_at(2026, 7, 13, 22, 0));
    /* 00:30 local on the 16th (22:30 UTC the 15th): still the 16th. */
    now = utc_at(2026, 7, 15, 22, 30);
    CHECK(local_midnight(rule, now, 0) == utc_at(2026, 7, 15, 22, 0));
    /* 23:59 local on the 15th (21:59 UTC): still the 15th. */
    now = utc_at(2026, 7, 15, 21, 59);
    CHECK(local_midnight(rule, now, 0) == utc_at(2026, 7, 14, 22, 0));

    /* Spring forward, Paris 2026-03-29: that day lasts 23 hours. */
    now = utc_at(2026, 3, 30, 10, 0);
    const u64 d30 = local_midnight(rule, now, 0), d29 = local_midnight(rule, now, 1), d28 = local_midnight(rule, now, 2);
    CHECK(d30 == utc_at(2026, 3, 29, 22, 0));            /* 00:00 CEST */
    CHECK(d29 == utc_at(2026, 3, 28, 23, 0));            /* 00:00 CET */
    CHECK(d30 - d29 == 23 * 3600);
    CHECK(d29 - d28 == 24 * 3600);
    CHECK(local_midnight(rule, now, 7) == utc_at(2026, 3, 22, 23, 0));   /* 7 calendar days, 167 h */
    CHECK(d30 - local_midnight(rule, now, 7) == 7 * 24 * 3600 - 3600);

    /* Fall back, Paris 2026-10-25: that day lasts 25 hours. */
    now = utc_at(2026, 10, 26, 10, 0);
    const u64 e26 = local_midnight(rule, now, 0), e25 = local_midnight(rule, now, 1);
    CHECK(e26 == utc_at(2026, 10, 25, 23, 0));           /* 00:00 CET */
    CHECK(e25 == utc_at(2026, 10, 24, 22, 0));           /* 00:00 CEST */
    CHECK(e26 - e25 == 25 * 3600);
    CHECK(e26 - local_midnight(rule, now, 7) == 7 * 24 * 3600 + 3600);   /* 169 h */
    /* The repeated hour (02:30 local, twice): the rule answers both. */
    const LocalTime twice = { 2026, 10, 25, 2, 30, 0, 0 };
    u64 c[2] = { 0, 0 };
    CHECK(rule->to_posix(rule->ctx, &twice, c) == 2 && c[1] - c[0] == 3600);
    CHECK(c[0] == utc_at(2026, 10, 25, 0, 30));
    /* The skipped hour (02:30 on 29 March does not exist). */
    const LocalTime skipped = { 2026, 3, 29, 2, 30, 0, 0 };
    CHECK(rule->to_posix(rule->ctx, &skipped, c) == 0);
    /* Both sides of the jump map to different local hours. */
    LocalTime l = local_of(utc_at(2026, 3, 29, 0, 59));
    CHECK(l.hour == 1 && l.minute == 59);
    l = local_of(utc_at(2026, 3, 29, 1, 0));
    CHECK(l.hour == 3 && l.minute == 0);

    /* New York, behind UTC: today began 04:00/05:00 UTC, and the change day is 23 h. */
    model.zone = Zone_NewYork;
    now = utc_at(2026, 7, 4, 3, 0);                       /* 23:00 on the 3rd */
    CHECK(local_midnight(rule, now, 0) == utc_at(2026, 7, 3, 4, 0));
    now = utc_at(2026, 3, 9, 12, 0);
    CHECK(local_midnight(rule, now, 0) == utc_at(2026, 3, 9, 4, 0));
    CHECK(local_midnight(rule, now, 1) == utc_at(2026, 3, 8, 5, 0));
    CHECK(local_midnight(rule, now, 0) - local_midnight(rule, now, 1) == 23 * 3600);

    /* UTC+5:45: midnight is 18:15 UTC the day before. */
    model.zone = Zone_Kathmandu;
    now = utc_at(2026, 3, 2, 3, 0);
    CHECK(local_midnight(rule, now, 0) == utc_at(2026, 3, 1, 18, 15));

    /* A zone that cannot answer: the day starts at UTC midnight, never a crash. */
    reset();
    now = 1791374592;
    CHECK(local_midnight(NULL, now, 0) == now - now % 86400);
}

static void test_formatting(void)
{
    char text[64];
    time_format_local(1, text, sizeof(text));
    CHECK(strcmp(text, "2026-10-07 14:03:12") == 0);
    time_format_local(0, text, sizeof(text)); /* falls back to UTC */
    CHECK(strcmp(text, "1970-01-01 00:00:00 UTC") == 0);
    time_format_utc(1791381792ULL, text, sizeof(text));
    CHECK(strstr(text, " UTC") != NULL);
}

static void test_dump_and_repetition(void)
{
    char dump[1024];
    TimeSnapshot snapshot;
    reset();
    model.fail_flag_root = 1;
    model.fail_flag_command = 200;
    time_clock_dump(dump, sizeof(dump));
    CHECK(strstr(dump, "Network clock accuracy sufficient: rc=0x00000701 unavailable") != NULL);
    CHECK(strstr(dump, "Clock service handles released.") != NULL);
    assert_released();
    for (unsigned i = 0; i < 20; i++) {
        reset();
        time_clock_snapshot(&snapshot);
        time_clock_dump(dump, sizeof(dump));
        CHECK(model.writes == 0);
        assert_released();
    }
}

int main(void)
{
    test_snapshot_failures();
    test_network_accuracy();
    test_automatic_gate(false);
    test_automatic_gate(true);
    test_apply_failures();
    test_readback_and_accuracy();
    test_read_only();
    test_set_to_user();
    test_dump_and_repetition();
    test_formatting();
    test_local_time();
    test_zone_offsets();
    test_zone_days();
    test_change_check();
    test_steady();
    return CHECK_DONE("time_ops lifecycle and read-only tests passed");
}
