/* ROM 0x0453E0: tick of the A4+0x240 sub-block (a turret that eases toward the
 * target wrapped at the weapon velocity A5-0x294C). Reads the target object
 * pointer from A4+0x244; a long at target+0xC is compared with -125952: if it
 * is smaller the sub-block is released (target word cleared, block disabled).
 * Otherwise the $258/$25C velocity is applied to the $24C/$250 position, the
 * frame list at ROM 0x4546A (byte, index = word A4+0x242, 0xFF = done) advances
 * the animation and the sprite is projected through 0x29BD8.
 *
 * The 0x0161/0x0162 extension words are 68020 full-format memory-indirect EAs
 * with the index suppressed: "([$244,a4])" is the long pointer P in RAM,
 * "([$244,a4],$42)" is P+0x42 and the cmpi's "([$244,a4],$c)" is P+0xC.
 */
#include "gl_auto.h"

int Gl_0453E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t p;
    uint32_t d5;
    int32_t s0, s1;
    uint8_t b;

    /* 0x0453E0 cmpi.l #$fffe1400,([$244,a4],$c) ; 0x0453EC blt.w $4547c */
    p = rd32(m, a4 + 0x244u);
    if ((int32_t)rd32(m, p + 0x0Cu) < (int32_t)0xFFFE1400u) {
        wr16(m, p, 0u);                            /* 0x04547C clr.w ([$244,a4]) */
        wr16(m, a4 + 0x240u, 0u);                  /* 0x045482 clr.w $240(a4) */
        r->a[7] += 4u;                             /* 0x045486 rts */
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x258u);                /* 0x0453F0 move.l $258(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x25Cu);                /* 0x0453F4 move.l $25c(a4),d1 */
    s0 = (int32_t)r->d[0] >> 5;                    /* 0x0453F8 asr.l #5,d0 */
    s1 = (int32_t)r->d[1] >> 5;                    /* 0x0453FA asr.l #5,d1 */
    r->d[0] = (uint32_t)s0;
    r->d[1] = (uint32_t)s1;
    if (s0 >= -1 && (uint32_t)s1 <= 1u) {          /* 0x0453FC..0x04540A */
        r->d[0] = rd32(m, a5 - 0x294Cu);           /* 0x04540C move.l -$294c(a5),d0 */
        wr32(m, a4 + 0x250u, rd32(m, a4 + 0x250u) + r->d[0]); /* 0x045410 */
    } else {
        wr32(m, a4 + 0x258u, rd32(m, a4 + 0x258u) - (uint32_t)s0); /* 0x045416 */
        r->d[0] = rd32(m, a4 + 0x258u);            /* 0x04541A move.l $258(a4),d0 */
        wr32(m, a4 + 0x24Cu, rd32(m, a4 + 0x24Cu) + r->d[0]);     /* 0x04541E */
        wr32(m, a4 + 0x25Cu, rd32(m, a4 + 0x25Cu) - (uint32_t)s1); /* 0x045422 */
        r->d[1] = rd32(m, a4 + 0x25Cu);            /* 0x045426 move.l $25c(a4),d1 */
        r->d[1] += rd32(m, a5 - 0x294Cu);          /* 0x04542A add.l -$294c(a5),d1 */
        wr32(m, a4 + 0x250u, rd32(m, a4 + 0x250u) + r->d[1]);     /* 0x04542E */
    }

    d5 = rd16(m, a4 + 0x242u);                     /* 0x045432 move.w $242(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    b = rd8(m, 0x04546Au + (uint32_t)(int32_t)(int16_t)d5); /* 0x045436 move.b tbl(PC,D5.w),d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | b;
    if ((b & 0x80u) != 0u) {                       /* 0x04543C bmi.b $45468 */
        r->a[7] += 4u;                             /* 0x045468 rts */
        return 0;
    }
    wr16(m, a4 + 0x242u, (uint16_t)(d5 + 1u));     /* 0x04543E addq.w #1,$242(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x045442 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] -= 0x2800u;                            /* 0x045448 subi.l #$2800,d0 */
    r->d[1] -= 0x3800u;                            /* 0x04544E subi.l #$3800,d1 */
    r->d[2] += 0x100u;                             /* 0x045454 addi.l #$100,d2 */
    r->d[3] = 0x0Au;                               /* 0x04545A moveq #$a,d3 */
    r->a[0] = 0x000C50E0u;                         /* 0x04545C lea.l $c50e0.l,a0 */
    return Gl_029BD8(m, r);                        /* 0x045462 jmp $29bd8.l */
}
