/* ROM 0x0611E8: also translated in this file (lines with its addresses) */
/* ROM 0x0611D6, 0x0611E8: cutscene/demo task body (pointer at 0x0608DC), entry segment up to the first
   yield: line-RAM priority fill 0x1356 (0x048196), mode 3 (0x05FD28), line fill 0x40E2 (0x04817C), two
   palette/object loads from 0x06538E (0x065640), A5-0x7ED4 = 0x78, seven sprite-group setups (0x05FB48),
   then the per-frame updates 0x06184C/0x06185C/0x061870 and jsr $A86. 0x0612A2.. is the rest of the script (texts 8-0x0B and 0x10),
   one yield per frame; every resume point after a yield is a case of the switch. 0x0611E8 is Ghidra's bogus entry in the middle of the
   jsr $5fd28.l at 0x0611E4 (covered here). */
#include "kk_auto.h"

/* ROM 0x002C92: save A0-A1 below the return address and find a free slot at A5-0x28C (1 = found). */
static int sKk_002C92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);                               /* 0x002C92 */
    uint32_t a0;
    uint16_t cnt = 0x000Fu;
    int found = 0;

    r->a[7] += 4u;
    r->a[7] -= 8u;                                                 /* 0x002C94 */
    wr32(m, r->a[7], r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, ret);

    a0 = r->a[5] - 0x028Cu;                                        /* 0x002C9A */
    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0 */
            found = 1;
            break;
        }
        a0 += 0x12u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x002CA8 */
        if (cnt == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[1] = cnt;
    r->a[7] += 4u;                                                 /* 0x002CAC */
    return found;
}

/* ROM 0x002CAE: advance A0 by 4 and assign the next non-zero sequence id at A5-0x16C. */
static void sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;

    r->a[0] += 4u;                                                 /* 0x002CAE */
    d1w = (uint16_t)(rd16(m, r->a[5] - 0x016Cu) + 1u);             /* 0x002CB0 */
    if (d1w == 0u) {
        /* 0x002CB8 (not run in this copy, not counted here: validated in another file) */
        r->d[1] = 1u;
        d1w = 1u;
    } else {
        r->d[1] = set_word(r->d[1], d1w);
    }
    wr16(m, r->a[5] - 0x016Cu, d1w);                               /* 0x002CBA */
    wr16(m, r->a[0], d1w);
    r->a[7] += 4u;
}

/* ROM 0x002CCE: queue a DMA slot at A5-0x28C (0x002D10/0x002D1E share it with other handlers). */
static int sKk_002CCE(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t handler)
{
    uint32_t sp = r->a[7];

    push_long(m, r, r->d[1]);                                      /* 0x002CCE */
    push_long(m, r, ret);
    if (!sKk_002C92(m, r)) {
        /* 0x002CFA (not run in this copy, not counted here: validated in another file) */
        r->a[0] = rd32(m, r->a[7]);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->d[1] = rd32(m, r->a[7] + 8u);
        r->a[7] = sp + 4u;
        return 0;
    }
    r->a[1] = handler;                                             /* 0x002CD4 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002CD8 */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7] + 8u));
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));
    push_long(m, r, 0x00002CEAu);
    sKk_002CAE(m, r);
    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002CEA */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002CF2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x002CF8 */
    return 0;
}

/* ROM 0x0481EE: compute scaled scroll coordinates in D2/D3 from D4 and A5-0x7EFA. */
static int sKk_0481EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (r->d[4] >> 16) | (r->d[4] << 16);               /* 0x0481EE */
    uint16_t d0w = (uint16_t)d0;
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d1w = (uint16_t)((uint8_t)((uint8_t)r->d[4] - 0x80u) << 8);
    int flip = rd16(m, r->a[5] - 0x7EFAu) != 0u;                   /* 0x0481F2 */

    if (flip)
        d3w = (uint16_t)((0x00E0u - d3w) * 2u);                    /* 0x0481F8 */
    else
        d3w = (uint16_t)((0xFFFFu - d3w) * 2u);                    /* 0x04821A */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)d3w);
    if (flip)
        d2w = (uint16_t)(rd16(m, 0x000481DEu + (int32_t)(int16_t)d0w * 2) - d2w); /* 0x04820A */
    else
        d2w = (uint16_t)(d2w + rd16(m, 0x000481E6u + (int32_t)(int16_t)d0w * 2)); /* 0x04822A */
    d0w = (uint16_t)(r->d[4] & 0xFF00u);                           /* 0x048210 / 0x04822E */
    r->d[0] = set_word(d0, d0w);
    r->d[2] = (uint32_t)d0w * (uint32_t)d2w;                       /* 0x048214 / 0x048232 */
    if (flip)
        r->d[2] = 0u - r->d[2];                                    /* 0x048216 */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x048246: select layer buffer from D4 high word + A5-0x7EF8 and queue a tilemap DMA. */
static int sKk_048246(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[4] >> 16);                      /* 0x048246 */
    uint32_t a1 = rd32(m, 0x00048236u + (int32_t)(int16_t)d0w * 4); /* 0x04824A */

    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x04824E */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                /* 0x048252 */
    r->d[0] = 0x000100DFu;
    if (d0w == 1u)
        sKk_002CCE(m, r, 0x00002D16u, 0x00002DBAu);                /* 0x048270 jmp $2d10 */
    else if (d0w == 3u)
        sKk_002CCE(m, r, 0x00002D24u, 0x00002DCEu);                /* 0x04827A jmp $2d1e */
    else
        sKk_002CCE(m, r, 0x00002CD2u, 0x00002DE2u);                /* 0x048266 jmp $2cce */
    return 0;
}

