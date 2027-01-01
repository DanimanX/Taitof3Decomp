/* ROM 0x063312: inner loop of 0x0632AC; flush active slots in A5-0x6152 / A5-0x6171 as 0x058F packets via Pb_062F4A, update DPRAM +0x480, and restore d0-d4/a0-a3 before rts. */
#include "pb_auto.h"

int Pb_063312(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    for (;;) {
        d3 = 1u;                                    /* 0x063312 moveq #$1, d3 */
        do {
            uint16_t idx = (uint16_t)((uint16_t)((uint16_t)d2 - 1u) << 3); /* 0x063314..0x06331A move.w d2,d0 ; subi.w #1,d0 ; asl.w #3,d0 */
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)(idx + (uint8_t)d3)); /* 0x06331C add.b d3, d0 */
            d0 = set_word(d0, idx);
            a3 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)idx * 2); /* 0x06331E lea.l -$6152(a5, d0.w*2), a3 */

            if (rd16(m, a3) != 0u) {                /* 0x063324..0x063326 tst.w (a3) ; beq.b $63348 */
                uint8_t val;
                a2 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)idx; /* 0x063328 lea.l -$6171(a5, d0.w), a2 */
                val = rd8(m, a2);                   /* 0x06332E move.b (a2), d0 */
                d0 = (d0 & 0xFFFFFF00u) | val;
                if (val != 0u) {                    /* 0x063330 beq.b $63348 */
                    uint32_t pkt = a5 - 0x7E2Cu;    /* 0x063336 lea.l -$7e2c(a5), a2 */
                    wr16(m, a3, 0u);                /* 0x063332 clr.w (a3) */
                    wr8(m, a2, 0u);                 /* 0x063334 clr.b (a2) */

                    wr16(m, pkt + 0u, 0x058Fu);     /* 0x06333A move.w #$58f, (a2)+ */
                    wr8(m, pkt + 2u, (uint8_t)d2);  /* 0x06333E move.b d2, (a2)+ */
                    wr8(m, pkt + 3u, (uint8_t)d3);  /* 0x063340 move.b d3, (a2)+ */
                    wr8(m, pkt + 4u, val);          /* 0x063342 move.b d0, (a2)+ */
                    a2 = pkt + 5u;

                    r->d[0] = d0;
                    r->d[1] = d1;
                    r->d[2] = d2;
                    r->d[3] = d3;
                    r->a[1] = a1;
                    r->a[2] = a2;
                    r->a[3] = a3;
                    push_long(m, r, 0x00063348u);   /* 0x063344 bsr.w $62f4a */
                    if (Pb_062F4A(m, r) < 0) {
                        return -1;
                    }
                    d0 = r->d[0];
                    d1 = r->d[1];
                    a2 = r->a[2];
                }
            }
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u)); /* 0x063348 addq.w #$1, d3 */
        } while ((uint16_t)d3 <= 8u);               /* 0x06334A..0x06334E cmpi.w #$8, d3 ; bls.b $63314 */

        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u)); /* 0x063350 addq.w #$1, d2 */
        {
            uint16_t cnt = (uint16_t)((uint16_t)d4 - 1u); /* 0x063352 dbra d4, $63312 */
            d4 = set_word(d4, cnt);
            if (cnt == 0xFFFFu) {
                break;
            }
        }
    }

    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d1)); /* 0x063356 add.w d1, d1 */
    wr16(m, a1 + 0x0480u, (uint16_t)d1);            /* 0x063358 move.w d1, $480(a1) */

    r->d[0] = rd32(m, sp + 0u);                     /* 0x06335C movem.l (a7)+, d0-d4/a0-a3 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->a[0] = rd32(m, sp + 20u);
    r->a[1] = rd32(m, sp + 24u);
    r->a[2] = rd32(m, sp + 28u);
    r->a[3] = rd32(m, sp + 32u);
    r->a[7] = sp + 40u;                             /* 0x06335C (+36) + 0x063360 rts (+4) */
    return 0;
}
