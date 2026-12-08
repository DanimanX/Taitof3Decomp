/* ROM 0x04569A: sub-state of the first shadow handler; integrates the
 * A4+0x298/0x29C velocity into A4+0x28C/0x290, advances the A4+0x282
 * sprite-script counter and, if the script byte is not negative, draws the
 * 0xC5080 script with 0x029BD8. */
#include "gl_auto.h"

int Gl_04569A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t obj = rd32(m, a4 + 0x0284u);
    uint32_t d0, d1;

    if ((int32_t)rd32(m, obj + 0x0Cu) < (int32_t)0xFFFE5300u) {
        /* 0x0456A6 blt.w $45736: the object was released (no capture reaches it yet). */
        wr16(m, rd32(m, a4 + 0x0284u), 0u);                           /* 0x045736 clr.w ([$284,a4]) */
        wr16(m, a4 + 0x0280u, 0u);                                    /* 0x04573C clr.w $280(a4) */
        r->a[7] += 4u;                                                /* 0x045740 rts */
        return 0;
    }

    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x0298u) >> 5);             /* 0x0456AA/0x0456B2 asr.l #$5 */
    d1 = (uint32_t)((int32_t)rd32(m, a4 + 0x029Cu) >> 5);
    r->d[0] = d0;
    r->d[1] = d1;
    if ((int32_t)d0 < -1 || d1 > 1u) {                                /* 0x0456B6 blt.b/0x0456BE bhi.b $456d0 */
        wr32(m, a4 + 0x0298u, rd32(m, a4 + 0x0298u) - d0);            /* 0x0456D0 sub.l d0,$298(a4) */
        d0 = rd32(m, a4 + 0x0298u);
        r->d[0] = d0;
        wr32(m, a4 + 0x028Cu, rd32(m, a4 + 0x028Cu) + d0);            /* 0x0456D8 add.l d0,$28c(a4) */
        wr32(m, a4 + 0x029Cu, rd32(m, a4 + 0x029Cu) - d1);            /* 0x0456DC sub.l d1,$29c(a4) */
        d1 = rd32(m, a4 + 0x029Cu);
        r->d[1] = d1;
        d1 += rd32(m, r->a[5] - 0x294Cu);                             /* 0x0456E4 add.l -$294c(a5),d1 */
        r->d[1] = d1;
        wr32(m, a4 + 0x0290u, rd32(m, a4 + 0x0290u) + d1);            /* 0x0456E8 add.l d1,$290(a4) */
    } else {
        d0 = rd32(m, r->a[5] - 0x294Cu);                              /* 0x0456C6 move.l -$294c(a5),d0 */
        r->d[0] = d0;
        wr32(m, a4 + 0x0290u, rd32(m, a4 + 0x0290u) + d0);            /* 0x0456CA add.l d0,$290(a4) */
    }

    /* 0x0456EC */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x0282u);        /* 0x0456EC move.w $282(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              rd8(m, 0x00045724u + r->d[5]);                         /* 0x0456F0 move.b $32(pc,d5.l),d5 (table 0x045724) */
    if ((r->d[5] & 0x80u) != 0u) {                                    /* 0x0456F6 bmi.b $45722 */
        r->a[7] += 4u;                                                /* 0x045722 rts */
        return 0;
    }

    wr16(m, a4 + 0x0282u, (uint16_t)(rd16(m, a4 + 0x0282u) + 1u));     /* 0x0456F8 addq.w #$1,$282(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                    /* 0x0456FC movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] -= 0x00003400u;                                           /* 0x045702 subi.l #$3400,d0 */
    r->d[1] += 0x00001C00u;                                           /* 0x045708 addi.l #$1c00,d1 */
    r->d[2] += 0x00000900u;                                           /* 0x04570E addi.l #$900,d2 */
    r->d[3] = 0x0000000Au;                                            /* 0x045714 moveq #$a,d3 */
    r->a[0] = 0x000C5080u;                                            /* 0x045716 lea.l $c5080.l,a0 */
    return Gl_029BD8(m, r);                                           /* 0x04571C jmp $29bd8.l (tail, pops our PC) */
}
