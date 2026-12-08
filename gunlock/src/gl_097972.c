/* ROM 0x097972: fan submission variant used for the mirrored/other half of a
 * sprite: the vertex bytes are read in the order d3, d4, d2, d5 and the two X
 * deltas are negated (neg.b before the <<8), then the object offsets
 * A4+0xd8/+0xdc are added on top of the world position A4+8/+0xc.
 *
 *   097972  clr.w d1 ; d6 = (a2)+ ; if negative -> rts
 *   097978  d3 = next.b ; d4 = next.b ; d2 = -next.b ; d5 = next.b
 *   097984  d2/d3 = sign(x.b)<<8 ; d4/d5 = sign(y.b)<<8
 *   097994  d2/d3 += A4+8 (x) ; d4/d5 += A4+0xc (y)
 *   0979a4  d2/d3 += A4+0xd8 ; d4/d5 += A4+0xdc
 *   0979b4  A4+0xc8 == 1 ? jsr $256a2 (0x257EA span) : jsr $25676 (0x256aa span)
 *           the 0x25676 path stops when the span call returns D1 != 0
 *   0979ce  dbra d6 -> back to 0x97978 ; 0979d2 rts
 *
 * The two jsr targets are 8-byte thunks ("<jsr 0x256aa/0x257ea> ; bra 0x25930"):
 * the span walk followed by the 0x25930 window-clip test, sharing the return
 * address pushed by this routine. */
#include "gl_auto.h"

int Gl_097972(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    int16_t d6;
    uint32_t d2, d3, d4, d5;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0u;         /* 0x097972 clr.w d1 */
    d6 = (int16_t)rd16(m, a2);                      /* 0x097974 move.w (a2)+,d6 */
    a2 += 2u;
    if (d6 < 0) {                                   /* 0x097976 bmi.b $979d2 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x0979d2 rts */
        return 0;
    }

    for (;;) {
        /* 0x097978..0x097992: bytes d3, d4, -d2, d5 (d3 and d2 are negated) */
        d3 = (uint32_t)(int32_t)(int16_t)((uint16_t)(uint8_t)(0u - rd8(m, a2)) << 8);
        a2 += 1u;
        d4 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8);
        a2 += 1u;
        d2 = (uint32_t)(int32_t)(int16_t)((uint16_t)(uint8_t)(0u - rd8(m, a2)) << 8);
        a2 += 1u;
        d5 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8);
        a2 += 1u;

        d2 += rd32(m, a4 + 0x08u);                  /* 0x097994 add.l $8(a4),d2 */
        d4 += rd32(m, a4 + 0x0Cu);                  /* 0x097998 add.l $c(a4),d4 */
        d3 += rd32(m, a4 + 0x08u);                  /* 0x09799C add.l $8(a4),d3 */
        d5 += rd32(m, a4 + 0x0Cu);                  /* 0x0979A0 add.l $c(a4),d5 */
        d2 += rd32(m, a4 + 0xD8u);                  /* 0x0979A4 add.l $d8(a4),d2 */
        d3 += rd32(m, a4 + 0xD8u);                  /* 0x0979A8 add.l $d8(a4),d3 */
        d4 += rd32(m, a4 + 0xDCu);                  /* 0x0979AC add.l $dc(a4),d4 */
        d5 += rd32(m, a4 + 0xDCu);                  /* 0x0979B0 add.l $dc(a4),d5 */
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = d5;

        if (rd16(m, a4 + 0xC8u) == 1u) {            /* 0x0979B4 cmpi.w #$1,$c8(a4) */
            push_long(m, r, 0x000979C2u);           /* 0x0979BC jsr $256a2.l */
            push_long(m, r, 0x000256A6u);           /* 0x0256A2 jsr $257ea(pc) */
            Gl_0257EA(m, r);
        } else {
            push_long(m, r, 0x000979CAu);           /* 0x0979C4 jsr $25676.l */
            push_long(m, r, 0x0002567Au);           /* 0x025676 jsr $256aa(pc) */
            Gl_0256AA(m, r);
            if ((uint16_t)r->d[1] != 0u) {          /* 0x0979CA tst.w d1 ; bne.b $979d2 */
                break;
            }
        }
        Gl_025930(m, r);                            /* the thunk's bra.w $25930 */

        d6 = (int16_t)((uint16_t)d6 - 1u);          /* 0x0979CE dbra d6,$97978 */
        if (d6 == -1) break;
    }

    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0979d2 rts */
    return 0;
}
