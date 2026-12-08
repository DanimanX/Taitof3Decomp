/* ROM 0x0978C6: submit one polygon fan from a ROM vertex list to the sprite
 * rasteriser.  (A2) is a header word: bit15 set means "empty list" and the
 * routine returns at once; otherwise it is the dbra count of 4-byte vertex
 * deltas (x.b, y.b, x2.b, y2.b) that follow, relative to the object position
 * in A4+8/+0xc.
 *
 *   0978c6  clr.w d1 ; d6 = (a2)+ ; if negative -> rts
 *   0978cc  d2 = sign(.b (a2)+)<<8 ; d4 = next ; d3 = next ; d5 = next
 *   0978e4  d2/d3 += A4+8 (x) ; d4/d5 += A4+0xc (y)
 *   0978f4  A4+0xc8 == 1 ? jsr $256a2 (0x257EA span) : jsr $25676 (0x256aa span)
 *           the 0x25676 path stops when the span call returns D1 != 0
 *   09790e  dbra d6 -> back to 0x978cc ; 097912 rts
 *
 * The two jsr targets are 8-byte thunks ("<jsr 0x256aa/0x257ea> ; bra 0x25930"):
 * the span walk followed by the 0x25930 window-clip test, sharing the return
 * address pushed by this routine. */
#include "gl_auto.h"

int Gl_0978C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    int16_t d6;
    uint32_t d2, d3, d4, d5;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0u;         /* 0x0978C6 clr.w d1 */
    d6 = (int16_t)rd16(m, a2);                      /* 0x0978C8 move.w (a2)+,d6 */
    a2 += 2u;
    if (d6 < 0) {                                   /* 0x0978CA bmi.b $97912 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
        r->a[2] = a2;
        r->a[7] += 4u;                              /* 0x097912 rts */
        return 0;
    }

    for (;;) {
        /* 0x0978CC..0x0978E2: four sign-extended byte coordinates */
        d2 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8);
        a2 += 1u;
        d4 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8);
        a2 += 1u;
        d3 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8);
        a2 += 1u;
        d5 = (uint32_t)(int32_t)(int16_t)((uint16_t)rd8(m, a2) << 8);
        a2 += 1u;

        d2 += rd32(m, a4 + 0x08u);                  /* 0x0978E4 add.l $8(a4),d2 */
        d4 += rd32(m, a4 + 0x0Cu);                  /* 0x0978E8 add.l $c(a4),d4 */
        d3 += rd32(m, a4 + 0x08u);                  /* 0x0978EC add.l $8(a4),d3 */
        d5 += rd32(m, a4 + 0x0Cu);                  /* 0x0978F0 add.l $c(a4),d5 */
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = d5;

        if (rd16(m, a4 + 0xC8u) == 1u) {            /* 0x0978F4 cmpi.w #$1,$c8(a4) */
            push_long(m, r, 0x00097902u);           /* 0x0978FC jsr $256a2.l */
            push_long(m, r, 0x000256A6u);           /* 0x0256A2 jsr $257ea(pc) */
            Gl_0257EA(m, r);
        } else {
            push_long(m, r, 0x0009790Au);           /* 0x097904 jsr $25676.l */
            push_long(m, r, 0x0002567Au);           /* 0x025676 jsr $256aa(pc) */
            Gl_0256AA(m, r);
            if ((uint16_t)r->d[1] != 0u) {          /* 0x09790A tst.w d1 ; bne.b $97912 */
                break;
            }
        }
        Gl_025930(m, r);                            /* the thunk's bra.w $25930 */

        d6 = (int16_t)((uint16_t)d6 - 1u);          /* 0x09790E dbra d6,$978cc */
        if (d6 == -1) break;
    }

    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)d6;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x097912 rts */
    return 0;
}
