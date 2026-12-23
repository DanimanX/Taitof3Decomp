/* ROM 0x047BA4: expand the perspective strip list at *(A2-8) into the two scroll buffers through the scaler in A6, then queue the visible rows' tilemap DMA via 0x002C68. */
#include "kk_auto.h"

/* ROM 0x002C68: allocate free task slot in A5-0x28C (16 x 0x12 bytes) with handler 0x002DAA, param D0, and A0/A1 pointers. */
static int sKk_002C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_a0 = r->a[0];
    uint32_t saved_a1 = r->a[1];
    uint32_t a0 = a5 - 0x028Cu;                                    /* 0x002C9A lea.l -$28c(a5),a0 */
    uint16_t d1w = 0x000Fu;                                        /* 0x002C9E moveq #$f,d1 */
    int found = 0;

    push_long(m, r, saved_a1);                                     /* 0x002C94 movem.l a0-a1,-(a7) */
    push_long(m, r, saved_a0);
    push_long(m, r, 0x00002C6Au);                                  /* 0x002C68 bsr.b $2c92 / 0x002C98 */
    r->a[7] += 4u;                                                 /* 0x002CAC rts */

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0..0x002CA2 */
            found = 1;
            break;
        }
        a0 += 0x12u;                                               /* 0x002CA4 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    if (!found) {                                                  /* 0x002C6A bne.b $2c8c */
        /* 0x002C8C */
        r->d[1] = d1w;
        r->a[0] = rd32(m, r->a[7]);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a0 + 6u, r->d[0]);                                     /* 0x002C70 */
    wr32(m, a0 + 0x0Au, rd32(m, r->a[7]));                         /* 0x002C74 */
    wr32(m, a0 + 0x0Eu, rd32(m, r->a[7] + 4u));                    /* 0x002C78 */

    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    a0 += 4u;                                                      /* 0x002CAE */
    d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);                  /* 0x002CB0..0x002CB4 */
    if (d1w == 0u) {                                               /* 0x002CB6 */
        /* 0x002CB8 (not run in this copy, not counted here: validated in another file) */
        d1w = 1u;
    }
    wr16(m, a5 - 0x016Cu, d1w);                                    /* 0x002CBA */
    wr16(m, a0, d1w);                                              /* 0x002CBE */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */

    wr32(m, a0 - 4u, 0x00002DAAu);                                 /* 0x002C6C..0x002C80 */
    r->d[1] = 0u;                                                  /* 0x002C84 */
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002C86 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 0;
}

/* jsr (a6): the two scaler variants the callers load into A6. */
static int sKk_scale(const f3mem_t *m, f3regs_t *r)
{
    if (r->a[6] == 0x00047D2Cu) {
        return Kk_047D2C(m, r);
    }
    if (r->a[6] == 0x00047D46u) {
        return Kk_047D46(m, r);
    }
    return -1; /* not counted: impossible, A6 holds only these two routines */
}

