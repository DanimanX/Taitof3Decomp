/* ROM 0x009C42: (mid-instruction entry inside 0x009C40 btst.b #$4,$3019(a5)) OR 0x19 into D4.b and clamp A5+0x27F8 (signed word) into 0..0x1F (wrapping <0 to 0x1F and >0x1F to 0). */
#include "kk_auto.h"

int Kk_009C42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d4b;
    uint16_t d0w;

    /* 0x009C42  ori.b #$19, d4 (always non-zero -> Z=0) */
    d4b = (uint8_t)((r->d[4] & 0xFFu) | 0x19u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;

    /* 0x009C46  bne.b $9c4c (always taken because ori.b #$19 leaves Z=0; 0x009C48 subq.w #$1,$27f8(a5) is unreachable from 0x009C42) */

    /* 0x009C4C  move.w $27f8(a5), d0 */
    d0w = rd16(m, a5 + 0x27F8u);
    /* 0x009C50  bpl.b $9c56 */
    if ((d0w & 0x8000u) != 0u) {
        /* 0x009C52  move.w #$1f, d0 (no capture reaches it yet, not counted) */
        d0w = 0x001Fu;
    }
    /* 0x009C56  cmpi.w #$1f, d0 ; 0x009C5A  ble.b $9c5e */
    if ((int16_t)d0w > 0x001F) {
        /* 0x009C5C  clr.w d0 (no capture reaches it yet, not counted) */
        d0w = 0x0000u;
    }
    /* 0x009C5E  move.w d0, $27f8(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 + 0x27F8u, d0w);

    r->a[7] += 4u;                                  /* 0x009C62  rts */
    return 0;
}
