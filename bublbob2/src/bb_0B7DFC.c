/* ROM 0x0B7DFC: spawn a radial fan of type-0x17 projectiles/enemies from A6
 * using angle step table 0x0B83D8[A5+0x6D3C & 0x1F] until angle A5+0x6E1C
 * exceeds 0x80 (or enemy slots fill up), then play sound 0x53 via 0x0F42E6
 * unless muted.
 * fixed: the inline 0x0B05F2/0x0B7DFC push_movem masks were transposed (d/a bits), so every saved register landed at the wrong address; now 0x5EFF / 0x01C3 and d1 is live for the callee frame.
 */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);                    /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                                     /* 0x0174C2 */

    wr32(m, sp - 16u, r->d[0]); wr32(m, sp - 12u, r->d[1]); /* 0x0174B2 movem.l */
    wr32(m, sp - 8u, r->d[2]); wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {                      /* 0x0174C4 */
            wr8(m, a0, 0u); wr8(m, a0 + 1u, 0u);          /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 2u, 0u); wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);                         /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);               /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;             /* 0x0174F0 */
        d2 += 1u;                                         /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);                         /* 0x0174F4 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                        /* 0x0174FC rts */
}

/* ROM 0x0B7E82: initialize spawned projectile/enemy A6 (type 0x17). */
static int h_0B7E82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0, d3, d4;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));  /* 0x0B7E82 */
    wr8(m, a6 + 3u, 0x80u);                               /* 0x0B7E88 */
    wr8(m, a6 + 0x0Fu, 1u);                               /* 0x0B7E8E */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 0x10u)); /* 0x0B7E94 */
    wr16(m, a6 + 4u, 0x0C32u);                            /* 0x0B7EA0 */
    wr16(m, a6 + 0x18u, 0x1111u);                         /* 0x0B7EA6 */
    wr16(m, a6 + 0x16u, 0u);                              /* 0x0B7EAC */
    push_word(m, r, rd16(m, a5 + 0x6E1Cu));               /* 0x0B7EB0 */
    push_word(m, r, 0x0200u);                             /* 0x0B7EB4 */
    push_long(m, r, 0u);                                  /* 0x0B7EB8 */
    push_long(m, r, 0u);                                  /* 0x0B7EBE */
    push_long(m, r, 0x000B7ECAu);                         /* 0x0B7EC4 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d3 = rd32(m, r->a[7] + 4u);                           /* 0x0B7ECA */
    d4 = rd32(m, r->a[7]);                                /* 0x0B7ECE */
    r->a[7] += 0x0Cu;                                     /* 0x0B7ED0 */
    a0 = rd32(m, a5 + 0x6CFCu);                           /* 0x0B7ED4 */
    r->a[0] = a0;
    if (rd8(m, a0 + 3u) & 1u)                             /* 0x0B7ED8-0x0B7EDE */
        d3 = (uint32_t)(-(int32_t)d3);                    /* 0x0B7EE0 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d3);              /* 0x0B7EE2 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d4);        /* 0x0B7EE6 */
    d3 = (uint32_t)((int32_t)d3 >> 2);                    /* 0x0B7EEA */
    d4 = (uint32_t)((int32_t)d4 >> 2);                    /* 0x0B7EEC */
    r->d[3] = d3; r->d[4] = d4;
    wr32(m, a6 + 0x68u, d3);                              /* 0x0B7EEE */
    wr32(m, a6 + 0x6Cu, d4);                              /* 0x0B7EF2 */
    wr16(m, a6 + 0x64u, rd16(m, a5 + 0x6E1Eu));           /* 0x0B7EF6 */
    wr8(m, a6 + 0x64u, 6u);                               /* 0x0B7EFC */
    wr32(m, a6 + 0x26u, 0x000B6B0Cu);                     /* 0x0B7F02 */
    wr32(m, a6 + 0x2Au, 0x000B6B0Cu);                     /* 0x0B7F0A */
    wr16(m, a6 + 0x2Eu, 0u);                              /* 0x0B7F12 */
    push_long(m, r, a6);                                  /* 0x0B7F16 */
    push_word(m, r, 4u);                                  /* 0x0B7F18 */
    push_long(m, r, 0x000B7F22u);                         /* 0x0B7F1C jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0B7F22 */
    r->a[7] += 4u;                                        /* 0x0B7F26 rts */
    return 0;
}

