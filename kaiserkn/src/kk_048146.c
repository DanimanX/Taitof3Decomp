/* ROM 0x048146: look up 4 tile words for char in D0.w from 0x10671E via 0x048092 table and write longs to -(A0) and -0x80(A0). */
#include "kk_auto.h"

int Kk_048146(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->a[1];                                         /* 0x048146 move.l a1,d1 */
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] - 0x0020u);        /* 0x048148 subi.w #$20,d0 */
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d0;

    d0w &= 0x003Fu;                                                /* 0x04814C andi.w #$3f,d0 */
    d0w = rd16(m, 0x00048092u + (uint32_t)d0w * 2u);               /* 0x048150 move.w ($ff40,pc,d0.w*2),d0 */
    a1 = 0x0010671Eu + (uint32_t)(int32_t)(int16_t)d0w;            /* 0x048156..0x04815C lea.l $10671e.l,a1 ; adda.w d0,a1 */

    d0 = set_word(r->d[0], rd16(m, a1));                           /* 0x04815E move.w (a1),d0 */
    a0 -= 4u;                                                      /* 0x048160 move.l d0,-(a0) */
    wr32(m, a0, d0);

    d0 = set_word(d0, rd16(m, a1 + 0x28u));                        /* 0x048162 move.w $28(a1),d0 */
    wr32(m, a0 - 0x80u, d0);                                       /* 0x048166 move.l d0,-$80(a0) */

    d0 = set_word(d0, rd16(m, a1 + 2u));                           /* 0x04816A move.w $2(a1),d0 */
    a0 -= 4u;                                                      /* 0x04816E move.l d0,-(a0) */
    wr32(m, a0, d0);

    d0 = set_word(d0, rd16(m, a1 + 0x2Au));                        /* 0x048170 move.w $2a(a1),d0 */
    wr32(m, a0 - 0x80u, d0);                                       /* 0x048174 move.l d0,-$80(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = d1;                                                  /* 0x048178 movea.l d1,a1 */
    r->a[7] += 4u;                                                 /* 0x04817A rts */
    return 0;
}
