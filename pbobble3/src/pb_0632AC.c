/* ROM 0x0632AC: flush active slots in A5-0x6152 / A5-0x6171 by queueing 0x058F packets via Pb_062F4A into sound DPRAM 0xC00000 (also includes dead sibling entry 0x0632BE..0x063304, never called by the game, which flushes A5-0x7EAC slots before falling through to 0x063308). */
#include "pb_auto.h"

int Pb_0632AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 36u;
    uint32_t dpram = 0x00C00000u;
    uint16_t d1w;
    uint16_t d2w, d4w;
    int seg = 0;

    if (r->pc == 0x000632BEu) {
        seg = 1;
        goto L_0632BE;
    }

    r->a[7] = save_sp;                              /* 0x0632AC movem.l d0-d4/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);
    wr32(m, save_sp + 32u, r->a[3]);

    /* 0x0632B0 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, dpram + 0x0480u) >> 1); /* 0x0632B6..0x0632BA move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->a[1] = dpram;
    r->d[1] = set_word(r->d[1], d1w);
    goto L_063308;                                  /* 0x0632BC bra.b $63308 */

L_0632BE:
    /* Dead sibling entry 0x0632BE..0x063304 (no callers in ROM; captured via mid-routine injection). */
    r->a[7] = save_sp;                              /* 0x0632BE movem.l d0-d4/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);
    wr32(m, save_sp + 32u, r->a[3]);

    r->a[1] = dpram;                                /* 0x0632C2 lea.l $c00000.l, a1 */
    d1w = rd16(m, dpram + 0x0480u);                 /* 0x0632C8 move.w $480(a1), d1 */
    d1w = (uint16_t)(d1w >> 1);                     /* 0x0632CC lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x0632CE moveq #$0, d3 */
    r->d[0] = 0u;                                   /* 0x0632D0 moveq #$0, d0 */
    d2w = 0x007Fu;                                  /* 0x0632D2 moveq #$7f, d2 */
    r->d[2] = 0x007Fu;

    for (;;) {
        uint32_t tbl = a5 - 0x7EACu;                /* 0x0632D4 lea.l -$7eac(a5), a2 */
        uint32_t slot_addr = tbl + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3];
        uint8_t d4b = rd8(m, slot_addr);            /* 0x0632D8 move.b (a2, d3.w), d4 */
        uint16_t cnt;

        r->a[2] = tbl;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        if (d4b != 0u) {                            /* 0x0632DC beq.b $63302 */
            uint32_t pkt = a5 - 0x7E2Cu;
            wr8(m, slot_addr, 0u);                  /* 0x0632DE clr.b (a2, d3.w) */

            /* 0x0632E2 lea.l -$7e2c(a5), a2 */
            wr16(m, pkt + 0u, 0x0486u);             /* 0x0632E6 move.w #$486, (a2)+ */
            wr8(m, pkt + 2u, d4b);                  /* 0x0632EA move.b d4, (a2)+ */
            wr8(m, pkt + 3u, 0x00u);                /* 0x0632EC move.b #$0, (a2)+ */
            r->a[2] = pkt + 4u;
            push_long(m, r, 0x000632F4u);           /* 0x0632F0 bsr.w $62f4a */
            if (Pb_062F4A(m, r) < 0) {
                return -1;
            }

            /* 0x0632F4 lea.l -$7e2c(a5), a2 */
            wr16(m, pkt + 0u, 0x0382u);             /* 0x0632F8 move.w #$382, (a2)+ */
            wr8(m, pkt + 2u, d4b);                  /* 0x0632FC move.b d4, (a2)+ */
            r->a[2] = pkt + 3u;
            push_long(m, r, 0x00063302u);           /* 0x0632FE bsr.w $62f4a */
            if (Pb_062F4A(m, r) < 0) {
                return -1;
            }
            d1w = (uint16_t)r->d[1];
        }
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 1u)); /* 0x063302 addq.w #$1, d3 */
        cnt = (uint16_t)(d2w - 1u);                 /* 0x063304 dbra d2, $632d4 */
        d2w = cnt;
        r->d[2] = set_word(r->d[2], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

L_063308:
    d2w = 1u;                                       /* 0x063308 move.w #$1, d2 */
    d4w = 4u;                                       /* 0x06330C move.w #$4, d4 */
    for (;;) {                                      /* 0x063310 bra.b $63352 */
        uint16_t cnt = (uint16_t)(d4w - 1u);        /* 0x063352 dbra d4, $63312 */
        uint32_t d3;
        d4w = cnt;
        if (cnt == 0xFFFFu) {
            break;
        }

        d3 = 1u;                                    /* 0x063312 moveq #$1, d3 */
        do {
            uint16_t idx = (uint16_t)((uint16_t)(d2w - 1u) << 3); /* 0x063314..0x06331A */
            uint32_t a3;
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)(idx + (uint8_t)d3)); /* 0x06331C add.b d3, d0 */
            a3 = (a5 - 0x6152u) + (uint32_t)((int32_t)(int16_t)idx * 2); /* 0x06331E lea.l -$6152(a5, d0.w*2), a3 */

            if (rd16(m, a3) != 0u) {                /* 0x063324..0x063326 tst.w (a3) ; beq.b $63348 */
                uint32_t a2 = (a5 - 0x6171u) + (uint32_t)(int32_t)(int16_t)idx; /* 0x063328 lea.l -$6171(a5, d0.w), a2 */
                uint8_t val = rd8(m, a2);           /* 0x06332E move.b (a2), d0 */
                if (val != 0u) {                    /* 0x063330 beq.b $63348 */
                    uint32_t pkt = a5 - 0x7E2Cu;    /* 0x063336 lea.l -$7e2c(a5), a2 */
                    wr16(m, a3, 0u);                /* 0x063332 clr.w (a3) */
                    wr8(m, a2, 0u);                 /* 0x063334 clr.b (a2) */

                    wr16(m, pkt + 0u, 0x058Fu);     /* 0x06333A move.w #$58f, (a2)+ */
                    wr8(m, pkt + 2u, (uint8_t)d2w); /* 0x06333E move.b d2, (a2)+ */
                    wr8(m, pkt + 3u, (uint8_t)d3);  /* 0x063340 move.b d3, (a2)+ */
                    wr8(m, pkt + 4u, val);          /* 0x063342 move.b d0, (a2)+ */

                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | val;
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[3] = d3;
                    r->a[2] = pkt + 5u;
                    r->a[3] = a3;
                    push_long(m, r, 0x00063348u);   /* 0x063344 bsr.w $62f4a */
                    if (Pb_062F4A(m, r) < 0) {
                        return -1;
                    }
                    d1w = (uint16_t)r->d[1];
                }
            }
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u)); /* 0x063348 addq.w #$1, d3 */
        } while ((uint16_t)d3 <= 8u);               /* 0x06334A..0x06334E cmpi.w #$8, d3 ; bls.b $63314 */

        d2w = (uint16_t)(d2w + 1u);                 /* 0x063350 addq.w #$1, d2 */
    }

    d1w = (uint16_t)(d1w + d1w);                    /* 0x063356 add.w d1, d1 */
    wr16(m, dpram + 0x0480u, d1w);                  /* 0x063358 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x06335C movem.l (a7)+, d0-d4/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[3] = rd32(m, save_sp + 32u);
    if (seg) {
        r->pc = rd32(m, sp);
    }
    r->a[7] = sp + 4u;                              /* 0x063360 rts */
    return 0;
}
