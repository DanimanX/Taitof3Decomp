/* ROM 0x03A790: picks the scroll/phase offset for the sprite list: derives a
 * base from the 16-bit phase word at 0x4000F6 and the offset at 0x405698,
 * then selects one of several 0x7000/0x3000/0x1000 variants depending on the
 * mode byte 0x404B12 and the object x words at 0x404B38 / 0x404C38. Result
 * in D0; D1/D2 are pushed and restored.
 * Capture coverage: all 7 calls enter with the mode byte 0x404B12 == 1, so only
 * 0x03A888 -> 0x03A88C -> (0x03A8A4 ->) 0x03A8AA / 0x03A89E is exercised. The
 * 0x03A7C2..0x03A828 and 0x03A84A / 0x03A8CA clusters are translated but no
 * capture reaches them yet (not counted). */
#include "gl_auto.h"

int Gl_03A790(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0, d1, d2;
    uint32_t w = rd32(m, 0x405698u);              /* -$2968(a5) */

    uint8_t b;
    int done = 0;

    /* 0x03A790 movem.l d1-d2,-(a7) */
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 4u, r->d[2]);

    /* 0x03A794..0x03A7AA: base = (0x4000F6 & 0xFFFF) * 7/8 - 0x7000 + W */
    d0 = rd32(m, 0x4000F6u) & 0xFFFFu;
    d1 = d0 >> 3;
    d0 -= d1;
    d0 -= 0x7000u;
    d0 += w;

    b = rd8(m, 0x404B12u);                        /* 0x03A7AE move.b -$34ee(a5),d1 */
    if (b == 0) {                                 /* 0x03A7B2 bne */
        done = 1;                                 /* 0x03A7B4 movem.l (a7)+,d1-d2 ; rts */
    } else if (b == 1) {                          /* 0x03A7BA cmpi.b #$1,d1 */
        d2 = rd32(m, 0x404B1Cu);                  /* 0x03A888 move.l -$34e4(a5),d2 */
        goto l88C;
    } else if (b == 2) {                          /* 0x03A7C2 cmpi.b #$2,d1 */
        d2 = rd32(m, 0x404C1Cu);                  /* 0x03A882 move.l -$33e4(a5),d2 */
        goto l88C;
    } else {
        d1 = rd32(m, 0x404B1Cu) - d0 + 0x2A00u;   /* 0x03A7CA..0x03A7D0 */
        if (d1 > 0x5400u) {                       /* 0x03A7D6 cmpi.l #$5400 ; bls */
            d1 = rd32(m, 0x404C1Cu) - d0 + 0x2A00u; /* 0x03A7DE..0x03A7E4 */
            if (d1 > 0x5400u) done = 1;           /* 0x03A7F0 bhi */
        }
    }

    if (!done) {
        /* 0x03A7F2 */
        /* 0x03A7F2..0x03A80A: both x words decide which branch is taken */
        if ((int16_t)rd16(m, 0x404B38u) >= 0) {   /* 0x03A7F2 tst.w ; bpl */
            /* fall into 0x3A806 */
        } else {
            if ((int16_t)rd16(m, 0x404C38u) < 0)  /* 0x03A7FC bmi.w */
                goto l8CA;
            if ((int16_t)rd16(m, 0x404B38u) < 0)  /* 0x03A804 bmi */
                goto l80E;
        }
        /* 0x03A806 tst.w -$33c8(a5) ; bpl.w */
        if ((int16_t)rd16(m, 0x404C38u) >= 0)
            goto l8AA;
    }

l80E:
    /* 0x03A80E..0x03A828 */
    d1 = (uint16_t)(rd16(m, 0x404B38u) + 0x38u);
    if (d1 <= 0x70u) goto l84A;
    d1 = (uint16_t)(rd16(m, 0x404C38u) + 0x38u);
    if (d1 <= 0x70u) goto l84A;
    {
        /* 0x03A82A..0x03A840 */
        d0 = rd32(m, 0x4000F6u) & 0x7FFFu;
        d1 = d0 >> 2;
        d0 -= d1;
        d0 -= 0x3000u;
        d0 += w;
        goto out;
    }

l84A:
    /* 0x03A84A..0x03A868 */
    d0 = rd32(m, 0x4000F6u) & 0x7FFFu;
    d1 = d0 >> 2;
    d0 -= d1;
    d0 -= 0x3000u;
    if ((int32_t)d0 < 0) {                        /* 0x03A860 bmi */
        d0 += 0x7000u;                            /* 0x03A872 */
        d0 += w;                                  /* 0x03A878 */
    } else {
        d0 -= 0x7000u;                            /* 0x03A862 */
        d0 += w;                                  /* 0x03A868 */
    }
    goto out;

l88C:
    /* 0x03A88C..0x03A8A8 */
    d1 = d2 - d0 + 0x2A00u;
    if (d1 > 0x5400u) goto out;                   /* 0x03A89C bls */
    d2 -= w;                                      /* 0x03A8A4 sub.l -$2968(a5),d2 */
    if ((int32_t)d2 < 0) goto l8CA;               /* 0x03A8A8 bmi */

l8AA:
    /* 0x03A8AA..0x03A8C0 */
    d0 = rd32(m, 0x4000F6u) & 0x7FFFu;
    d1 = d0 >> 2;
    d0 -= d1;
    d0 -= 0x7000u;
    d0 += w;
    goto out;

l8CA:
    /* 0x03A8CA..0x03A8E0 */
    d0 = rd32(m, 0x4000F6u) & 0x7FFFu;
    d1 = d0 >> 2;
    d0 -= d1;
    d0 += 0x1000u;
    d0 += w;
    goto out;

out:
    r->d[0] = d0;
    r->a[7] = sp + 4u;                            /* rts */
    return 0;
}
