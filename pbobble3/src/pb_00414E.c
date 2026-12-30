/* ROM 0x00414E: if cached note at A5-0x04A1 matches table[arg0]+5 (and is nonzero), emit 0x058B packet to C00480 ring via Pb_003C32. */
#include "pb_auto.h"

int Pb_00414E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t d0w;
    uint32_t a0;
    uint8_t val;

    r->a[7] = save_sp;                              /* 0x00414E movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    d0w = rd16(m, save_sp + 0x18u);                 /* 0x004152 move.w $18(a7), d0 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x004156 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x00415A movea.l (a0, d0.w * 4), a0 */
    a0 += 1u;                                       /* 0x00415E adda.w #$1, a0 */

    d0w = rd8(m, a0);                               /* 0x004162..0x004164 moveq #$0, d0 ; move.b (a0), d0 */
    d0w = (uint16_t)(d0w - 1u);                     /* 0x004166 subi.w #$1, d0 */
    d0w = (uint16_t)(d0w << 3);                     /* 0x00416A asl.w #$3, d0 */
    d0w = (uint16_t)((d0w & 0xFF00u) | (uint8_t)((d0w & 0xFFu) + rd8(m, a0 + 2u))); /* 0x00416C add.b $2(a0), d0 */

    val = rd8(m, (uint32_t)((int32_t)(a5 - 0x04A1u) + (int32_t)(int16_t)d0w)); /* 0x004170 move.b $fb5f(a5, d0.w), d0 */
    if (val != 0u && val == rd8(m, a0 + 5u)) {      /* 0x004176..0x00417C beq.b $41a6 ; cmp.b $5(a0), d0 ; bne.b $41a6 */
        uint32_t a1 = 0x00C00000u;                  /* 0x00417E lea.l $c00000.l, a1 */
        uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1); /* 0x004184..0x004188 move.w $480(a1), d1 ; lsr.w #$1, d1 */
        uint32_t a2 = a5 - 0x1AD4u;                 /* 0x00418A lea.l -$1ad4(a5), a2 */

        wr16(m, a2, 0x058Bu);                       /* 0x00418E move.w #$58b, (a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                /* 0x004192 move.b (a0), (a2)+ */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x004194 move.b $2(a0), (a2)+ */
        wr8(m, a2 + 4u, rd8(m, save_sp + 0x1Bu));   /* 0x004198 move.b $1b(a7), (a2)+ */

        r->d[0] = (uint32_t)val;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2 + 5u;
        push_long(m, r, 0x000041A0u);               /* 0x00419C bsr.w $3c32 */
        if (Pb_003C32(m, r) < 0) {
            return -1;
        }
        d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x0041A0 add.w d1, d1 */
        wr16(m, a1 + 0x0480u, d1w);                 /* 0x0041A2 move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0041A6 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0041AA rts */
    return 0;
}
