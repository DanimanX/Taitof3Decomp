/* ROM 0x0CD44C: look for a live player (state byte 2) within 0x78 of the
 * object in A6: scan the four state bytes at A5-0x3280 (player array
 * A5-0x36B8, stride 0x80), comparing X first (in the direction given by bit 1
 * of A6's first byte) and then |Y|; D0 = 0 if one is near, 0xFFFFFFFF if not.
 * Fixed (stack compare): push the 0x0CD450 movem.l d1-d5/a0-a1 frame and pop it at 0x0CD4AA. */
#include "bb_auto.h"

int Bb_0CD44C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a1, d1, d2;
    const uint32_t a6 = r->a[6];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((r->d[0] & 0xFFu) | 1u); /* 0x0CD44C ori.b #$1,d0 */
    push_movem(m, r, 0x033Eu);                       /* 0x0CD450 movem.l d1-d5/a0-a1,-(a7) */
    a0 = r->a[5] - 0x3280u;                          /* 0x0CD454 lea -$3280(a5),a0 */
    a1 = r->a[5] - 0x36B8u;                          /* 0x0CD458 lea -$36b8(a5),a1 */
    d1 = 3u;                                         /* 0x0CD45C moveq #$3,d1 */
    for (;;) {
        if (rd8(m, a0) == 2u) {                      /* 0x0CD45E cmpi.b #$2,(a0) */
            if ((rd8(m, a6) & 0x02u) != 0u)          /* 0x0CD464 btst.b #$1,(a6) */
                d2 = (uint32_t)(rd16(m, a6 + 6u) - rd16(m, a1 + 6u)) & 0xFFFFu; /* 0x0CD474 */
            else
                d2 = (uint32_t)(rd16(m, a1 + 6u) - rd16(m, a6 + 6u)) & 0xFFFFu; /* 0x0CD46A */
            if ((int16_t)d2 >= 0 && (int16_t)d2 < 0x78) {   /* 0x0CD47C tst.w / bmi, cmpi.w #$78 / bge */
                d2 = (uint32_t)(rd16(m, a6 + 0xAu) - rd16(m, a1 + 0xAu)) & 0xFFFFu; /* 0x0CD486 */
                if ((int16_t)d2 < 0)                 /* 0x0CD48E bpl */
                    d2 = (uint16_t)(0u - (d2 & 0xFFFFu));   /* 0x0CD490 neg.w d2 */
                if ((int16_t)d2 < 0x78) {            /* 0x0CD492 cmpi.w #$78,d2 / bge */
                    r->d[0] = 0u;                    /* 0x0CD498 moveq #$0,d0 */
                    break;
                }
            }
        }
        a0 += 1u;                                    /* 0x0CD49C adda.w #$1,a0 */
        a1 += 0x80u;                                 /* 0x0CD4A0 adda.w #$80,a1 */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)((d1 & 0xFFFFu) - 1u);        /* 0x0CD4A4 dbra d1,$0CD45E */
        if ((d1 & 0xFFFFu) == 0xFFFFu) {
            r->d[0] = 0xFFFFFFFFu;                   /* 0x0CD4A8 moveq #$ff,d0 */
            break;
        }
    }
    r->a[7] += 0x1Cu;                                /* 0x0CD4AA movem.l (a7)+,d1-d5/a0-a1 */
    r->a[7] += 4u;                                   /* 0x0CD4AE rts */
    return 0;
}
