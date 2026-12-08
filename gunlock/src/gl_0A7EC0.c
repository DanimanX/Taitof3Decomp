/* ROM 0x0A7EC0: queue the three scrolling logo bands - base A5-0x2968..-0x2960 plus
 * the offsets at 0x40F052/56/5A - into the display list: the 0xC6472 band through
 * 0x2E68C, then the 0xC64B2 and 0xC64C6 bands through 0x2ECCE (with 0x40F04D's bit 0
 * as the D5 select). Depth 0 after the first band aborts. */
#include "gl_auto.h"

static void s02E68C(const f3mem_t *m, f3regs_t *r);

int Gl_0A7EC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x0A7EC0  movem.l d0-d5,-(a7) */
    r->a[7] -= 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);

    /* 0x0A7EC4 move.w -$2968(a5),d0 ; 0x0A7EC8 add.w $40f052.l,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x2968u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + rd16(m, 0x0040F052u));
    /* 0x0A7ECE move.w -$2964(a5),d1 ; 0x0A7ED2 add.w $40f056.l,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x2964u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] + rd16(m, 0x0040F056u));
    /* 0x0A7ED8 move.w -$2960(a5),d2 ; 0x0A7EDC add.w $40f05a.l,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a5 - 0x2960u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] + rd16(m, 0x0040F05Au));
    /* 0x0A7EE2 lea.l $c6472.l,a0 ; 0x0A7EE8 move.w #$120,d3 ; 0x0A7EEC move.w #$0,d5 */
    r->a[0] = 0x000C6472u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0120u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0000u;
    /* 0x0A7EF0 jsr $2e68c.l */
    push_long(m, r, 0x0A7EF6u);
    s02E68C(m, r);
    /* 0x0A7EF6 move.w d3,d7 ; 0x0A7EF8 beq.w $a7f40 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[3];
    if ((uint16_t)r->d[3] == 0u)
        goto done;

    /* 0x0A7EFC move.w d2,d1 ; 0x0A7EFE move.w d3,d2 ; 0x0A7F00 addq.w #$1,d2 ;
     * 0x0A7F02 move.w #$120,d3 ; 0x0A7F06 lea.l $c64b2.l,a0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[2];
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)r->d[3];
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] + 1u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0120u;
    r->a[0] = 0x000C64B2u;
    /* 0x0A7F0C btst.b #$0,$40f04d.l ; 0x0A7F14 beq ; 0x0A7F18/0x0A7F20 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (((rd8(m, 0x0040F04Du) & 1u) != 0u) ? 0x0001u : 0x0000u);
    /* 0x0A7F24 jsr $2ecce.l */
    push_long(m, r, 0x0A7F2Au);
    Gl_02ECCE(m, r);
    /* 0x0A7F2A move.w d2,d7 ; 0x0A7F2C bmi.w $a7f40 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[2];
    if (((uint16_t)r->d[2] & 0x8000u) != 0u)
        goto done;
    /* 0x0A7F30 move.w #$120,d3 ; 0x0A7F34 lea.l $c64c6.l,a0 ; 0x0A7F3A jsr $2ecce.l */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0120u;
    r->a[0] = 0x000C64C6u;
    push_long(m, r, 0x0A7F40u);
    Gl_02ECCE(m, r);

done:
    /* 0x0A7F40 movem.l (a7)+,d0-d5 ; 0x0A7F44 rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] = sp + 4u;
    return 0;
}

/* 0x02E68C: project (D0,D1,D2) with 0x02E458 and, if the depth D3 is valid and the
 * list count A5-0x291A is below 0x7F, append a 0x3247C display record whose size
 * word comes from 0x10000/D3 (or the table byte at 0x2EE74+D3); otherwise return
 * D0 = D2 = 0x7FF and D3 = -1. */
