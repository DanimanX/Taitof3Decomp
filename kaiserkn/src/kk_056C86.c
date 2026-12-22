/* ROM 0x056C86: convert unsigned word D0.w into 3 base-10 digit bytes packed in D0[23:0] (hundreds, tens, units). */
#include "kk_auto.h"

int Kk_056C86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint32_t d1 = (uint32_t)(uint16_t)r->d[0];                     /* 0x056C8A..0x056C8C moveq #$0, d1 ; move.w d0, d1 */
    uint32_t d0 = 0u;                                              /* 0x056C8E moveq #$0, d0 */

    r->a[7] -= 12u;                                                /* 0x056C86 movem.l d1-d3, -(a7) */
    sp = r->a[7];
    wr32(m, sp + 0u, r->d[1]);
    wr32(m, sp + 4u, r->d[2]);
    wr32(m, sp + 8u, r->d[3]);

    for (;;) {
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 0x0064u); /* 0x056C90 subi.w #$64, d1 */
        if ((int16_t)(uint16_t)d1 < 0) {                           /* 0x056C94..0x056C96 tst.w d1 ; bmi.w $56ca4 */
            break;
        }
        d1 += 0x00010000u;                                         /* 0x056C9A addi.l #$10000, d1 ; 0x056CA0 bra.w $56c90 */
    }
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x0064u);  /* 0x056CA4 addi.w #$64, d1 */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x056CA8 swap d1 */
    d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);                        /* 0x056CAA move.b d1, d0 */
    d1 &= 0xFFFF0000u;                                             /* 0x056CAC clr.w d1 */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x056CAE swap d1 */
    d0 = (d0 << 8) | (d0 >> 24);                                   /* 0x056CB0 rol.l #$8, d0 */

    for (;;) {
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 0x000Au); /* 0x056CB2 subi.w #$a, d1 */
        if ((int16_t)(uint16_t)d1 < 0) {                           /* 0x056CB6..0x056CB8 tst.w d1 ; bmi.w $56cc6 */
            break;
        }
        d1 += 0x00010000u;                                         /* 0x056CBC addi.l #$10000, d1 ; 0x056CC2 bra.w $56cb2 */
    }
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x000Au);  /* 0x056CC6 addi.w #$a, d1 */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x056CCA swap d1 */
    d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);                        /* 0x056CCC move.b d1, d0 */
    d1 &= 0xFFFF0000u;                                             /* 0x056CCE clr.w d1 */
    d1 = (d1 << 16) | (d1 >> 16);                                  /* 0x056CD0 swap d1 */
    d0 = (d0 << 8) | (d0 >> 24);                                   /* 0x056CD2 rol.l #$8, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);                        /* 0x056CD4 move.b d1, d0 */

    r->d[0] = d0;
    r->d[1] = rd32(m, sp + 0u);                                    /* 0x056CD6 movem.l (a7)+, d1-d3 */
    r->d[2] = rd32(m, sp + 4u);
    r->d[3] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u + 4u;                                       /* 0x056CDA rts */
    return 0;
}
