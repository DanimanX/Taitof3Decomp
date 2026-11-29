/* ROM 0x0BD620: convert a pair of screen coordinates in D0/D1 into a pointer
 * to an entry of the row table hanging off A5+0x990.
 *
 *   0BD620  move.w D2,-(A7)                ; save (D2 is scratch here)
 *   0BD622  D0.W = D0.W - [A5+0x99A]       ; 0x40899A: x origin
 *   0BD626  D0.W >>= 1 (asr)
 *   0BD628  cmp.w [A5+0x99E],D0.W ; bcc 0BD67C
 *   0BD62E  D2.W = D1.W - [A5+0x998]       ; 0x408998: y origin
 *   0BD634  D2.W >>= 2 (asr)
 *   0BD636  cmp.w [A5+0x99C],D2.W ; bcc 0BD67C
 *   0BD63C  A0 = [A5+0x990]                ; row-offset table
 *   0BD640  bra 0BD662
 *   0BD662  D0.W = [A0 + D0.W*2]           ; header word for this column
 *   0BD666  D0.W = -D0.W
 *   0BD668  A0 += sext.w [A0 - 2 + D0.W*2] ; seek to the row block
 *   0BD66C  subq.w #4,A0 ; 0BD66E addq.w #4,A0   (net no change)
 *   0BD670  cmp.w (A0),D1.W ; bgt 0BD66E   ; scan 4-byte entries, word key at +0
 *   0BD674  D0.W = [A0] ; A0 += 2          ; move.w (A0)+,D0
 *   0BD676  A0 += sext.w [A0]              ; word offset to the payload
 *   0BD678  restore D2 ; rts
 *   0BD67C  D0.W = 0x7FFF ; A0 = 0x0BD5AE ; restore D2 ; rts   (not found) */
#include "ea_auto.h"

int Ea_0BD620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;
    int32_t idx;

    sp -= 2u;                                          /* 0x0BD620 move.w D2,-(A7) */
    wr16(m, sp, (uint16_t)d2);

    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x099Au));
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((int16_t)(uint16_t)d0 >> 1); /* 0x0BD626 asr.w #1 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Eu))         /* 0x0BD628 cmp.w / bcc */
        goto l_notfound;

    d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x0998u));
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((int16_t)(uint16_t)d2 >> 2); /* 0x0BD634 asr.w #2 */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Cu))         /* 0x0BD636 cmp.w / bcc */
        goto l_notfound;

    a0 = rd32(m, a5 + 0x0990u);                        /* 0x0BD63C movea.l $990(A5),A0 */
    /* 0x0BD640 bra 0BD662 */
    idx = (int32_t)(int16_t)(uint16_t)d0;              /* (A0,D0.w*2) sign-extends the word */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + (uint32_t)(idx * 2)); /* 0x0BD662 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(0u - (uint16_t)d0);     /* 0x0BD666 neg.w */
    idx = (int32_t)(int16_t)(uint16_t)d0;
    /* 0x0BD668 adda.w -$2(A0,D0.w),A0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u + (uint32_t)(idx * 2));

    /* 0x0BD66C subq.w #4,A0 ; 0x0BD66E addq.w #4,A0 — net unchanged */
    for (;;) {                                         /* 0x0BD66E addq.w #4,A0 */
        a0 += 4u;
        if ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0)) /* 0x0BD670 cmp.w (A0),D1 / 0x0BD672 bgt */
            continue;
        break;
    }
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a0);    /* 0x0BD674 move.w (A0)+,D0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);      /* 0x0BD676 adda.w (A0),A0 */

l_ret:                                                 /* 0x0BD678 move.w (A7)+,D2 ; rts */
    d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, sp);
    sp += 2u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;

l_notfound:                                            /* 0x0BD67C */
    d0 = (d0 & 0xFFFF0000u) | 0x7FFFu;
    a0 = 0x000BD5AEu;
    goto l_ret;
}
