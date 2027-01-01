/* ROM 0x04CD40: advance scroll accumulator A5+0x2F02/A5+0x2F06 by A5+0x2EFE and stream tilemap row via 0x005430 on underflow. */
#include "pb_auto.h"

int Pb_04CD40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp;
    uint32_t d0, v2f02, v2f06;
    uint16_t d2_w;

    /* Note: 0x04CD94 calls $005430 (unrelocated mid-loop inside 0x0053A0); the game never reaches v2f06 < 0.
     * Mid-routine segment entry 0x04CD9A verifies 0x04CD9A..0x04CDBA after the $005430 call. */
    if (r->pc == 0x0004CD9Au) {
        save_sp = r->a[7] + 24u;
        d2_w = (uint16_t)r->d[2];
        goto L_04CD9A;
    }

    save_sp = r->a[7] - 16u;
    r->a[7] = save_sp;                              /* 0x04CD40 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    d0 = rd32(m, a5 + 0x2EFEu);                     /* 0x04CD44 move.l $2efe(a5), d0 */
    v2f02 = rd32(m, a5 + 0x2F02u) + d0;             /* 0x04CD48 add.l d0, $2f02(a5) */
    wr32(m, a5 + 0x2F02u, v2f02);
    v2f06 = rd32(m, a5 + 0x2F06u) - d0;             /* 0x04CD4C sub.l d0, $2f06(a5) */
    wr32(m, a5 + 0x2F06u, v2f06);
    r->d[0] = d0;

    if ((int32_t)v2f06 < 0) {                       /* 0x04CD50 bpl.w $4cdb0 */
        uint16_t d0_w;
        uint32_t d1, a0;

        wr32(m, a5 + 0x2F06u, v2f06 + 0x00100000u); /* 0x04CD54 addi.l #$100000, $2f06(a5) */
        wr16(m, a5 + 0x2F10u, (uint16_t)(rd16(m, a5 + 0x2F10u) + 1u)); /* 0x04CD5C addq.w #$1, $2f10(a5) */
        d0_w = rd16(m, a5 + 0x2F10u) & 0x001Fu;     /* 0x04CD60..0x04CD64 */
        d1 = 0u;                                    /* 0x04CD68 moveq #$0, d1 */
        d2_w = rd16(m, a5 + 0x2F0Eu);               /* 0x04CD6A move.w $2f0e(a5), d2 */
        a0 = rd32(m, a5 + 0x2F0Au);                 /* 0x04CD6E movea.l $2f0a(a5), a0 */

        r->d[0] = set_word(d0, d0_w);
        r->d[1] = d1;
        r->d[2] = set_word(r->d[2], d2_w);
        r->a[0] = a0;

        r->a[7] -= 8u;                              /* 0x04CD72 movem.l d0-d1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        push_word(m, r, 0u);                        /* 0x04CD76 clr.w -(a7) */
        push_word(m, r, 0u);                        /* 0x04CD78 clr.w -(a7) */
        push_word(m, r, 0u);                        /* 0x04CD7A clr.w -(a7) */
        push_word(m, r, rd16(m, a5 + 0x2F12u));     /* 0x04CD7C move.w $2f12(a5), -(a7) */
        d0_w = (uint16_t)(d0_w << 2);               /* 0x04CD80 asl.w #$2, d0 */
        d0 = (uint32_t)(int32_t)(int16_t)d0_w + 0x00613000u; /* 0x04CD82..0x04CD88 */
        r->d[0] = d0;
        push_long(m, r, d0);                        /* 0x04CD8E move.l d0, -(a7) */
        push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d2_w * 4))); /* 0x04CD90 */
        push_long(m, r, 0x0004CD9Au);               /* 0x04CD94 jsr $5430.l */
        if (r->pc == 0x0004CD40u) {
            r->pc = 0x00005430u;
            return 0;
        }
        if (Pb_005430(m, r) < 0) {
            return -1;
        }
L_04CD9A:
        r->a[7] += 16u;                             /* 0x04CD9A lea.l $10(a7), a7 */

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x04CD9E movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d2_w = (uint16_t)(d2_w + 1u);               /* 0x04CDA2 addq.w #$1, d2 */
        if ((int16_t)d2_w >= 0x0015) {              /* 0x04CDA4..0x04CDA8 cmpi.w #$15, d2 ; blt.b */
            d2_w = 0u;                              /* 0x04CDAA moveq #$0, d2 */
        }
        wr16(m, a5 + 0x2F0Eu, d2_w);                /* 0x04CDAC move.w d2, $2f0e(a5) */
    }

    wr32(m, a5 - 0x0640u, rd32(m, a5 + 0x2F02u));   /* 0x04CDB0 move.l $2f02(a5), -$640(a5) */
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04CDB6 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    if (r->pc == 0x0004CD40u || r->pc == 0x0004CD9Au) {
        r->pc = rd32(m, save_sp + 16u);
    }
    r->a[7] = save_sp + 16u + 4u;                   /* 0x04CDBA rts */
    return 0;
}
