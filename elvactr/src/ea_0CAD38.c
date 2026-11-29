/* ROM 0x0CAD38: announce one of the 18 stage events selected by
 * (A5+0x1C64 >> 1) — clears the two "seen" flags and arms the 0x101/0xFFFF
 * hint pair for the left (A5-0x840/A5-0x1C) and right (A5+0x9C/A5+0x8C0)
 * riders, then pushes a request on the A5+0x1D00 stack pointing at the event
 * handler from the 0xCADE0 table. Out of range (or a negative selector) just
 * latches A5+0x1C63. */
#include "ea_auto.h"

int Ea_0CAD38(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d0, d1, d2;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x1C64u));      /* 0x0CAD38 */
    d0 = r->d[0];
    if ((int16_t)d0 < 0)                                     /* 0x0CAD3C bmi */
        goto L_CADD8;
    d0 = (uint16_t)((uint16_t)d0 >> 1);                      /* 0x0CAD40 lsr.w */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    if ((uint16_t)d0 > 0x0011u) {                            /* 0x0CAD42 bhi */
        wr8(m, a5 + 0x1C63u, 0xFFu);                         /* 0x0CADDA st.b */
        goto L_CADD8;
    }
    if ((uint16_t)d0 > 0x0003u)                              /* 0x0CAD4A bhi */
        goto L_CADA8;

    /* 0x0CAD50 (word (A5+0x1C64) + 1) << 4 -- the left door' X position */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x1C64u));    /* 0x0CAD50 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u));
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 4));
    d2 = (uint16_t)r->d[2];
    if ((int16_t)rd16(m, a5 - 0x840u) < 0) {                 /* 0x0CAD58 bpl */
        if (rd8(m, a5 + 0x1C68u) == 0u) {                    /* 0x0CAD5E bne */
            r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x788u)); /* 0x0CAD64 */
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1]
                            - rd16(m, a5 + 0x1BC4u)));
            d1 = (uint16_t)r->d[1];
            if ((int16_t)d1 <= (int16_t)d2) {                /* 0x0CAD6C bgt */
                wr8(m, a5 + 0x1C68u, 0xFFu);                 /* 0x0CAD70 st.b */
                wr16(m, a5 - 0x1Cu, 0x0101u);                /* 0x0CAD74 */
                wr16(m, a5 - 0x1Au, 0xFFFFu);                /* 0x0CAD7A */
            }
        }
    }
    if ((int16_t)rd16(m, a5 + 0x009Cu) < 0) {                /* 0x0CAD80 bpl */
        if (rd8(m, a5 + 0x1C69u) == 0u) {                    /* 0x0CAD86 bne */
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x0154u)); /* 0x0CAD8C */
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1]
                            - rd16(m, a5 + 0x1BC4u)));
            d1 = (uint16_t)r->d[1];
            if ((int16_t)d1 <= (int16_t)d2) {                /* 0x0CAD94 bgt */
                wr8(m, a5 + 0x1C69u, 0xFFu);                 /* 0x0CAD98 st.b */
                wr16(m, a5 + 0x08C0u, 0x0101u);              /* 0x0CAD9C */
                wr16(m, a5 + 0x08C2u, 0xFFFFu);              /* 0x0CADA2 */
            }
        }
    }

L_CADA8:
    /* 0x0CADA8 lea.l $cade0(pc),a0 ; movea.l (a0,d0.w*4),a1 */
    a0 = 0x0CADE0u;
    a1 = rd32(m, a0 + (int32_t)(int16_t)(uint16_t)d0 * 4);
    r->a[1] = a1;
    if (rd16(m, a5 + 0x1CF0u) == 0u)                         /* 0x0CADB0 beq */
        goto L_CADD8;
    a0 = rd32(m, a5 + 0x1D00u);                              /* 0x0CADB6 */
    wr16(m, a0 - 2u, 0u);                                    /* 0x0CADBA clr.w */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                                    /* 0x0CADBC clr.w */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0x003Eu);                               /* 0x0CADBE */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0x0028u);                               /* 0x0CADC2 */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0x0000u);                               /* 0x0CADC6 */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                                    /* 0x0CADCA clr.w */
    a0 -= 2u;
    wr16(m, a0 - 2u, 0u);                                    /* 0x0CADCC clr.w */
    a0 -= 2u;
    wr32(m, a0 - 4u, a1);                                    /* 0x0CADCE move.l a1,-(a0) */
    a0 -= 4u;
    wr16(m, a5 + 0x1CF0u,                                    /* 0x0CADD0 subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);                               /* 0x0CADD4 */
    r->a[0] = a0;

L_CADD8:
    r->a[7] += 4u;                                           /* 0x0CADD8 rts */
    return 0;
}