/* ROM 0x0B05F2: allocate an enemy slot at A5-0x3EB8 and initialize it with
 * type SP+8 at position (SP+6, SP+4); carry set if full. */
static int h_0B05F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a0, a2, a3;
    uint32_t sv[13];
    uint16_t d1 = rd16(m, sp + 8u);
    int k = 0;

    for (int i = 0; i < 8; i++) sv[k++] = r->d[i];
    for (int i = 1; i <= 4; i++) sv[k++] = r->a[i];
    sv[k++] = r->a[6];
    push_movem(m, r, 0x5EFFu);                            /* 0x0B05F2 movem.l d0-d7/a1-a4/a6,-(a7) */
    push_long(m, r, a5 - 0x3EB8u);                        /* 0x0B05F6 */
    push_word(m, r, 0x80u);                               /* 0x0B05FA */
    push_word(m, r, 0x0Fu);                               /* 0x0B05FE */
    push_long(m, r, 0u);                                  /* 0x0B0602 */
    push_long(m, r, 0x000B060Eu);                         /* 0x0B0608 jsr 0x0174B2 */
    h_0174B2(m, r);
    a0 = rd32(m, r->a[7]);                                /* 0x0B060E */
    r->a[0] = a0;
    r->a[7] += 0x0Cu;                                     /* 0x0B0610 */
    if (a0 == 0u) {                                       /* 0x0B0614-0x0B061A */
        k = 0;
        for (int i = 0; i < 8; i++) r->d[i] = sv[k++];
        for (int i = 1; i <= 4; i++) r->a[i] = sv[k++];
        r->a[6] = sv[k++];
        r->sr |= 1u;                                      /* 0x0B0696 */
        r->a[7] = sp + 4u;                                /* 0x0B069A rts */
        return 0;
    }
    wr32(m, a0, 0u);                                      /* 0x0B061C */
    r->d[1] = set_word(r->d[1], d1);                      /* 0x0B0622 move.w $3c(a7),d1 */
    wr8(m, a0, 0x84u);                                    /* 0x0B061E */
    wr16(m, a0 + 8u, 0u);                                 /* 0x0B0626 */
    wr16(m, a0 + 0x0Cu, 0u);                              /* 0x0B062A */
    wr16(m, a0 + 6u, rd16(m, sp + 6u));                   /* 0x0B062E */
    wr16(m, a0 + 0x0Au, rd16(m, sp + 4u));                /* 0x0B0634 */
    wr32(m, a0 + 0x22u, rd32(m, 0x00051BD4u + (uint32_t)(int32_t)(int16_t)d1 * 8u)); /* 0x0B063A */
    a3 = rd32(m, 0x00051BD0u + (uint32_t)(int32_t)(int16_t)d1 * 8u); /* 0x0B0644 */
    a2 = rd32(m, a3);                                     /* 0x0B064C */
    a3 += 4u;
    wr32(m, a0 + 0x32u, a3);                              /* 0x0B064E */
    push_long(m, r, r->a[6]);                             /* 0x0B0652 movem.l a0/a6,-(a7) */
    push_long(m, r, a0);
    r->a[6] = a0;                                         /* 0x0B0656 */
    r->a[1] = d1; r->a[2] = a2; r->a[3] = a3;
    if (a2 != 0x000B7E82u)
        return -1;
    push_long(m, r, 0x000B065Au);                         /* 0x0B0658 jsr (a2) */
    if (h_0B7E82(m, r) < 0)
        return -1;
    a0 = rd32(m, r->a[7]);                                /* 0x0B065A movem.l (a7)+,a0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[0] = a0;
    push_long(m, r, a0);                                  /* 0x0B065E */
    push_word(m, r, rd16(m, a0 + 0x3Eu));                 /* 0x0B0660 */
    push_long(m, r, 0x000B066Au);                         /* 0x0B0664 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0B066A */
    wr16(m, a0 + 0x54u, rd16(m, a0 + 0x3Eu));             /* 0x0B066E */
    wr32(m, a0 + 0x40u, 0u);                              /* 0x0B0674 */
    push_long(m, r, a0);                                  /* 0x0B067C */
    push_long(m, r, 0x000B0684u);                         /* 0x0B067E jsr 0x01B34E */
    if (Bb_01B34E(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                        /* 0x0B0684 */
    k = 0;
    for (int i = 0; i < 8; i++) r->d[i] = sv[k++];
    for (int i = 1; i <= 4; i++) r->a[i] = sv[k++];
    r->a[6] = sv[k++];
    r->sr &= ~1u;                                         /* 0x0B068C */
    r->a[7] = sp + 4u;                                    /* 0x0B0690 rts */
    return 0;
}

int Bb_0B7DFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a6 = r->a[6];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv6 = r->d[6], sv7 = r->d[7], sva0 = r->a[0];
    uint16_t idx, step, cur;

    push_movem(m, r, 0x01C3u);                            /* 0x0B7DFC movem.l d0-d1/d6-d7/a0,-(a7) */
    wr16(m, a5 + 0x6E1Cu, 0u);                            /* 0x0B7E00 */
    wr16(m, a5 + 0x6E1Eu, 1u);                            /* 0x0B7E04 */
    idx = rd16(m, a5 + 0x6D3Cu) & 0x1Fu;                  /* 0x0B7E0A-0x0B7E0E */
    step = rd16(m, 0x000B83D8u + (uint32_t)idx * 2u);     /* 0x0B7E12 */
    r->d[7] = set_word(r->d[7], step);
    for (;;) {
        uint16_t y = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x10u); /* 0x0B7E18-0x0B7E1C */
        r->d[0] = set_word(r->d[0], y);                   /* move.w into d0 stays live for the callees */

        push_word(m, r, 0x17u);                           /* 0x0B7E20 */
        push_word(m, r, rd16(m, a6 + 6u));                /* 0x0B7E24 */
        push_word(m, r, y);                               /* 0x0B7E28 */
        push_long(m, r, 0x000B7E30u);                     /* 0x0B7E2A jsr 0x0B05F2 */
        if (h_0B05F2(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                    /* 0x0B7E30 */
        if (r->sr & 1u)                                   /* 0x0B7E34 bcs 0x0B7E7C */
            goto out;
        wr16(m, a5 + 0x6E1Eu, (uint16_t)(rd16(m, a5 + 0x6E1Eu) + 1u)); /* 0x0B7E38 */
        cur = (uint16_t)(rd16(m, a5 + 0x6E1Cu) + step);   /* 0x0B7E3C */
        wr16(m, a5 + 0x6E1Cu, cur);
        if ((int16_t)cur > 0x0080)                        /* 0x0B7E40-0x0B7E46 */
            break;
    }
    if (rd8(m, a5 - 0x7E62u) == 0u &&                     /* 0x0B7E48 */
        rd8(m, a5 + 0x21Cu) != 0u &&                      /* 0x0B7E4E */
        rd8(m, a5 - 0x326Bu) != 2u)                       /* 0x0B7E54 */
        goto out;                                         /* 0x0B7E5C-0x0B7E68 0x53 != 0x8B */
    wr16(m, a5 - 0x32B4u, 0x53u);                         /* 0x0B7E6A */
    push_word(m, r, 0x53u);                               /* 0x0B7E70 */
    push_long(m, r, 0x000B7E7Au);                         /* 0x0B7E74 jsr 0x0F42E6 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                        /* 0x0B7E7A */
out:
    r->d[0] = sv0; r->d[1] = sv1; r->d[6] = sv6; r->d[7] = sv7; r->a[0] = sva0; /* 0x0B7E7C */
    r->a[7] = sp + 4u;                                    /* 0x0B7E80 rts */
    return 0;
}
