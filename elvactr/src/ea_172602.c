/* ROM 0x172602: horizontal auto-pan clamp driver. A delay counter at
 * 0x40CEC8 is reset when the flags word has both 4 and 8 set; otherwise,
 * when the counter is 0 or > 0x14, a step word is applied (added, or
 * subtracted when flag 8 is set) 1 or 10 times and the result clamped into
 * [arg2, arg3]; the counter then ticks up unless it is already >= 0x12C.
 * Args: SP+4 flags, SP+6 value, SP+8 min, SP+10 max, SP+12 step.
 * Returns the clamped value in the low word of D0. */
#include "ea_auto.h"

int Ea_172602(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d3 = r->d[3], d4 = r->d[4];
    uint16_t flags = rd16(m, sp + 4u);              /* 172606 move.w 10(a7),d5 */
    uint16_t val = rd16(m, sp + 6u);                /* 17260A move.w 12(a7),d1 */
    uint16_t vmin = rd16(m, sp + 8u);               /* 14(a7) */
    uint16_t vmax = rd16(m, sp + 10u);              /* 16(a7) */
    uint16_t step = rd16(m, sp + 12u);              /* 18(a7) */

    r->a[7] = sp - 12u;                             /* 172602 movem.l d3-d5 */
    wr32(m, sp - 12u, r->d[5]);
    wr32(m, sp - 8u, r->d[4]);
    wr32(m, sp - 4u, r->d[3]);

    a0 = 0x40CEC8u;                                 /* 17260E movea.l #$40cec8 */
    d0 = (d0 & 0xFFFF0000u) | (flags & 4u);         /* 172614 andi.w #4 */
    if (d0 & 4u) {                                  /* 17261A beq */
        d0 = (d0 & 0xFFFF0000u) | (flags & 8u);     /* 17261C andi.w #8 */
        if (d0 & 8u) {                              /* 172622 bne */
            wr16(m, a0, 0u);                        /* 172674 clr.w (a0) */
            goto out;
        }
    }

    if (rd16(m, a0) != 0) {                         /* 172624 tst.w (a0) */
        if ((int16_t)rd16(m, a0) <= (int16_t)0x14)  /* 172628 cmpi #$14 / ble */
            goto tick;
    }
    /* 17262E cmpi.w #$12c,(a0) ; bge */
    d3 = (d3 & 0xFFFF0000u) |
         ((int16_t)rd16(m, a0) >= (int16_t)0x12C ? 0x0000000Au : 0x00000001u);
    d4 = 0u;                                        /* 17263A moveq #0,d4 */
    while ((int32_t)d4 < (int32_t)d3) {             /* 172666 cmp.l d3,d4 / blt */
        /* 17263E */
        d0 = (d0 & 0xFFFF0000u) | (flags & 8u);
        if (d0 & 8u)                                /* 172644 bne */
            val = (uint16_t)(val - step);           /* 17264C sub.w 18(a7),d1 */
        else
            val = (uint16_t)(val + step);           /* 172646 add.w 18(a7),d1 */
        if ((int16_t)val > (int16_t)vmax)          /* 172650 cmp.w 16(a7) */
            val = vmax;                            /* 172656 move.w 16(a7),d1 */
        if ((int16_t)val < (int16_t)vmin)          /* 17265A cmp.w 14(a7) */
            val = vmin;                            /* 172660 move.w 14(a7),d1 */
        d4++;                                       /* 172664 addq.l #1,d4 */
    }

tick:
    if ((int16_t)rd16(m, a0) < (int16_t)0x12C)      /* 17266A cmpi #$12c / bge */
        wr16(m, a0, (uint16_t)(rd16(m, a0) + 1u));  /* 172670 addq.w #1,(a0) */

out:
    d1 = (d1 & 0xFFFF0000u) | val;
    d0 = (d0 & 0xFFFF0000u) | (d1 & 0xFFFFu);       /* 172676 move.w d1,d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[5] = rd32(m, sp - 12u);                    /* 172678 movem.l (a7)+ */
    r->d[4] = rd32(m, sp - 8u);
    r->d[3] = rd32(m, sp - 4u);
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 17267C rts */
    return 0;
}
