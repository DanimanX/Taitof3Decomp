/* ROM 0x004270: if entry table[arg0] is active at A5-0x1B54, emit a 0x068C/0x01 sound packet to C00480 ring via Pb_003C32. */
#include "pb_auto.h"

int Pb_004270(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a5 = r->a[5];
    uint16_t idx;
    uint32_t d0, d1, a0, a1, a2;
    int rc;

    r->a[7] = save_sp;                              /* 0x004270 movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    idx = rd16(m, save_sp + 0x18u);                 /* 0x004274 move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x004278 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x00427C movea.l (a0, d0.w * 4), a0 */
    a0 += 1u;                                       /* 0x004280 adda.w #$1, a0 */
    d0 = (uint32_t)(rd8(m, a0) & 0x7Fu);            /* 0x004284..0x004288 moveq #0, d0 ; move.b (a0), d0 ; andi.w #$7f, d0 */
    a1 = a5 - 0x1B54u;                              /* 0x00428C lea.l -$1b54(a5), a1 */

    if (rd8(m, a1 + d0) != 0u) {                    /* 0x004290..0x004294 tst.b (a1, d0.w) ; beq.b $42c2 */
        a1 = 0x00C00000u;                           /* 0x004296 lea.l $c00000.l, a1 */
        d1 = set_word(r->d[1], (uint16_t)(rd16(m, a1 + 0x480u) >> 1)); /* 0x00429C..0x0042A0 move.w $480(a1), d1 ; lsr.w #$1, d1 */
        a2 = a5 - 0x1AD4u;                          /* 0x0042A2 lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x068Cu);                       /* 0x0042A6 move.w #$68c, (a2)+ */
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));                     /* 0x0042AA move.b (a0), (a2)+ */
        a2 += 1u;
        wr8(m, a2, rd8(m, save_sp + 0x1Bu));        /* 0x0042AC move.b $1b(a7), (a2)+ */
        a2 += 1u;
        wr8(m, a2, 0x01u);                          /* 0x0042B0 move.b #$1, (a2)+ */
        a2 += 1u;
        wr8(m, a2, rd8(m, save_sp + 0x1Du));        /* 0x0042B4 move.b $1d(a7), (a2)+ */
        a2 += 1u;

        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        push_long(m, r, 0x000042BCu);               /* 0x0042B8 bsr.w $3c32 */
        if ((rc = Pb_003C32(m, r)) < 0) {
            return rc;
        }
        wr16(m, a1 + 0x480u, (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x0042BC..0x0042BE add.w d1, d1 ; move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0042C2 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0042C6 rts */
    return 0;
}
