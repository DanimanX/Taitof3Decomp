/* ROM 0x0280EA: task that reserves a DMA slot, uploads a sprite/tile strip from 0x029142, waits, clears the region, and exits via 0x000CFE. */
#include "kk_auto.h"

int Kk_0280EA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0280EAu: break;
    case 0x0280FCu: goto L_0280FC;
    case 0x02811Au: goto L_02811A;
    default: return -1;
    }

    r->d[0] = 0x1F00001Fu;                                           /* 0x0280EA move.l #$1f00001f,d0 */
    push_long(m, r, 0x000280F4u);                                    /* 0x0280F0 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                        /* 0x0280F4 move.w #$1,-(a7) */
    push_long(m, r, 0x000280FCu);                                    /* 0x0280F8 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0280FC:
    r->a[7] += 2u;                                                   /* 0x0280FC addq.l #$2,a7 */
    r->d[0] = 0x1F00001Fu;                                           /* 0x0280FE move.l #$1f00001f,d0 */
    r->d[1] = 0x0C150020u;                                           /* 0x028104 move.l #$c150020,d1 */
    r->a[0] = 0x00029142u;                                           /* 0x02810A lea $29142(pc),a0 */
    push_long(m, r, 0x00028112u);                                    /* 0x02810E jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) return -1;
    push_word(m, r, 0x001Au);                                        /* 0x028112 move.w #$1a,-(a7) */
    push_long(m, r, 0x0002811Au);                                    /* 0x028116 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02811A:
    r->a[7] += 2u;                                                   /* 0x02811A addq.l #$2,a7 */
    r->d[0] = 0x9F00001Fu;                                           /* 0x02811C move.l #$9f00001f,d0 */
    r->d[1] = 0x10100030u;                                           /* 0x028122 move.l #$10100030,d1 */
    push_long(m, r, 0x0002812Cu);                                    /* 0x028128 jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) return -1;
    push_long(m, r, 0x00028130u);                                    /* 0x02812C jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
