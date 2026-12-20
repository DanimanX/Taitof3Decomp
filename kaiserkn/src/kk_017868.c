/* ROM 0x017868: initialize attack anim 0x48 on fighter A2, play SFX 0x5E, clear velocity, step forward using offset table at 0x0178E8 until A4+6 != 0, then charge at X-vel +/-0xA0000 until wall/floor contact (exiting via 0x000A86 inside Kk_0066DE). */
#include "kk_auto.h"

/* 0x03C558 keeps D0 as a long; Kk_0066DE's static copy truncates it to a word, so redo the high
 * halves of the hitbox entries and of D0 (same fix as kk_01697E). */
static void s_fix_03c558_017868(const f3mem_t *m, f3regs_t *r, uint32_t hi)
{
    uint32_t a2 = r->a[2], hb, e, n, i;
    if (rd8(m, a2) & 0x04u) return;
    hb = rd32(m, r->a[4] + 8u);
    if (hb == 0u) return;
    if (!(rd8(m, a2 + 0x0Cu) & 0x01u)) {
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

static int s_play_sfx_017868(const f3mem_t *m, f3regs_t *r, uint16_t sfx, uint32_t ret_pc)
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

static int s_yield_0066de_017868(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sp = r->a[7];
    uint32_t hi = r->d[0] & 0xFFFF0000u;
    push_long(m, r, ret_pc);                                       /* jsr $66de.w */
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp - 4u) {
            return -1;
        }
        s_fix_03c558_017868(m, r, hi);
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 1;
    }
    return 0;
}

int Kk_017868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a1;
    uint16_t d0w;
    int rc;

    wr16(m, a2 + 0x5Au, 0x0048u);                                  /* 0x017868 move.w #$48, $5a(a2) */
    push_long(m, r, 0x00017872u);                                  /* 0x01786E jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    if (s_play_sfx_017868(m, r, 0x005Eu, 0x00017880u) < 0) {       /* 0x017872..0x017880 */
        return -1;
    }
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x04u));    /* 0x017884 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0058u);                                  /* 0x01788A move.w #$58, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x017890 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x017894 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x017898 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01789C clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0006u);                                  /* 0x0178A0 move.w #$6, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x0178A6 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x0178AA move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x0178B0 clr.w $54(a2) */
    a1 = 0x000178E8u;                                              /* 0x0178B4 lea.l $178e8(pc), a1 */
    r->a[1] = a1;

    while (rd8(m, r->a[4] + 6u) == 0u) {                           /* 0x0178B8..0x0178BC tst.b $6(a4) ; bne.b $178f0 */
        d0w = rd16(m, r->a[4]);                                    /* 0x0178BE move.w $0(a4), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == rd16(m, a2 + 0x62u)) {                          /* 0x0178C2..0x0178C6 cmp.w $62(a2), d0 ; bne.b $178da */
            a1 += 2u;                                              /* 0x0178C8 addq.w #$2, a1 */
            r->a[1] = a1;
            d0w = rd16(m, a1);                                     /* 0x0178CA move.w (a1), d0 */
            if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {              /* 0x0178CC..0x0178D2 btst.b #$0, $c(a2) ; bne.b $178d6 */
                d0w = (uint16_t)(0u - d0w);                        /* 0x0178D4 neg.w d0 */
            }
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 0x04u, (uint16_t)(rd16(m, a2 + 0x04u) + d0w)); /* 0x0178D6 add.w d0, $4(a2) */
        }
        push_long(m, r, a1);                                       /* 0x0178DA movem.l a1, -(a7) */
        rc = s_yield_0066de_017868(m, r, 0x000178E2u);             /* 0x0178DE jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
        a1 = rd32(m, r->a[7]);                                     /* 0x0178E2 movem.l (a7)+, a1 */
        r->a[1] = a1;
        r->a[7] += 4u;
    }

    if (s_play_sfx_017868(m, r, 0x00B2u, 0x000178FEu) < 0) {       /* 0x0178F0..0x0178FE */
        return -1;
    }
    wr32(m, a2 + 0x34u, 0x000A0000u);                              /* 0x017902 move.l #$a0000, $34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x01790A..0x017910 btst.b #$0, $c(a2) ; beq.b $17916 */
        wr32(m, a2 + 0x34u, (uint32_t)(0u - rd32(m, a2 + 0x34u))); /* 0x017912 neg.l $34(a2) */
    }
    for (;;) {
        if (rd16(m, a2 + 0x54u) != 0u) {                           /* 0x017916..0x01791A tst.w $54(a2) ; bne.w $179ac */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x0179AC clr.w $5c(a2) */
            r->pc = 0x00005D4Au;                                   /* 0x0179B0 jmp $5d4a.w */
            return 0;
        }
        d0w = (uint16_t)(rd8(m, a2 + 0x01u) & 0x03u);              /* 0x01791E..0x017922 move.b $1(a2), d0 ; andi.b #$3, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0w;
        if (d0w != 0u) {                                           /* 0x017926 bne.b $1792e */
            break;
        }
        rc = s_yield_0066de_017868(m, r, 0x0001792Cu);             /* 0x017928 jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
    }
    if (s_play_sfx_017868(m, r, 0x00B2u, 0x0001793Cu) < 0) {       /* 0x01792E..0x01793C */
        return -1;
    }
    r->a[4] += 0x1Au;                                              /* 0x017940 lea.l $1a(a4), a4 */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x017944 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x017948 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01794C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x017950 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x017954 clr.w $62(a2) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u)); /* 0x017958 eori.w #$100, $c(a2) */
    for (;;) {
        if (rd16(m, a2 + 0x54u) != 0u) {                           /* 0x01795E..0x017962 tst.w $54(a2) ; bne.b $179ac */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x0179AC clr.w $5c(a2) */
            r->pc = 0x00005D4Au;                                   /* 0x0179B0 jmp $5d4a.w */
            return 0;
        }
        if (rd32(m, a2 + 0x08u) == 0u) {                           /* 0x017964..0x017968 tst.l $8(a2) ; beq.b $179a4 */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x0179A4 clr.w $5c(a2) */
            r->pc = 0x00005A70u;                                   /* 0x0179A8 jmp $5a70.w */
            return 0;
        }
        if (rd16(m, a2 + 0x3Cu) == 0u && rd8(m, r->a[4] + 6u) != 0u) { /* 0x01796A..0x017974 */
            wr32(m, a2 + 0x3Cu, 0xFFFB0000u);                      /* 0x017976 move.l #$fffb0000, $3c(a2) */
            wr32(m, a2 + 0x34u, 0xFFF80000u);                      /* 0x01797E move.l #$fff80000, $34(a2) */
            wr32(m, a2 + 0x38u, 0x00002000u);                      /* 0x017986 move.l #$2000, $38(a2) */
            if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {              /* 0x01798E..0x017994 btst.b #$0, $c(a2) ; bne.b $1799e */
                wr32(m, a2 + 0x34u, (uint32_t)(0u - rd32(m, a2 + 0x34u))); /* 0x017996 neg.l $34(a2) */
                wr32(m, a2 + 0x38u, (uint32_t)(0u - rd32(m, a2 + 0x38u))); /* 0x01799A neg.l $38(a2) */
            }
        }
        rc = s_yield_0066de_017868(m, r, 0x000179A2u);             /* 0x01799E jsr $66de.w */
        if (rc != 0) {
            return (rc > 0) ? 0 : -1;
        }
    }
}
