/* ROM 0x06E56A: initialize high-score name-entry state at A5+0x6A6C..0x6AAA, look up player score rank via Kk_06E824 and Kk_06F21A, and either exit (no rank) or enter the name-entry task loop. */
#include "kk_auto.h"

int Kk_06E56A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0, a1;

    push_long(m, r, r->a[4]);                                      /* 0x06E56A movem.l d0-d7/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    wr8(m, a5 + 0x6A6Cu, 0u);                                      /* 0x06E56E move.b #$0, $6a6c(a5) */
    wr8(m, a5 + 0x6A6Eu, 0u);                                      /* 0x06E574 move.b #$0, $6a6e(a5) */
    wr16(m, a5 + 0x6A7Eu, 0u);                                     /* 0x06E57A move.w #$0, $6a7e(a5) */
    wr16(m, a5 + 0x6A80u, 0u);                                     /* 0x06E580 move.w #$0, $6a80(a5) */
    wr8(m, a5 + 0x6AA8u, 0u);                                      /* 0x06E586 move.b #$0, $6aa8(a5) */
    wr8(m, a5 + 0x6AA9u, 0u);                                      /* 0x06E58C move.b #$0, $6aa9(a5) */
    wr16(m, a5 + 0x6A70u, 0x04B0u);                                /* 0x06E592 move.w #$4b0, $6a70(a5) */
    wr16(m, a5 + 0x6A82u, 0xFFFFu);                                /* 0x06E598 move.w #$ffff, $6a82(a5) */
    wr32(m, a5 + 0x6A86u, 0xFFFFFFFFu);                            /* 0x06E59E move.l #$ffffffff, $6a86(a5) */
    wr8(m, a5 + 0x6A72u, 0xFFu);                                   /* 0x06E5A6 move.b #$ff, $6a72(a5) */
    wr16(m, a5 + 0x6A84u, 0xFFFFu);                                /* 0x06E5AC move.w #$ffff, $6a84(a5) */
    wr32(m, a5 + 0x6A8Au, 0xFFFFFFFFu);                            /* 0x06E5B2 move.l #$ffffffff, $6a8a(a5) */
    wr8(m, a5 + 0x6A77u, 0xFFu);                                   /* 0x06E5BA move.b #$ff, $6a77(a5) */
    wr32(m, a5 + 0x6A96u, 0u);                                     /* 0x06E5C0 move.l #$0, $6a96(a5) */
    wr32(m, a5 + 0x6A9Eu, 0u);                                     /* 0x06E5C8 move.l #$0, $6a9e(a5) */
    wr16(m, a5 + 0x6A8Eu, 0u);                                     /* 0x06E5D0 move.w #$0, $6a8e(a5) */
    wr16(m, a5 + 0x6A92u, 0u);                                     /* 0x06E5D6 move.w #$0, $6a92(a5) */
    wr8(m, a5 + 0x6A7Cu, 1u);                                      /* 0x06E5DC move.b #$1, $6a7c(a5) */

    if ((int16_t)d0 >= 0) {                                        /* 0x06E5E2 tst.w d0 ; 0x06E5E4 bmi.b $6e636 */
        wr8(m, a5 + 0x6A7Cu, 0u);                                  /* 0x06E5E6 move.b #$0, $6a7c(a5) */
        a1 = 0x0006E612u;                                          /* 0x06E648 lea.l $6e612(pc), a1 */
        if ((int8_t)d0 != 0) {                                     /* 0x06E64C tst.b d0 ; 0x06E64E beq.b $6e654 */
            a1 = 0x0006E624u;                                      /* 0x06E650 lea.l $6e624(pc), a1 */
        }
    } else if ((int8_t)d0 >= 0) {                                  /* 0x06E636 tst.b d0 ; 0x06E638 bmi.b $6e69c */
        /* 0x06E63A (no capture reaches it yet, not counted) */
        a1 = 0x0006E5EEu;                                          /* 0x06E63A lea.l $6e5ee(pc), a1 */
        if ((int8_t)d0 != 0) {                                     /* 0x06E63E tst.b d0 ; 0x06E640 beq.b $6e654 */
            a1 = 0x0006E600u;                                      /* 0x06E642 lea.l $6e600(pc), a1 */
        }
    } else {
        /* 0x06E69C (no capture reaches it yet, not counted): 2P high-score entry task yielding via jsr $a86 */
        return -1;
    }

    a0 = rd32(m, a1 + 2u);                                         /* 0x06E654 movea.l $2(a1), a0 */
    push_long(m, r, a1);                                           /* 0x06E658 movem.l a1, -(a7) */
    d0 = rd32(m, a0 + 0xE0u);                                      /* 0x06E65C move.l $e0(a0), d0 */
    wr8(m, a0 + 0xF3u, (uint8_t)~rd8(m, a0 + 0xF3u));              /* 0x06E660 not.b $f3(a0) */
    wr8(m, a0 + 0xF4u, (uint8_t)~rd8(m, a0 + 0xF4u));              /* 0x06E664 not.b $f4(a0) */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x0006E66Cu);                                  /* 0x06E668 jsr $6e824(pc) */
    if (Kk_06E824(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0006E670u);                                  /* 0x06E66C jsr $6f21a(pc) */
    if (Kk_06F21A(m, r) < 0) {
        return -1;
    }
    a1 = rd32(m, r->a[7]);                                         /* 0x06E670 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    if ((int16_t)r->d[1] >= 0) {                                   /* 0x06E674 tst.w d1 ; 0x06E676 bmi.w $6ec58 */
        /* 0x06E67A (no capture reaches it yet, not counted): rank found, enters jsr $a86 name-entry loop */
        return -1;
    }

    wr8(m, a5 + 0x6AAAu, 0u);                                      /* 0x06EC58 move.b #$0, $6aaa(a5) */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x06EC5E movem.l (a7)+, d0-d7/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] += 56u;                                                /* pop d0-d7/a0-a4 + 0x06EC62 rts */
    return 0;
}
