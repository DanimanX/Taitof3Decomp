/* ROM 0x0483B8: play sound 0x1EB via 0x096D0A and advance either the right or left scroll-lock gauge pointer in A5+0x6178, updating A5+0x6158 or A5+0x6156. */
#include "kk_auto.h"

/* ROM 0x096D0A: gate sound-command dispatch on A5+0x1398 bit 7 or A5+0x3156 bit 6, tailing into Kk_096D1A. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0 ||                        /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) != 0u) {                    /* 0x096D10..0x096D16 btst.b #$6,$3156(a5) ; bne.b $96d1a */
        return Kk_096D1A(m, r);
    }
    /* 0x096D18 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                                 /* 0x096D18 rts */
    return 0;
}

int Kk_0483B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint32_t a0;

    push_word(m, r, 0x01EBu);                                      /* 0x0483B8 move.w #$1eb,-(a7) */
    push_long(m, r, 0x000483C2u);                                  /* 0x0483BC jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x0483C2 addq.l #$2,a7 */

    d0w = rd16(m, a4);                                             /* 0x0483C4 move.w (a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != rd16(m, a5 + 0x6156u)) {                            /* 0x0483C6..0x0483CA cmp.w $6156(a5),d0 ; beq.b $483e6 */
        d0w = (uint16_t)(rd16(m, a5 + 0x618Cu) + 1u);              /* 0x0483CC..0x0483D0 addq.w #$1,$618c(a5) ; move.w $618c(a5),d0 */
        wr16(m, a5 + 0x618Cu, d0w);
        r->d[0] = set_word(r->d[0], d0w);
        a0 = rd32(m, a5 + 0x6178u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0483D4 movea.l $6178(a5,d0.w*4),a0 */
        r->a[0] = a0;
        wr16(m, a5 + 0x6158u, rd16(m, rd32(m, a0 - 8u) + 2u));    /* 0x0483DA move.w ([$fff8,a0],$2),$6158(a5) */
        r->a[7] += 4u;                                             /* 0x0483E4 rts */
        return 0;
    }

    /* 0x0483E6 (no capture reaches it yet, not counted) */
    d0w = (uint16_t)(rd16(m, a5 + 0x618Au) - 1u);                  /* 0x0483E6..0x0483EA subq.w #$1,$618a(a5) ; move.w $618a(a5),d0 */
    wr16(m, a5 + 0x618Au, d0w);
    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a5 + 0x6178u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0483EE movea.l $6178(a5,d0.w*4),a0 */
    r->a[0] = a0;
    wr16(m, a5 + 0x6156u, rd16(m, rd32(m, a0 - 8u)));              /* 0x0483F4 move.w ([$fff8,a0]),$6156(a5) */
    r->a[7] += 4u;                                                 /* 0x0483FC rts */
    return 0;
}
