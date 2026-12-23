/* ROM 0x04D264: update and draw D7+1 particle slots (stride 0x40) from A6, dispatching each slot handler and calling Kk_003E34. */
#include "kk_auto.h"

int Kk_04D264(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)r->d[7];

    for (;;) {
        uint32_t d4 = rd32(m, r->a[6]);                   /* 0x04D264 move.l (a6),d4 */
        r->d[4] = d4;

        if ((int32_t)d4 >= 0) {                           /* 0x04D266 bmi.b $4d29e */
            uint32_t a6 = r->a[6];
            uint16_t d0w;
            int rc;

            r->d[0] = rd32(m, a6 + 0x08u);                /* 0x04D268 movem.l $8(a6),d0-d3/d5 */
            r->d[1] = rd32(m, a6 + 0x0Cu);
            r->d[2] = rd32(m, a6 + 0x10u);
            r->d[3] = rd32(m, a6 + 0x14u);
            r->d[5] = rd32(m, a6 + 0x18u);

            if ((rd8(m, a5 + 0x13A9u) & 2u) == 0u) {      /* 0x04D26E..0x04D274 btst.b #1,$13a9(a5) ; bne.b $4d286 */
                uint32_t fn = rd32(m, a6 + 4u);           /* 0x04D276 jsr ([$4,a6]) */
                push_long(m, r, 0x0004D27Cu);
                r->pc = fn;
                if (fn == 0x0004D2A8u) {
                    rc = Kk_04D2A8(m, r);
                    if (rc < 0) {
                        return rc;
                    }
                    if (r->pc == 0x04D29Eu) goto L_04D29E;    /* 0x04D2DA the particle is gone */
                } else if (fn == 0x04D2DEu || fn == 0x04D2ECu) {
                    if (Kk_04D2DE(m, r) < 0) return -1;
                    if (r->pc != 0x04D27Cu) return 0;         /* the particle is gone and the rest of the loop is done */
                } else if (fn == 0x0004D340u) {
                    if (Kk_04D340(m, r) < 0) return -1;
                } else if (fn == 0x0004D37Cu) {
                    if (Kk_04D37C(m, r) < 0) return -1;
                } else if (fn == 0x0004D35Au) {
                    if (Kk_04D35A(m, r) < 0) return -1;
                    if (rd16(m, a6) == 0xFFFFu) {         /* the particle is gone: the callee did the rest of the loop and its rts */
                        r->pc = rd32(m, r->a[7] - 4u);
                        return 0;
                    }
                } else if (fn == 0x0004D366u) {
                    if (Kk_04D366(m, r) < 0) return -1;
                    if (r->pc == 0x0004D2D4u) {
                        r->a[7] += 4u;                    /* 0x04D2D4 addq.l #$4,a7 */
                        wr16(m, a6, 0xFFFFu);             /* 0x04D2D6 move.w #$ffff,(a6) */
                        goto L_04D29E;                    /* 0x04D2DA bra.b $4d29e */
                    }
                } else {
                    return -1;                            /* the table 0x04D1B6-0x04D1CD and the handlers store no other */ /* impossible, the table holds only the handlers above */
                }
                wr32(m, a6 + 0x08u, r->d[0]);             /* 0x04D27C movem.l d0-d3/d5,$8(a6) */
                wr32(m, a6 + 0x0Cu, r->d[1]);
                wr32(m, a6 + 0x10u, r->d[2]);
                wr32(m, a6 + 0x14u, r->d[3]);
                wr32(m, a6 + 0x18u, r->d[5]);
                wr16(m, a6 + 2u, (uint16_t)r->d[4]);      /* 0x04D282 move.w d4,$2(a6) */
            }

            r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);  /* 0x04D286 swap d4 */
            r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);  /* 0x04D288 swap d5 */
            r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);  /* 0x04D28A swap d2 */
            r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);  /* 0x04D28C swap d3 */

            d0w = (uint16_t)(rd16(m, a6 + 0x1Cu) + rd16(m, a6 + 0x1Eu)); /* 0x04D28E..0x04D292 */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 0x0030u)); /* 0x04D296 addi.w #$30,d4 */

            push_long(m, r, 0x0004D29Eu);                 /* 0x04D29A jsr $3e34.w */
            rc = Kk_003E34(m, r);
            if (rc < 0) {
                return rc;
            }
        }

L_04D29E:
        r->a[6] += 0x40u;                                 /* 0x04D29E lea.l $40(a6),a6 */
        d7w = (uint16_t)(d7w - 1u);                       /* 0x04D2A2 dbra d7,$4d264 */
        r->d[7] = set_word(r->d[7], d7w);                 /* the handlers that end a particle go on with this count */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                        /* 0x04D2A6 rts */
    return 0;
}
