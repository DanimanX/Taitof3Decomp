/* ROM 0x087274: clear layers, reset palettes/line tables, spawn subtask 0x086ACE, and yield one frame via 0x000A86 (later task segments not yet captured). */
#include "kk_auto.h"

static int call(const f3mem_t *m, f3regs_t *r, uint32_t next,
                int (*routine)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, next);
    return routine(m, r);
}

/* ROM 0x00262A: clear the three tile layers and reset their line tables. */
static int clear_layers(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t caller[] = {0x00262Eu, 0x002632u, 0x002636u};
    static const uint32_t cleared[] = {0x0024E8u, 0x002510u, 0x002538u};
    for (unsigned layer = 0; layer < 3; layer++) {
        push_long(m, r, caller[layer]);            /* 0x00262A / 0x00262E / 0x002632 */
        r->a[0] = 0x610000u + layer * 0x1000u;     /* 0x0024D6 / 0x0024FE / 0x002526 */
        r->d[1] = 0x1000u;                         /* 0x0024DC / 0x002504 / 0x00252C */
        if (call(m, r, cleared[layer], Kk_001FC4) < 0) /* 0x0024E2 / 0x00250A / 0x002532 */
            return -1;
        r->a[0] = 0x62A000u + layer * 0x200u;      /* 0x0024E8 / 0x002510 / 0x002538 */
        r->d[1] = 0x200u;                          /* 0x0024EE / 0x002516 / 0x00253E */
        r->d[0] = set_word(r->d[0], 0x3Fu);        /* 0x0024F4 / 0x00251C / 0x002544 */
        if (layer < 2) {
            if (Kk_001FC6(m, r) < 0)               /* 0x0024F8 / 0x002520 */
                return -1;
        } else {
            if (call(m, r, 0x00254Eu, Kk_001FC6) < 0) /* 0x002548 */
                return -1;
            r->a[0] = 0x624400u;                   /* 0x00254E */
            r->d[1] = 0x200u;                      /* 0x002554 */
            push_long(m, r, 0x00255Eu);            /* 0x00255A jsr 0x0025CA */
            r->d[0] = set_word(r->d[0], 0xFE00u);  /* 0x0025CA */
            for (unsigned i = 0; i < 0x100u; i++) { /* 0x0025CE..0x0025D4 */
                wr16(m, r->a[0], rd16(m, r->a[0]) & 0xFE00u);
                r->a[0] += 2u;
            }
            r->d[1] = 0xFFFFu;
            r->a[7] += 4u;                         /* 0x0025D8 */
            r->a[0] = 0x628400u + (int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
            r->d[0] = set_word(r->d[0], 0x80u);    /* 0x002568 */
            r->d[1] = 0x1C0u;                      /* 0x00256C */
            if (Kk_001FC6(m, r) < 0)               /* 0x002572 */
                return -1;
        }
    }
    if (call(m, r, 0x00263Au, Kk_002578) < 0 ||    /* 0x002636 */
        call(m, r, 0x00263Eu, Kk_0025DA) < 0)      /* 0x00263A */
        return -1;
    r->a[7] += 4u;                                 /* 0x00263E -> 0x00265C */
    return 0;
}

int Kk_087274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc != 0x00087274u) {
        /* 0x0872CA..0x08742E (no capture reaches it yet, not counted) */
        return -1;
    }

    if (call(m, r, 0x00087278u, Kk_0026BA) < 0)    /* 0x087274 jsr $26ba.w */
        return -1;
    wr8(m, a5 - 0x7EA0u, 0x00u);                   /* 0x087278 sf.b -$7ea0(a5) */
    if (call(m, r, 0x00087280u, clear_layers) < 0) /* 0x08727C jsr $262a.w */
        return -1;
    if (call(m, r, 0x00087284u, Kk_00268E) < 0)    /* 0x087280 jsr $268e.w */
        return -1;
    if (call(m, r, 0x00087288u, Kk_0003D2) < 0)    /* 0x087284 jsr $3d2.w */
        return -1;

    r->d[0] = 0x00F000F0u;                         /* 0x087288 move.l #$f000f0, d0 */
    r->d[1] = set_word(r->d[1], 0x006Fu);          /* 0x08728E move.w #$6f, d1 */
    r->a[0] = 0x00626200u + (int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x087292..0x087298 */
    for (unsigned i = 0; i < 0x70u; i++) {         /* 0x08729C..0x08729E dbra d1, $8729c */
        wr32(m, r->a[0], r->d[0]);
        r->a[0] += 4u;
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);

    r->a[0] = 0x00620400u;                         /* 0x0872A2 lea.l $620400.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);          /* 0x0872A8 move.w #$2, d0 */
    if (call(m, r, 0x000872B2u, Kk_029DA8) < 0)    /* 0x0872AC jsr $29da8.l */
        return -1;

    push_long(m, r, 0x00086ACEu);                  /* 0x0872B2 move.l #$86ace, -(a7) */
    push_word(m, r, 0x0014u);                      /* 0x0872B8 move.w #$14, -(a7) */
    if (call(m, r, 0x000872C0u, Kk_000C4C) < 0)    /* 0x0872BC jsr $c4c.w */
        return -1;
    r->a[7] += 6u;                                 /* 0x0872C0 addq.l #$6, a7 */

    push_word(m, r, 0x0001u);                      /* 0x0872C2 move.w #$1, -(a7) */
    push_long(m, r, 0x000872CAu);                  /* 0x0872C6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
