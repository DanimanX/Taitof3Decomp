/* ROM 0x0467E0: the players' blow-effect sprites (records at A5-0x6C98,
 * 0x20 apart): each record is reset to 0x80; a player in play (state 2),
 * not hit (+0x3E == 0) and in action 6 gets the sprite at its position with
 * the tile picked by how far its script has run ((+0x2A - +0x26) / 4, table
 * 0x04684E) and bit 2 set. */
#include "bb_auto.h"

int Bb_0467E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int p;

    r->a[6] = a5 - 0x36B8u;                    /* 0x0467E0 */
    r->a[4] = a5 - 0x6C98u;                    /* 0x0467E4 */
    r->d[0] = 0u;                              /* 0x0467EA moveq #0,d0 */
    for (p = 1; p >= 0; p--) {                 /* 0x0467E8 moveq #1,d7 ... dbra */
        uint32_t a4 = r->a[4], a6 = r->a[6];

        r->d[7] = (uint32_t)p;
        wr8(m, a4, 0x80u);                     /* 0x0467EC */
        if (rd8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)r->d[0]) == 2u && /* 0x0467F0 */
            rd16(m, a6 + 0x3Eu) == 0u && rd16(m, a6 + 0x58u) == 6u) { /* 0x0467FA / 0x046802 */
            uint32_t d1;

            wr16(m, a4 + 0x10u, 0u);           /* 0x04680A */
            wr16(m, a4 + 0x12u, 0x01FFu);      /* 0x046810 */
            wr16(m, a4 + 0x0Eu, 0u);           /* 0x046816 */
            wr16(m, a4 + 6u, rd16(m, a6 + 6u)); /* 0x04681C */
            wr16(m, a4 + 0x0Au, rd16(m, a6 + 0x0Au)); /* 0x046822 */
            d1 = rd32(m, a6 + 0x2Au) - rd32(m, a6 + 0x26u); /* 0x046828-0x04682C */
            if (d1 != 0u) {
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 2); /* 0x046832 lsr.w #2 */
                wr16(m, a4 + 4u, rd16(m, 0x0004684Eu + (uint32_t)(int32_t)(int16_t)d1 * 2u)); /* 0x046834 */
                wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u)); /* 0x04683C */
            }
            r->d[1] = d1;
        }
        r->d[0] += 1u;                         /* 0x046840 addq.l #1,d0 */
        r->a[6] = a6 + 0x80u;                  /* 0x046842 */
        r->a[4] = a4 + 0x20u;                  /* 0x046846 */
    }
    r->d[7] = 0x0000FFFFu;
    r->a[7] += 4u;                             /* 0x04684E rts */
    return 0;
}