static void s02E68C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1;
    uint16_t d6w;

    /* 0x02E68C cmpi.w #$7f,-$291a(a5) ; 0x02E692 bge.w $2e6f6 */
    if ((int16_t)rd16(m, a5 - 0x291Au) >= (int16_t)0x007F)
        goto fail;

    push_word(m, r, (uint16_t)r->d[3]);            /* 0x02E696 move.w d3,-(a7) */
    push_long(m, r, 0x02E69Cu);                    /* 0x02E698 jsr $2e458(pc) */
    Gl_02E458(m, r);
    /* 0x02E69C tst.w d3 ; 0x02E69E bpl.b $2e6a6 */
    if (((uint16_t)r->d[3] & 0x8000u) != 0u) {
        r->a[7] += 2u;                             /* 0x02E6A0 addq.l #$2,a7 */
        goto fail;
    }

    /* 0x02E6A6 move.w -$291a(a5),d6 ; 0x02E6AA addq.w #$1,d6 ; 0x02E6AC move.w d6,-$291a(a5) */
    d6w = (uint16_t)(rd16(m, a5 - 0x291Au) + 1u);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    wr16(m, a5 - 0x291Au, d6w);
    /* 0x02E6B0 movea.l -$2918(a5),a1 ; 0x02E6B4 move.w d6,(a1)+ ;
     * 0x02E6B6 move.w d3,(a1)+ ; 0x02E6B8 move.l a1,-$2918(a5) */
    a1 = rd32(m, a5 - 0x2918u);
    wr16(m, a1, d6w);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);
    /* 0x02E6BC movea.l -$2914(a5),a1 ; 0x02E6C0 clr.w (a1)+ */
    a1 = rd32(m, a5 - 0x2914u);
    wr16(m, a1, 0u);
    a1 += 2u;
    /* 0x02E6C2 cmpi.w #$800,d3 ; 0x02E6C6 bcs.b $2e6d8 */
    if ((uint16_t)r->d[3] >= 0x0800u) {
        /* 0x02E6C8 move.l #$10000,d4 ; 0x02E6CE divs.w d3,d4 ;
         * 0x02E6D0 neg.w d4 ; 0x02E6D2 addi.w #$100,d4 */
        uint32_t d4 = 0x00010000u;
        int16_t div = (int16_t)(uint16_t)r->d[3];

        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0000u;
        r->d[4] = d4;
        if (div != 0) {
            int32_t num = (int32_t)d4;
            int32_t quo = num / (int32_t)div;
            int32_t rem = num % (int32_t)div;
            if (quo >= -32768 && quo <= 32767)
                r->d[4] = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)(int16_t)quo;
        }
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[4]);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[4] + 0x0100u);
    } else {
        /* 0x02E6D8 move.b $79a(a16,d3.w),d4  (table at 0x2EE74, byte index D3.w) */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) |
                  rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3]);
    }
    /* 0x02E6DE move.w d4,(a1)+ ; 0x02E6E0 move.w (a7)+,(a1)+ */
    wr16(m, a1, (uint16_t)r->d[4]);
    a1 += 2u;
    wr16(m, a1, rd16(m, r->a[7]));
    a1 += 2u;
    r->a[7] += 2u;
    /* 0x02E6E2 move.w d0,(a1)+ ; 0x02E6E4 move.w d2,(a1)+ ; 0x02E6E6 move.w d5,(a1)+ */
    wr16(m, a1, (uint16_t)r->d[0]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);
    a1 += 2u;
    /* 0x02E6E8 move.l a0,(a1)+ ; 0x02E6EA move.l #$3247c,(a1)+ */
    wr32(m, a1, r->a[0]);
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);
    a1 += 4u;
    /* 0x02E6F0 move.l a1,-$2914(a5) ; 0x02E6F4 rts */
    wr32(m, a5 - 0x2914u, a1);
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return;

fail:
    /* 0x02E6F6 move.w #$7ff,d0 ; 0x02E6FA move.w #$7ff,d2 ; 0x02E6FE move.w #$ffff,d3 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x07FFu;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] = sp + 4u;                             /* 0x02E702 rts */
}
