/* ROM 0x062F8A: tick positive timers in A5-0x6152; when a timer reaches 0, queue a 0x058F packet with A5-0x6171 byte via Pb_062F4A. */
#include "pb_auto.h"

int Pb_062F8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t dpram = 0x00C00000u;
    uint16_t d1w;
    uint16_t d2w, d4w;

    r->a[7] = save_sp;                              /* 0x062F8A movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    /* 0x062F8E lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, dpram + 0x0480u) >> 1); /* 0x062F94..0x062F98 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->a[1] = dpram;
    r->d[1] = set_word(r->d[1], d1w);

    d2w = 1u;                                       /* 0x062F9A move.w #$1, d2 */
    d4w = 4u;                                       /* 0x062F9E move.w #$4, d4 */
    for (;;) {                                      /* 0x062FA2 bra.b $62fe8 */
        uint16_t cnt = (uint16_t)(d4w - 1u);        /* 0x062FE8 dbra d4, $62fa4 */
        uint32_t d3;
        d4w = cnt;
        if (cnt == 0xFFFFu) {
            break;
        }

        d3 = 1u;                                    /* 0x062FA4 moveq #$1, d3 */
        do {
            uint16_t idx = (uint16_t)((uint16_t)(d2w - 1u) << 3); /* 0x062FA6..0x062FAC */
            uint32_t a2;
            uint16_t tmr;
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)(idx + (uint8_t)d3)); /* 0x062FAE add.b d3, d0 */
            a2 = (a5 - 0x6152u) + (uint32_t)((int32_t)(int16_t)idx * 2); /* 0x062FB0 lea.l -$6152(a5, d0.w*2), a2 */
            tmr = rd16(m, a2);

            if ((int16_t)tmr > 0) {                 /* 0x062FB6..0x062FBA tst.w (a2) ; beq/bmi $62fde */
                tmr = (uint16_t)(tmr - 1u);         /* 0x062FBC subq.w #$1, (a2) */
                wr16(m, a2, tmr);
                if (tmr == 0u) {                    /* 0x062FBE bne.b $62fde */
                    uint32_t flag_p = (a5 - 0x6171u) + (uint32_t)(int32_t)(int16_t)idx; /* 0x062FC0 */
                    uint8_t val = rd8(m, flag_p);   /* 0x062FC6 move.b (a2), d0 */
                    if (val != 0u) {                /* 0x062FC8 beq.b $62fde */
                        uint32_t pkt = a5 - 0x7E2Cu; /* 0x062FCC lea.l -$7e2c(a5), a2 */
                        wr8(m, flag_p, 0u);         /* 0x062FCA clr.b (a2) */

                        wr16(m, pkt + 0u, 0x058Fu); /* 0x062FD0 move.w #$58f, (a2)+ */
                        wr8(m, pkt + 2u, (uint8_t)d2w); /* 0x062FD4 move.b d2, (a2)+ */
                        wr8(m, pkt + 3u, (uint8_t)d3);  /* 0x062FD6 move.b d3, (a2)+ */
                        wr8(m, pkt + 4u, val);      /* 0x062FD8 move.b d0, (a2)+ */

                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | val;
                        r->d[2] = set_word(r->d[2], d2w);
                        r->d[3] = d3;
                        r->a[2] = pkt + 5u;
                        push_long(m, r, 0x00062FDEu); /* 0x062FDA bsr.w $62f4a */
                        if (Pb_062F4A(m, r) < 0) {
                            return -1;
                        }
                        d1w = (uint16_t)r->d[1];
                    }
                }
            }
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u)); /* 0x062FDE addq.w #$1, d3 */
        } while ((uint16_t)d3 <= 8u);               /* 0x062FE0..0x062FE4 cmpi.w #$8, d3 ; bls.b $62fa6 */

        d2w = (uint16_t)(d2w + 1u);                 /* 0x062FE6 addq.w #$1, d2 */
    }

    d1w = (uint16_t)(d1w + d1w);                    /* 0x062FEC add.w d1, d1 */
    wr16(m, dpram + 0x0480u, d1w);                  /* 0x062FEE move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x062FF2 movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x062FF6 rts */
    return 0;
}
