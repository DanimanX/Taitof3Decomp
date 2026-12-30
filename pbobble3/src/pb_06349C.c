/* ROM 0x06349C: queue a 3-byte sound/MIDI packet (0x487, table byte, arg1) to sound DPRAM ring buffer at 0xC00480 if channel is enabled. */
#include "pb_auto.h"

int Pb_06349C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t arg0;
    uint32_t a0;
    uint8_t byte_val;
    uint16_t chan;

    r->a[7] = save_sp;                              /* 0x06349C movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    arg0 = rd16(m, save_sp + 0x18u);                /* 0x0634A0 move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x0634A4 movea.l -$7eb4(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)arg0 * 4u); /* 0x0634A8 movea.l (a0, d0.w*4), a0 */
    a0 += 1u;                                       /* 0x0634AC adda.w #$1, a0 */

    byte_val = rd8(m, a0);                          /* 0x0634B0..0x0634B2 moveq #$0, d0 ; move.b (a0), d0 */
    chan = (uint16_t)(byte_val & 0x7Fu);            /* 0x0634B4 andi.w #$7f, d0 */

    if (rd8(m, (a5 - 0x7EACu) + (uint32_t)chan) != 0u) { /* 0x0634B8..0x0634C0 lea -$7eac(a5), a1 ; tst.b (a1, d0.w) ; beq.b $634e6 */
        uint32_t dpram = 0x00C00000u;               /* 0x0634C2 lea $c00000.l, a1 */
        uint16_t d1w = (uint16_t)(rd16(m, dpram + 0x0480u) >> 1); /* 0x0634C8..0x0634CC move.w $480(a1), d1 ; lsr.w #$1, d1 */
        uint32_t pkt = a5 - 0x7E2Cu;                /* 0x0634CE lea -$7e2c(a5), a2 */

        wr16(m, pkt, 0x0487u);                      /* 0x0634D2 move.w #$487, (a2)+ */
        wr8(m, pkt + 2u, byte_val);                 /* 0x0634D6 move.b (a0), (a2)+ */
        wr8(m, pkt + 3u, rd8(m, save_sp + 0x1Bu));  /* 0x0634D8 move.b $1b(a7), (a2)+ */

        r->d[0] = (uint32_t)chan;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = dpram;
        r->a[2] = pkt + 4u;
        push_long(m, r, 0x000634E0u);               /* 0x0634DC bsr.w $62f4a */
        if (Pb_062F4A(m, r) < 0) {
            return -1;
        }
        d1w = (uint16_t)r->d[1];
        d1w = (uint16_t)(d1w + d1w);                /* 0x0634E0 add.w d1, d1 */
        wr16(m, r->a[1] + 0x0480u, d1w);            /* 0x0634E2 move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0634E6 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0634EA rts */
    return 0;
}
