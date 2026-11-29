/* ROM 0x0BD7E6: nearest-record scan over the map list at [A5+0x990].
 *
 * Clamps three word args against the map origin/limits at A5+0x998..0x99E,
 * indexes the word table at [A5+0x990] with the two clamped args, then walks
 * the linked 4-byte-stride records keeping the lowest value seen (starting at
 * 0x7FFF) and the pointer of that record, and stores the pair back over the
 * caller's arg slots. Out-of-range index takes the 0x7FFF / 0x0BD5AE path.
 *
 *   0BD7E6  movem.l d0-d3/a0-a2,-(a7)
 *   0BD7EA  d0 = (word)(arg0 - A5+0x998) >> 2 (asr) ; bcc A5+0x99C -> fail
 *   0BD7FC  d2 = clamp(arg2): <0 -> 0, else >>1, cap A5+0x99E - 1
 *   0BD818  d1 = clamp(arg1): same
 *   0BD834  a1 = [A5+0x990] ; d1 = a1[d1*2], d2 = a1[d2*2] ; d2 -= d1
 *   0BD842  d0 = 0x7FFF ; d3 = arg0 ; a0 = 0x0BD5AE ; d1 = -2*d1-2
 *   0BD856  loop (dbra d2, d2+1 times): scan forward by 4 from
 *           a1 + (word)[a1+d1.w] until arg0 <= record value; if that value is
 *           below d0 keep it and set a0 = record+2 + (word)[record+2]
 *   0BD874  arg0 slot = d0, arg1/arg2 slot = a0
 *   0BD87C  movem.l (a7)+ ; rts
 *   0BD882  fail: arg0 = 0x7FFF, arg1/arg2 = 0x0BD5AE ; rts
 *
 * d0-d3/a0-a2 are restored by the epilogue, so only the two arg slots and the
 * 28-byte register save area change in memory. */
#include "ea_auto.h"

