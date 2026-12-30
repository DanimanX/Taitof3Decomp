/* ROM 0x0635BC: if cached note at A5-0x6171 matches table[arg0]+5 (and is nonzero), emit 0x0690 packet to C00480 ring via Pb_0637C4 and Pb_062F4A. */
#include "pb_auto.h"

int Pb_0635BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t d0w;
    uint32_t a0;
    uint8_t val;

    r->a[7] = save_sp;                              /* 0x0635BC movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    d0w = rd16(m, save_sp + 0x18u);                 /* 0x0635C0 move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x0635C4 movea.l -$7eb4(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0635C8 movea.l (a0, d0.w * 4), a0 */
    a0 += 1u;                                       /* 0x0635CC adda.w #$1, a0 */

    d0w = rd8(m, a0);                               /* 0x0635D0..0x0635D2 moveq #$0, d0 ; move.b (a0), d0 */
    d0w = (uint16_t)(d0w - 1u);                     /* 0x0635D4 subi.w #$1, d0 */
    d0w = (uint16_t)(d0w << 3);                     /* 0x0635D8 asl.w #$3, d0 */
    d0w = (uint16_t)((d0w & 0xFF00u) | (uint8_t)((d0w & 0xFFu) + rd8(m, a0 + 2u))); /* 0x0635DA add.b $2(a0), d0 */

    val = rd8(m, (uint32_t)((int32_t)(a5 - 0x6171u) + (int32_t)(int16_t)d0w)); /* 0x0635DE move.b $9e8f(a5, d0.w), d0 */
    if (val != 0u && val == rd8(m, a0 + 5u)) {      /* 0x0635E4..0x0635EA beq.b $6362c ; cmp.b $5(a0), d0 ; bne.b $6362c */
        uint32_t a1 = 0x00C00000u;                  /* 0x0635EC lea.l $c00000.l, a1 */
        uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1); /* 0x0635F2..0x0635F6 move.w $480(a1), d1 ; lsr.w #$1, d1 */
        uint32_t a2 = a5 - 0x7E2Cu;

        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);             /* 0x0635F8 move.w #$ffff, -$7e1c(a5) */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x0635FE clr.w -$7e1a(a5) */
        wr8(m, a5 - 0x7E19u, rd8(m, save_sp + 0x1Bu)); /* 0x063602 move.b $1b(a7), -$7e19(a5) */

        r->d[0] = (uint32_t)val;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = a1;
        push_long(m, r, 0x0006360Cu);               /* 0x063608 bsr.w $637c4 */
        if (Pb_0637C4(m, r) < 0) {
            return -1;
        }

        wr16(m, a2, 0x0690u);                       /* 0x06360C..0x063610 lea.l -$7e2c(a5), a2 ; move.w #$690, (a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                /* 0x063614 move.b (a0), (a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x063616 move.b $2(a0), (a2)+ */
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));           /* 0x06361A move.b $5(a0), (a2)+ */
        wr8(m, a2 + 5u, rd8(m, a5 - 0x7E18u));      /* 0x06361E move.b -$7e18(a5), (a2)+ */
        r->a[2] = a2 + 6u;

        push_long(m, r, 0x00063626u);               /* 0x063622 bsr.w $62f4a */
        if (Pb_062F4A(m, r) < 0) {
            return -1;
        }
        d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x063626 add.w d1, d1 */
        wr16(m, a1 + 0x0480u, d1w);                 /* 0x063628 move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x06362C movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x063630 rts */
    return 0;
}
