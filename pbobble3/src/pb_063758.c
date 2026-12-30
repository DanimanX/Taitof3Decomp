/* ROM 0x063758: if channel is enabled in A5-0x7EAC, compute scaled byte via Pb_0637C4 and queue 0x068C packet (subcmd 7) to sound DPRAM via Pb_062F4A. */
#include "pb_auto.h"

int Pb_063758(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t arg0;
    uint32_t a0;
    uint8_t byte_val;
    uint16_t chan;

    r->a[7] = save_sp;                              /* 0x063758 movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    arg0 = rd16(m, save_sp + 0x18u);                /* 0x06375C move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x063760 movea.l -$7eb4(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)arg0 * 4u); /* 0x063764 movea.l (a0, d0.w*4), a0 */
    a0 += 1u;                                       /* 0x063768 adda.w #$1, a0 */

    byte_val = rd8(m, a0);                          /* 0x06376C..0x06376E moveq #$0, d0 ; move.b (a0), d0 */
    chan = (uint16_t)(byte_val & 0x7Fu);            /* 0x063770 andi.w #$7f, d0 */

    if (rd8(m, (a5 - 0x7EACu) + (uint32_t)chan) != 0u) { /* 0x063774..0x06377C lea -$7eac(a5), a1 ; tst.b (a1, d0.w) ; beq.b $637be */
        uint32_t dpram = 0x00C00000u;               /* 0x06377E lea.l $c00000.l, a1 */
        uint16_t d1w = (uint16_t)(rd16(m, dpram + 0x0480u) >> 1); /* 0x063784..0x063788 move.w $480(a1), d1 ; lsr.w #$1, d1 */
        uint32_t pkt = a5 - 0x7E2Cu;

        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);             /* 0x06378A move.w #$ffff, -$7e1c(a5) */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x063790 clr.w -$7e1a(a5) */
        wr8(m, a5 - 0x7E19u, rd8(m, save_sp + 0x1Du)); /* 0x063794 move.b $1d(a7), -$7e19(a5) */

        r->d[0] = (uint32_t)chan;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = dpram;
        push_long(m, r, 0x0006379Eu);               /* 0x06379A bsr.w $637c4 */
        if (Pb_0637C4(m, r) < 0) {
            return -1;
        }

        /* 0x06379E lea.l -$7e2c(a5), a2 */
        wr16(m, pkt + 0u, 0x068Cu);                 /* 0x0637A2 move.w #$68c, (a2)+ */
        wr8(m, pkt + 2u, byte_val);                 /* 0x0637A6 move.b (a0), (a2)+ */
        wr8(m, pkt + 3u, rd8(m, save_sp + 0x1Bu));  /* 0x0637A8 move.b $1b(a7), (a2)+ */
        wr8(m, pkt + 4u, 0x07u);                    /* 0x0637AC move.b #$7, (a2)+ */
        wr8(m, pkt + 5u, rd8(m, a5 - 0x7E18u));     /* 0x0637B0 move.b -$7e18(a5), (a2)+ */

        r->a[2] = pkt + 6u;
        push_long(m, r, 0x000637B8u);               /* 0x0637B4 bsr.w $62f4a */
        if (Pb_062F4A(m, r) < 0) {
            return -1;
        }
        d1w = (uint16_t)r->d[1];
        d1w = (uint16_t)(d1w + d1w);                /* 0x0637B8 add.w d1, d1 */
        wr16(m, dpram + 0x0480u, d1w);              /* 0x0637BA move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0637BE movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0637C2 rts */
    return 0;
}
