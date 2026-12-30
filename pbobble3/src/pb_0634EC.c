/* ROM 0x0634EC: if cached note at A5-0x6171 matches table[arg0]+5 (and is nonzero), scale arg1 via Pb_0637C4 and emit 0x058A packet to C00480 ring via Pb_062F4A. */
#include "pb_auto.h"

int Pb_0634EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t arg0;
    uint32_t a0;
    uint16_t idx;
    uint8_t val;

    r->a[7] = save_sp;                              /* 0x0634EC movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    arg0 = rd16(m, save_sp + 0x18u);                /* 0x0634F0 move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x0634F4 movea.l -$7eb4(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)arg0 * 4u); /* 0x0634F8 movea.l (a0, d0.w * 4), a0 */
    a0 += 1u;                                       /* 0x0634FC adda.w #$1, a0 */

    idx = (uint16_t)((uint16_t)rd8(m, a0) - 1u);    /* 0x063500..0x063504 moveq #$0, d0 ; move.b (a0), d0 ; subi.w #$1, d0 */
    idx = (uint16_t)((int16_t)idx << 3);            /* 0x063508 asl.w #$3, d0 */
    idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u))); /* 0x06350A add.b $2(a0), d0 */

    val = rd8(m, (a5 - 0x6171u) + (uint32_t)(int32_t)(int16_t)idx); /* 0x06350E move.b $9e8f(a5, d0.w), d0 */
    if (val != 0u && val == rd8(m, a0 + 5u)) {      /* 0x063514..0x06351A beq.b $63558 ; cmp.b $5(a0), d0 ; bne.b $63558 */
        uint32_t a1 = 0x00C00000u;                  /* 0x06351C lea.l $c00000.l, a1 */
        uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1); /* 0x063522..0x063526 move.w $480(a1), d1 ; lsr.w #$1, d1 */
        uint32_t a2 = a5 - 0x7E2Cu;                 /* 0x06353C lea.l -$7e2c(a5), a2 */

        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);             /* 0x063528 move.w #$ffff, -$7e1c(a5) */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x06352E clr.w -$7e1a(a5) */
        wr8(m, a5 - 0x7E19u, rd8(m, save_sp + 0x1Bu)); /* 0x063532 move.b $1b(a7), -$7e19(a5) */

        r->d[0] = (uint32_t)((idx & 0xFF00u) | val);
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = a1;
        push_long(m, r, 0x0006353Cu);               /* 0x063538 bsr.w $637c4 */
        if (Pb_0637C4(m, r) < 0) {
            return -1;
        }

        wr16(m, a2, 0x058Au);                       /* 0x063540 move.w #$58a, (a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                /* 0x063544 move.b (a0), (a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x063546 move.b $2(a0), (a2)+ */
        wr8(m, a2 + 4u, rd8(m, a5 - 0x7E18u));      /* 0x06354A move.b -$7e18(a5), (a2)+ */

        r->a[2] = a2 + 5u;
        push_long(m, r, 0x00063552u);               /* 0x06354E bsr.w $62f4a */
        if (Pb_062F4A(m, r) < 0) {
            return -1;
        }
        d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x063552 add.w d1, d1 */
        wr16(m, a1 + 0x0480u, d1w);                 /* 0x063554 move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x063558 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x06355C rts */
    return 0;
}
