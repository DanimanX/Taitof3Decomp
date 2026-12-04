/* ROM 0x00EAA8: task body resumed after a Line-A 0xA010 yield (it first drops
 * the argument word): run the per-frame HUD/tilemap update 0x00EBA0, refresh
 * the object's tile A6+4 from the table at 0x00EBAA (index = bit 29 of the
 * word at A5-0x8000) and drop the object 4 px per frame.  While the object is
 * still on screen (y >= 0x80 signed) it just yields again via 0xA010; once it
 * has left, 29 more frames are played with the same tile lookup. */
#include "bb_auto.h"

#define BF29(m, a5) ((uint16_t)(((rd32(m, (a5) - 0x8000u) >> 2) & 1u)))

int Bb_00EAA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0;

    r->a[7] += 2u;                                    /* 0x00EAA8 addq.l #2,a7 */
    push_long(m, r, 0x0000EAACu);                     /* 0x00EAAA bsr.w 0x00EBA0 */
    if (Bb_00EBA0(m, r) < 0)
        return -1;
    d0 = BF29(m, a5);                                 /* 0x00EAAE bfextu -$8000(a5){29:1},d0 */
    r->d[0] = d0;
    wr16(m, a6 + 4u, rd16(m, 0x0000EBAAu + (uint32_t)d0 * 2u)); /* 0x00EAB4 */
    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - 4u);        /* 0x00EABC-0x00EAC0 */
    wr16(m, a6 + 0x0Au, d0);                          /* 0x00EAC2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (((uint16_t)(d0 - 0x0080u) & 0x8000u) == 0u) { /* 0x00EAC6 cmpi.w #$80 ; 0x00EACA bpl */
        /* 0x00EAA0: still on screen, yield via Line-A 0xA010 (no capture
         * reaches it yet, not counted: the loop needs one frame per pass) */
        return -1;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x001Du;      /* 0x00EACC move.w #$1d,d7 */
    d0 = BF29(m, a5);                                 /* 0x00EAD0 */
    r->d[0] = d0;
    wr16(m, a6 + 4u, rd16(m, 0x0000EBAAu + (uint32_t)d0 * 2u)); /* 0x00EAD6 */
    push_word(m, r, 1u);                              /* 0x00EADE move.w #1,-(a7) */
    /* 0x00EAE2 dc.w $a010: Line-A frame yield; the capture stops here. */
    return 0;
}
