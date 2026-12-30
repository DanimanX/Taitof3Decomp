/* ROM 0x0041AC: if sound entry table[arg0] matches active slot state in A5-0x4A1, emit 6-byte 0x0690 packet to C00480 ring. */
#include "pb_auto.h"

int Pb_0041AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t save_sp = sp - 20u;
    uint16_t idx;
    uint32_t a0, d0;
    uint8_t val;

    r->a[7] = save_sp;                              /* 0x0041AC movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    idx = rd16(m, save_sp + 0x18u);                 /* 0x0041B0 move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x0041B4 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x0041B8 movea.l (a0, d0.w * 4), a0 */
    a0 += 1u;                                       /* 0x0041BC adda.w #$1, a0 */

    d0 = rd8(m, a0);                                /* 0x0041C0..0x0041C2 moveq #$0, d0 ; move.b (a0), d0 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));         /* 0x0041C4 subi.w #$1, d0 */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 << 3)); /* 0x0041C8 asl.w #$3, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u)); /* 0x0041CA add.b $2(a0), d0 */
    val = rd8(m, a5 - 0x04A1u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0041CE move.b $fb5f(a5, d0.w), d0 */

    if (val != 0u && val == rd8(m, a0 + 5u)) {      /* 0x0041D4..0x0041DA beq.b/cmp.b/bne.b $4208 */
        uint32_t a1 = 0x00C00000u;                  /* 0x0041DC lea.l $c00000.l, a1 */
        uint32_t d1 = set_word(r->d[1], (uint16_t)(rd16(m, a1 + 0x480u) >> 1)); /* 0x0041E2..0x0041E6 move.w $480(a1), d1 ; lsr.w #$1, d1 */
        uint32_t a2 = a5 - 0x1AD4u;                 /* 0x0041E8 lea.l -$1ad4(a5), a2 */
        uint16_t w;
        int rc;

        wr16(m, a2, 0x0690u);                       /* 0x0041EC move.w #$690, (a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                /* 0x0041F0 move.b (a0), (a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x0041F2 move.b $2(a0), (a2)+ */
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));           /* 0x0041F6 move.b $5(a0), (a2)+ */
        wr8(m, a2 + 5u, rd8(m, save_sp + 0x1Bu));   /* 0x0041FA move.b $1b(a7), (a2)+ */

        r->d[0] = (d0 & 0xFFFFFF00u) | val;
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2 + 6u;
        push_long(m, r, 0x00004202u);               /* 0x0041FE bsr.w $3c32 */
        if ((rc = Pb_003C32(m, r)) < 0) {
            return rc;
        }
        w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x004202 add.w d1, d1 */
        wr16(m, a1 + 0x480u, w);                  /* 0x004204 move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x004208 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x00420C rts */
    return 0;
}
