/* ROM 0x0D131C: select an object update by the state at A5+0x6EFD. */
#include "bb_auto.h"

/* ROM 0x0D133C: choose the animation update from the state at A0+0x6C. */
static int update_animation(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);         /* 0x0D133C-0x0D133E */
    uint32_t target = rd32(m, 0x0D134Cu + r->d[0] * 4u);

    push_long(m, r, 0x0D1348u);                /* 0x0D1342 */
    switch (target) {
    case 0x0D13B4u:                            /* ROM 0x0D13B4: clear bit 2 of (A6). */
        wr8(m, r->a[6], rd8(m, r->a[6]) & ~0x04u); /* 0x0D13B4 */
        r->a[7] += 4u;                         /* 0x0D13B8 rts */
        break;
    case 0x0D13BAu:
        if (Bb_0D13BA(m, r) < 0)
            return -1;
        break;
    case 0x0D13D8u:                            /* ROM 0x0D13D8: clear bit 2 of (A6). */
        wr8(m, r->a[6], rd8(m, r->a[6]) & ~0x04u); /* 0x0D13D8 */
        r->a[7] += 4u;                         /* 0x0D13DC rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0D1348 nop / 0x0D134A rts */
    return 0;
}

/* ROM 0x0D1358: toggle the object flag and follow the parent with an offset. */
static int follow_parent(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);         /* 0x0D1358-0x0D135A */
    uint32_t target = rd32(m, 0x0D1368u + r->d[0] * 4u);
    int result = 0;

    push_long(m, r, 0x0D1364u);                /* 0x0D135E */
    switch (target) {
    case 0x0D13DEu:
        result = Bb_0D13DE(m, r);
        break;
    case 0x0D13FCu:
        result = Bb_0D13FC(m, r);
        break;
    case 0x0D141Au:                            /* ROM 0x0D141A: clear bit 2 of (A6). */
        wr8(m, r->a[6], rd8(m, r->a[6]) & ~0x04u); /* 0x0D141A */
        r->a[7] += 4u;                         /* 0x0D141E rts */
        break;
    case 0x0D1420u:
        result = Bb_0D1420(m, r);
        break;
    default:
        return -1;
    }
    if (result < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D1364 nop / 0x0D1366 rts */
    return 0;
}

/* ROM 0x0D1378: select how the object approaches the parent position. */
static int approach_parent(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);         /* 0x0D1378-0x0D137A */
    uint32_t target = rd32(m, 0x0D1388u + r->d[0] * 4u);
    int result;

    push_long(m, r, 0x0D1384u);                /* 0x0D137E */
    switch (target) {
    case 0x0D143Eu:
        result = Bb_0D143E(m, r);
        break;
    case 0x0D148Cu:
        result = Bb_0D148C(m, r);
        break;
    case 0x0D14E0u:
        result = Bb_0D14E0(m, r);
        break;
    default:
        return -1;
    }
    if (result < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D1384 nop / 0x0D1386 rts */
    return 0;
}

/* ROM 0x0D1394: copy the parent position with an offset in states 0 to 2. */
static int copy_parent_position(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);         /* 0x0D1394-0x0D1396 */
    uint32_t target = rd32(m, 0x0D13A4u + r->d[0] * 4u);

    push_long(m, r, 0x0D13A0u);                /* 0x0D139A */
    switch (target) {
    case 0x0D14E0u:
        if (Bb_0D14E0(m, r) < 0)
            return -1;
        break;
    case 0x0D14FAu:                            /* ROM 0x0D14FA: return in parent state 3. */
        r->a[7] += 4u;                         /* 0x0D14FA rts */
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                             /* 0x0D13A0 nop / 0x0D13A2 rts */
    return 0;
}

int Bb_0D131C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[5] + 0x6EFDu);       /* 0x0D131C-0x0D131E */
    uint32_t target = rd32(m, 0x0D132Cu + r->d[0] * 4u);
    int result;

    push_long(m, r, 0x0D1328u);                /* 0x0D1322 */
    switch (target) {
    case 0x0D133Cu:
        result = update_animation(m, r);
        break;
    case 0x0D1358u:
        result = follow_parent(m, r);
        break;
    case 0x0D1378u:
        result = approach_parent(m, r);
        break;
    case 0x0D1394u:
        result = copy_parent_position(m, r);
        break;
    default:
        return -1;
    }
    if (result < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0D1328 nop / 0x0D132A rts */
    return 0;
}
