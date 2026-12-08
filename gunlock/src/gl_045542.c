/* ROM 0x045542: tick of the A4+0x260 sub-block (the second turret, same shape as
 * the 0x240 one but mirrored: +0x2800 on x). The long at target+0xC is compared
 * with -125952 and the block is released when it is smaller. Otherwise the
 * $278/$27C velocity is applied to the $26C/$270 position, the frame list at ROM
 * 0x455CC (byte, index = word A4+0x262, 0xFF = done) advances the animation and
 * the sprite is projected through 0x29BD8.
 *
 * "([$264,a4])" is the long pointer P at A4+0x264, "([$264,a4],$c)" is P+0xC
 * (68020 full-format memory-indirect EA with the index suppressed).
 */
#include "gl_auto.h"

int Gl_045542(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t p;
    uint32_t d5;
    int32_t s0, s1;
    uint8_t b;

    /* 0x045542 cmpi.l #$fffe1400,([$264,a4],$c) ; 0x04554E blt.w $455de */
    p = rd32(m, a4 + 0x264u);
    if ((int32_t)rd32(m, p + 0x0Cu) < (int32_t)0xFFFE1400u) {
        wr16(m, p, 0u);                            /* 0x0455DE clr.w ([$264,a4]) */
        wr16(m, a4 + 0x260u, 0u);                  /* 0x0455E4 clr.w $260(a4) */
        r->a[7] += 4u;                             /* 0x0455E8 rts */
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x278u);                /* 0x045552 move.l $278(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x27Cu);                /* 0x045556 move.l $27c(a4),d1 */
    s0 = (int32_t)r->d[0] >> 5;                    /* 0x04555A asr.l #5,d0 */
    s1 = (int32_t)r->d[1] >> 5;                    /* 0x04555C asr.l #5,d1 */
    r->d[0] = (uint32_t)s0;
    r->d[1] = (uint32_t)s1;
    if ((uint32_t)s0 > 1u || (uint32_t)s1 > 1u) {  /* 0x04555E..0x04556C */
        wr32(m, a4 + 0x278u, rd32(m, a4 + 0x278u) - (uint32_t)s0); /* 0x045578 */
        r->d[0] = rd32(m, a4 + 0x278u);            /* 0x04557C move.l $278(a4),d0 */
        wr32(m, a4 + 0x26Cu, rd32(m, a4 + 0x26Cu) + r->d[0]);     /* 0x045580 */
        wr32(m, a4 + 0x27Cu, rd32(m, a4 + 0x27Cu) - (uint32_t)s1); /* 0x045584 */
        r->d[1] = rd32(m, a4 + 0x27Cu);            /* 0x045588 move.l $27c(a4),d1 */
        r->d[1] += rd32(m, a5 - 0x294Cu);          /* 0x04558C add.l -$294c(a5),d1 */
        wr32(m, a4 + 0x270u, rd32(m, a4 + 0x270u) + r->d[1]);     /* 0x045590 */
    } else {
        r->d[0] = rd32(m, a5 - 0x294Cu);           /* 0x04556E move.l -$294c(a5),d0 */
        wr32(m, a4 + 0x270u, rd32(m, a4 + 0x270u) + r->d[0]);     /* 0x045572 */
    }

    d5 = rd16(m, a4 + 0x262u);                     /* 0x045594 move.w $262(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    b = rd8(m, 0x0455CCu + (uint32_t)(int32_t)(int16_t)d5); /* 0x045598 move.b tbl(PC,D5.w),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | b;
    if ((b & 0x80u) != 0u) {                       /* 0x04559E bmi.b $455ca */
        r->a[7] += 4u;                             /* 0x0455CA rts */
        return 0;
    }
    wr16(m, a4 + 0x262u, (uint16_t)(d5 + 1u));     /* 0x0455A0 addq.w #1,$262(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x0455A4 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0x2800u;                            /* 0x0455AA addi.l #$2800,d0 */
    r->d[1] -= 0x3800u;                            /* 0x0455B0 subi.l #$3800,d1 */
    r->d[2] += 0x100u;                             /* 0x0455B6 addi.l #$100,d2 */
    r->d[3] = 0x0Au;                               /* 0x0455BC moveq #$a,d3 */
    r->a[0] = 0x000C5200u;                         /* 0x0455BE lea.l $c5200.l,a0 */
    return Gl_029BD8(m, r);                        /* 0x0455C4 jmp $29bd8.l */
}