/* ROM 0x048196 (helper): for each of the 4 nibbles of D0.w (high first) that is nonzero, fill 0xE0 words of
   line RAM 0x62B000 + (A5-0x7EF8) with (first word & 0xFFF0) | nibble, block stride 0x200. */
static void sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1], d3 = 0, d4;

    push_long(m, r, r->d[4]);                                      /* 0x048196 movem.l d2-d4,-(a7) */
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    a0 = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04819C lea ; 0x0481A2 adda.w -$7ef8(a5),a0 */
    for (d4 = 3u;; ) {                                             /* 0x04819A moveq #$3,d4 */
        d0 = (uint16_t)((d0 << 4) | (d0 >> 12));                   /* 0x0481A6 rol.w #$4,d0 */
        d1 = (uint16_t)(d0 & 0x000Fu);                             /* 0x0481A8 move.w d0,d1 ; 0x0481AA andi.w #$f,d1 */
        if (d1 != 0u) {                                            /* 0x0481AE beq.b $481d0 */
            d1 = (uint16_t)(d1 | (rd16(m, a0) & 0xFFF0u));         /* 0x0481B0..0x0481B6 */
            for (d3 = 0x00DFu;; ) {                                /* 0x0481B8 move.w #$df,d3 */
                wr16(m, a0, d1); a0 += 2u;                         /* 0x0481BC move.w d1,(a0)+ */
                if (d3-- == 0u) break;                             /* 0x0481BE dbra d3,$481bc */
            }
            a0 += 0x40u;                                           /* 0x0481C2 lea.l $40(a0),a0 */
        } else {
            a0 += 0x200u;                                          /* 0x0481D0 lea.l $200(a0),a0 */
        }
        if (d4-- == 0u) break;                                     /* 0x0481C6 / 0x0481D4 dbra d4,$481a6 */
    }
    (void)d3;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7]);                                    /* 0x0481CA movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                                 /* 0x0481CE rts */
}

static int sprite_group(const f3mem_t *m, f3regs_t *r, uint32_t d0, uint32_t ret)
{
    r->d[0] = d0;                                                  /* moveq / move.l #..,d0 */
    r->d[4] = 0u;                                                  /* moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* move.b #$ff,d1 */
    push_long(m, r, ret);                                          /* jsr $5fb48.l */
    return Kk_05FB48(m, r);
}

