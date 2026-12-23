/* ROM 0x05DAAA: move the scroll of a layer one step on its way (record of 16 bytes for each layer (D2 >> 16) and 3), or set the record up when D2 is negative; D0 = 0 going on, FFFF = arrived */
/* DATA 0x05DB62-0x05DBA1: pointer tables: 4 records in RAM (0x4166CE.., read at 0x05DACC and 0x05DBB2), 4 pointers to pairs of scroll variables (read at 0x05DB14 and 0x05DB4C) */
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
    r->d[1] = set_word(r->d[1], cnt);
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


int Kk_05DAAA(const f3mem_t *m, f3regs_t *r)
{


    push_long(m, r, r->a[4]);                                          /* 0x05DAAA movem.l d1-d7/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    if ((int32_t)r->d[2] < 0) goto L_05DBA2;                           /* 0x05DAAE..0x05DAB0 tst.l d2 ; bmi.w $5dba2 */
    goto L_05DABE;                                                     /* 0x05DAB4 bra.w $5dabe */
L_05DAB8:
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05DAB8 movem.l (a7)+, d1-d7/a0-a4 */
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05DABC rts  */
    return 0;
L_05DABE:
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x05DABE swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0003u)); /* 0x05DAC0 andi.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x05DAC4 add.w d2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x05DAC6 add.w d2, d2 */
    r->a[0] = 0x0005DB62u;                                             /* 0x05DAC8 lea.l $5db62(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x05DACC movea.l (a0, d2.w), a0 */
    if ((int32_t)rd32(m, r->a[0]) < 0) goto L_05DAB8;                  /* 0x05DAD0..0x05DAD2 tst.l (a0) ; bmi.b $5dab8 */
    r->d[2] = 0u;                                                      /* 0x05DAD4 moveq #$0, d2 */
    r->d[3] = 0u;                                                      /* 0x05DAD6 moveq #$0, d3 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 0x4u));              /* 0x05DAD8 move.w $4(a0), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[0] + 0x6u));              /* 0x05DADC move.w $6(a0), d3 */
    r->d[4] = rd32(m, r->a[0]);                                        /* 0x05DAE0 move.l (a0), d4 */
    r->d[5] = rd32(m, r->a[0] + 0x8u);                                 /* 0x05DAE2 move.l $8(a0), d5 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[4] + (uint8_t)r->d[5]); /* 0x05DAE6 add.b d5, d4 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x05DAE8 swap d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] + (uint16_t)r->d[5])); /* 0x05DAEA add.w d5, d4 */
    wr32(m, r->a[0], r->d[4]);                                         /* 0x05DAEC move.l d4, (a0) */
    if ((uint8_t)r->d[4] == rd8(m, r->a[0] + 0xCu)) goto L_05DB28;     /* 0x05DAEE..0x05DAF2 cmp.b $c(a0), d4 ; beq.w $5db28 */
    push_long(m, r, r->a[0]);                                          /* 0x05DAF6 movem.l a0, -(a7) */
    push_long(m, r, 0x0005DB00u);                                      /* 0x05DAFA jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x0005DB06u);                                      /* 0x05DB00 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05DB06 movem.l (a7)+, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x05DB0A move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DB0C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DB0E add.w d0, d0 */
    r->a[0] = 0x0005DB72u;                                             /* 0x05DB10 lea.l $5db72(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05DB14 movea.l (a0, d0.w), a0 */
    r->a[1] = rd32(m, r->a[0]);                                        /* 0x05DB18 movea.l (a0), a1 */
    r->a[2] = rd32(m, r->a[0] + 0x4u);                                 /* 0x05DB1A movea.l $4(a0), a2 */
    wr32(m, r->a[1], r->d[2]);                                         /* 0x05DB1E move.l d2, (a1) */
    wr32(m, r->a[2], r->d[3]);                                         /* 0x05DB20 move.l d3, (a2) */
    r->d[0] = 0u;                                                      /* 0x05DB22 moveq #$0, d0 */
    goto L_05DAB8;                                                     /* 0x05DB24 bra.w $5dab8 */
L_05DB28:
    push_long(m, r, r->a[0]);                                          /* 0x05DB28 movem.l a0, -(a7) */
    push_long(m, r, 0x0005DB32u);                                      /* 0x05DB2C jsr $481ee.l */
    if (sKk_0481EE(m, r) < 0) return -1;
    push_long(m, r, 0x0005DB38u);                                      /* 0x05DB32 jsr $48246.l */
    if (sKk_048246(m, r) < 0) return -1;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05DB38 movem.l (a7)+, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x05DB3C move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DB3E add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x05DB40 add.w d0, d0 */
    wr32(m, r->a[0], 0xFFFFFFFFu);                                     /* 0x05DB42 move.l #$ffffffff, (a0) */
    r->a[0] = 0x0005DB72u;                                             /* 0x05DB48 lea.l $5db72(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x05DB4C movea.l (a0, d0.w), a0 */
    r->a[1] = rd32(m, r->a[0]);                                        /* 0x05DB50 movea.l (a0), a1 */
    r->a[2] = rd32(m, r->a[0] + 0x4u);                                 /* 0x05DB52 movea.l $4(a0), a2 */
    wr32(m, r->a[1], r->d[2]);                                         /* 0x05DB56 move.l d2, (a1) */
    wr32(m, r->a[2], r->d[3]);                                         /* 0x05DB58 move.l d3, (a2) */
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x05DB5A move.w #$ffff, d0 */
    goto L_05DAB8;                                                     /* 0x05DB5E bra.w $5dab8 */
L_05DBA2:
    r->d[4] = r->d[2];                                                 /* 0x05DBA2 move.l d2, d4 */
    r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);                       /* 0x05DBA4 swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x0003u)); /* 0x05DBA6 andi.w #$3, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x05DBAA add.w d2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x05DBAC add.w d2, d2 */
    r->a[0] = 0x0005DB62u;                                             /* 0x05DBAE lea.l $5db62(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x05DBB2 movea.l (a0, d2.w), a0 */
    r->d[4] &= 0x00FFFFFFu;                                            /* 0x05DBB6 andi.l #$ffffff, d4 */
    wr32(m, r->a[0], r->d[4]);                                         /* 0x05DBBC move.l d4, (a0) */
    wr32(m, r->a[0] + 0x4u, r->d[1]);                                  /* 0x05DBBE move.l d1, $4(a0) */
    wr8(m, r->a[0] + 0xCu, (uint8_t)r->d[0]);                          /* 0x05DBC2 move.b d0, $c(a0) */
    wr32(m, r->a[0] + 0x8u, r->d[3]);                                  /* 0x05DBC6 move.l d3, $8(a0) */
    r->d[0] = 0u;                                                      /* 0x05DBCA moveq #$0, d0 */
    r->d[1] = 0u;                                                      /* 0x05DBCC moveq #$0, d1 */
    r->d[2] = 0u;                                                      /* 0x05DBCE moveq #$0, d2 */
    r->d[3] = 0u;                                                      /* 0x05DBD0 moveq #$0, d3 */
    goto L_05DAB8;                                                     /* 0x05DBD2 bra.w $5dab8 */
}
