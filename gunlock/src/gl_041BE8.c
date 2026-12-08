/* ROM 0x041BE8: emit the effect-slot sprites for this object into the render
 * list that grows downward from A0 (walks the 10 slots at A4+0x154 down by
 * 0x14) until the list pointer passes the limit at A5+0x6204. */
#include "gl_auto.h"

int Gl_041BE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = r->a[0], a2;
    uint16_t d3;
    int i;

    r->a[1] = rd32(m, a5 + 0x6204u);                    /* 0x041BE8 movea.l $6204(a5),a1 */
    if ((int32_t)a0 <= (int32_t)r->a[1]) {              /* 0x041BEC cmpa.l a1,a0 ; ble.b */
        r->a[7] += 4u;                                  /* 0x041C40 rts */
        return 0;
    }

    a2 = a4 + 0xA0u + 0xB4u;                            /* 0x041BF0 lea $a0(a4),a2 ; 0x041BF4 adda.l */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0014u;        /* 0x041BFA move.w #$14,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0009u;        /* 0x041BFE move.w #$9,d3 */
    d3 = 9u;

    for (i = 0; i < 10; i++) {                          /* 0x041C02..0x041C3C dbra d3 */
        if (rd16(m, a2) != 0u) {                        /* 0x041C02 tst.w (a2) ; beq.b */
            uint32_t d0, d1;
            uint16_t ptr;

            a0 -= 8u;                                   /* 0x041C06 subq.w #$8,a0 */
            wr16(m, a0, 0x010Eu);                       /* 0x041C08 move.w #$10e,(a0) */

            d0 = rd32(m, a2 + 0x04u);                   /* 0x041C0C movem.l 4(a2),d0-d1 */
            d1 = rd32(m, a2 + 0x08u);
            d0 -= rd32(m, a5 - 0x2968u);                /* 0x041C12 sub.l -$2968(a5),d0 */
            d0 = (uint32_t)((int32_t)d0 >> 8);          /* 0x041C16 asr.l #$8,d0 */
            d1 = (uint32_t)((int32_t)d1 >> 8);          /* 0x041C18 asr.l #$8,d1 */
            d0 -= 8u;                                   /* 0x041C1A subq.l #$8,d0 */
            d1 -= 8u;                                   /* 0x041C1C subq.l #$8,d1 */
            d0 = (d0 & 0xFFFF0000u) | ((uint16_t)d0 & 0x0FFFu); /* 0x041C1E andi.w #$fff,d0 */
            d1 = (d1 & 0xFFFF0000u) | ((uint16_t)d1 & 0x0FFFu); /* 0x041C22 andi.w #$fff,d1 */
            r->d[0] = d0;
            r->d[1] = d1;

            a0 -= 2u;                                   /* 0x041C26 move.w d0,-(a0) */
            wr16(m, a0, (uint16_t)d0);
            a0 -= 2u;                                   /* 0x041C28 move.w d1,-(a0) */
            wr16(m, a0, (uint16_t)d1);
            a0 -= 4u;                                   /* 0x041C2A clr.l -(a0) */
            wr32(m, a0, 0u);

            r->a[0] = a0;
            push_long(m, r, 0x041C30u);                 /* 0x041C2C jsr $419fa(pc) */
            Gl_0419FA(m, r);

            /* 0x041C30 move.w ([$41c42,pc,d5.w*4]),(a0): the table holds ROM
             * pointers to word tables (0xC81BC + n*4), so read the word there. */
            ptr = (uint16_t)rd32(m, 0x00041C42u + (uint32_t)((r->d[5] & 0xFFFFu) * 4u));
            wr16(m, a0, rd16(m, (uint32_t)ptr));

            /* 0x041C36 cmpa.l a1,a0 ; ble.b $41c40 */
            if ((int32_t)a0 <= (int32_t)r->a[1])
                break;
        }
        a2 -= 0x14u;                                    /* 0x041C3A suba.w d2,a2 */
        d3 = (uint16_t)(d3 - 1u);                       /* 0x041C3C dbra d3,$41c02 */
    }

    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;             /* dbra's counter, 0xFFFF when done */
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x041C40 rts */
    return 0;
}
