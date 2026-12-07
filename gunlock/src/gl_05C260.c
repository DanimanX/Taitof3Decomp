/* ROM 0x05C260: stash D0/D1/(D2+0x100) into the object at A1+8, then walk 36
 * 8-byte slots starting at A1+0x60 for the first zero (free) one and stamp it
 * with FF FF plus the HIGH words of D2, D0, D1; if none is free A1 ends past
 * the last slot and D5 = -1.
 *
 *   05C260  addi.l #$100,d2
 *   05C266  movem.l d0-d2,$8(a1)          ; D0->8, D1->0xC, D2->0x10
 *   05C26C  lea.l $60(a1),a1
 *   05C270  moveq #$23,d5
 *   05C272  tst.b (a1) / beq $5c280 / lea $8(a1),a1 / dbra d5,$5c272 / rts
 *   05C280  move.b #$ff,(a1)+ ; move.b #$ff,(a1)+
 *           asr.l #$8,d2 ; move.w d2,(a1)+
 *           asr.l #$8,d0 ; move.w d0,(a1)+
 *           asr.l #$8,d1 ; move.w d1,(a1)+ ; rts
 *
 * Capture check: A1 0x414208 -> 0x414270 and 0x418588 -> 0x4185F0 (both +0x68,
 * i.e. the first slot at +0x60 was free), D2 0x00020000 -> 0x00000201,
 * D1 0xFFFE0800 -> 0xFFFFFE08, D0 0x00003000 -> 0x00000030, D5 -> 0x23. */
#include "gl_auto.h"

int Gl_05C260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d5;

    d2 += 0x100u;                                   /* 0x05C260 addi.l #$100,d2 */
    r->d[2] = d2;

    wr32(m, a1 + 0x08u, d0);                        /* 0x05C266 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, d1);
    wr32(m, a1 + 0x10u, d2);

    a1 += 0x60u;                                    /* 0x05C26C lea.l $60(a1),a1 */

    d5 = 0x23u;                                     /* 0x05C270 moveq #$23,d5 */
    for (;;) {
        if (rd8(m, a1) == 0u) {                     /* 0x05C272 tst.b (a1) */
            wr8(m, a1 + 0u, 0xFFu);                 /* 0x05C280 move.b #$ff,(a1)+ */
            wr8(m, a1 + 1u, 0xFFu);                 /* 0x05C284 move.b #$ff,(a1)+ */
            d2 = (uint32_t)((int32_t)d2 >> 8);      /* 0x05C288 asr.l #$8,d2 */
            wr16(m, a1 + 2u, (uint16_t)d2);         /* 0x05C28A move.w d2,(a1)+ */
            d0 = (uint32_t)((int32_t)d0 >> 8);      /* 0x05C28C asr.l #$8,d0 */
            wr16(m, a1 + 4u, (uint16_t)d0);         /* 0x05C28E move.w d0,(a1)+ */
            d1 = (uint32_t)((int32_t)d1 >> 8);      /* 0x05C290 asr.l #$8,d1 */
            wr16(m, a1 + 6u, (uint16_t)d1);         /* 0x05C292 move.w d1,(a1)+ */
            a1 += 8u;                               /* the three (a1)+ together */
            break;                                  /* 0x05C294 rts */
        }
        a1 += 8u;                                   /* 0x05C276 lea.l $8(a1),a1 */
        d5 -= 1u;                                   /* 0x05C27A dbra d5,$5c272 */
        if (d5 == 0xFFFFFFFFu) break;               /* 0x05C27E rts (no free slot) */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[5] = d5;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                              /* rts pops the caller's PC */
    return 0;
}
