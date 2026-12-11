/* ROM 0x0A474A: display first 4 high-score/credits entries via 0x0A4A38, 0x0A49EE, 0x0A4ABA, 0x0A4B5C, yielding per frame via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x0A4C3A: write '_' glyph via 0x00252A at cursor *(A1) and advance *(A1). */
static int sub_0A4C3A(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x5Fu;             /* 0x0A4C3A move.b #$5f, d1 */
    r->a[0] = rd32(m, r->a[1]);                            /* 0x0A4C3E movea.l (a1), a0 */
    push_long(m, r, 0x000A4C46u);                          /* 0x0A4C40 jsr $252a.l */
    if (Gl_00252A(m, r) < 0)
        return -1;
    wr32(m, r->a[1], r->a[0]);                             /* 0x0A4C46 move.l a0, (a1) */
    r->a[7] += 4u;                                         /* 0x0A4C48 rts */
    return 0;
}

/* ROM 0x0A4A38: draw entry header and yield via 0x0014F2. */
static int sub_0A4A38(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[1], r->a[0]);                             /* 0x0A4A38 move.l a0, (a1) */
    wr32(m, r->a[1] + 4u, r->a[0]);                        /* 0x0A4A3A move.l a0, $4(a1) */
    r->d[1] = set_word(r->d[1], 0x2600u);                  /* 0x0A4A3E move.w #$2600, d1 */
    push_long(m, r, 0x000A4A46u);                          /* 0x0A4A42 bsr.w $a4c3a */
    if (sub_0A4C3A(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A4A4Au);                          /* 0x0A4A46 bsr.w $a4c70 */
    if (Gl_0A4C70(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A4A50u);                          /* 0x0A4A4A jsr $a46b6.l */
    if (Gl_0A46B6(m, r) < 0)
        return -1;
    push_word(m, r, 1u);                                   /* 0x0A4A50 move.w #$1, -(a7) */
    push_long(m, r, 0x000A4A5Au);                          /* 0x0A4A54 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A4A5Au)                              /* yielded to scheduler */
        return 0;
    /* 0x0A4A5A..0x0A4AB8 (no capture reaches it yet, not counted) */
    return -1;
}

int Gl_0A474A(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = 0x0040EFF4u;                                 /* 0x0A474A lea.l $40eff4.l, a3 */
    r->a[0] = 0x0061C034u;                                 /* 0x0A4750 lea.l $61c034.l, a0 */
    r->a[2] = 0x000A4CDAu;                                 /* 0x0A4756 lea.l $a4cda.l, a2 */
    push_long(m, r, 0x000A4760u);                          /* 0x0A475C bsr.w $a4a38 */
    if (sub_0A4A38(m, r) < 0)
        return -1;
    if (r->pc != 0x000A4760u)
        return 0;
    /* 0x0A4760..0x0A489A (no capture reaches it yet, not counted) */
    return -1;
}
