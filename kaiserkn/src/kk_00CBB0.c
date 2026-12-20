/* ROM 0x00CBB0: mid-routine slice of debug HUD task 0x00C9A6; display fighter status, DEF, DAM, X-DIST, and Y-DIST via 0x002370/0x0022B2/0x0022F8, then yield 1 frame at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x0022B2: write NUL-terminated inline string at (A7) right-to-left as words at -(A0), using D6.w attribute high byte, and align return PC to even. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */
    uint8_t ch;

    for (;;) {
        ch = rd8(m, a1++);                                         /* 0x0022B4 move.b (a1)+, d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022B6 beq.b $22bc */
            break;
        }
        r->a[0] -= 2u;                                             /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }                                                              /* 0x0022BA bra.b $22b4 */

    a1 = (a1 + 1u) & ~1u;                                          /* 0x0022BC..0x0022C6 exg/addq/bclr/move/exg */
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

/* ROM 0x0022F8: save D4-D7, zero-extend D0.b into D4, set fill char D5=' ', and tail-branch to Kk_00232C (which restores D4-D7 and returns). */
static int sKk_0022F8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 16u;                                                /* 0x0022F8 movem.l d4-d7, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    r->d[4] = r->d[0] & 0x000000FFu;                               /* 0x0022FC..0x0022FE move.l d0,d4 ; andi.l #$ff,d4 */
    r->d[5] = set_word(r->d[5], 0x0020u);                          /* 0x002304 move.w #$20, d5 */
    return Kk_00232C(m, r);                                        /* 0x002308 bra.b $232c */
}