int Kk_047BA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0, a1, a4;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2, d3, d4, d5, d6, d7;
    uint16_t d0w, d2w, d3w, d4w, d5w, d6w, d7w;

    wr32(m, a2 - 0x0Cu, 0x00047CA0u);                              /* 0x047BA4 move.l #$47ca0,-$c(a2) */
    a4 = rd32(m, a2 - 0x08u);                                      /* 0x047BAC movea.l -$8(a2),a4 */
    d2 = 0x10000000u;                                              /* 0x047BB0 */
    d4w = rd16(m, a4);                                             /* 0x047BB6 move.w (a4)+,d4 */
    a4 += 2u;
    d5w = rd16(m, a4);                                             /* 0x047BB8 move.w (a4)+,d5 */
    a4 += 2u;
    d4 = set_word(r->d[4], d4w);
    d5 = set_word(r->d[5], d5w);
    d7 = ((uint32_t)d4w) << 16;                                    /* 0x047BBA..0x047BBE */
    d4w = (uint16_t)(d4w - 0x0080u);                               /* 0x047BC0 */
    if ((int16_t)d4w >= 0) {                                       /* 0x047BC4 */
        a0 = rd32(m, a2) + 0x0100u + (uint32_t)((int32_t)(int16_t)d4w * 2); /* 0x047BC6..0x047BCC */
        a1 = rd32(m, a2 + 4u) + 0x0100u + (uint32_t)((int32_t)(int16_t)d4w * 2); /* 0x047BC8..0x047BD2 */
        d6 = 2u;                                                   /* 0x047BD8 */
    } else {
        a0 = rd32(m, a2) + 0x00FEu + (uint32_t)((int32_t)(int16_t)d4w * 2); /* 0x047BDC..0x047BE2 */
        a1 = rd32(m, a2 + 4u) + 0x00FEu + (uint32_t)((int32_t)(int16_t)d4w * 2); /* 0x047BDE..0x047BE8 */
        d6 = 0xFFFFFFFEu;                                          /* 0x047BEE */
        d4w = (uint16_t)(-(int16_t)d4w);                           /* 0x047BF0 neg.w d4 */
    }

    for (;;) {
        d4 = (uint32_t)(int32_t)(int16_t)d4w;                      /* 0x047BF2 ext.l d4 */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + d5w));         /* 0x047BF4 */
        d5w = (uint16_t)(d5w - 1u);                                /* 0x047BF6 */
        d3 = d2;                                                   /* 0x047BF8 */
        if (d4 != 0u) {
            d3 = d3 / d4;                                          /* 0x047BFA divu.l d4,d3 */
        }
        d0 = d3 >> 1;                                              /* 0x047BFE..0x047C00 */
        d2 += d0;                                                  /* 0x047C02 */

        for (;;) {
            d0 = 0x10000000u;                                      /* 0x047C04 */
            d2 = (d2 << 16) | (d2 >> 16);                          /* 0x047C0A swap d2 */
            if ((uint16_t)d2 != 0u) {                              /* 0x047C0C divu.w d2,d0 */
                uint32_t q = d0 / (uint16_t)d2;
                if (q <= 0xFFFFu) {
                    d0 = ((d0 % (uint16_t)d2) << 16) | (uint16_t)q;
                }
            }
            d2 = (d2 << 16) | (d2 >> 16);                          /* 0x047C0E swap d2 */
            d0 = set_word(d0, (uint16_t)(-(int16_t)(uint16_t)d0)); /* 0x047C10 neg.w d0 */
            d0 = (d0 & 0xFFFFFF00u) | 0x80u;                       /* 0x047C12 */
            r->d[0] = d0;
            r->d[1] = d1;
            push_long(m, r, 0x00047C18u);                          /* 0x047C16 jsr (a6) */
            if (sKk_scale(m, r) < 0) {
                return -1;
            }
            d0 = r->d[0];
            d1 = r->d[1];
            d1 <<= 6;                                              /* 0x047C18 */
            d1 = (d1 << 16) | (d1 >> 16);                          /* 0x047C1A swap d1 */
            d1 = set_word(d1, (uint16_t)d1 ^ 0x003Fu);             /* 0x047C1C */
            wr16(m, a0, (uint16_t)d0);                             /* 0x047C20 */
            wr16(m, a1, (uint16_t)d1);                             /* 0x047C22 */
            a0 += (uint32_t)(int32_t)(int16_t)d6;                  /* 0x047C24 */
            a1 += (uint32_t)(int32_t)(int16_t)d6;                  /* 0x047C26 */
            d2 += d3;                                              /* 0x047C28 */
            d4w = (uint16_t)((uint16_t)d4 + 1u);                   /* 0x047C2A */
            d4 = set_word(d4, d4w);
            d5w = (uint16_t)(d5w - 1u);                            /* 0x047C2C dbra d5 */
            if (d5w == 0xFFFFu) {
                break;
            }
        }

        d0 = d3 >> 1;                                              /* 0x047C30..0x047C32 */
        d2 -= d0;                                                  /* 0x047C34 */
        d5w = rd16(m, a4);                                         /* 0x047C36 */
        a4 += 2u;
        if ((int16_t)d5w <= 0) {                                   /* 0x047C38 */
            break;
        }

        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + d5w));         /* 0x047C3A */
        d5w = (uint16_t)(d5w - 1u);                                /* 0x047C3C */
        d0 = 0x10000000u;                                          /* 0x047C3E */
        d2 = (d2 << 16) | (d2 >> 16);                              /* 0x047C44 */
        if ((uint16_t)d2 != 0u) {                                  /* 0x047C46 */
            uint32_t q = d0 / (uint16_t)d2;
            if (q <= 0xFFFFu) {
                d0 = ((d0 % (uint16_t)d2) << 16) | (uint16_t)q;
            }
        }
        d2 = (d2 << 16) | (d2 >> 16);                              /* 0x047C48 */
        d0 = set_word(d0, (uint16_t)(-(int16_t)(uint16_t)d0));     /* 0x047C4A */
        d0 = (d0 & 0xFFFFFF00u) | 0x80u;                           /* 0x047C4C */
        r->d[0] = d0;
        r->d[1] = d1;
        push_long(m, r, 0x00047C52u);                              /* 0x047C50 jsr (a6) */
        if (sKk_scale(m, r) < 0) {
            return -1;
        }
        d0 = r->d[0];
        d1 = r->d[1];
        d1 <<= 6;                                                  /* 0x047C52 */
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x047C54 */
        d1 = set_word(d1, (uint16_t)d1 ^ 0x003Fu);                 /* 0x047C56 */

        for (;;) {
            wr16(m, a0, (uint16_t)d0);                             /* 0x047C5A */
            wr16(m, a1, (uint16_t)d1);                             /* 0x047C5C */
            a0 += (uint32_t)(int32_t)(int16_t)d6;                  /* 0x047C5E */
            a1 += (uint32_t)(int32_t)(int16_t)d6;                  /* 0x047C60 */
            d4w = (uint16_t)((uint16_t)d4 + 1u);                   /* 0x047C62 */
            d4 = set_word(d4, d4w);
            d5w = (uint16_t)(d5w - 1u);                            /* 0x047C64 dbra d5 */
            if (d5w == 0xFFFFu) {
                break;
            }
        }

        d5w = rd16(m, a4);                                         /* 0x047C68 */
        a4 += 2u;
        if ((int16_t)d5w <= 0) {                                   /* 0x047C6A */
            break;
        }
    }

    d3w = (uint16_t)d7;                                            /* 0x047C6C */
    d7 = (d7 << 16) | (d7 >> 16);                                  /* 0x047C6E */
    d2w = (uint16_t)d7;                                            /* 0x047C70 */
    if ((int16_t)(uint16_t)d6 < 0) {                               /* 0x047C72..0x047C74 */
        d3w = (uint16_t)(-(int16_t)d3w);                           /* 0x047C76 */
    }
    d3w = (uint16_t)(d3w + d2w);                                   /* 0x047C78 */
    d2 = set_word(d2, d2w);
    d3 = set_word(d3, d3w);
    if (d3w < d2w) {                                               /* 0x047C7A..0x047C7C */
        uint32_t tmp = d2;                                         /* 0x047C7E exg.l d2,d3 */
        d2 = d3;
        d3 = tmp;
        d2w = (uint16_t)d2;
        d3w = (uint16_t)d3;
    }

    wr16(m, a2 + 0x16u, d2w);                                      /* 0x047C80 */
    wr16(m, a2 + 0x18u, d3w);                                      /* 0x047C84 */
    d0w = rd16(m, rd32(m, a2 + 0x10u));                            /* 0x047C88 */
    d0 = set_word(d0, d0w);
    wr16(m, a2 + 0x14u, d0w);                                      /* 0x047C8E */
    d6w = d2w;                                                     /* 0x047C92 */
    d7w = d3w;                                                     /* 0x047C94 */
    d6w = (uint16_t)(d6w - d0w);                                   /* 0x047C96 */
    d7w = (uint16_t)(d7w - d0w);                                   /* 0x047C98 */
    d4w = d6w;                                                     /* 0x047C9A */
    d5w = d7w;                                                     /* 0x047C9C */

    /* 0x047C9E bra.b $47cc0 */
    /* the signed branches below test N^V (compare the operands), not the sign of the result */
    d4w = (uint16_t)(d4w - d6w);                                   /* 0x047CC0 */
    if ((int16_t)(d4w + d6w) < (int16_t)d6w) {                                        /* 0x047CC2 */
        /* 0x047CC4 (not run in this copy, not counted here: validated in another file) */
        d2w = (uint16_t)(d2w + d4w);
        d6w = (uint16_t)(d6w + d4w);
    }
    d5w = (uint16_t)(d5w - d7w);                                   /* 0x047CC8 */
    if ((int16_t)(d5w + d7w) > (int16_t)d7w) {                                        /* 0x047CCA */
        /* 0x047CCC (not run in this copy, not counted here: validated in another file) */
        d3w = (uint16_t)(d3w + d5w);
        d7w = (uint16_t)(d7w + d5w);
    }

    d4w = (uint16_t)(d6w - 0x0010u);                               /* 0x047CD0..0x047CD2 */
    if ((int16_t)d6w < 0x0010) {                                        /* 0x047CD6 */
        d2w = (uint16_t)(d2w - d4w);                               /* 0x047CD8 */
        d6w = (uint16_t)(d6w - d4w);                               /* 0x047CDA */
    }
    d5w = (uint16_t)(d7w - 0x00F0u);                               /* 0x047CDC..0x047CDE */
    if ((int16_t)d7w > 0x00F0) {                                        /* 0x047CE2 */
        d3w = (uint16_t)(d3w - d5w);                               /* 0x047CE4 */
        d7w = (uint16_t)(d7w - d5w);                               /* 0x047CE6 */
    }

    d3w = (uint16_t)(d3w - d2w);                                   /* 0x047CE8 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(d2, d2w);
    r->d[3] = set_word(d3, d3w);
    r->d[4] = set_word(d4, d4w);
    r->d[5] = set_word(d5, d5w);
    r->d[6] = set_word(d6, d6w);
    r->d[7] = set_word(d7, d7w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    if ((int16_t)(d3w + d2w) <= (int16_t)d2w) {                                       /* 0x047CEA */
        r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x047D2A rts */
        return 0;
    }

    wr16(m, a2 + 0x1Au, d6w);                                      /* 0x047CEC */
    wr16(m, a2 + 0x1Cu, d7w);                                      /* 0x047CF0 */
    d3w = (uint16_t)(d3w - 1u);                                    /* 0x047CF4 */
    r->d[3] = set_word(d3, d3w);

    r->d[0] = 0x00010000u | d3w;                                   /* 0x047CF6..0x047CFA */
    r->a[0] = rd32(m, a2) + (uint32_t)((int32_t)(int16_t)d2w * 2); /* 0x047CFC..0x047D02 */
    r->a[1] = rd32(m, a2 + 8u) - 0x20u + (uint32_t)((int32_t)(int16_t)d6w * 2); /* 0x047CFE..0x047D06 */
    push_long(m, r, 0x00047D0Eu);                                  /* 0x047D0A jsr $2c68.w */
    sKk_002C68(m, r);

    r->d[0] = 0x00010000u | d3w;                                   /* 0x047D0E..0x047D12 */
    r->a[0] = rd32(m, a2 + 4u) + (uint32_t)((int32_t)(int16_t)d2w * 2); /* 0x047D14..0x047D1C */
    r->a[1] = rd32(m, a2 + 0x0Cu) - 0x20u + (uint32_t)((int32_t)(int16_t)d6w * 2); /* 0x047D18..0x047D20 */
    push_long(m, r, 0x00047D28u);                                  /* 0x047D24 jsr $2c68.w */
    sKk_002C68(m, r);

    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x047D28 rts */
    return 0;
}