int Ea_0BD7E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t w0, w1, w2;
    int32_t s;

    /* 0x0BD7E6 movem.l d0-d3/a0-a2,-(a7) */
    r->a[7] = sp - 28u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, a0);
    wr32(m, r->a[7] + 20u, a1);
    wr32(m, r->a[7] + 24u, a2);

    /* 0x0BD7EA move.w 0x20(a7),d0 ; sub.w 0x998(a5),d0 ; asr.w #2,d0
     * 0x0BD7F4 cmp.w 0x99C(a5),d0 ; bcc.w 0x0BD882 */
    w0 = (uint16_t)(rd16(m, r->a[7] + 0x20u) - rd16(m, a5 + 0x998u));
    w0 = (uint16_t)((int32_t)(int16_t)w0 >> 2);
    d0 = (d0 & 0xFFFF0000u) | w0;
    if ((uint16_t)d0 >= rd16(m, a5 + 0x99Cu)) {
        /* 0x0BD882 move.w #0x7FFF,0x20(a7) ; move.l #0x0BD5AE,0x22(a7) */
        wr16(m, r->a[7] + 0x20u, 0x7FFFu);
        wr32(m, r->a[7] + 0x22u, 0x0BD5AEu);
        goto restore;
    }

    /* 0x0BD7FC move.w 0x24(a7),d2 ; sub.w 0x99A(a5),d2 ; bpl 0x0BD80A */
    w2 = (uint16_t)(rd16(m, r->a[7] + 0x24u) - rd16(m, a5 + 0x99Au));
    if ((int16_t)w2 < 0) {
        d2 = 0u;                                   /* 0x0BD806 moveq #0,d2 */
    } else {
        /* 0x0BD80A asr.w #1,d2 ; cmp.w 0x99E(a5),d2 ; bcs 0x0BD818
         * 0x0BD812 move.w 0x99E(a5),d2 ; subq.w #1,d2 */
        w2 = (uint16_t)((int32_t)(int16_t)w2 >> 1);
        if ((uint16_t)w2 >= rd16(m, a5 + 0x99Eu))
            w2 = (uint16_t)(rd16(m, a5 + 0x99Eu) - 1u);
        d2 = (d2 & 0xFFFF0000u) | w2;
    }

    /* 0x0BD818 move.w 0x22(a7),d1 ; sub.w 0x99A(a5),d1 ; bpl 0x0BD826 */
    w1 = (uint16_t)(rd16(m, r->a[7] + 0x22u) - rd16(m, a5 + 0x99Au));
    if ((int16_t)w1 < 0) {
        d1 = 0u;                                   /* 0x0BD822 moveq #0,d1 */
    } else {
        /* 0x0BD826 asr.w #1,d1 ; cmp.w 0x99E(a5),d1 ; bcs 0x0BD834
         * 0x0BD82E move.w 0x99E(a5),d1 ; subq.w #1,d1 */
        w1 = (uint16_t)((int32_t)(int16_t)w1 >> 1);
        if ((uint16_t)w1 >= rd16(m, a5 + 0x99Eu))
            w1 = (uint16_t)(rd16(m, a5 + 0x99Eu) - 1u);
        d1 = (d1 & 0xFFFF0000u) | w1;
    }

    /* 0x0BD834 movea.l 0x990(a5),a1
     * 0x0BD838 move.w (a1,d1.w*2),d1 ; 0x0BD83C move.w (a1,d2.w*2),d2
     * 0x0BD840 sub.w d1,d2 */
    a1 = rd32(m, a5 + 0x990u);
    s = (int32_t)(int16_t)(uint16_t)d1;
    w1 = rd16(m, a1 + (uint32_t)(s * 2));
    s = (int32_t)(int16_t)(uint16_t)d2;
    w2 = rd16(m, a1 + (uint32_t)(s * 2));
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(w2 - w1);
    d1 = (d1 & 0xFFFF0000u) | w1;

    /* 0x0BD842 move.w #0x7FFF,d0 ; 0x0BD846 move.w 0x20(a7),d3
     * 0x0BD84A movea.l #0x0BD5AE,a0
     * 0x0BD850 neg.w d1 ; subq.w #1,d1 ; 0x0BD854 add.w d1,d1 */
    d0 = (d0 & 0xFFFF0000u) | 0x7FFFu;
    d3 = (d3 & 0xFFFF0000u) | rd16(m, r->a[7] + 0x20u);
    a0 = 0x0BD5AEu;
    w1 = (uint16_t)(-(int32_t)(int16_t)w1);
    w1 = (uint16_t)(w1 - 1u);
    w1 = (uint16_t)(w1 + w1);
    d1 = (d1 & 0xFFFF0000u) | w1;

    for (;;) {
        /* 0x0BD856 movea.l a1,a2 ; 0x0BD858 adda.w (a1,d1.w),a2
         * 0x0BD85C subq.w #4,a2 */
        a2 = a1;
        s = (int32_t)(int16_t)(uint16_t)d1;
        a2 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + (uint32_t)s);
        a2 -= 4u;
        /* 0x0BD85E addq.w #4,a2 ; 0x0BD860 cmp.w (a2),d3 ; bgt 0x0BD85E */
        do {
            a2 += 4u;
            w0 = rd16(m, a2);
        } while ((int16_t)(uint16_t)d3 > (int16_t)w0);
        /* 0x0BD864 cmp.w (a2),d0 ; ble 0x0BD86E
         * 0x0BD868 move.w (a2)+,d0 ; 0x0BD86A lea (a2),a0
         * 0x0BD86C adda.w (a2),a0 */
        if ((int16_t)(uint16_t)d0 > (int16_t)w0) {
            d0 = (d0 & 0xFFFF0000u) | w0;
            a2 += 2u;
            a0 = a2;
            a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a2);
        }
        /* 0x0BD86E subq.w #2,d1 ; 0x0BD870 dbra d2,0x0BD856 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 2u);
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }

    /* 0x0BD874 move.w d0,0x20(a7) ; 0x0BD878 move.l a0,0x22(a7) */
    wr16(m, r->a[7] + 0x20u, (uint16_t)d0);
    wr32(m, r->a[7] + 0x22u, a0);

restore:
    /* 0x0BD87C/0x0BD890 movem.l (a7)+,d0-d3/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                    /* the rts pops the return address */
    return 0;
}
