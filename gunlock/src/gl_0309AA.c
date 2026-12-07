/* ROM 0x0309AA: reset lock-on laser slot fields and idle/tail-draw active trails */
#include "gl_auto.h"

/* ROM 0x031142: if any trail slot (0x80/0x98/0xB0/0xC8) is active, queue draw via 0x02941E */
static int sGl_031142(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x80u) | rd32(m, a4 + 0x98u) |
                  rd32(m, a4 + 0xB0u) | rd32(m, a4 + 0xC8u); /* 0x031142..0x031150 */

    r->d[0] = d0;
    if (d0 == 0u) {                                     /* 0x031154 bne.b $31158 */
        r->a[7] += 4u;                                  /* 0x031156 rts */
        return 0;
    }

    /* 0x031158 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x45u) + 0x00FCu));
    r->a[0] = 0x00031E80u;
    return Gl_02941E(m, r);
}

int Gl_0309AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = 0u;                                       /* 0x0309AA moveq #$0, d0 */
    wr16(m, a4 + 0x30u, 0u);                            /* 0x0309AC move.w d0, $30(a4) */
    wr16(m, a4 + 0x32u, 0u);                            /* 0x0309B0 move.w d0, $32(a4) */
    wr16(m, a4 + 0x48u, 0u);                            /* 0x0309B4 move.w d0, $48(a4) */
    wr8(m, a4 + 0x4Au, 0u);                             /* 0x0309B8 sf.b $4a(a4) */
    wr8(m, a4 + 0x22u, 0u);                             /* 0x0309BC sf.b $22(a4) */
    wr32(m, a4, 0x000309C6u);                           /* 0x0309C0 move.l #$309c6, (a4) */

    if (rd16(m, a4 + 0x30u) == 0u) {                    /* 0x0309C6 tst.w $30(a4) ; bne.b $309d0 */
        return sGl_031142(m, r);                        /* 0x0309CC bra.w $31142 */
    }

    /* 0x0309D0 (no capture reaches it yet, not counted) */
    return -1;
}
