/* ROM 0x026788: every 4th call of the 1..8 cycle, print the tile string at
 * 0x0267C4 ("LEVEL") on the tilemap row at 0x61C200 (or 0x61C880 for the
 * second player) with attribute 0x4000 (0x6800 when stage bit 2 of a4+0xCA is
 * set), then print the level number byte at a4+0x82 with 0x24E6. */
#include "gl_auto.h"

/* ROM 0x001D58: print the zero-terminated byte string at A1 into the tilemap
 * column at A0 (one word per 0x80 step), then replace the return address on
 * the stack with the aligned address just past the string (it rewrites (a7)
 * so the rts continues after the inline data).  Leaves D0 = that address and
 * A1 past the terminator. */
static void sub_001D58(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t str)
{
    uint32_t a1 = str;

    for (;;) {
        uint8_t c = rd8(m, a1);                    /* 0x001D5A move.b (a1)+,d1 */
        a1 += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
        if (c == 0u) {                             /* 0x001D5C beq 0x1d66 */
            break;
        }
        wr16(m, a0, (uint16_t)r->d[1]);            /* 0x001D5E move.w d1,(a0) */
        a0 += 0x80u;                               /* 0x001D60 lea $80(a0),a0 */
    }
    r->d[0] = a1;                                  /* 0x001D66 move.l a1,d0 */
    r->d[0] = r->d[0] + 1u;                        /* 0x001D68 addq.l #1,d0 */
    r->d[0] &= 0xFFFFFFFEu;                        /* 0x001D6A bclr.b #0,d0 */
    wr32(m, r->a[7], r->d[0]);                     /* 0x001D6E move.l d0,(a7) */
    r->a[0] = a0;
    r->a[1] = a1;
    /* 0x001D70 rts (to the rewritten address) */
}

int Gl_026788(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint8_t b;

    b = (uint8_t)(rd8(m, a4 + 0x00CAu) + 1u);      /* 0x026788..0x02678C addq.b #1,d0 */
    b = (uint8_t)(b & 7u);                         /* 0x02678E andi.b #7,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr8(m, a4 + 0x00CAu, b);                       /* 0x026792 move.b d0,$ca(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(b & 3u); /* 0x026796 andi.b #3,d0 */
    if ((b & 3u) != 0u) {                          /* 0x02679A beq 0x2679e */
        r->a[7] = sp + 4u;                         /* 0x02679C rts */
        return 0;
    }

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4000u;   /* 0x02679E move.w #$4000,d1 */
    if ((rd8(m, a4 + 0x00CAu) & 0x04u) != 0u) {    /* 0x0267A2 btst.b #2,$ca(a4) */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6800u; /* 0x0267AA move.w #$6800,d1 */
    }
    a0 = 0x0061C200u;                              /* 0x0267AE lea $61c200,a0 */
    if (rd16(m, a4) != 0u) {                       /* 0x0267B4 tst.w (a4) */
        a0 = 0x0061C880u;                          /* 0x0267B8 lea $61c880,a0 */
    }

    r->a[7] = sp - 4u;                             /* 0x0267BE jsr $1d58 */
    wr32(m, r->a[7], 0x000267C4u);
    sub_001D58(m, r, a0, 0x000267C4u);
    r->a[7] = sp;
    /* the rts of 0x001D58 continues at 0x0267CA (past the "LEVEL" data) */
    r->a[0] = r->a[0] + 2u;                        /* 0x0267CA addq.l #2,a0 */

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0082u); /* 0x0267CC move.b $82(a4),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)((r->d[2] & 0xFFu) + 1u); /* 0x0267D0 addq.b #1,d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x0267D2 move.b d2,d0 */

    push_long(m, r, 0x000267DAu);                  /* 0x0267D4 jsr $24e6 */
    if (Gl_0024E6(m, r) < 0) {
        return -1;
    }

    r->a[7] = sp + 4u;                             /* 0x0267DA rts */
    return 0;
}
