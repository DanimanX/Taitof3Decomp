/* ROM 0x013100: play SFX 0xE/0xB6, advance A4 by 0x10, set launch velocities D0/D1 (negated if facing left), loop D7 frames writing sprite tile entries from 0x0131E4 to A2+0xAA+0xA and calling Kk_0066DE, exiting via 0x005A74/0x005D4A. */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_01EDDE). */
static void s_fix_03c558_013100(const f3mem_t *m, f3regs_t *r, uint32_t hi)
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
        r->d[0] = (r->d[0] & 0x0000FFFFu) | hi;
    }
}

static int s_play_sfx_013100(const f3mem_t *m, f3regs_t *r, uint16_t sfx, uint32_t ret_pc)
{
    push_long(m, r, r->d[0]);                                      /* movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], sfx);                              /* move.w #sfx, d0 */
    push_long(m, r, ret_pc);                                       /* jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* movem.l (a7)+, d0 */
    r->a[7] += 4u;
    return 0;
}

static int s_step_66de_013100(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp;
    uint32_t hi;

    push_long(m, r, ret_pc);                                       /* 0x0131CA jsr $66de.w */
    sp = r->a[7];
    hi = r->d[0] & 0xFFFF0000u;
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp) {
            return -1;
        }
        s_fix_03c558_013100(m, r, hi);
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 1;
    }
    return 0;
}

int Kk_013100(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0, a3;
    uint32_t d0, d1;
    uint16_t d0w;
    uint8_t b0, b1;
    int rc;

    if (s_play_sfx_013100(m, r, 0x000Eu, 0x0001310Eu) < 0) {       /* 0x013100..0x01310E */
        return -1;
    }
    if (s_play_sfx_013100(m, r, 0x00B6u, 0x00013120u) < 0) {       /* 0x013112..0x013120 */
        return -1;
    }
    r->a[4] += 0x10u;                                              /* 0x013124 lea.l $10(a4), a4 */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x013128 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 8u, 0x0010u);                                     /* 0x01312E move.w #$10, $8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x013134 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x013138 move.w #$b, $10(a2) */
    wr16(m, a2 + 0xA8u, 0x0020u);                                  /* 0x01313E move.w #$20, $a8(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                      /* 0x013144 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                  /* 0x01314A move.w #$8, $5c(a2) */
    a3 = 0x000131E4u;                                              /* 0x013150 lea.l $131e4(pc), a3 */
    r->a[3] = a3;

    d0 = r->d[0];
    d1 = r->d[1];
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x013154..0x01315A btst.b #$0, $c(a2) ; bne.b $13160 */
        d0 = (uint32_t)(0u - d0);                                  /* 0x01315C neg.l d0 */
        d1 = (uint32_t)(0u - d1);                                  /* 0x01315E neg.l d1 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a2 + 0x34u, d0);                                       /* 0x013160 move.l d0, $34(a2) */
    wr32(m, a2 + 0x38u, d1);                                       /* 0x013164 move.l d1, $38(a2) */

    for (;;) {
        if (rd16(m, a2 + 0x54u) != 0u) {                           /* 0x013168..0x01316C tst.w $54(a2) ; bne.b $131dc */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x0131DC clr.w $5c(a2) */
            r->pc = 0x00005D4Au;                                   /* 0x0131E0 jmp $5d4a.w */
            return 0;
        }
        {
            uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - 1u);     /* 0x01316E subq.w #$1, d7 */
            r->d[7] = set_word(r->d[7], d7w);
            if ((int16_t)d7w < 0) {                                /* 0x013170 bmi.b $131d4 */
                wr16(m, a2 + 0x5Cu, 0u);                           /* 0x0131D4 clr.w $5c(a2) */
                r->pc = 0x00005A74u;                               /* 0x0131D8 jmp $5a74.w */
                return 0;
            }
        }
        if (rd8(m, a5 + 0x6175u) != 0u) {                          /* 0x013172..0x013176 tst.b $6175(a5) ; bne.b $131d4 */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x0131D4 clr.w $5c(a2) */
            r->pc = 0x00005A74u;                                   /* 0x0131D8 jmp $5a74.w */
            return 0;
        }

        b0 = rd8(m, a2 + 0x0Cu) & 1u;                              /* 0x013178..0x01317C */
        b1 = (uint8_t)(b0 << 1);                                   /* 0x013180..0x013182 */
        b0 = (uint8_t)(b0 | b1);                                   /* 0x013184 or.b d1, d0 */
        b1 = rd8(m, a2 + 1u) & 3u;                                 /* 0x013186..0x01318A */
        b0 = (uint8_t)(b0 ^ b1);                                   /* 0x01318E eor.b d1, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b0;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b1;
        if (b0 == 2u) {                                            /* 0x013190..0x013194 cmpi.b #$2, d0 ; beq.b $131d4 */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x0131D4 clr.w $5c(a2) */
            r->pc = 0x00005A74u;                                   /* 0x0131D8 jmp $5a74.w */
            return 0;
        }

        a0 = rd32(m, a2 + 0xAAu) + 0x0Au;                          /* 0x013196..0x01319A */
        r->a[0] = a0;
        d0w = rd16(m, a3);                                         /* 0x01319E move.w (a3)+, d0 */
        a3 += 2u;
        r->a[3] = a3;
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x0131A0 beq.b $131c6 */
            if ((int16_t)d0w < 0) {                                /* 0x0131A2 bpl.b $131a8 */
                a3 = rd32(m, a3);                                  /* 0x0131A4 movea.l (a3), a3 */
                d0w = rd16(m, a3);                                 /* 0x0131A6 move.w (a3)+, d0 */
                a3 += 2u;
                r->a[3] = a3;
            }
            d0w = (uint16_t)(d0w + 0x12B1u);                       /* 0x0131A8 addi.w #$12b1, d0 */
            wr16(m, a0, d0w); a0 += 2u;                            /* 0x0131AC move.w d0, (a0)+ */
            wr16(m, a0, 0u); a0 += 2u;                             /* 0x0131AE move.w #$0, (a0)+ */
            wr16(m, a0, 0u); a0 += 2u;                             /* 0x0131B2 move.w #$0, (a0)+ */
            d0w = (uint16_t)(rd16(m, a2 + 0x10u) - 1u);            /* 0x0131B6..0x0131BA */
            wr16(m, a0, d0w); a0 += 2u;                            /* 0x0131BC move.w d0, (a0)+ */
            d0w = (uint16_t)(0x0006u | rd16(m, a2 + 0x0Cu));       /* 0x0131BE moveq #$6, d0 ; 0x0131C0 or.w $c(a2), d0 */
            r->d[0] = d0w;                                         /* moveq #$6, d0 clears the high word */
            wr16(m, a0, d0w); a0 += 2u;                            /* 0x0131C4 move.w d0, (a0)+ */
            r->a[0] = a0;
        }

        push_long(m, r, a3);                                       /* 0x0131C6 movem.l a3, -(a7) */
        rc = s_step_66de_013100(m, r, 0x000131CEu);                /* 0x0131CA jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
        a3 = rd32(m, r->a[7]);                                     /* 0x0131CE movem.l (a7)+, a3 */
        r->a[7] += 4u;
        r->a[3] = a3;
    }
}
