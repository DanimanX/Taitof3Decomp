/* ROM 0x013B38: thunk to the walk state at 0x005690 (speed $44(a2)); leaves through jmp ($78(A2)). */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long (swap ; move.l d0,(a1)+). Kk_0066DE's static copy truncates it to
 * a word, so redo the high halves of the hitbox entries and of D0. hi = D0's high word before. */
static void s_fix_03c558(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                     /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                               /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                /* 0x03C5A8..0x03C5BC */
        n = (uint32_t)rd16(m, hb) + 1u;
        e = rd32(m, r->a[5] + 0x40F8u) - n * 8u;
        for (i = 0; i < n; i++) {
            uint16_t x = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, hb + 2u + i * 8u) - rd16(m, hb + 4u + i * 8u));
            wr16(m, e + i * 8u, x);
            hi = (uint32_t)x << 16;
        }
    }
    r->d[0] = hi | (r->d[0] & 0xFFFFu);
}

/* jsr $66de yields at 0x006906 (move.w #1,-(a7) ; jsr $a86), ending the segment there;
 * SP still at the callee level tells the yield apart from a failing sub-call. */
#define CALL(fn, ret) do { uint32_t sp_ = r->a[7], hi_ = r->d[0] & 0xFFFF0000u; push_long(m, r, (ret)); \
    if (fn(m, r) < 0) { if (fn != Kk_0066DE || r->a[7] != sp_ - 4u) return -1; \
        s_fix_03c558(m, r, hi_); \
        push_word(m, r, 1u); push_long(m, r, 0x0000690Au); r->pc = 0x000A86u; return 0; } } while (0)

int Kk_013B38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x013B38 jmp $5690.w */
    wr16(m, a2 + 0x5Au, 0x0001u);                       /* 0x005690 */
    r->d[0] = rd32(m, a2 + 0x44u);                      /* 0x005696 ; bra $5708 */

    push_long(m, r, r->d[0]);                           /* 0x005708 movem.l d0,-(a7) */
    CALL(Kk_0076F0, 0x00005710u);
    r->d[0] = rd32(m, r->a[7]);                         /* 0x005710 */
    r->a[7] += 4u;
    if (rd8(m, a2 + 0x0Cu) & 0x01u)                     /* 0x005714 */
        r->d[0] = 0u - r->d[0];
    wr32(m, a2 + 0x34u, r->d[0]);                       /* 0x00571E */
    CALL(Kk_0066D0, 0x00005726u);
    wr32(m, a2 + 0x38u, 0u);                            /* 0x005726 */
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
    wr16(m, a2 + 0x96u, 0u);
    wr16(m, a2 + 0x9Au, 0u);
    wr16(m, a2 + 0x9Cu, 0u);
    wr16(m, a2 + 0xA0u, 0u);
    wr16(m, a2 + 0xA2u, 0u);
    wr16(m, a2 + 0x10u, 0x000Au);                       /* 0x005746 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x98u));
    CALL(Kk_0066DE, 0x0000575Cu);                       /* 0x005758 */
    wr16(m, a2 + 0x98u, rd16(m, a2 + 0x62u));
    r->a[0] = rd32(m, a2 + 0x78u);                      /* 0x005762 ; jmp (a0) */
    r->pc = r->a[0];
    return 0;
}
