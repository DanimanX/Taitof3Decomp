/* ROM 0x018CC8: player fall/descend state update: clear air-jump state if
 * jump/button pressed (calling 0x018158 when flag bit 6 of (A6) is clear),
 * move horizontally by +-0x7000 on left/right input (updating facing bit 0 of
 * +3(A6)), and add fall speed from 0x01BD44[speed] scaled x1.5 / x0.5 on
 * down/up input to Y (+0x0A(A6)). */
#include "bb_auto.h"

int Bb_018CC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0 = rd32(m, a6 + 0x7Cu);           /* 0x018CC8 movea.l $7c(a6),a0 */
    uint16_t d0 = (uint16_t)r->d[0];
    uint32_t d0l, d1l;
    int enter_18ce8 = 0;

    if (rd8(m, a0 + 2u) & 0x10u) {              /* 0x018CCC btst #4,2(a0); 0x018CD2 bne */
        enter_18ce8 = 1;
    } else if (rd8(m, a0 + 3u) & 0x10u) {       /* 0x018CD4 btst #4,3(a0); 0x018CDA beq */
        d0 = rd16(m, a6 + 0x7Au);               /* 0x018CDC move.w $7a(a6),d0 */
        if (rd8(m, a5 + 0x21E8u + (int16_t)d0) != 0u) /* 0x018CE0 tst.b $21e8(a5,d0.w) */
            enter_18ce8 = 1;
    }
    if (enter_18ce8) {                          /* 0x018CE8 */
        d0 = rd16(m, a6 + 0x7Au);               /* 0x018CE8 move.w $7a(a6),d0 */
        wr8(m, a5 + 0x26Au + (int16_t)d0, 0u);  /* 0x018CEC move.b #0,$26a(a5,d0.w) */
        if ((rd8(m, a6) & 0x40u) == 0u)         /* 0x018CF4 btst #6,(a6); 0x018CF8 bne */
            return -1;                          /* 0x018CFA (no capture reaches it yet, not counted) bsr.w 0x018158 */
    }
    a0 = rd32(m, a6 + 0x7Cu);                   /* 0x018CFE movea.l $7c(a6),a0 */
    {
        uint8_t inp0 = rd8(m, a0);
        if (inp0 & 0x08u) {                     /* 0x018D02 btst #3,(a0); 0x018D06 beq */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) + 0x7000u); /* 0x018D08 addi.l #$7000,$6(a6) */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x01u); /* 0x018D10 bclr #0,3(a6) */
        } else if (inp0 & 0x04u) {              /* 0x018D18 btst #2,(a0); 0x018D1C beq */
            wr32(m, a6 + 6u, rd32(m, a6 + 6u) - 0x7000u); /* 0x018D1E subi.l #$7000,$6(a6) */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x01u); /* 0x018D26 bset #0,3(a6) */
        }
        d0 = rd16(m, a6 + 0x7Au);               /* 0x018D2C move.w $7a(a6),d0 */
        d0 = (uint16_t)rd8(m, a5 + 0x266u + (int16_t)d0); /* 0x018D30; 0x018D36 andi.w #$ff,d0 */
        d0l = rd32(m, 0x0001BD44u + (uint32_t)d0 * 4u); /* 0x018D3A move.l $1bd44(d0.w*4),d0 */
        d1l = 0u;                               /* 0x018D42 moveq #0,d1 */
        if (inp0 & 0x02u) {                     /* 0x018D44 btst #1,(a0); 0x018D48 beq */
            d1l = (uint32_t)((int32_t)d0l >> 1); /* 0x018D4A move.l d0,d1; 0x018D4C asr.l #1,d1 */
            d0l += d1l;                         /* 0x018D4E add.l d1,d0 */
        } else if (inp0 & 0x01u) {              /* 0x018D52 btst #0,(a0); 0x018D56 beq */
            d1l = (uint32_t)((int32_t)d0l >> 1); /* 0x018D58 move.l d0,d1; 0x018D5A asr.l #1,d1 */
            d0l -= d1l;                         /* 0x018D5C sub.l d1,d0 */
        }
        wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + d0l); /* 0x018D5E add.l d0,$a(a6) */
    }
    r->d[0] = d0l;
    r->d[1] = d1l;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x018D62 rts */
    return 0;
}
