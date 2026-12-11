/* ROM 0x073E42: initialize and step sub-object slot A3, then fall through to 0x073F24. */
#include "gl_auto.h"

int Gl_073E42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;
    uint16_t w;

    /* 0x073E42 move.l #$73e80,$4(a3) */
    wr32(m, a3 + 0x0004u, 0x00073E80u);
    /* 0x073E4A move.l #$a0,$14(a3) ; 0x073E52 move.l #$20,$18(a3) */
    wr32(m, a3 + 0x0014u, 0x000000A0u);
    wr32(m, a3 + 0x0018u, 0x00000020u);
    /* 0x073E5A move.l $20(a4),$1c(a3) */
    wr32(m, a3 + 0x001Cu, rd32(m, a4 + 0x0020u));
    /* 0x073E60 move.w $15e(a4),d0 ; 0x073E64 lsl.w #$8,d0 ; 0x073E66 move.w d0,$2(a3) */
    w = (uint16_t)(rd16(m, a4 + 0x015Eu) << 8);
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a3 + 0x0002u, w);
    /* 0x073E6A movem.l $150(a4),d0-d1 ; 0x073E70 move.l $10(a4),d2 ; 0x073E74 addi.l #$100,d2 */
    d0 = rd32(m, a4 + 0x0150u);
    d1 = rd32(m, a4 + 0x0154u);
    d2 = rd32(m, a4 + 0x0010u) + 0x00000100u;
    /* 0x073E7A movem.l d0-d2,$8(a3) */
    wr32(m, a3 + 0x0008u, d0);
    wr32(m, a3 + 0x000Cu, d1);
    wr32(m, a3 + 0x0010u, d2);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x073E80 addi.l #$8,$14(a3) ; 0x073E88 cmpi.l #$150,$14(a3) ; 0x073E90 ble.b $73ea2 */
    d0 = rd32(m, a3 + 0x0014u) + 8u;
    wr32(m, a3 + 0x0014u, d0);
    if ((int32_t)d0 > 0x0150) {
        /* 0x073E92 (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x0014u, 0x00000150u);
        wr32(m, a3 + 0x0004u, 0x00073EBEu);
    }

    /* 0x073EA2 addi.l #$2,$18(a3) ; 0x073EAA cmpi.l #$100,$18(a3) ; 0x073EB2 ble.b $73f24 */
    d0 = rd32(m, a3 + 0x0018u) + 2u;
    wr32(m, a3 + 0x0018u, d0);
    if ((int32_t)d0 > 0x0100) {
        /* 0x073EB4 (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x0018u, 0x00000100u);
    }

    /* 0x073EB2 / 0x073EBC fall through / bra.b $73f24 */
    return Gl_073F24(m, r);
}
