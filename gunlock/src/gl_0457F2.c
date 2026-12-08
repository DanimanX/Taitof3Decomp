/* ROM 0x0457F2: sub-state of 0x04578A; integrates the A4+0x2B8/0x2BC velocity
 * into A4+0x2AC/0x2B0, advances the A4+0x2A2 sprite-script counter and, if the
 * script byte is not negative, draws the 0xC4F60 script with 0x029BD8. */
#include "gl_auto.h"

int Gl_0457F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t obj = rd32(m, a4 + 0x02A4u);
    uint32_t d0, d1;

    if ((int32_t)rd32(m, obj + 0x0Cu) < (int32_t)0xFFFE5300u) {
        /* 0x0457FE blt.w $4588e: the object was released (no capture reaches it yet). */
        wr16(m, rd32(m, a4 + 0x02A4u), 0u);                           /* 0x04588E clr.w ([$2a4,a4]) */
        wr16(m, a4 + 0x02A0u, 0u);                                    /* 0x045894 clr.w $2a0(a4) */
        r->a[7] += 4u;                                                /* 0x045898 rts */
        return 0;
    }

    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x02B8u) >> 5);             /* 0x045802/0x04580A asr.l #$5 */
    d1 = (uint32_t)((int32_t)rd32(m, a4 + 0x02BCu) >> 5);
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 > 1u || d1 > 1u) {                                         /* 0x04580E/0x045816 bhi $45828 */
        wr32(m, a4 + 0x02B8u, rd32(m, a4 + 0x02B8u) - d0);            /* 0x045828 sub.l d0,$2b8(a4) */
        d0 = rd32(m, a4 + 0x02B8u);
        r->d[0] = d0;
        wr32(m, a4 + 0x02ACu, rd32(m, a4 + 0x02ACu) + d0);            /* 0x045830 add.l d0,$2ac(a4) */
        wr32(m, a4 + 0x02BCu, rd32(m, a4 + 0x02BCu) - d1);            /* 0x045834 sub.l d1,$2bc(a4) */
        d1 = rd32(m, a4 + 0x02BCu);
        r->d[1] = d1;
        d1 += rd32(m, r->a[5] - 0x294Cu);                             /* 0x04583C add.l -$294c(a5),d1 */
        r->d[1] = d1;
        wr32(m, a4 + 0x02B0u, rd32(m, a4 + 0x02B0u) + d1);            /* 0x045840 add.l d1,$2b0(a4) */
    } else {
        d0 = rd32(m, r->a[5] - 0x294Cu);                              /* 0x04581E move.l -$294c(a5),d0 */
        r->d[0] = d0;
        wr32(m, a4 + 0x02B0u, rd32(m, a4 + 0x02B0u) + d0);            /* 0x045822 add.l d0,$2b0(a4) */
    }

    /* 0x045844 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x02A2u);        /* 0x045844 move.w $2a2(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              rd8(m, 0x0004587Cu + r->d[5]);                         /* 0x045848 move.b $32(pc,d5.l),d5 (table 0x04587C) */
    if ((r->d[5] & 0x80u) != 0u) {                                    /* 0x04584E bmi.b $4587a */
        r->a[7] += 4u;                                                /* 0x04587A rts */
        return 0;
    }

    wr16(m, a4 + 0x02A2u, (uint16_t)(rd16(m, a4 + 0x02A2u) + 1u));     /* 0x045850 addq.w #$1,$2a2(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                    /* 0x045854 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0x00003400u;                                           /* 0x04585A addi.l #$3400,d0 */
    r->d[1] += 0x00001C00u;                                           /* 0x045860 addi.l #$1c00,d1 */
    r->d[2] += 0x00000900u;                                           /* 0x045866 addi.l #$900,d2 */
    r->d[3] = 0x0000000Au;                                            /* 0x04586C moveq #$a,d3 */
    r->a[0] = 0x000C4F60u;                                            /* 0x04586E lea.l $c4f60.l,a0 */
    return Gl_029BD8(m, r);                                           /* 0x045874 jmp $29bd8.l (tail, pops our PC) */
}
