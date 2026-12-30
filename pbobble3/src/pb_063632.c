/* ROM 0x063632: if channel/slot table entry matches state byte at A5-0x6171, queue a 5-byte packet (0x068C, b0, b2, 1, arg1) to sound DPRAM via Pb_062F4A. */
#include "pb_auto.h"

int Pb_063632(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t arg0;
    uint32_t a0;
    uint16_t idx;
    uint8_t val;

    r->a[7] = save_sp;                              /* 0x063632 movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    arg0 = rd16(m, save_sp + 0x18u);                /* 0x063636 move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x06363A movea.l -$7eb4(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)arg0 * 4u); /* 0x06363E movea.l (a0, d0.w*4), a0 */
    a0 += 1u;                                       /* 0x063642 adda.w #$1, a0 */

    idx = (uint16_t)(((uint16_t)rd8(m, a0) - 1u) << 3); /* 0x063646..0x06364E */
    idx = (uint16_t)((idx & 0xFF00u) | ((uint8_t)(idx + rd8(m, a0 + 2u)))); /* 0x063650 add.b $2(a0), d0 */
    val = rd8(m, (a5 - 0x6171u) + (uint32_t)(int32_t)(int16_t)idx); /* 0x063654 move.b -$6171(a5, d0.w), d0 */

    if (val != 0u && val == rd8(m, a0 + 5u)) {      /* 0x06365A..0x063660 */
        uint32_t dpram = 0x00C00000u;               /* 0x063662 lea.l $c00000.l, a1 */
        uint16_t d1w = (uint16_t)(rd16(m, dpram + 0x0480u) >> 1); /* 0x063668..0x06366C */
        uint32_t pkt = a5 - 0x7E2Cu;                /* 0x06366E lea.l -$7e2c(a5), a2 */

        wr16(m, pkt, 0x068Cu);                      /* 0x063672 move.w #$68c, (a2)+ */
        wr8(m, pkt + 2u, rd8(m, a0));               /* 0x063676 move.b (a0), (a2)+ */
        wr8(m, pkt + 3u, rd8(m, a0 + 2u));          /* 0x063678 move.b $2(a0), (a2)+ */
        wr8(m, pkt + 4u, 0x01u);                    /* 0x06367C move.b #$1, (a2)+ */
        wr8(m, pkt + 5u, rd8(m, save_sp + 0x1Bu));  /* 0x063680 move.b $1b(a7), (a2)+ */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | val;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = dpram;
        r->a[2] = pkt + 6u;
        push_long(m, r, 0x00063688u);               /* 0x063684 bsr.w $62f4a */
        if (Pb_062F4A(m, r) < 0) {
            return -1;
        }
        d1w = (uint16_t)r->d[1];
        d1w = (uint16_t)(d1w + d1w);                /* 0x063688 add.w d1, d1 */
        wr16(m, dpram + 0x0480u, d1w);              /* 0x06368A move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x06368E movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x063692 rts */
    return 0;
}
