/* ROM 0x028130: task that reserves a DMA slot, waits, uploads a sprite/tile strip from 0x029142, waits, clears the region, and exits via 0x000CFE. */
#include "kk_auto.h"

int Kk_028130(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x028130u: break;
    case 0x028142u: goto L_028142;
    case 0x028160u: goto L_028160;
    default: return -1;
    }

    r->d[0] = 0x1F00001Fu;                                           /* 0x028130 move.l #$1f00001f,d0 */
    push_long(m, r, 0x0002813Au);                                    /* 0x028136 jsr $2812.w */
    if (Kk_002812(m, r) < 0) return -1;
    push_word(m, r, 0x0005u);                                        /* 0x02813A move.w #$5,-(a7) */
    push_long(m, r, 0x00028142u);                                    /* 0x02813E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_028142:
    r->a[7] += 2u;                                                   /* 0x028142 addq.l #$2,a7 */
    r->d[0] = 0x1F20001Fu;                                           /* 0x028144 move.l #$1f20001f,d0 */
    r->d[1] = 0x0A150020u;                                           /* 0x02814A move.l #$a150020,d1 */
    r->a[0] = 0x00029142u;                                           /* 0x028150 lea $29142(pc),a0 */
    push_long(m, r, 0x00028158u);                                    /* 0x028154 jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) return -1;
    push_word(m, r, 0x0016u);                                        /* 0x028158 move.w #$16,-(a7) */
    push_long(m, r, 0x00028160u);                                    /* 0x02815C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_028160:
    r->a[7] += 2u;                                                   /* 0x028160 addq.l #$2,a7 */
    r->d[0] = 0x9F20001Fu;                                           /* 0x028162 move.l #$9f20001f,d0 */
    r->d[1] = 0x10100030u;                                           /* 0x028168 move.l #$10100030,d1 */
    push_long(m, r, 0x00028172u);                                    /* 0x02816E jsr $28aa.w */
    if (Kk_0028AA(m, r) < 0) return -1;
    push_long(m, r, 0x00028176u);                                    /* 0x028172 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
