/* ROM 0x0CF532: dispatch on the object state byte at A0+0x6C. */
#include "bb_auto.h"

/* ROM 0x0CF5AC: initialize coordinates and script pointers. */
static int initialize_object(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6];

    wr16(m, object + 6u, 0x00D4u);                             /* 0x0CF5AC */
    wr16(m, object + 0x0Au, 0xFFE0u);                          /* 0x0CF5B2 */
    wr32(m, object + 0x26u, 0x0CDEA0u);                        /* 0x0CF5B8 */
    wr32(m, object + 0x2Au, rd32(m, object + 0x26u));           /* 0x0CF5C0 */
    wr16(m, object + 0x2Eu, 0u);                               /* 0x0CF5C6 */
    wr32(m, object + 0x66u, rd32(m, object + 0x26u));           /* 0x0CF5CA */
    r->a[7] += 4u;                                             /* 0x0CF5D0 rts */
    return 0;
}

/* ROM 0x0CF5D2: approach the offset position and change scripts on arrival. */
static int approach_target(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[6], target = r->a[0];
    uint32_t arrival_flags = r->a[5] + 0x6F01u;
    uint16_t x, y, distance;

    wr8(m, object, rd8(m, object) | 0x04u);                    /* 0x0CF5D2 */
    push_long(m, r, 0x0CF5DAu);                                /* 0x0CF5D6 bsr */
    if (Bb_0D15D2(m, r) < 0)
        return -1;
    x = (uint16_t)(rd16(m, target + 6u) + rd16(m, object + 0x62u));    /* 0x0CF5DA-0x0CF5DE */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | x;
    y = (uint16_t)(rd16(m, target + 0x0Au) + rd16(m, object + 0x64u)); /* 0x0CF5E2-0x0CF5E6 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | y;

    distance = (uint16_t)(rd16(m, object + 6u) - x);             /* 0x0CF5EA-0x0CF5EE */
    if (distance & 0x8000u)                                     /* 0x0CF5F0-0x0CF5F2 */
        distance = (uint16_t)-distance;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | distance;
    if ((int16_t)distance > 10)                                 /* 0x0CF5F4-0x0CF5F8 */
        goto done;
    distance = (uint16_t)(rd16(m, object + 0x0Au) - y);          /* 0x0CF5FA-0x0CF5FE */
    if (distance & 0x8000u)                                     /* 0x0CF600-0x0CF602 */
        distance = (uint16_t)-distance;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | distance;
    if ((int16_t)distance > 10)                                 /* 0x0CF604-0x0CF608 */
        goto done;
    wr8(m, arrival_flags, rd8(m, arrival_flags) | 0x02u);      /* 0x0CF60A */
    wr16(m, object + 6u, x);                                    /* 0x0CF610 */
    wr16(m, object + 0x0Au, y);                                 /* 0x0CF614 */
    wr32(m, object + 0x26u, 0x0CDE28u);                         /* 0x0CF618 */
    wr32(m, object + 0x2Au, 0x0CDE28u);                         /* 0x0CF620 */
    wr16(m, object + 0x2Eu, 0u);                                /* 0x0CF628 */
    wr32(m, object + 0x66u, rd32(m, object + 0x26u));            /* 0x0CF62C */
done:
    r->a[7] += 4u;                                              /* 0x0CF632 rts */
    return 0;
}

int Bb_0CF532(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                         /* 0x0CF532-0x0CF534 */
    push_long(m, r, 0x0CF53Eu);                                /* 0x0CF538 jsr */
    switch (r->d[0]) {
    case 0:
        r->a[7] += 4u;                                         /* ROM 0x0CF5AA: immediate return. */
        break;
    case 1:
        if (initialize_object(m, r) < 0)
            return -1;
        break;
    case 2:
        if (approach_target(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->a[7] += 4u;                                             /* 0x0CF53E nop, 0x0CF540 rts */
    return 0;
}
