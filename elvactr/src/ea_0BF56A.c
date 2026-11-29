/* ROM 0x0BF56A: HUD reset for one player slot.  If all five "busy" guards at
 * A4+0x84C (long) and A4+0x850/0x852/0x854/0x856 (words) are already negative
 * the call is a no-op (bmi 0BF568).  Otherwise the guards are re-stamped with
 * -1 and the 13-long text row at 0x61C000 selected by A4+4 (0 = player 0,
 * non-zero = player 1) is cleared:
 *
 *   0BF56A  tst.l A4+0x84C ; bpl 0BF588
 *   0BF570  tst.w A4+0x850 ; bpl 0BF588
 *   0BF576  tst.w A4+0x852 ; bpl 0BF588
 *   0BF57C  tst.w A4+0x854 ; bpl 0BF588
 *   0BF582  tst.w A4+0x856 ; bmi 0BF568 (bare rts, nothing written)
 *   0BF588  A4+0x84C = #$FFFFFFFF ; A4+0x850/0x852/0x854/0x856 = #$FFFF
 *   0BF5A8  lea.l $61C000.l,A0
 *   0BF5AE  tst.w A4+4 ; bne.w 0BF5EA
 *   0BF5B6  clr.l A0+0x00,04,08,0C, 0x80,84,88,8C,90, 0x100,104,108,10C ; rts
 *   0BF5EA  clr.l A0+0x40,44,48,4C, 0xBC,C0,C4,C8,CC, 0x14C,148,144,140 ; rts
 *
 * Only A0 (0x61C000) is clobbered; the early rts leaves every register alone. */
#include "ea_auto.h"

int Ea_0BF56A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x0BF56A..0x0BF586: all five guards negative -> bare rts at 0x0BF568 */
    if ((int32_t)rd32(m, a4 + 0x084Cu) < 0 &&
        (int16_t)rd16(m, a4 + 0x0850u) < 0 &&
        (int16_t)rd16(m, a4 + 0x0852u) < 0 &&
        (int16_t)rd16(m, a4 + 0x0854u) < 0 &&
        (int16_t)rd16(m, a4 + 0x0856u) < 0) {
        r->a[7] += 4u;                             /* 0x0BF568 rts */
        return 0;
    }

    /* 0x0BF588: re-stamp the guards */
    wr32(m, a4 + 0x084Cu, 0xFFFFFFFFu);
    wr16(m, a4 + 0x0850u, 0xFFFFu);
    wr16(m, a4 + 0x0852u, 0xFFFFu);
    wr16(m, a4 + 0x0854u, 0xFFFFu);
    wr16(m, a4 + 0x0856u, 0xFFFFu);

    a0 = 0x61C000u;                                /* 0x0BF5A8 lea.l */
    r->a[0] = a0;

    if (rd16(m, a4 + 0x0004u) != 0) {              /* 0x0BF5AE bne.w 0BF5EA */
        /* 0x0BF5EA: player 1 text row */
        wr32(m, a0 + 0x040u, 0u);
        wr32(m, a0 + 0x044u, 0u);
        wr32(m, a0 + 0x048u, 0u);
        wr32(m, a0 + 0x04Cu, 0u);
        wr32(m, a0 + 0x0BCu, 0u);
        wr32(m, a0 + 0x0C0u, 0u);
        wr32(m, a0 + 0x0C4u, 0u);
        wr32(m, a0 + 0x0C8u, 0u);
        wr32(m, a0 + 0x0CCu, 0u);
        wr32(m, a0 + 0x14Cu, 0u);
        wr32(m, a0 + 0x148u, 0u);
        wr32(m, a0 + 0x144u, 0u);
        wr32(m, a0 + 0x140u, 0u);
    } else {
        /* 0x0BF5B6: player 0 text row */
        wr32(m, a0 + 0x000u, 0u);
        wr32(m, a0 + 0x004u, 0u);
        wr32(m, a0 + 0x008u, 0u);
        wr32(m, a0 + 0x00Cu, 0u);
        wr32(m, a0 + 0x080u, 0u);
        wr32(m, a0 + 0x084u, 0u);
        wr32(m, a0 + 0x088u, 0u);
        wr32(m, a0 + 0x08Cu, 0u);
        wr32(m, a0 + 0x090u, 0u);
        wr32(m, a0 + 0x100u, 0u);
        wr32(m, a0 + 0x104u, 0u);
        wr32(m, a0 + 0x108u, 0u);
        wr32(m, a0 + 0x10Cu, 0u);
    }

    r->a[7] += 4u;                                 /* rts pops the caller's PC */
    return 0;
}
