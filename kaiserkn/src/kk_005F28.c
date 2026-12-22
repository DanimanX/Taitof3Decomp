/* ROM 0x005F28: process input/button event: mask D0, delay, conditionally
 * spawn effect and play sound, then query object state via 0x3CF3E */
#include "kk_auto.h"

/* 0x04D7D6: spark effect of kind D0 at x = D1: sound 0x1ED (0x096D0A plays it only when 0x1398 or
 * 0x3156 of A5 allow it), then falls into 0x04D7E2 */
static int spark(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x01EDu);                                          /* 0x04D7D6 move.w #$1ed, -(a7) */
    push_long(m, r, 0x04D7E0u);                                        /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) != 0u || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) {
        if (Kk_096D1A(m, r) < 0) return -1;
    } else {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (no capture reaches it yet, not counted) */
    }
    r->a[7] += 2u;                                                     /* 0x04D7E0 addq.l #$2, a7 */
    return Kk_04D7E2(m, r);
}

int Kk_005F28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0;

    /* 0x005F28: adda.l $4cdf(a6), a1 */
    r->a[1] += rd32(m, a6 + 0x4CDFu);

    /* 0x005F2C: andi.b #$ea, d0 */
    d0 = r->d[0];
    r->d[0] = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) & 0xEAu);

    /* 0x005F30: ori.b #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((r->d[0] & 0xFFu) | 0x03u);

    /* 0x005F34: movem.l d0, -(a7) */
    r->a[7] -= 4;
    wr32(m, r->a[7], r->d[0]);

    /* 0x005F38: move.w #$d6, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00D6u;

    /* 0x005F3C: jsr $7c16.l */
    push_long(m, r, 0x005F42);
    Kk_007C16(m, r);

    /* 0x005F42: movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4;

    /* 0x005F46: jsr $7bc2.w */
    push_long(m, r, 0x005F4A);
    Kk_007BC2(m, r);

    /* 0x005F4A: cmpi.b #$3, $6(a4) */
    if (rd8(m, a4 + 6u) != 3u)
        goto skip_block;

    /* 0x005F52: move.w #$20, $6166(a5) */
    wr16(m, a5 + 0x6166u, 0x0020u);

    /* 0x005F58: moveq #$0, d0 */
    r->d[0] = 0;

    /* 0x005F5A: move.w $ae(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a2 + 0x00AEu);

    /* 0x005F5E: movem.l a1, -(a7) */
    r->a[7] -= 4;
    wr32(m, r->a[7], r->a[1]);

    /* 0x005F62: jsr $4d7d6.l */
    push_long(m, r, 0x005F68);
    spark(m, r);

    /* 0x005F68: movem.l (a7)+, a1 */
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4;

    /* 0x005F6C: movem.l d0, -(a7) */
    r->a[7] -= 4;
    wr32(m, r->a[7], r->d[0]);

    /* 0x005F70: move.w #$b4, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00B4u;

    /* 0x005F74: jsr $7c16.l */
    push_long(m, r, 0x005F7A);
    Kk_007C16(m, r);

    /* 0x005F7A: movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4;

skip_block:
    /* 0x005F7E: movea.l a4, a0 */
    r->a[0] = a4;

    /* 0x005F80: movem.l a1, -(a7) */
    r->a[7] -= 4;
    wr32(m, r->a[7], r->a[1]);

    /* 0x005F84: movea.l $6c(a2), a1 */
    r->a[1] = rd32(m, a2 + 0x006Cu);

    /* 0x005F88: jsr $3cf3e.l */
    push_long(m, r, 0x005F8E);
    Kk_03CF3E(m, r);

    /* 0x005F8E: movem.l (a7)+, a1 */
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4;

    /* 0x005F92: tst.w $60(a3) */
    {
        int16_t val = (int16_t)rd16(m, a3 + 0x0060u);
        if (val >= 0)
            goto done;

        /* 0x005F98: st.b $139a(a5) */
        wr8(m, a5 + 0x139Au, 0xFFu);

        /* 0x005F9C: move.w #$1e, $64(a2) */
        wr16(m, a2 + 0x0064u, 0x001Eu);
    }

done:
    /* rts: pop return address */
    r->pc = rd32(m, entry_sp);
    r->a[7] = entry_sp + 4u;
    return 0;
}