static uint32_t s_swap(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

int Kk_00CBB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    push_long(m, r, 0x0000CBB4u);                                  /* 0x00CBB0 jsr $2370.w */
    if (Kk_002370(m, r) < 0) return -1;
    r->d[0] = s_swap(r->d[0]);                                     /* 0x00CBB4 swap d0 */
    push_long(m, r, 0x0000CBBAu);                                  /* 0x00CBB6 jsr $2370.w */
    if (Kk_002370(m, r) < 0) return -1;

    r->a[0] = 0x0061C4A6u;                                         /* 0x00CBBA lea.l $61c4a6.l, a0 */
    push_long(m, r, 0x0000CBC4u);                                  /* 0x00CBC0 jsr $22b2.w ("STUS P2\0") */
    sKk_0022B2(m, r);

    r->a[0] = 0x0061C496u;                                         /* 0x00CBCC lea.l $61c496.l, a0 */
    r->d[0] = s_swap(rd32(m, a3 + 0x00u));                         /* 0x00CBD2..0x00CBD6 move.l (a3), d0 ; swap d0 */
    push_long(m, r, 0x0000CBDCu);                                  /* 0x00CBD8 jsr $2370.w */
    if (Kk_002370(m, r) < 0) return -1;
    r->d[0] = s_swap(r->d[0]);                                     /* 0x00CBDC swap d0 */
    push_long(m, r, 0x0000CBE2u);                                  /* 0x00CBDE jsr $2370.w */
    if (Kk_002370(m, r) < 0) return -1;

    r->a[0] = 0x0061C54Cu;                                         /* 0x00CBE2 lea.l $61c54c.l, a0 */
    push_long(m, r, 0x0000CBECu);                                  /* 0x00CBE8 jsr $22b2.w ("DEF  P1\0") */
    sKk_0022B2(m, r);
    r->a[0] = 0x0061C53Cu;                                         /* 0x00CBF4 lea.l $61c53c.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x11Eu));             /* 0x00CBFA move.w $11e(a2), d0 */
    push_long(m, r, 0x0000CC02u);                                  /* 0x00CBFE jsr $22f8.w */
    if (sKk_0022F8(m, r) < 0) return -1;

    r->a[0] = 0x0061C526u;                                         /* 0x00CC02 lea.l $61c526.l, a0 */
    push_long(m, r, 0x0000CC0Cu);                                  /* 0x00CC08 jsr $22b2.w ("DEF  P2\0") */
    sKk_0022B2(m, r);
    r->a[0] = 0x0061C516u;                                         /* 0x00CC14 lea.l $61c516.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x11Eu));             /* 0x00CC1A move.w $11e(a3), d0 */
    push_long(m, r, 0x0000CC22u);                                  /* 0x00CC1E jsr $22f8.w */
    if (sKk_0022F8(m, r) < 0) return -1;

    r->a[0] = 0x0061C54Cu;                                         /* 0x00CC22 lea.l $61c54c.l, a0 */
    push_long(m, r, 0x0000CC2Cu);                                  /* 0x00CC28 jsr $22b2.w ("DAM  P1\0") */
    sKk_0022B2(m, r);
    r->a[0] = 0x0061C53Cu;                                         /* 0x00CC34 lea.l $61c53c.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x1Au));              /* 0x00CC3A move.w $1a(a2), d0 */
    push_long(m, r, 0x0000CC42u);                                  /* 0x00CC3E jsr $22f8.w */
    if (sKk_0022F8(m, r) < 0) return -1;

    r->a[0] = 0x0061C526u;                                         /* 0x00CC42 lea.l $61c526.l, a0 */
    push_long(m, r, 0x0000CC4Cu);                                  /* 0x00CC48 jsr $22b2.w ("DAM  P2\0") */
    sKk_0022B2(m, r);
    r->a[0] = 0x0061C516u;                                         /* 0x00CC54 lea.l $61c516.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x1Au));              /* 0x00CC5A move.w $1a(a3), d0 */
    push_long(m, r, 0x0000CC62u);                                  /* 0x00CC5E jsr $22f8.w */
    if (sKk_0022F8(m, r) < 0) return -1;

    r->a[0] = 0x0061CC32u;                                         /* 0x00CC62 lea.l $61cc32.l, a0 */
    push_long(m, r, 0x0000CC6Cu);                                  /* 0x00CC68 jsr $22b2.w ("X-DIST \0") */
    sKk_0022B2(m, r);
    r->a[0] = 0x0061CC24u;                                         /* 0x00CC74 lea.l $61cc24.l, a0 */
    d0w = (uint16_t)(rd16(m, a2 + 0x04u) - rd16(m, a3 + 0x04u));   /* 0x00CC7A..0x00CC7E move.w $4(a2),d0 ; sub.w $4(a3),d0 */
    if ((int16_t)d0w < 0) {                                        /* 0x00CC82 bpl.b $cc86 */
        d0w = (uint16_t)(0u - d0w);                                /* 0x00CC84 neg.w d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0000CC8Au);                                  /* 0x00CC86 jsr $2370.w */
    if (Kk_002370(m, r) < 0) return -1;

    r->a[0] = 0x0061CBB2u;                                         /* 0x00CC8A lea.l $61cbb2.l, a0 */
    push_long(m, r, 0x0000CC94u);                                  /* 0x00CC90 jsr $22b2.w ("Y-DIST \0") */
    sKk_0022B2(m, r);
    r->a[0] = 0x0061CBA4u;                                         /* 0x00CC9C lea.l $61cba4.l, a0 */
    d0w = (uint16_t)(rd16(m, a2 + 0x08u) - rd16(m, a3 + 0x08u));   /* 0x00CCA2..0x00CCA6 move.w $8(a2),d0 ; sub.w $8(a3),d0 */
    if ((int16_t)d0w < 0) {                                        /* 0x00CCAA bpl.b $ccae */
        d0w = (uint16_t)(0u - d0w);                                /* 0x00CCAC neg.w d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0000CCB2u);                                  /* 0x00CCAE jsr $2370.w */
    if (Kk_002370(m, r) < 0) return -1;

    push_word(m, r, 1u);                                           /* 0x00CCB2 move.w #$1, -(a7) */
    push_long(m, r, 0x0000CCBAu);                                  /* 0x00CCB6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
