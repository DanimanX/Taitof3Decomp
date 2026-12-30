/* ROM 0x08ECD4: bounce Y at A4+0x0C off top edge (Y = 0, negate VY at A4+0x14), check X bounds via cmp2.w at 0x08ED04, and keep active or deactivate object. */
#include "pb_auto.h"

int Pb_08ECD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t vy;
    uint16_t d0w, lo, hi;

    wr32(m, a4 + 0x0Cu, 0u);                            /* 0x08ECD4 clr.l $c(a4) */
    vy = (uint32_t)(-(int32_t)rd32(m, a4 + 0x14u));     /* 0x08ECD8 neg.l $14(a4) */
    wr32(m, a4 + 0x14u, vy);

    if ((int16_t)rd16(m, a4 + 0x0Cu) >= 0x00E8) {       /* 0x08ECDC..0x08ECE2 cmpi.w #$e8, $c(a4) ; blt.b $8ecf0 */
        /* 0x08ECE4 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x0Cu, 0x00E80000u);
        wr32(m, a4 + 0x14u, (uint32_t)(-(int32_t)vy));
    }

    d0w = rd16(m, a4 + 8u);                             /* 0x08ECF0 move.w $8(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    lo = rd16(m, 0x0008ED04u);                          /* 0x08ECF4 cmp2.w $8ed04(pc), d0 */
    hi = rd16(m, 0x0008ED06u);
    if ((uint16_t)(d0w - lo) <= (uint16_t)(hi - lo)) {  /* 0x08ECFA bcc.b $8ec86 */
        wr32(m, a6, 0x0008EC8Eu);                       /* 0x08EC86 move.l #$8ec8e, (a6) */
        r->a[7] += 4u;                                  /* 0x08EC8C rts */
        return 0;
    }

    /* 0x08ECFC (no capture reaches it yet, not counted) */
    wr8(m, a5 - 0x03EEu, 0xFFu);
    wr32(m, a6, 0u);
    r->a[7] += 4u;
    return 0;
}
