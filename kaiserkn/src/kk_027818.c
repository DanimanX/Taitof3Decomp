/* ROM 0x027818: update playfield scroll accumulators at A6-0x88/A6-0x84 and write layer hardware shadow registers from table 0x02787C. */
#include "kk_auto.h"

int Kk_027818(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t a0, a1;
    uint32_t d4;
    uint16_t d4w;

    r->a[7] = sp - 20u;                                            /* 0x027818 movem.l d0-d2/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    r->d[2] = rd32(m, a4);                                         /* 0x02781C move.l (a4),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[7] >> 16));        /* 0x02781E..0x027822 swap d7 ; move.w d7,d2 ; swap d7 */
    r->d[0] = set_word(r->d[0], 0x00A0u);                          /* 0x027824 move.w #$a0,d0 */
    r->d[1] = set_word(r->d[1], 0x0070u);                          /* 0x027828 move.w #$70,d1 */
    push_long(m, r, 0x00027832u);                                  /* 0x02782C jsr $29e20.l */
    if (Kk_029E20(m, r) < 0) {
        return -1;
    }

    d4 = rd32(m, a6 - 0x88u) + rd32(m, a4 + 0x10u);                /* 0x027832..0x027836 move.l -$88(a6),d4 ; add.l $10(a4),d4 */
    wr32(m, a6 - 0x88u, d4);                                       /* 0x02783A move.l d4,-$88(a6) */
    r->d[0] += d4;                                                 /* 0x02783E add.l d4,d0 */

    d4 = rd32(m, a6 - 0x84u) + rd32(m, a4 + 0x14u);                /* 0x027840..0x027844 move.l -$84(a6),d4 ; add.l $14(a4),d4 */
    wr32(m, a6 - 0x84u, d4);                                       /* 0x027848 move.l d4,-$84(a6) */
    r->d[1] += d4;                                                 /* 0x02784C add.l d4,d1 */

    d4w = (uint16_t)(rd16(m, a4) * 4u);                            /* 0x02784E..0x027852 move.w (a4),d4 ; add.w d4,d4 ; add.w d4,d4 */
    r->d[4] = set_word(d4, d4w);
    a1 = 0x0002787Cu + (uint32_t)((int32_t)(int16_t)d4w * 4);      /* 0x027854..0x02785A lea.l $2787c(pc,d4.w*4),a1 ; nop ; nop */

    a0 = rd32(m, a1);                                              /* 0x02785C movea.l (a1)+,a0 */
    a1 += 4u;
    wr32(m, a0, r->d[0]);                                          /* 0x02785E move.l d0,(a0) */

    a0 = rd32(m, a1);                                              /* 0x027860 movea.l (a1)+,a0 */
    a1 += 4u;
    wr32(m, a0, r->d[1]);                                          /* 0x027862 move.l d1,(a0) */

    a0 = rd32(m, a1);                                              /* 0x027864 movea.l (a1)+,a0 */
    a1 += 4u;
    wr8(m, a0, (uint8_t)(r->d[2] & 0xFFu));                        /* 0x027866 move.b d2,(a0) */

    wr8(m, rd32(m, a1), (uint8_t)(r->d[3] & 0xFFu));               /* 0x027868 move.b d3,([a1]) */

    r->d[7] += 0x00006000u;                                        /* 0x02786C addi.l #$6000,d7 */
    if ((int32_t)r->d[7] < 0) {                                    /* 0x027872 bpl.b $27876 */
        r->d[7] = 0u;                                              /* 0x027874 moveq #$0,d7 */
    }

    r->d[0] = rd32(m, sp - 20u + 0u);                              /* 0x027876 movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, sp - 20u + 4u);
    r->d[2] = rd32(m, sp - 20u + 8u);
    r->a[0] = rd32(m, sp - 20u + 12u);
    r->a[1] = rd32(m, sp - 20u + 16u);
    r->a[7] = sp + 4u;                                             /* 0x02787A rts */
    return 0;
}
