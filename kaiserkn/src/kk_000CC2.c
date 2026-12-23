/* ROM 0x000CC2: resume after `jsr $b56` in 0x000CBA: drop the id argument and allocate a task slot with flags 0xFFFF, scanning from the back (join of 0x000CC4). */
#include "kk_auto.h"

int Kk_000CC2(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x000CC2u) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000CC2 addq.l #$2,a7 */
    const uint32_t sp = r->a[7];                                   /* points at the return address */
    push_long(m, r, r->a[6]);                                      /* 0x000CC4 move.l a6,-(a7) */
    uint32_t a6 = 0x0040DF62u;                                     /* 0x000CC6 lea.l $40df62.l,a6 */
    push_long(m, r, r->d[1]);                                      /* 0x000CCC move.l d1,-(a7) */
    const uint32_t d1 = 0xFFFFFFFFu;                               /* 0x000CCE moveq #$ff,d1 ; 0x000CD0 bra.b $ce8 */

    while (rd16(m, a6) != 0u) {                                    /* 0x000CE8 tst.w (a6) ; 0x000CEA beq.b $c78 */
        a6 -= 0x200u;                                              /* 0x000CEC lea.l -$200(a6),a6 */
        if (a6 < 0x00408162u) {                                    /* 0x000CF0 cmpa.l #$408162,a6 ; 0x000CF6 bcc.b $ce8 */
            r->d[1] = rd32(m, r->a[7]);                            /* 0x000CF8 move.l (a7)+,d1 */
            r->a[6] = rd32(m, r->a[7] + 4u);                       /* 0x000CFA movea.l (a7)+,a6 */
            r->a[7] = sp;
            r->pc = rd32(m, r->a[7]);                              /* 0x000CFC rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    push_word(m, r, (uint16_t)r->d[0]);                            /* 0x000C78 move.w d0,-(a7) */
    uint16_t id = rd16(m, r->a[7] + 0x0Eu);                        /* 0x000C7A move.w $e(a7),d0 */
    push_long(m, r, r->a[0]);                                      /* 0x000C7E move.l a0,-(a7) */

    wr16(m, a6, 0xFF01u);                                          /* 0x000C80 move.w #$ff01,(a6)+ */
    a6 += 2u;
    uint32_t a0 = a6 + 0x1BAu;                                     /* 0x000C84 lea.l $1ba(a6),a0 */
    wr32(m, a6, a0);                                               /* 0x000C88 move.l a0,(a6)+ */
    a6 += 4u;
    wr16(m, a6, id);                                               /* 0x000C8A move.w d0,(a6)+ */
    a6 += 2u;
    wr32(m, a6, 0u);                                               /* 0x000C8C clr.l (a6) */
    wr16(m, a6 + 6u, (uint16_t)d1);                                /* 0x000C8E move.w d1,$6(a6) */

    const uint32_t tbl = (uint32_t)(0x00000FF6 + (int32_t)(int16_t)id * 4); /* 0x000C92 lea.l $362(pc,d0.w*4),a6 */
    for (int i = 0; i <= 0x0E; i++) {                              /* 0x000C98 move.w #$e,d0 */
        wr32(m, a0, 0u);                                           /* 0x000C9C clr.l (a0)+ */
        a0 += 4u;                                                  /* 0x000C9E dbra d0,$c9c */
    }
    wr32(m, a0 - 8u, 0x00410000u);                                 /* 0x000CA2 move.l #$410000,-$8(a0) */
    wr32(m, a0, rd32(m, tbl));                                     /* 0x000CAA move.l (a6),(a0)+ */
    a0 += 4u;
    wr32(m, a0, rd32(m, r->a[7] + 0x14u));                         /* 0x000CAC move.l $14(a7),(a0) */

    r->a[0] = rd32(m, r->a[7]);                                    /* 0x000CB0 movea.l (a7)+,a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 4u);     /* 0x000CB2 move.w (a7)+,d0 */
    r->d[1] = rd32(m, r->a[7] + 6u);                               /* 0x000CB4 move.l (a7)+,d1 */
    r->a[6] = rd32(m, r->a[7] + 10u);                              /* 0x000CB6 movea.l (a7)+,a6 */
    r->a[7] = sp;
    r->pc = rd32(m, r->a[7]);                                      /* 0x000CB8 rts */
    r->a[7] += 4u;
    return 0;
}
