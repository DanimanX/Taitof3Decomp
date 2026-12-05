/* ROM 0x0B6572: build the high-score screen's six ranking lines: after the
 * 0x01B3E0/0x00CFE6 setup (sprite block at A0 = 0x4A4EC) it runs 0x0B66C0 to
 * redraw the six lines, clears the "lines" area through 0x0AFC24 with the
 * rectangle 0x28,0xA0 size 0x108, then walks the six entries of the 8-byte
 * table at 0x0B65F8 backwards through 0x0AFC24 and stores the resulting glyph
 * long at A3+0x2C and the line's sprite block (0x0B670C + 4*D6) at A3+0x28.
 * Finally it pushes yield code 2 for Line-A 0xA010.
 * PREFIX ONLY: $A010 hands the frame to the scheduler, so the capture stops
 * at the trap PC (0x0B65F0); the yield itself is not translated. */
#include "bb_auto.h"

int Bb_0B6572(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0, d6;
    uint16_t d1, d2;
    uint32_t d3;

    push_long(m, r, 0x000B6578u);                    /* 0x0B6572 jsr $1b3e0.l */
    if (Bb_01B3E0(m, r) < 0)
        return -1;
    r->a[0] = 0x0004A4ECu;                           /* 0x0B6578 lea.l $4a4ec.l,a0 */
    push_long(m, r, 0x000B6584u);                    /* 0x0B657E jsr $cfe6.l */
    if (Bb_00CFE6(m, r) < 0)
        return -1;
    push_long(m, r, 0x000B6588u);                    /* 0x0B6584 bsr.w $b66c0 */
    if (Bb_0B66C0(m, r) < 0)
        return -1;

    wr16(m, a5 + 0x6DBAu, 0x0258u);                  /* 0x0B6588 move.w #$258,$6dba(a5) */
    push_word(m, r, 0x0108u);                        /* 0x0B658E move.w #$108,-(a7) */
    push_word(m, r, 0x00A0u);                        /* 0x0B6592 move.w #$a0,-(a7) */
    push_word(m, r, 0x0028u);                        /* 0x0B6596 move.w #$28,-(a7) */
    push_long(m, r, 0x000B65A0u);                    /* 0x0B659A jsr $afc24.l */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0B65A0 lea.l $6(a7),a7 */
    if (!(r->sr & 0x01u))                            /* 0x0B65A4 bcs.b $b65ac */
        wr16(m, r->a[3] + 0x2Cu, 5u);                /* 0x0B65A6 move.w #$5,$2c(a3) */

    d0 = 5u;                                         /* 0x0B65AC move.w #$5,d0 */
    r->d[6] &= 0xFFFF0000u;                          /* 0x0B65B0 clr.w d6 */
    for (;;) {
        d6 = (uint16_t)r->d[6];
        d1 = rd16(m, 0x000B65F8u + (uint32_t)(uint16_t)d0 * 8u); /* 0x0B65B2 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        d2 = rd16(m, 0x000B65FAu + (uint32_t)(uint16_t)d0 * 8u); /* 0x0B65B8 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        d3 = rd32(m, 0x000B65FCu + (uint32_t)(uint16_t)d0 * 8u); /* 0x0B65BE */
        r->d[3] = d3;

        push_word(m, r, 0x0132u);                    /* 0x0B65C4 move.w #$132,-(a7) */
        push_word(m, r, d1);                         /* 0x0B65C8 move.w d1,-(a7) */
        push_word(m, r, d2);                         /* 0x0B65CA move.w d2,-(a7) */
        push_long(m, r, 0x000B65D2u);                /* 0x0B65CC jsr $afc24.l */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                               /* 0x0B65D2 lea.l $6(a7),a7 */
        if (!(r->sr & 0x01u)) {                      /* 0x0B65D6 bcs.b $b65e6 */
            wr32(m, r->a[3] + 0x2Cu, d3);            /* 0x0B65D8 move.l d3,$2c(a3) */
            r->a[0] = rd32(m, 0x000B670Cu + (uint32_t)(uint16_t)d6 * 4u); /* 0x0B65DC */
            wr32(m, r->a[3] + 0x28u, r->a[0]);       /* 0x0B65E2 move.l a0,$28(a3) */
        }
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(d6 + 1u); /* 0x0B65E6 addq.w #1,d6 */
        d0 = (uint16_t)(d0 - 1u);                    /* 0x0B65E8 dbra d0 */
        if (d0 == 0xFFFFu) {
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
            break;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    }

    push_word(m, r, 2u);                             /* 0x0B65EC move.w #$2,-(a7) */
    /* 0x0B65F0 dc.w $a010 -> 0x0E9716: yield; capture exit. */
    return 0;
}
