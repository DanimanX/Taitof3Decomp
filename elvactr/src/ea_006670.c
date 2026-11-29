/* ROM 0x006670: backup-RAM (0x4001F0) validation against the ROM defaults at
 * 0x1744A8 — it checks the five-byte tag, the 0x19276 word pair, the checksum
 * via 0x0060F8 and the two player-record words, and returns -1 in D0 when any
 * of them changed. The screen rebuild that follows a change needs 0x004E38
 * (and its 0x004F82/0x00508A callees), which are not translated yet, so that
 * path returns -1. */
#include "ea_auto.h"

/* 0x0060F8: checksum the len-byte block at arg1 — sum its words into D3, then
 * replace the trailing word with -D3 and return D0.w = D3 + that word (zero
 * when the record is intact). D2/D3 are saved; A0, A1 and D1 are not. */
static void h_0060F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];                           /* (a7) = return address */
    uint32_t a1 = rd32(m, sp0 + 4u);                  /* 0x0060FC movea.l $c(a7) */
    uint32_t len = rd32(m, sp0 + 8u);                 /* 0x00610C move.l $10(a7) */
    uint32_t d3 = 0, d2 = 0, d0;
    uint32_t a0;

    r->a[7] = sp0 - 8u;                               /* 0x0060F8 push d3, push d2 */
    wr32(m, r->a[7] + 0u, r->d[3]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    d0 = len;
    if ((int32_t)d0 < 0)                              /* 0x006110 bpl */
        d0 += 1u;
    d0 = (uint32_t)((int32_t)d0 >> 1);                /* 0x006114 asr.l */
    d0 -= 1u;                                         /* 0x006116 */
    while ((int32_t)d2 < (int32_t)d0) {                /* 0x00611A blt */
        d3 = (d3 & 0xFFFF0000u) |
             (uint16_t)((d3 & 0xFFFFu) + rd16(m, a1 + d2 * 2u)); /* 0x006106 */
        d2 += 1u;                                     /* 0x00610A */
    }
    a0 = (uint32_t)(d3 & 0xFFFFu);                    /* 0x00611C movea.w d3,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + d2 * 2u); /* 0x00611E */
    d0 = a0 & 0xFFFFu;                                /* 0x006124..0x006126 */
    {
        uint32_t d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d3;
        d1 = (uint32_t)(-(int32_t)d1);                /* 0x006128..0x00612C */
        wr16(m, a1 + d2 * 2u, (uint16_t)d1);          /* 0x00612E */
        r->d[1] = d1;
    }
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, r->a[7] + 4u);                  /* 0x006132 pop d2 */
    r->d[3] = rd32(m, r->a[7] + 0u);                  /* 0x006134 pop d3 */
    r->a[7] = sp0 + 12u;                              /* frame + rts */
}

