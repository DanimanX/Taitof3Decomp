/* ROM 0x01B8AE: fighter state dispatcher: clear A2+0x1A and bit 2 of A2+1, then dispatch A2+0x58 via PC-relative jump table 0x01B8C6. */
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

int Kk_01B8AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, disp;
    uint32_t target;

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x01B8AE clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x01B8B2 bclr.b #$2,$1(a2) */
    st = rd16(m, a2 + 0x58u);                                      /* 0x01B8B8 move.w $58(a2),d0 */
    st = (uint16_t)(st + st);                                      /* 0x01B8BC add.w d0,d0 */
    disp = rd16(m, 0x0001B8C6u + (uint32_t)(int32_t)(int16_t)st);  /* 0x01B8BE move.w $1b8c6(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x0001B8C6 + (int32_t)(int16_t)disp);      /* 0x01B8C2 jmp $1b8c6(pc,d0.w) */

    switch (target) {
    case 0x0001B952u: {
        uint32_t sp_ = r->a[7];
        uint32_t hi_ = r->d[0] & 0xFFFF0000u;
        /* 0x01B952 jmp $5606.w: Kk_01B952 returns -1 when Kk_0066DE yields at 0x006906 (jsr $a86) */
        if (Kk_01B952(m, r) < 0) {
            if (r->a[7] != sp_ - 4u)
                return -1;
            s_fix_03c558(m, r, hi_);
            push_word(m, r, 1u);                                   /* 0x006902 move.w #$1,-(a7) */
            push_long(m, r, 0x0000690Au);                          /* 0x006906 jsr $a86.w */
            r->pc = 0x000A86u;
            return 0;
        }
        return 0;
    }
    case 0x0001B956u:
        /* 0x01B956 (no capture reaches it yet, not counted) */
        return Kk_01B956(m, r);
    case 0x0001B95Au:
        /* 0x01B95A (no capture reaches it yet, not counted) */
        return Kk_01B95A(m, r);
    case 0x0001B9F8u:
        /* 0x01B9F8 (no capture reaches it yet, not counted) */
        return Kk_01B9F8(m, r);
    default:
        r->pc = target;                                            /* the other actions are own routines */
        return 0;
    }
}
