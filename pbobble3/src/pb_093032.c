/* ROM 0x093032: draw sprite via Pb_002A70, abort state (A6) if A5+0x3026 is non-zero, otherwise decrement D7.w and save state to (A4) and advance (A6) to $9306C when done. */
#include "pb_auto.h"

int Pb_093032(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d7w;
    int rc;

    push_word(m, r, (uint16_t)r->d[5]);             /* 0x093032 move.w d5, -(a7) */
    push_word(m, r, 0x01ACu);                       /* 0x093034 move.w #$1ac, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x093038 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x09303A move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09303C move.w #$0, -(a7) */
    push_long(m, r, r->d[6]);                       /* 0x093040 move.l d6, -(a7) */
    push_long(m, r, 0x00093048u);                   /* 0x093042 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x093048 lea.l $e(a7), a7 */

    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x09304C swap d1 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x09304E swap d0 */
    if (rd8(m, a5 + 0x3026u) != 0u) {               /* 0x093050..0x093054 tst.b $3026(a5) ; bne.w $930c4 */
        /* Tail at $930c4: clear state (A6) and return. */
        wr32(m, a6, 0u);
        r->a[7] += 4u;
        return 0;
    }

    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);       /* 0x093058 dbra d7, $92fcc */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        /* Tail at $92fcc: save state to (A4), keep (A6) at $92fd8, and return. */
        wr32(m, a4 + 0u, r->d[0]);
        wr32(m, a4 + 4u, r->d[1]);
        wr32(m, a4 + 8u, r->d[2]);
        wr32(m, a4 + 12u, r->d[3]);
        wr32(m, a4 + 16u, r->d[4]);
        wr32(m, a4 + 20u, r->d[7]);
        wr32(m, a6, 0x00092FD8u);
        r->a[7] += 4u;
        return 0;
    }

    r->d[7] = set_word(r->d[7], 0x001Du);           /* 0x09305C move.w #$1d, d7 */
    wr32(m, a4 + 0u, r->d[0]);                      /* 0x093060 movem.l d0-d4/d7, (a4) */
    wr32(m, a4 + 4u, r->d[1]);
    wr32(m, a4 + 8u, r->d[2]);
    wr32(m, a4 + 12u, r->d[3]);
    wr32(m, a4 + 16u, r->d[4]);
    wr32(m, a4 + 20u, r->d[7]);
    wr32(m, a6, 0x0009306Cu);                       /* 0x093064 move.l #$9306c, (a6) */
    r->a[7] += 4u;                                  /* 0x09306A rts */
    return 0;
}