static int yield_0611D6(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

int Kk_0611D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0612A2u: goto L_0612A2;
    case 0x0612F0u: goto L_0612F0;
    case 0x061322u: goto L_061322;
    case 0x0613A4u: goto L_0613A4;
    case 0x0613C2u: goto L_0613C2;
    case 0x0613EEu: goto L_0613EE;
    case 0x061486u: goto L_061486;
    /* Inject at the isolated delay initializer after the unconditional loop. */
    case 0x061516u: goto L_061516;
    case 0x061510u: goto L_061510;
    case 0x061538u: goto L_061538;
    case 0x061564u: goto L_061564;
    case 0x0615EEu: goto L_0615EE;
    case 0x06161Eu: goto L_06161E;
    case 0x061686u: goto L_061686;
    case 0x0616FEu: goto L_0616FE;
    case 0x06170Cu: goto L_06170C;
    case 0x061712u: goto L_061712;
    case 0x061744u: goto L_061744;
    case 0x061776u: goto L_061776;
    case 0x06179Eu: goto L_06179E;
    case 0x0617ECu: goto L_0617EC;
    case 0x061814u: goto L_061814;
    case 0x061846u: goto L_061846;
    case 0x0612C2u: goto L_0612C2;
    case 0x0612CCu: goto L_0612CC;
    case 0x061344u: goto L_061344;
    case 0x061406u: goto L_061406;
    case 0x061432u: goto L_061432;
    case 0x0614B8u: goto L_0614B8;
    case 0x061606u: goto L_061606;
    case 0x06160Eu: goto L_06160E;
    case 0x061632u: goto L_061632;
    case 0x0616D4u: goto L_0616D4;
    case 0x06172Eu: goto L_06172E;
    case 0x061750u: goto L_061750;
    case 0x0617B6u: goto L_0617B6;
    default: break;                                                /* 0x0611D6: task entry */
    }

    r->d[0] = set_word(r->d[0], 0x1356u);                          /* 0x0611D6 move.w #$1356,d0 */
    push_long(m, r, 0x000611E0u);                                  /* 0x0611DA jsr $48196.l */
    sKk_048196(m, r);
    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x0611E0 move.w #$3,d0 */
    push_long(m, r, 0x000611EAu);                                  /* 0x0611E4 jsr $5fd28.l */
    if (Kk_05FD28(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x40E2u);                          /* 0x0611EA..0x0611EC move.w #$40e2,d0 (0x0611EC is its operand; it decodes apart from the bogus entry 0x0611E8) */
    push_long(m, r, 0x000611F4u);                                  /* 0x0611EE jsr $4817c.l */
    if (Kk_04817C(m, r) < 0)
        return -1;
    r->a[0] = 0x0006538Eu;                                         /* 0x0611F4 lea.l $6538e.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x0611FA move.w #$0,d0 */
    push_long(m, r, 0x00061204u);                                  /* 0x0611FE jsr $65640.l */
    if (Kk_065640(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x061204 move.w #$1,d0 */
    push_long(m, r, 0x0006120Eu);                                  /* 0x061208 jsr $65640.l */
    if (Kk_065640(m, r) < 0)
        return -1;
    wr16(m, r->a[5] - 0x7ED4u, 0x0078u);                           /* 0x06120E move.w #$78,-$7ed4(a5) */
    if (sprite_group(m, r, 0x0000003Du, 0x00061222u) < 0) return -1; /* 0x061214..0x06121C */
    if (sprite_group(m, r, 0x0001003Fu, 0x00061234u) < 0) return -1; /* 0x061222..0x06122E */
    if (sprite_group(m, r, 0x00020040u, 0x00061246u) < 0) return -1; /* 0x061234..0x061240 */
    if (sprite_group(m, r, 0x00030052u, 0x00061258u) < 0) return -1; /* 0x061246..0x061252 */
    if (sprite_group(m, r, 0x00040053u, 0x0006126Au) < 0) return -1; /* 0x061258..0x061264 */
    if (sprite_group(m, r, 0x00050054u, 0x0006127Cu) < 0) return -1; /* 0x06126A..0x061276 */
    if (sprite_group(m, r, 0x00060055u, 0x0006128Eu) < 0) return -1; /* 0x06127C..0x061288 */

L_06128E:
    push_long(m, r, 0x00061292u);                                  /* 0x06128E jsr $6184c(pc) */
    if (Kk_06184C(m, r) < 0)
        return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    push_long(m, r, 0x00061296u);                                  /* 0x061292 jsr $6185c(pc) */
    if (Kk_06185C(m, r) < 0)
        return -1;
    push_long(m, r, 0x0006129Au);                                  /* 0x061296 jsr $61870(pc) */
    if (Kk_061870(m, r) < 0)
        return -1;
    return yield_0611D6(m, r, 0x0001u, 0x000612A2u);               /* 0x06129A..0x06129E move.w #$1,-(a7) ; jsr $a86 */

L_0612A2:
    r->a[7] += 2u;                                                 /* 0x0612A2 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x40u) != 0u) goto L_06128E;       /* 0x0612A4 btst.b #$6,$67c2(a5) ; 0x0612AA bne.b $6128e */
    wr32(m, a5 + 0x67BAu, 0x00000000u);                            /* 0x0612AC move.l #$0,$67ba(a5) */
    r->d[0] = set_word(r->d[0], 0xFF08u);                          /* 0x0612B4 move.w #$ff08,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x0612B8 move.w #$3,d1 */
    push_long(m, r, 0x000612C2u);                                  /* 0x0612BC jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0612C2:
    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x0612C2 move.w #$8,d0 */
    push_long(m, r, 0x000612CCu);                                  /* 0x0612C6 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0612CC:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_0612F6;                  /* 0x0612CC cmpi.b #$f0,d0 ; 0x0612D0 beq.w $612f6 */
    push_long(m, r, 0x000612D8u);                                  /* 0x0612D4 jsr $6184c(pc) */
    if (Kk_06184C(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    push_long(m, r, 0x000612DCu);                                  /* 0x0612D8 jsr $6185c(pc) */
    if (Kk_06185C(m, r) < 0) return -1;
    push_long(m, r, 0x000612E0u);                                  /* 0x0612DC jsr $61870(pc) */
    if (Kk_061870(m, r) < 0) return -1;
    push_long(m, r, 0x000612E4u);                                  /* 0x0612E0 jsr $61884(pc) */
    if (Kk_061884(m, r) < 0) return -1;
    push_long(m, r, 0x000612E8u);                                  /* 0x0612E4 jsr $61898(pc) */
    if (Kk_061898(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x000612F0u);               /* 0x0612E8..0x0612EC move.w #$1,-(a7) ; jsr $a86 */
L_0612F0:
    r->a[7] += 2u;                                                 /* 0x0612F0 addq.l #$2,a7 */
    goto L_0612C2;                                                 /* 0x0612F2 bra.w $612c2 */
L_0612F6:
    r->d[0] = 0x00u;                                               /* 0x0612F6 moveq #$0,d0 */
    r->d[1] = set_word(r->d[1], 0x0000u);                          /* 0x0612F8 move.w #$0,d1 */
    push_long(m, r, 0x00061302u);                                  /* 0x0612FC jsr $5c496.l */
    if (Kk_05C496(m, r) < 0) return -1;
    if (rd16(m, a5 - 0x7ED4u) == 0u) goto L_061328;                /* 0x061302 tst.w -$7ed4(a5) ; 0x061306 beq.w $61328 */
    wr16(m, a5 - 0x7ED4u, (uint16_t)(rd16(m, a5 - 0x7ED4u) - 0x0004u)); /* 0x06130A subq.w #$4,-$7ed4(a5) */
    push_long(m, r, 0x00061312u);                                  /* 0x06130E jsr $6184c(pc) */
    if (Kk_06184C(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    push_long(m, r, 0x00061316u);                                  /* 0x061312 jsr $6185c(pc) */
    if (Kk_06185C(m, r) < 0) return -1;
    push_long(m, r, 0x0006131Au);                                  /* 0x061316 jsr $61870(pc) */
    if (Kk_061870(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x00061322u);               /* 0x06131A..0x06131E move.w #$1,-(a7) ; jsr $a86 */
L_061322:
    r->a[7] += 2u;                                                 /* 0x061322 addq.l #$2,a7 */
    goto L_0612F6;                                                 /* 0x061324 bra.w $612f6 */
L_061328:
    r->d[0] = 0x00030041u;                                         /* 0x061328 move.l #$30041,d0 */
    r->d[4] = 0x00u;                                               /* 0x06132E moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061330 move.b #$ff,d1 */
    push_long(m, r, 0x0006133Au);                                  /* 0x061334 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
L_06133A:
    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x06133A move.w #$8,d0 */
    push_long(m, r, 0x00061344u);                                  /* 0x06133E jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061344:
    if ((int16_t)r->d[0] < 0) goto L_0613AA;                       /* 0x061344 tst.w d0 ; 0x061346 bmi.w $613aa */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x00FFu));    /* 0x06134A andi.w #$ff,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                /* 0x06134E move.w d0,d1 */
    push_long(m, r, r->d[1]);                                      /* 0x061350 movem.l d1,-(a7) */
    r->d[0] = 0x3Du;                                               /* 0x061354 moveq #$3d,d0 */
    r->d[4] = 0x02u;                                               /* 0x061356 moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x061358 move.b #$0,d1 */
    push_long(m, r, 0x00061362u);                                  /* 0x06135C jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x061362 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    push_long(m, r, r->d[1]);                                      /* 0x061366 movem.l d1,-(a7) */
    r->d[0] = 0x0001003Fu;                                         /* 0x06136A move.l #$1003f,d0 */
    r->d[4] = 0x00u;                                               /* 0x061370 moveq #$0,d4 */
    push_long(m, r, 0x00061378u);                                  /* 0x061372 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x061378 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->d[0] = 0x00020040u;                                         /* 0x06137C move.l #$20040,d0 */
    r->d[4] = 0x00u;                                               /* 0x061382 moveq #$0,d4 */
    push_long(m, r, 0x0006138Au);                                  /* 0x061384 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = 0x00030041u;                                         /* 0x06138A move.l #$30041,d0 */
    r->d[4] = 0x01u;                                               /* 0x061390 moveq #$1,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061392 move.b #$ff,d1 */
    push_long(m, r, 0x0006139Cu);                                  /* 0x061396 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x000613A4u);               /* 0x06139C..0x0613A0 move.w #$1,-(a7) ; jsr $a86 */
L_0613A4:
    r->a[7] += 2u;                                                 /* 0x0613A4 addq.l #$2,a7 */
    goto L_06133A;                                                 /* 0x0613A6 bra.w $6133a */
L_0613AA:
    r->d[0] = set_word(r->d[0], 0x0048u);                          /* 0x0613AA move.w #$48,d0 */
L_0613AE:
    push_long(m, r, r->d[0]);                                      /* 0x0613AE movem.l d0,-(a7) */
    push_long(m, r, 0x000613B6u);                                  /* 0x0613B2 jsr $6184c(pc) */
    if (Kk_06184C(m, r) < 0) return -1;
    if (r->pc == 0x003E26u || r->pc == 0x003E30u) return 0;        /* the sprite routine reported an error and hangs */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0613B6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0611D6(m, r, 0x0001u, 0x000613C2u);               /* 0x0613BA..0x0613BE move.w #$1,-(a7) ; jsr $a86 */
L_0613C2:
    r->a[7] += 2u;                                                 /* 0x0613C2 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x0613C4 dbra d0,$613ae */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0613AE;
    push_long(m, r, 0x00064104u);                                  /* 0x0613C8 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x0613CE move.w #$2b,-(a7) */
    push_long(m, r, 0x000613D6u);                                  /* 0x0613D2 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x0613D6 addq.l #$6,a7 */
L_0613D8:
    r->d[0] = 0x3Du;                                               /* 0x0613D8 moveq #$3d,d0 */
    r->d[4] = 0x02u;                                               /* 0x0613DA moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0613DC move.b #$ff,d1 */
    push_long(m, r, 0x000613E6u);                                  /* 0x0613E0 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x000613EEu);               /* 0x0613E6..0x0613EA move.w #$1,-(a7) ; jsr $a86 */
L_0613EE:
    r->a[7] += 2u;                                                 /* 0x0613EE addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_0613D8;       /* 0x0613F0 btst.b #$5,$67c2(a5) ; 0x0613F6 bne.b $613d8 */
    r->d[0] = set_word(r->d[0], 0xFF09u);                          /* 0x0613F8 move.w #$ff09,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x0613FC move.w #$3,d1 */
    push_long(m, r, 0x00061406u);                                  /* 0x061400 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061406:
    r->a[0] = 0x0006538Eu;                                         /* 0x061406 lea.l $6538e.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                          /* 0x06140C move.w #$2,d0 */
    push_long(m, r, 0x00061416u);                                  /* 0x061410 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = 0x00030042u;                                         /* 0x061416 move.l #$30042,d0 */
    r->d[4] = 0x00u;                                               /* 0x06141C moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x06141E move.b #$ff,d1 */
    push_long(m, r, 0x00061428u);                                  /* 0x061422 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
L_061428:
    r->d[0] = set_word(r->d[0], 0x0009u);                          /* 0x061428 move.w #$9,d0 */
    push_long(m, r, 0x00061432u);                                  /* 0x06142C jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061432:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_06148C;                  /* 0x061432 cmpi.b #$f0,d0 ; 0x061436 beq.w $6148c */
    r->d[0] = 0x3Du;                                               /* 0x06143A moveq #$3d,d0 */
    r->d[4] = 0x02u;                                               /* 0x06143C moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x06143E move.b #$ff,d1 */
    push_long(m, r, 0x00061448u);                                  /* 0x061442 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = 0x0001003Fu;                                         /* 0x061448 move.l #$1003f,d0 */
    r->d[4] = 0x00u;                                               /* 0x06144E moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061450 move.b #$ff,d1 */
    push_long(m, r, 0x0006145Au);                                  /* 0x061454 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = 0x00020040u;                                         /* 0x06145A move.l #$20040,d0 */
    r->d[4] = 0x00u;                                               /* 0x061460 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061462 move.b #$ff,d1 */
    push_long(m, r, 0x0006146Cu);                                  /* 0x061466 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = 0x00030042u;                                         /* 0x06146C move.l #$30042,d0 */
    r->d[4] = 0x01u;                                               /* 0x061472 moveq #$1,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061474 move.b #$ff,d1 */
    push_long(m, r, 0x0006147Eu);                                  /* 0x061478 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x00061486u);               /* 0x06147E..0x061482 move.w #$1,-(a7) ; jsr $a86 */
L_061486:
    r->a[7] += 2u;                                                 /* 0x061486 addq.l #$2,a7 */
    goto L_061428;                                                 /* 0x061488 bra.w $61428 */
L_06148C:
    r->a[0] = 0x0006538Eu;                                         /* 0x06148C lea.l $6538e.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0001u);                          /* 0x061492 move.w #$1,d0 */
    push_long(m, r, 0x0006149Cu);                                  /* 0x061496 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = 0x00030041u;                                         /* 0x06149C move.l #$30041,d0 */
    r->d[4] = 0x00u;                                               /* 0x0614A2 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0614A4 move.b #$ff,d1 */
    push_long(m, r, 0x000614AEu);                                  /* 0x0614A8 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
L_0614AE:
    r->d[0] = set_word(r->d[0], 0x0009u);                          /* 0x0614AE move.w #$9,d0 */
    push_long(m, r, 0x000614B8u);                                  /* 0x0614B2 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0614B8:
    if ((int16_t)r->d[0] < 0) goto L_06153E;                       /* 0x0614B8 tst.w d0 ; 0x0614BA bmi.w $6153e */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x00FFu));    /* 0x0614BE andi.w #$ff,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                /* 0x0614C2 move.w d0,d1 */
    r->d[0] = 0x00030041u;                                         /* 0x0614C4 move.l #$30041,d0 */
    r->d[4] = 0x01u;                                               /* 0x0614CA moveq #$1,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0614CC move.b #$ff,d1 */
    push_long(m, r, 0x000614D6u);                                  /* 0x0614D0 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = 0x3Du;                                               /* 0x0614D6 moveq #$3d,d0 */
    r->d[4] = 0x02u;                                               /* 0x0614D8 moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x0614DA move.b #$0,d1 */
    push_long(m, r, 0x000614E4u);                                  /* 0x0614DE jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = 0x00030052u;                                         /* 0x0614E4 move.l #$30052,d0 */
    r->d[4] = 0x00u;                                               /* 0x0614EA moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x02u;                     /* 0x0614EC move.b #$2,d1 */
    push_long(m, r, 0x000614F6u);                                  /* 0x0614F0 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = 0x00040053u;                                         /* 0x0614F6 move.l #$40053,d0 */
    r->d[4] = 0x00u;                                               /* 0x0614FC moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x02u;                     /* 0x0614FE move.b #$2,d1 */
    push_long(m, r, 0x00061508u);                                  /* 0x061502 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x00061510u);               /* 0x061508..0x06150C move.w #$1,-(a7) ; jsr $a86 */
L_061510:
    r->a[7] += 2u;                                                 /* 0x061510 addq.l #$2,a7 */
    goto L_0614AE;                                                 /* 0x061512 bra.w $614ae */
L_061516:
    r->d[0] = set_word(r->d[0], 0x0040u);                          /* 0x061516 move.w #$40,d0 */
L_06151A:
    push_long(m, r, r->d[0]);                                      /* 0x06151A movem.l d0,-(a7) */
    r->d[0] = 0x3Du;                                               /* 0x06151E moveq #$3d,d0 */
    r->d[4] = 0x02u;                                               /* 0x061520 moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x061522 move.b #$0,d1 */
    push_long(m, r, 0x0006152Cu);                                  /* 0x061526 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x06152C movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0611D6(m, r, 0x0001u, 0x00061538u);               /* 0x061530..0x061534 move.w #$1,-(a7) ; jsr $a86 */
L_061538:
    r->a[7] += 2u;                                                 /* 0x061538 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x06153A dbra d0,$6151a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_06151A;
L_06153E:
    push_long(m, r, 0x00064104u);                                  /* 0x06153E move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061544 move.w #$2b,-(a7) */
    push_long(m, r, 0x0006154Cu);                                  /* 0x061548 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x06154C addq.l #$6,a7 */
L_06154E:
    r->d[0] = 0x3Du;                                               /* 0x06154E moveq #$3d,d0 */
    r->d[4] = 0x02u;                                               /* 0x061550 moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x061552 move.b #$0,d1 */
    push_long(m, r, 0x0006155Cu);                                  /* 0x061556 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x00061564u);               /* 0x06155C..0x061560 move.w #$1,-(a7) ; jsr $a86 */
L_061564:
    r->a[7] += 2u;                                                 /* 0x061564 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x67C2u) & 0x20u) != 0u) goto L_06154E;       /* 0x061566 btst.b #$5,$67c2(a5) ; 0x06156C bne.b $6154e */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x06156E move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x061574 move.w #$0,$6782(a5) */
    wr32(m, a5 + 0x67BAu, 0x00000000u);                            /* 0x06157A move.l #$0,$67ba(a5) */
    r->d[5] = set_word(r->d[5], 0x0080u);                          /* 0x061582 move.w #$80,d5 */
L_061586:
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 0xFEu); /* 0x061586 addi.b #$fe,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 0x0400u));    /* 0x06158A addi.w #$400,d5 */
    r->d[4] = 0x00u;                                               /* 0x06158E moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[5]));    /* 0x061590 add.w d5,d4 */
    r->d[2] = set_word(r->d[2], 0x0100u);                          /* 0x061592 move.w #$100,d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                          /* 0x061596 move.w #$90,d3 */
    push_long(m, r, 0x000615A0u);                                  /* 0x06159A jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x000615A6u);                                  /* 0x0615A0 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                /* 0x0615A6 move.l d2,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                /* 0x0615AA move.l d3,-$7eec(a5) */
    r->d[2] = set_word(r->d[2], 0x0100u);                          /* 0x0615AE move.w #$100,d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                          /* 0x0615B2 move.w #$90,d3 */
    r->d[4] = 0x00010000u;                                         /* 0x0615B6 move.l #$10000,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[5]));    /* 0x0615BC add.w d5,d4 */
    push_long(m, r, 0x000615C4u);                                  /* 0x0615BE jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x000615CAu);                                  /* 0x0615C4 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                /* 0x0615CA move.l d2,-$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                /* 0x0615CE move.l d3,-$7edc(a5) */
    push_long(m, r, 0x000615D8u);                                  /* 0x0615D2 jsr $618ac.l */
    if (Kk_0618AC(m, r) < 0) return -1;
    r->d[0] = 0x3Du;                                               /* 0x0615D8 moveq #$3d,d0 */
    r->d[4] = 0x00u;                                               /* 0x0615DA moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x0615DC move.b #$0,d1 */
    push_long(m, r, 0x000615E6u);                                  /* 0x0615E0 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x000615EEu);               /* 0x0615E6..0x0615EA move.w #$1,-(a7) ; jsr $a86 */
L_0615EE:
    r->a[7] += 2u;                                                 /* 0x0615EE addq.l #$2,a7 */
    if ((uint8_t)r->d[5] == 0x40u) goto L_0615FA;                  /* 0x0615F0 cmpi.b #$40,d5 ; 0x0615F4 beq.w $615fa */
    goto L_061586;                                                 /* 0x0615F8 bra.b $61586 */
L_0615FA:
    r->d[0] = set_word(r->d[0], 0xFF0Au);                          /* 0x0615FA move.w #$ff0a,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x0615FE move.w #$3,d1 */
    push_long(m, r, 0x00061606u);                                  /* 0x061602 jsr $5c6d8(pc) */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061606:
    r->d[0] = set_word(r->d[0], 0x000Au);                          /* 0x061606 move.w #$a,d0 */
    push_long(m, r, 0x0006160Eu);                                  /* 0x06160A jsr $5c6d8(pc) */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06160E:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_061622;                  /* 0x06160E cmpi.b #$f0,d0 ; 0x061612 beq.w $61622 */
    return yield_0611D6(m, r, 0x0001u, 0x0006161Eu);               /* 0x061616..0x06161A move.w #$1,-(a7) ; jsr $a86 */
L_06161E:
    r->a[7] += 2u;                                                 /* 0x06161E addq.l #$2,a7 */
    goto L_061606;                                                 /* 0x061620 bra.b $61606 */
L_061622:
    wr32(m, a5 + 0x67BAu, 0x00000000u);                            /* 0x061622 move.l #$0,$67ba(a5) */
L_06162A:
    r->d[0] = set_word(r->d[0], 0x000Au);                          /* 0x06162A move.w #$a,d0 */
    push_long(m, r, 0x00061632u);                                  /* 0x06162E jsr $5c6d8(pc) */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061632:
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] - 0xFFu); /* 0x061632 subi.b #$ff,d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 0x0200u));    /* 0x061636 subi.w #$200,d5 */
    r->d[4] = 0x00u;                                               /* 0x06163A moveq #$0,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[5]));    /* 0x06163C add.w d5,d4 */
    r->d[2] = set_word(r->d[2], 0x0100u);                          /* 0x06163E move.w #$100,d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                          /* 0x061642 move.w #$90,d3 */
    push_long(m, r, 0x0006164Cu);                                  /* 0x061646 jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x00061652u);                                  /* 0x06164C jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                /* 0x061652 move.l d2,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                /* 0x061656 move.l d3,-$7eec(a5) */
    r->d[2] = set_word(r->d[2], 0x0100u);                          /* 0x06165A move.w #$100,d2 */
    r->d[3] = set_word(r->d[3], 0x0090u);                          /* 0x06165E move.w #$90,d3 */
    r->d[4] = 0x00010000u;                                         /* 0x061662 move.l #$10000,d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[5]));    /* 0x061668 add.w d5,d4 */
    push_long(m, r, 0x00061670u);                                  /* 0x06166A jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x00061676u);                                  /* 0x061670 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    wr32(m, a5 - 0x7ED4u, r->d[2]);                                /* 0x061676 move.l d2,-$7ed4(a5) */
    wr32(m, a5 - 0x7EDCu, r->d[3]);                                /* 0x06167A move.l d3,-$7edc(a5) */
    return yield_0611D6(m, r, 0x0001u, 0x00061686u);               /* 0x06167E..0x061682 move.w #$1,-(a7) ; jsr $a86 */
L_061686:
    r->a[7] += 2u;                                                 /* 0x061686 addq.l #$2,a7 */
    if ((uint8_t)r->d[5] == 0x80u) goto L_061694;                  /* 0x061688 cmpi.b #$80,d5 ; 0x06168C beq.w $61694 */
    goto L_06162A;                                                 /* 0x061690 bra.w $6162a */
L_061694:
    wr32(m, a5 + 0x67BEu, rd32(m, a5 + 0x677Eu));                  /* 0x061694 move.l $677e(a5),$67be(a5) */
    wr32(m, a5 + 0x677Eu, 0x00000000u);                            /* 0x06169A move.l #$0,$677e(a5) */
    wr32(m, a5 + 0x67BAu, 0x00000000u);                            /* 0x0616A2 move.l #$0,$67ba(a5) */
    r->a[0] = 0x0006538Eu;                                         /* 0x0616AA lea.l $6538e.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                          /* 0x0616B0 move.w #$2,d0 */
    push_long(m, r, 0x000616BAu);                                  /* 0x0616B4 jsr $65640.l */
    if (Kk_065640(m, r) < 0) return -1;
    r->d[0] = 0x00030042u;                                         /* 0x0616BA move.l #$30042,d0 */
    r->d[4] = 0x00u;                                               /* 0x0616C0 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0616C2 move.b #$ff,d1 */
    push_long(m, r, 0x000616CCu);                                  /* 0x0616C6 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
L_0616CC:
    r->d[0] = set_word(r->d[0], 0x000Au);                          /* 0x0616CC move.w #$a,d0 */
    push_long(m, r, 0x000616D4u);                                  /* 0x0616D0 jsr $5c6d8(pc) */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0616D4:
    if ((int16_t)r->d[0] < 0) goto L_061704;                       /* 0x0616D4 tst.w d0 ; 0x0616D6 bmi.w $61704 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x00FFu));    /* 0x0616DA andi.w #$ff,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                /* 0x0616DE move.w d0,d1 */
    r->d[0] = 0x00030042u;                                         /* 0x0616E0 move.l #$30042,d0 */
    r->d[4] = 0x01u;                                               /* 0x0616E6 moveq #$1,d4 */
    push_long(m, r, 0x000616EEu);                                  /* 0x0616E8 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    push_long(m, r, 0x000616F2u);                                  /* 0x0616EE jsr $6185c(pc) */
    if (Kk_06185C(m, r) < 0) return -1;
    push_long(m, r, 0x000616F6u);                                  /* 0x0616F2 jsr $61870(pc) */
    if (Kk_061870(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x000616FEu);               /* 0x0616F6..0x0616FA move.w #$1,-(a7) ; jsr $a86 */
L_0616FE:
    r->a[7] += 2u;                                                 /* 0x0616FE addq.l #$2,a7 */
    goto L_0616CC;                                                 /* 0x061700 bra.w $616cc */
L_061704:
    return yield_0611D6(m, r, 0x0048u, 0x0006170Cu);               /* 0x061704..0x061708 move.w #$48,-(a7) ; jsr $a86 */
L_06170C:
    r->a[7] += 2u;                                                 /* 0x06170C addq.l #$2,a7 */
    push_long(m, r, 0x00061712u);                                  /* 0x06170E jsr $64248(pc) : yields inside */
    r->pc = 0x00064248u;
    return Kk_064248(m, r);
L_061712:                                                    /* after 0x064248 returns */
    wr32(m, a5 + 0x677Eu, rd32(m, a5 + 0x67BEu));                  /* 0x061712 move.l $67be(a5),$677e(a5) */
    wr32(m, a5 + 0x67BAu, 0x00000000u);                            /* 0x061718 move.l #$0,$67ba(a5) */
    r->d[0] = set_word(r->d[0], 0xFF0Bu);                          /* 0x061720 move.w #$ff0b,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061724 move.w #$3,d1 */
    push_long(m, r, 0x0006172Eu);                                  /* 0x061728 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_06172E:
    r->d[0] = 0x3Eu;                                               /* 0x06172E moveq #$3e,d0 */
    r->d[4] = 0x02u;                                               /* 0x061730 moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x061732 move.b #$ff,d1 */
    push_long(m, r, 0x0006173Cu);                                  /* 0x061736 jsr $5fb48.l */
    if (Kk_05FB48(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0008u, 0x00061744u);               /* 0x06173C..0x061740 move.w #$8,-(a7) ; jsr $a86 */
L_061744:
    r->a[7] += 2u;                                                 /* 0x061744 addq.l #$2,a7 */
L_061746:
    r->d[0] = set_word(r->d[0], 0x000Bu);                          /* 0x061746 move.w #$b,d0 */
    push_long(m, r, 0x00061750u);                                  /* 0x06174A jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_061750:
    if ((uint8_t)r->d[0] == 0xF0u) goto L_06177C;                  /* 0x061750 cmpi.b #$f0,d0 ; 0x061754 beq.w $6177c */
    r->d[0] = 0x00u;                                               /* 0x061758 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];          /* 0x06175A move.b d1,d0 */
    push_long(m, r, 0x00061760u);                                  /* 0x06175C jsr $618c8(pc) */
    if (Kk_0618C8(m, r) < 0) return -1;
    r->d[0] = 0x3Eu;                                               /* 0x061760 moveq #$3e,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x02u;                     /* 0x061762 move.b #$2,d1 */
    r->d[4] = 0x00u;                                               /* 0x061766 moveq #$0,d4 */
    push_long(m, r, 0x0006176Eu);                                  /* 0x061768 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x00061776u);               /* 0x06176E..0x061772 move.w #$1,-(a7) ; jsr $a86 */
L_061776:
    r->a[7] += 2u;                                                 /* 0x061776 addq.l #$2,a7 */
    goto L_061746;                                                 /* 0x061778 bra.w $61746 */
L_06177C:
    push_long(m, r, 0x00061780u);                                  /* 0x06177C jsr $618c8(pc) */
    if (Kk_0618C8(m, r) < 0) return -1;
    if (rd16(m, a5 + 0x677Eu) == 0u) goto L_0617A4;                /* 0x061780 tst.w $677e(a5) ; 0x061784 beq.w $617a4 */
    r->d[0] = 0x3Eu;                                               /* 0x061788 moveq #$3e,d0 */
    r->d[4] = 0x02u;                                               /* 0x06178A moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x00u;                     /* 0x06178C move.b #$0,d1 */
    push_long(m, r, 0x00061796u);                                  /* 0x061790 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x0006179Eu);               /* 0x061796..0x06179A move.w #$1,-(a7) ; jsr $a86 */
L_06179E:
    r->a[7] += 2u;                                                 /* 0x06179E addq.l #$2,a7 */
    goto L_06177C;                                                 /* 0x0617A0 bra.w $6177c */
L_0617A4:
    wr32(m, a5 + 0x677Eu, 0x00000000u);                            /* 0x0617A4 move.l #$0,$677e(a5) */
L_0617AC:
    r->d[0] = set_word(r->d[0], 0x0010u);                          /* 0x0617AC move.w #$10,d0 */
    push_long(m, r, 0x000617B6u);                                  /* 0x0617B0 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_0617B6:
    if ((int16_t)r->d[0] < 0) goto L_0617F2;                       /* 0x0617B6 tst.w d0 ; 0x0617B8 bmi.w $617f2 */
    r->d[0] = 0x00u;                                               /* 0x0617BC moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];          /* 0x0617BE move.b d1,d0 */
    r->d[0] = 0x00030042u;                                         /* 0x0617C0 move.l #$30042,d0 */
    r->d[4] = 0x00u;                                               /* 0x0617C6 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0617C8 move.b #$ff,d1 */
    push_long(m, r, 0x000617D2u);                                  /* 0x0617CC jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    push_long(m, r, 0x000617D6u);                                  /* 0x0617D2 jsr $618c8(pc) */
    if (Kk_0618C8(m, r) < 0) return -1;
    r->d[0] = 0x3Eu;                                               /* 0x0617D6 moveq #$3e,d0 */
    r->d[4] = 0x02u;                                               /* 0x0617D8 moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x02u;                     /* 0x0617DA move.b #$2,d1 */
    push_long(m, r, 0x000617E4u);                                  /* 0x0617DE jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x000617ECu);               /* 0x0617E4..0x0617E8 move.w #$1,-(a7) ; jsr $a86 */
L_0617EC:
    r->a[7] += 2u;                                                 /* 0x0617EC addq.l #$2,a7 */
    goto L_0617AC;                                                 /* 0x0617EE bra.w $617ac */
L_0617F2:
    r->d[0] = set_word(r->d[0], 0x0024u);                          /* 0x0617F2 move.w #$24,d0 */
L_0617F6:
    push_long(m, r, r->d[0]);                                      /* 0x0617F6 movem.l d0,-(a7) */
    r->d[0] = 0x3Eu;                                               /* 0x0617FA moveq #$3e,d0 */
    r->d[4] = 0x02u;                                               /* 0x0617FC moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x02u;                     /* 0x0617FE move.b #$2,d1 */
    push_long(m, r, 0x00061808u);                                  /* 0x061802 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061808 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    return yield_0611D6(m, r, 0x0001u, 0x00061814u);               /* 0x06180C..0x061810 move.w #$1,-(a7) ; jsr $a86 */
L_061814:
    r->a[7] += 2u;                                                 /* 0x061814 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));         /* 0x061816 dbra d0,$617f6 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0617F6;
    push_long(m, r, 0x00064104u);                                  /* 0x06181A move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061820 move.w #$2b,-(a7) */
    push_long(m, r, 0x00061828u);                                  /* 0x061824 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                                 /* 0x061828 addq.l #$6,a7 */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x04u)); /* 0x06182A bset.b #$2,$67c2(a5) */
L_061830:
    r->d[0] = 0x3Eu;                                               /* 0x061830 moveq #$3e,d0 */
    r->d[4] = 0x02u;                                               /* 0x061832 moveq #$2,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x02u;                     /* 0x061834 move.b #$2,d1 */
    push_long(m, r, 0x0006183Eu);                                  /* 0x061838 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    return yield_0611D6(m, r, 0x0001u, 0x00061846u);               /* 0x06183E..0x061842 move.w #$1,-(a7) ; jsr $a86 */
L_061846:
    r->a[7] += 2u;                                                 /* 0x061846 addq.l #$2,a7 */
    goto L_061830;                                                 /* 0x061848 bra.w $61830 */
}
