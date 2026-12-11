/* ROM 0x0A4B5C: blink/prompt initials entry or display fallback entry via Gl_0A49EE across frame yields. */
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

static int yield_one(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_word(m, r, 1u);                                   /* move.w #$1, -(a7) */
    push_long(m, r, ret_pc);                               /* jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != ret_pc)
        return 1;                                          /* yielded to scheduler */
    r->a[7] += 2u;                                         /* addq.l #$2, a7 */
    return 0;
}

int Gl_0A4B5C(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = rd8(m, r->a[2] + 3u);                    /* 0x0A4B5C move.b $3(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    if (d0b >= 8u) {                                       /* 0x0A4B60..0A4B64 cmpi.b #$8, d0 ; bcc $a4c26 */
        r->a[2] = 0x000A4CF6u;                             /* 0x0A4C26 lea.l $a4cf6.l, a2 */
        r->d[1] = set_word(r->d[1], 0x2400u);              /* 0x0A4C2C move.w #$2400, d1 */
        r->d[3] = set_word(r->d[3], 0x0002u);              /* 0x0A4C30 move.w #$2, d3 */
        push_long(m, r, 0x000A4C38u);                      /* 0x0A4C34 bsr.w $a49ee */
        if (Gl_0A49EE(m, r) < 0)
            return -1;
        if (r->pc != 0x000A4C38u)                          /* yielded inside callee */
            return 0;
        r->a[7] += 4u;                                     /* 0x0A4C38 rts */
        return 0;
    }

    wr32(m, r->a[1], r->a[0]);                             /* 0x0A4B68 move.l a0, (a1) */
    wr32(m, r->a[1] + 4u, r->a[0]);                        /* 0x0A4B6A move.l a0, $4(a1) */
    r->d[1] = set_word(r->d[1], 0x2200u);                  /* 0x0A4B6E move.w #$2200, d1 */
    push_long(m, r, 0x000A4B76u);                          /* 0x0A4B72 bsr.w $a4c3a */
    if (sub_0A4C3A(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A4B7Au);                          /* 0x0A4B76 bsr.w $a4c70 */
    if (Gl_0A4C70(m, r) < 0)
        return -1;
    push_long(m, r, 0x000A4B80u);                          /* 0x0A4B7A jsr $a46b6.l */
    if (Gl_0A46B6(m, r) < 0)
        return -1;
    int y = yield_one(m, r, 0x000A4B8Au);                  /* 0x0A4B80..0A4B8A */
    if (y < 0)
        return -1;
    if (y > 0)
        return 0;

    /* 0x0A4B8C..0A4C22 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
