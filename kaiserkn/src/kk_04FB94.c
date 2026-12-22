/* ROM 0x04FB94: task that scrolls a wavy line-effect table (A5+0x5F0A) and queues it to line RAM via 0x002C68/0x002CCE. */
#include "kk_auto.h"

/* ROM 0x002C92: find a free 0x12-byte DMA slot in A5-0x28C (leaves A0,A1 saved on the stack). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint16_t n = 0x000Fu;
    int found = 0;

    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002C92 move.l (a7)+,d1 */
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                      /* 0x002C98 move.l d1,-(a7) */
    r->a[0] = r->a[5] - 0x028Cu;                                   /* 0x002C9A lea.l -$28c(a5),a0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x002C9E moveq #$f,d1 */
    for (;;) {
        if (rd32(m, r->a[0]) == 0u) {                              /* 0x002CA0 tst.l (a0) ; beq.b $2cac */
            found = 1;
            break;
        }
        r->a[0] += 0x12u;                                          /* 0x002CA4 lea.l $12(a0),a0 */
        n = (uint16_t)(n - 1u);                                    /* 0x002CA8 dbra d1,$2ca0 */
        r->d[1] = set_word(r->d[1], n);
        if (n == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    return found;
}

/* ROM 0x002CAE: stamp the slot with the next non-zero sequence number. */
static void sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t seq;

    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    seq = (uint16_t)(rd16(m, r->a[5] - 0x016Cu) + 1u);             /* 0x002CB0 */
    r->d[1] = set_word(r->d[1], seq);                              /* 0x002CB4 */
    if (seq == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        r->d[1] = 1u;                                              /* 0x002CB8 moveq #$1,d1 */
        seq = 1u;
    }
    wr16(m, r->a[5] - 0x016Cu, seq);                               /* 0x002CBA */
    wr16(m, r->a[0], seq);                                         /* 0x002CBE */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */
}

/* ROM 0x002C68: queue a 0x002DAA block copy (A0 -> A1, count D0). */
static void sKk_002C68(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00002C6Au);                                  /* 0x002C68 bsr.b $2c92 */
    if (!sKk_002C92(m, r)) {                                       /* 0x002C6A bne.b $2c8c */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                 /* 0x002C8C movem.l (a7)+,a0-a1 */
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[7] += 4u;                                             /* 0x002C90 rts */
        return;
    }
    r->a[1] = 0x00002DAAu;                                         /* 0x002C6C lea.l $2daa(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002C70 */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7]));                    /* 0x002C74 */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));               /* 0x002C78 */
    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    sKk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002C80 */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[7] += 4u;                                                 /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
}

/* ROM 0x002CCE: queue a 0x002DE2 word fill (value D1 to A1, count D0). */
static void sKk_002CCE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[1]);                                      /* 0x002CCE move.l d1,-(a7) */
    push_long(m, r, 0x00002CD2u);                                  /* 0x002CD0 bsr.b $2c92 */
    if (!sKk_002C92(m, r)) {                                       /* 0x002CD2 bne.b $2cfa */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                 /* 0x002CFA movem.l (a7)+,a0-a1 */
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                 /* 0x002CFE */
        r->a[7] += 4u;                                             /* 0x002D02 rts */
        return;
    }
    r->a[1] = 0x00002DE2u;                                         /* 0x002CD4 lea.l $2de2(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002CD8 */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7] + 8u));               /* 0x002CDC */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));               /* 0x002CE2 */
    push_long(m, r, 0x00002CEAu);                                  /* 0x002CE8 bsr.b $2cae */
    sKk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002CEA */
    r->a[7] += 4u;                                                 /* 0x002CF0 addq.l #$4,a7 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002CF2 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002CF4 */
    r->a[7] += 4u;                                                 /* 0x002CF8 rts */
}

int Kk_04FB94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t n;

    switch (r->pc) {
    case 0x04FB94u: break;
    case 0x04FBE6u: goto L_4FBE6;
    case 0x04FC66u: goto L_4FC66;
    default: return -1;
    }

    r->d[7] = 0u;                                                  /* 0x04FB94 */
    r->d[4] = 0u;                                                  /* 0x04FB96 */
    r->a[2] = 0x00628000u;                                         /* 0x04FB98 */
    r->a[3] = 0x0062A000u;                                         /* 0x04FB9E */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7EF8u));            /* 0x04FBA4 */
    r->a[2] += (uint32_t)(int32_t)(int16_t)r->d[0];                /* 0x04FBA8 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)r->d[0];                /* 0x04FBAA */
    if (rd16(m, a5 + 0x5EA4u) != 0u)                               /* 0x04FBAC ; bne.w $4fc5e ; 0x04FBB0 bne.w $4fc5e */
        goto L_4FC5E;
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x04FBB4 */
    r->d[1] = 0x0000005Fu;                                         /* 0x04FBB8 */
    r->a[0] = a5 + 0x5F0Au;                                        /* 0x04FBBA */
    for (n = 0; n < 0x60u; n++) {                                  /* 0x04FBBE..0x04FBC0 */
        wr16(m, r->a[0], (uint16_t)r->d[0]);
        r->a[0] += 2u;
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);

L_4FBC4:
    push_long(m, r, 0x0004FBC8u);                                  /* 0x04FBC4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFu) + 0x80u)); /* 0x04FBC8..0x04FBCC */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                /* 0x04FBD0 */
    push_long(m, r, 0x0004FBD6u);                                  /* 0x04FBD2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0x0Fu) + 3u)); /* 0x04FBD6..0x04FBDA */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]);                /* 0x04FBDC */

