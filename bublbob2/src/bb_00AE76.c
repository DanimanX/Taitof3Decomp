/* ROM 0x00AE76: enter a stage phase. Resets the phase cursor A5+0x15C, clears
 * A5+0x205, loads the phase id A5+0x1E2 from the ROM table at 0x46D3C indexed
 * by the round A5+0xF6 (and, when the ROM word at 0xAEB4 is set and the round's
 * entry in the table at 0x00AEB6 is non-zero, clears A5+0x160/0x6CEA), marks
 * A5+0x202, reloads the music/effect id A5+0x20C8 for a phase change (through
 * 0x045B5C) or queues it at A5+0x2284/0x2286, and finally calls 0x00D244 and
 * 0x00D272. The capture is taken at 0x00AF72 (jsr 0x0AD67E), so the
 * translation stops there. In the captured state A5+0x203 is 0, A5+0x1E6
 * (0x91) differs from A5+0x20C4 (0) and A5+0x21C is 0. */
#include "bb_auto.h"

int Bb_00AE76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    r->a[7] += 8u;                                 /* 0x00AE76 addq.l #$8,a7 */

    push_long(m, r, 0x0000AE7Eu);                  /* 0x00AE78 jsr 0x00E93C */
    if (Bb_00E93C(m, r) < 0)
        return -1;

    wr32(m, a5 + 0x015Cu, 0u);                     /* 0x00AE7C */
    wr8(m, a5 + 0x0205u, 0u);                      /* 0x00AE84 */

    d0 = rd16(m, a5 + 0x00F6u);                    /* 0x00AE88 move.w $f6(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
    wr16(m, a5 + 0x01E2u, rd16(m, 0x0046D3Cu + (uint32_t)(int32_t)(int16_t)d0 * 2u)); /* 0x00AE8C */

    if (rd16(m, 0x0000AEB4u) != 0u) {              /* 0x00AE96 tst.w $aeb4 */
        d0 = rd16(m, a5 + 0x00F6u);                /* 0x00AE9E */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
        if (rd16(m, 0x0000AEB6u + (uint32_t)(int32_t)(int16_t)d0 * 2u) != 0u) { /* 0x00AEA2 */
            wr32(m, a5 + 0x0160u, 0u);             /* 0x00AEAA */
            wr8(m, a5 + 0x6CEAu, 0u);              /* 0x00AEAE */
        }
    }

    wr8(m, a5 + 0x0202u, 1u);                      /* 0x00AEE0 */
    wr8(m, a5 + 0x6CE5u, 0u);                      /* 0x00AEE6 */

    if (rd8(m, a5 + 0x0203u) == 0u) {              /* 0x00AEEA tst.b $203(a5) ; bne $af5a */
        d0 = rd16(m, a5 + 0x00F8u);                /* 0x00AEF0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
        if ((uint16_t)d0 == rd16(m, a5 + 0x01E2u)) {           /* 0x00AEF4 cmp.w $1e2(a5),d0 */
            /* 0x00AEFA: phase id unchanged -> sound id from A5+0x1F2 */
            if (rd8(m, a5 - 0x7E62u) != 0u ||      /* 0x00AEFA tst.b -$7e62(a5) */
                rd8(m, a5 + 0x021Cu) == 0u ||      /* 0x00AF00 tst.b $21c(a5) */
                rd8(m, a5 - 0x326Bu) == 2u) {      /* 0x00AF06 cmpi.b #2,-$326b(a5) */
                if (rd16(m, a5 + 0x01F2u) == 0x008Bu) {        /* 0x00AF12 cmpi.w #$8b,(a7) */
                    wr16(m, a5 - 0x32B4u, rd16(m, a5 + 0x01F2u));     /* 0x00AF1C */
                    r->a[7] -= 2u;                 /* 0x00AF22 move.w $1f2(a5),-(a7) */
                    wr16(m, r->a[7], rd16(m, a5 + 0x01F2u));
                    push_long(m, r, 0x0000AF2Eu);  /* 0x00AF26 jsr 0x0F42E6 */
                    if (Bb_0F42E6(m, r) < 0)
                        return -1;
                    r->a[7] += 2u;                 /* 0x00AF2C addq.l #$2,a7 */
                }
            } else {
                r->a[7] -= 2u;                     /* 0x00AF0E move.w $1f2(a5),-(a7) */
                wr16(m, r->a[7], rd16(m, a5 + 0x01F2u));
                r->a[7] += 2u;                     /* 0x00AF16 adda.w #$2,a7 */
                /* 0x00AF1A bne $af2e: the pushed id != 0x8b, nothing to do */
            }
        } else {
            /* 0x00AF30: phase changed */
            d0 = rd16(m, a5 + 0x01E6u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
            if ((uint16_t)d0 != rd16(m, a5 + 0x20C4u) ||   /* 0x00AF34 cmp.w $20c4(a5),d0 ; bne */
                rd8(m, a5 + 0x020Cu) != 0u) {              /* 0x00AF3A tst.b $20c(a5) ; beq $af66 */
                if (rd8(m, a5 + 0x021Cu) == 0u ||          /* 0x00AF40 tst.b $21c(a5) ; beq $af4e */
                    rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x00AF46 cmpi.b #2,-$326b(a5) ; bne $af5a */
                    wr16(m, a5 + 0x20C8u, rd16(m, a5 + 0x01E6u));  /* 0x00AF4E */
                    push_long(m, r, 0x0000AF5Au);  /* 0x00AF54 jsr 0x045B5C */
                    if (Bb_045B5C(m, r) < 0)
                        return -1;
                }
                wr16(m, a5 + 0x2286u, 4u);         /* 0x00AF5A */
                wr16(m, a5 + 0x2284u, rd16(m, a5 + 0x01ECu)); /* 0x00AF60 */
            }
        }
    } else {
        /* 0x00AF5A */
        wr16(m, a5 + 0x2286u, 4u);
        wr16(m, a5 + 0x2284u, rd16(m, a5 + 0x01ECu));
    }

    wr8(m, a5 + 0x020Cu, 0u);                      /* 0x00AF66 */
    push_long(m, r, 0x0000AF6Eu);                  /* 0x00AF6A bsr 0x00D244 */
    if (Bb_00D244(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000AF72u);                  /* 0x00AF6E bsr 0x00D272 */
    if (Bb_00D272(m, r) < 0)
        return -1;
    return 0;                                      /* stop at 0x00AF72 (captured exit) */
}
