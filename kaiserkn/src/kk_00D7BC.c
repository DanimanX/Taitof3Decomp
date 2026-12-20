/* ROM 0x00D7BC: initialize projectile/effect bounce state (A2+8=0x10000, negate A2+0x34 if A2+0x84 bit 0 clear), trigger sKk_00E678 at frame 6, load per-fighter offset table at 0x00D6B6, update sprite slot at A2+0xAA on even frames, spawn tasks 0x4F/0x50/0x51 every 16 frames, and advance Kk_0066DE until yield at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x00E678: if A2+0x60 < 0, set A0 to sound table 0x00E6F4 and tail-branch to Kk_00E6A0. */
static int sKk_00E678(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) {                  /* 0x00E678 tst.w $60(a2) / 0x00E67C bpl.b $e6c2 */
        /* 0x00E6C2 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                             /* 0x00E6C2 rts */
        return 0;
    }
    r->a[0] = 0x0000E6F4u;                                         /* 0x00E67E lea.l $e6f4(pc), a0 */
    return Kk_00E6A0(m, r);                                        /* 0x00E682 bra.b $e6a0 */
}

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_014F62). hi = D0's high word before. */
static void s_fix_03c558_00D7BC(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;                                /* 0x0068DE: not called */
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;                                          /* 0x03C56C */
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {                           /* 0x03C5A8..0x03C5BC */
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

static int s_spawn_00D7BC(const f3mem_t *m, f3regs_t *r, uint16_t task_id, uint32_t ret_pc)
{
    push_long(m, r, r->a[2]);                                      /* move.l a2, -(a7) */
    push_word(m, r, task_id);                                      /* move.w #task_id, -(a7) */
    push_long(m, r, ret_pc);                                       /* jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* addq.l #$6, a7 */
    return 0;
}

int Kk_00D7BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0, sp, hi;
    uint16_t d0w, d6w, d7w;

    wr32(m, a2 + 8u, 0x00010000u);                                 /* 0x00D7BC move.l #$10000, $8(a2) */
    if ((rd8(m, a2 + 0x84u) & 1u) == 0u) {                         /* 0x00D7C4 btst.b #$0, $84(a2) / 0x00D7CA bne.b $d7da */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x00D7CC neg.l $34(a2) */
    }

    for (;;) {
        if ((rd8(m, a2 + 3u) & 0x08u) == 0u &&                     /* 0x00D7DA btst.b #$3, $3(a2) / 0x00D7E0 bne.b $d7f4 */
            rd16(m, a2 + 0x62u) == 6u) {                           /* 0x00D7E2 cmpi.w #$6, $62(a2) / 0x00D7E8 bne.b $d7f4 */
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x08u));   /* 0x00D7EA bset.b #$3, $3(a2) */
            push_long(m, r, 0x0000D7F4u);                          /* 0x00D7F0 jsr $e678(pc) */
            if (sKk_00E678(m, r) < 0) {
                return -1;
            }
        }

        a0 = rd32(m, a2 + 0xAAu);                                  /* 0x00D7F4 movea.l $aa(a2), a0 */
        r->a[0] = a0;
        d0w = rd16(m, a2 + 0x56u);                                 /* 0x00D7F8 move.w $56(a2), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        {
            uint32_t off = (uint32_t)((int32_t)(int16_t)d0w * 8);
            d6w = rd16(m, 0x0000D6B6u + off);                      /* 0x00D7FC move.w $feb8(pc,d0.w*8), d6 */
            d7w = rd16(m, 0x0000D6B8u + off);                      /* 0x00D802 move.w $feb4(pc,d0.w*8), d7 */
            if ((int16_t)rd16(m, a2 + 0x62u) >= 4) {               /* 0x00D808 cmpi.w #$4, $62(a2) / 0x00D80E blt.b $d81c */
                d6w = rd16(m, 0x0000D6BAu + off);                  /* 0x00D810 move.w $fea8(pc,d0.w*8), d6 */
                d7w = rd16(m, 0x0000D6BCu + off);                  /* 0x00D816 move.w $fea4(pc,d0.w*8), d7 */
            }
        }
        if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                     /* 0x00D81C btst.b #$0, $c(a2) / 0x00D822 bne.b $d826 */
            d6w = (uint16_t)(-(int16_t)d6w);                       /* 0x00D824 neg.w d6 */
        }
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = set_word(r->d[7], d7w);

        d0w = rd16(m, a2 + 0x62u);                                 /* 0x00D826 move.w $62(a2), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((d0w & 1u) == 0u) {                                    /* 0x00D82A btst.b #$0, d0 / 0x00D82E bne.b $d850 */
            d0w = (uint16_t)((int16_t)d0w >> 1);                   /* 0x00D830 asr.w #$1, d0 */
            d0w &= 3u;                                             /* 0x00D832 andi.w #$3, d0 */
            d0w = (uint16_t)(d0w + 0x12E5u);                       /* 0x00D836 addi.w #$12e5, d0 */
            wr16(m, a0, d0w); a0 += 2u;                            /* 0x00D83A move.w d0, (a0)+ */
            wr16(m, a0, d6w); a0 += 2u;                            /* 0x00D83C move.w d6, (a0)+ */
            wr16(m, a0, d7w); a0 += 2u;                            /* 0x00D83E move.w d7, (a0)+ */
            wr16(m, a0, rd16(m, a2 + 0x10u)); a0 += 2u;            /* 0x00D840 move.w $10(a2), (a0)+ */
            r->d[0] = 6u;                                          /* 0x00D844 moveq #$6, d0 */
            d0w = (uint16_t)((6u | rd16(m, a2 + 0x0Cu)) ^ 0x0100u); /* 0x00D846 or.w $c(a2), d0 / 0x00D84A eori.w #$100, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a0, d0w);                                      /* 0x00D84E move.w d0, (a0) */
            r->a[0] = a0;
        }

        d0w = rd16(m, a2 + 0x62u);                                 /* 0x00D850 move.w $62(a2), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((d0w & 0x000Fu) == 0u) {                               /* 0x00D854 andi.w #$f, d0 / 0x00D858 bne.b $d87e */
            if (s_spawn_00D7BC(m, r, 0x004Fu, 0x0000D864u) < 0) return -1; /* 0x00D85A..0x00D864 */
            if (s_spawn_00D7BC(m, r, 0x0050u, 0x0000D870u) < 0) return -1; /* 0x00D866..0x00D870 */
            if (s_spawn_00D7BC(m, r, 0x0051u, 0x0000D87Cu) < 0) return -1; /* 0x00D872..0x00D87C */
        }

        sp = r->a[7];
        hi = r->d[0] & 0xFFFF0000u;
        push_long(m, r, 0x0000D882u);                              /* 0x00D87E jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            if (r->a[7] != sp - 4u) {
                return -1;
            }
            s_fix_03c558_00D7BC(m, r, hi);
            push_word(m, r, 1u);                                   /* 0x006902 move.w #$1, -(a7) */
            push_long(m, r, 0x0000690Au);                          /* 0x006906 jsr $a86.w */
            r->pc = 0x00000A86u;
            return 0;
        }

        /* 0x00D7D2..0x00D7D6, 0x00D886..0x00D894 (no capture reaches it yet, not counted) */
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x00D7D2 tst.l $8(a2) / 0x00D7D6 ble.w $d886 */
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x08u));  /* 0x00D886 bclr.b #$3, $3(a2) */
            push_long(m, r, 0x0000D890u);                          /* 0x00D88C jsr $e78e(pc) */
            if (Kk_00E78E(m, r) < 0) {
                return -1;
            }
            r->d[0] = set_word(r->d[0], 0x001Eu);                  /* 0x00D890 move.w #$1e, d0 */
            r->pc = 0x0000CD80u;
            return 0;                                              /* 0x00D894 bra.w $cd80 (stack untouched) */
        }
    }
}