L_4FBDE:
    push_word(m, r, 1u);                                           /* 0x04FBDE */
    push_long(m, r, 0x0004FBE6u);                                  /* 0x04FBE2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_4FBE6:
    r->a[7] += 2u;                                                 /* 0x04FBE6 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                /* 0x04FBE8 */
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x7EECu));            /* 0x04FBEA */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x04FBEE */
    if ((int16_t)r->d[4] >= 0x100) {                               /* 0x04FBF0 ; blt.b $4fc16 ; 0x04FBF4 blt.b $4fc16 */
        if ((int16_t)r->d[5] < 0x100) {                            /* 0x04FBF6 ; bge.b $4fbde ; 0x04FBFA bge.b $4fbde */
            r->a[1] = r->a[2];                                     /* 0x04FBFC */
            r->d[1] = set_word(r->d[1], 0x0080u);                  /* 0x04FBFE */
            r->d[0] = 0x5Fu;                                       /* 0x04FC02 */
            push_long(m, r, 0x0004FC08u);                          /* 0x04FC04 jsr $2cce.w */
            sKk_002CCE(m, r);
            r->a[1] = r->a[3];                                     /* 0x04FC08 */
            r->d[1] = set_word(r->d[1], 0x003Fu);                  /* 0x04FC0A */
            r->d[0] = 0x5Fu;                                       /* 0x04FC0E */
            push_long(m, r, 0x0004FC14u);                          /* 0x04FC10 jsr $2cce.w */
            sKk_002CCE(m, r);
        }
        goto L_4FBDE;                                              /* 0x04FC14 */
    }

    r->a[0] = a5 + 0x5FC8u;                                        /* 0x04FC16 */
    r->a[1] = a5 + 0x5FCAu;                                        /* 0x04FC1A */
    r->d[6] = 0x5Eu;                                               /* 0x04FC1E */
    for (n = 0; n < 0x5Fu; n++) {                                  /* 0x04FC20..0x04FC22 */
        r->a[0] -= 2u;
        r->a[1] -= 2u;
        wr16(m, r->a[1], rd16(m, r->a[0]));
    }
    r->d[6] = set_word(r->d[6], 0xFFFFu);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                /* 0x04FC26 */
    push_long(m, r, 0x0004FC2Cu);                                  /* 0x04FC28 jsr $dce.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] + 0xC0u) & 0xFFu)); /* 0x000DCE..0x000DD2 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x000DF6u + (uint32_t)(uint16_t)r->d[0] * 2u)); /* 0x000DD6 */
    r->a[7] += 4u;                                                 /* 0x000DDC rts */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]); /* 0x04FC2C */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x04FC2E */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] ^ 0x3Fu));      /* 0x04FC30 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                           /* 0x04FC34 */
    r->a[0] += 2u;
    if ((int16_t)r->d[5] >= 0x100) {                               /* 0x04FC36 ; blt.b $4fc48 ; 0x04FC3A blt.b $4fc48 */
        r->a[1] = r->a[2];                                         /* 0x04FC3C */
        r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x5EA6u));        /* 0x04FC3E */
        r->d[0] = 0x5Fu;                                           /* 0x04FC42 */
        push_long(m, r, 0x0004FC48u);                              /* 0x04FC44 jsr $2cce.w */
        sKk_002CCE(m, r);
    }
    r->a[0] = a5 + 0x5F0Au + (uint32_t)((int32_t)(int16_t)r->d[4] * 2); /* 0x04FC48 */
    r->a[1] = r->a[3];                                             /* 0x04FC4E */
    r->d[0] = 0x5Fu;                                               /* 0x04FC50 */
    push_long(m, r, 0x0004FC56u);                                  /* 0x04FC52 jsr $2c68.w */
    sKk_002C68(m, r);
    {
        uint32_t s = (r->d[7] & 0xFFu) + (r->d[3] & 0xFFu);        /* 0x04FC56 add.b d3,d7 */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (s & 0xFFu);
        if (s < 0x100u)                                            /* 0x04FC58 bcc.b $4fbde */
            goto L_4FBDE;
    }
    goto L_4FBC4;                                                  /* 0x04FC5A */

L_4FC5E:
    push_word(m, r, 1u);                                           /* 0x04FC5E */
    push_long(m, r, 0x0004FC66u);                                  /* 0x04FC62 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_4FC66:
    r->a[7] += 2u;                                                 /* 0x04FC66 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                /* 0x04FC68 */
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x7EECu));            /* 0x04FC6A */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x04FC6E */
    if ((int16_t)r->d[4] >= 0x100) {                               /* 0x04FC70 ; blt.b $4fc8a ; 0x04FC74 blt.b $4fc8a */
        if ((int16_t)r->d[5] >= 0x100)                             /* 0x04FC76 ; bge.b $4fc5e ; 0x04FC7A bge.b $4fc5e */
            goto L_4FC5E;
        r->a[1] = r->a[2];                                         /* 0x04FC7C */
        r->d[1] = set_word(r->d[1], 0x0080u);                      /* 0x04FC7E */
        r->d[0] = 0x5Fu;                                           /* 0x04FC82 */
        push_long(m, r, 0x0004FC88u);                              /* 0x04FC84 jsr $2cce.w */
        sKk_002CCE(m, r);
        goto L_4FC5E;                                              /* 0x04FC88 */
    }
    if ((int16_t)r->d[5] >= 0x100) {                               /* 0x04FC8A ; blt.b $4fc5e ; 0x04FC8E blt.b $4fc5e */
        r->a[1] = r->a[2];                                         /* 0x04FC90 */
        r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x5EA6u));        /* 0x04FC92 */
        r->d[0] = 0x5Fu;                                           /* 0x04FC96 */
        push_long(m, r, 0x0004FC9Cu);                              /* 0x04FC98 jsr $2cce.w */
        sKk_002CCE(m, r);
    }
    goto L_4FC5E;                                                  /* 0x04FC9C */
}