int Ea_006670(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 32u;                      /* 0x006670 movem.l (8 regs) */
    uint32_t a2, a3, a4, d2, d3, d4, d5, d6, d0, d1;

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->d[3]);
    wr32(m, sp + 8u, r->d[4]);
    wr32(m, sp + 12u, r->d[5]);
    wr32(m, sp + 16u, r->d[6]);
    wr32(m, sp + 20u, r->a[2]);
    wr32(m, sp + 24u, r->a[3]);
    wr32(m, sp + 28u, r->a[4]);

    a2 = 0x004001F0u;                                 /* 0x006674 */
    a3 = 0x001744A8u;                                 /* 0x00667A */
    a4 = 0x000064D4u;                                 /* 0x006680 */
    d3 = 0x00006354u;                                 /* 0x006686 */
    d4 = 0x0040013Eu;                                 /* 0x00668C */
    d5 = 0x000063EAu;                                 /* 0x006692 */
    d6 = 0x000065C4u;                                 /* 0x006698 */
    d2 = 0u;                                          /* 0x00669E moveq #0,d2 */

    /* 0x0066A0..0x0066CC: the five-byte tag must match the ROM copy. */
    if (rd8(m, a2 + 0u) != rd8(m, a3 + 0u) ||
        rd8(m, a2 + 1u) != rd8(m, a3 + 1u) ||
        rd8(m, a2 + 2u) != rd8(m, a3 + 2u) ||
        rd8(m, a2 + 3u) != rd8(m, a3 + 3u) ||
        rd8(m, a2 + 4u) != rd8(m, a3 + 4u)) {
        /* 0x0066CE jsr $6614 ; 0x0066D2 jsr $1014C: the 0x6614 chain and the
         * 0x1014C machine reset are not translated. */
        return -1;
    }

    /* 0x0066D8 move.b $5(a2),d0 ; extb.l d0 ; movea.l d0,a0 */
    d0 = (uint32_t)(int32_t)(int8_t)rd8(m, a2 + 5u);
    {
        uint32_t a0 = d0;
        d0 = set_word(d0, rd16(m, 0x001FFFFEu));      /* 0x0066E0 */
        d1 = 0u;                                      /* 0x0066E6 moveq #0,d1 */
        d1 = (d1 & 0xFFFFFF00u) | (d0 & 0x00FFu);     /* 0x0066E8 move.b d0,d1 */
        if (a0 != d1) {                               /* 0x0066EA cmpa.l/beq */
            /* 0x0066EE jsr $63ac ; jsr $63ea ; jsr $64d4 ; jsr $65c4 */
            return -1;
        }
    }

    /* 0x0066FE: verify the 0x20-byte player record at 0x4001F0. */
    push_long(m, r, 0x00000020u);                     /* 0x0066FE pea.l $20.w */
    push_long(m, r, a2);                              /* 0x006702 */
    push_long(m, r, 0x006708u);                       /* 0x006704 jsr $60f8 */
    h_0060F8(m, r);
    r->a[7] += 8u;                                    /* 0x006708 addq.l #8,a7 */
    if (r->d[0] != 0) {                               /* 0x00670A tst.l/beq */
        /* 0x00670E jsr $63ac ; jsr $63ea ; jsr $64d4 */
        return -1;
    }

    /* 0x00671A: the 0x19276 word pair must match. */
    d0 = 0u;                                          /* 0x00671A moveq #0,d0 */
    d0 = set_word(d0, rd16(m, a2 + 6u));              /* 0x00671C */
    d0 = (d0 << 16) | (d0 >> 16);                     /* 0x006720 swap */
    d0 = set_word(d0, 0u);                            /* 0x006722 clr.w */
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) |
                                 rd16(m, a2 + 8u)));  /* 0x006724 or.w */
    r->d[0] = d0;
    if (d0 != 0x00019276u) {                          /* 0x006728 beq */
        /* 0x006730 jsr $63ea ; jsr $64d4 ; jsr $65c4 */
        return -1;
    }

    /* 0x00673C: the two record words at 0x174544/0x174545. */
    d0 = 0u;                                          /* 0x00673C moveq #0,d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2 + 0x12u);     /* 0x00673E */
    d1 = 0u;                                          /* 0x006742 move.b */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x00174544u);
    d1 = (uint32_t)(int32_t)(int8_t)(d1 & 0xFFu);     /* 0x006748 extb.l */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1) {                                   /* 0x00674C bne */
        /* 0x006760 jsr $64d4 ; jsr $6354 */
        return -1;
    }
    d0 = 0u;
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2 + 0x13u);     /* 0x00674E */
    d1 = 0u;
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x00174545u);    /* 0x006754 */
    d1 = (uint32_t)(int32_t)(int8_t)(d1 & 0xFFu);     /* 0x00675A extb.l */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1) {                                   /* 0x00675E beq */
        /* 0x006760 jsr $64d4 ; jsr $6354 */
        return -1;
    }

    /* 0x006766: verify the 0x60-byte block at 0x400210. */
    push_long(m, r, 0x00000060u);                     /* 0x006766 pea.l $60.w */
    push_long(m, r, a2 + 0x20u);                      /* 0x00676A */
    push_long(m, r, 0x006772u);                       /* 0x00676E jsr $60f8 */
    h_0060F8(m, r);
    r->a[7] += 8u;                                    /* 0x006772 addq.l #8,a7 */
    if (r->d[0] != 0) {                               /* 0x006774 tst.l/beq */
        /* 0x006778 jsr $65c4 ; jsr $6354 */
        return -1;
    }

    if (d2 == 0) {                                    /* 0x006780 tst.l/beq */
        r->d[0] = d2;                                 /* 0x00680C move.l d2,d0 */
        r->d[2] = rd32(m, sp + 0u);                   /* 0x00680E movem.l (a7)+ */
        r->d[3] = rd32(m, sp + 4u);
        r->d[4] = rd32(m, sp + 8u);
        r->d[5] = rd32(m, sp + 12u);
        r->d[6] = rd32(m, sp + 16u);
        r->a[2] = rd32(m, sp + 20u);
        r->a[3] = rd32(m, sp + 24u);
        r->a[4] = rd32(m, sp + 28u);
        r->a[7] = sp + 32u + 4u;                      /* frame + rts */
        return 0;
    }

    /* 0x006786: a changed record rebuilds the screen. The 0x4E38 call at
     * 0x0067A6 needs 0x4F82/0x508A, which are not translated yet. */
    d0 = 0u;                                          /* 0x006786 moveq #0,d0 */
    d0 = (d0 & 0xFFFFFF00u) |
         ((rd8(m, a2 + 0x0Au) & 0x80u) ? 0xFFu : 0u); /* 0x006788 btst.b/sne */
    d0 = (d0 & 0xFFFFFF00u) | ((uint8_t)(0u - (d0 & 0xFFu))); /* 0x006790 neg.b */
    d0 = (uint32_t)(int32_t)(int16_t)((d0 & 0xFFFFu) *
                                     (uint16_t)0xFFFFu); /* 0x006792 muls.l */
    r->d[0] = d0;
    wr16(m, d4, (uint16_t)d0);                        /* 0x00679C move.w d0,(a0) */
    d0 = 0u;                                          /* 0x00679E moveq #0,d0 */
    d0 = set_word(d0, rd16(m, d4));                   /* 0x0067A0 move.w (a0),d0 */
    d0 = ~d0;                                         /* 0x0067A2 not.l */
    wr16(m, d4, (uint16_t)d0);                        /* 0x0067A4 move.w d0,(a0) */
    r->d[0] = d0;
    (void)a4; (void)d3; (void)d5; (void)d6; (void)a5;
    return -1;
}
