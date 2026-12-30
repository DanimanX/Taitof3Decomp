/* ROM 0x04A1E2: tick animation/script timer struct at arg0 (8(A6)), advancing pointer +4 and handling loop entries. */
#include "pb_auto.h"

int Pb_04A1E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 12u;
    uint32_t a4, a3;
    uint16_t cnt;

    wr32(m, a6_frame, r->a[6]);                     /* 0x04A1E2 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x04A1E6 movem.l d0/a3-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[3]);
    wr32(m, save_sp + 8u, r->a[4]);

    a4 = rd32(m, a6_frame + 8u);                    /* 0x04A1EA movea.l $8(a6), a4 */
    cnt = rd16(m, a4);                              /* 0x04A1EE tst.w (a4) */
    if (cnt != 0u) {                                /* 0x04A1F0 beq.b $4a224 */
        cnt = (uint16_t)(cnt - 1u);                 /* 0x04A1F2 subq.w #$1, (a4) */
        wr16(m, a4, cnt);
        if ((int16_t)cnt <= 0) {                    /* 0x04A1F4 bgt.b $4a224 */
            a3 = rd32(m, a4 + 4u);                  /* 0x04A1F6 movea.l $4(a4), a3 */
            for (;;) {
                uint16_t d0w;
                a3 += 8u;                           /* 0x04A1FA lea.l $8(a3), a3 */
                for (;;) {
                    d0w = rd16(m, a3);              /* 0x04A1FE move.w (a3), d0 */
                    if ((int16_t)d0w >= 0) {        /* 0x04A200 bpl.b $4a21e */
                        wr16(m, a4, d0w);           /* 0x04A21E move.w d0, (a4) */
                        wr32(m, a4 + 4u, a3);       /* 0x04A220 move.l a3, $4(a4) */
                        goto done;
                    }
                    d0w = rd16(m, a3 + 2u);         /* 0x04A202 move.w $2(a3), d0 */
                    if (d0w != 0u) {                /* 0x04A206 beq.b $4a212 */
                        uint16_t loop_cnt = (uint16_t)(rd16(m, a4 + 2u) + 1u); /* 0x04A208 addq.w #$1, $2(a4) */
                        wr16(m, a4 + 2u, loop_cnt);
                        if ((int16_t)d0w <= (int16_t)loop_cnt) { /* 0x04A20C..0x04A210 cmp.w $2(a4), d0 ; ble.b $4a218 */
                            wr16(m, a4 + 2u, 0u);   /* 0x04A218 clr.w $2(a4) */
                            break;                  /* 0x04A21C bra.b $4a1fa */
                        }
                    }
                    a3 = rd32(m, a3 + 4u);          /* 0x04A212 movea.l $4(a3), a3 */
                }
            }
        }
    }

done:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04A224 movem.l (a7)+, d0/a3-a4 */
    r->a[3] = rd32(m, save_sp + 4u);
    r->a[4] = rd32(m, save_sp + 8u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04A228 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04A22A rts */
    return 0;
}
