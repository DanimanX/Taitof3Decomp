/* ROM 0x002BC8: palette fade nibble-step state handler; steps active nibbles of +0x0E and queues word-fill via 0x002CCE. */
#include "kk_auto.h"

/* ROM 0x002CCE: reserve a DMA slot in A5-0x28C for 0x002DE2 word fill of D1 to A1, count D0; returns 1 on success (Z=1), 0 if full. */
static int sKk_002CCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret_2cd2;
    uint16_t d1w;
    int found = 0;

    push_long(m, r, r->d[1]);                                      /* 0x002CCE move.l d1,-(a7) */
    push_long(m, r, 0x00002CD2u);                                  /* 0x002CD0 bsr.b $2c92 */

    ret_2cd2 = rd32(m, r->a[7]); r->a[7] += 4u;                    /* 0x002C92 move.l (a7)+,d1 */
    r->d[1] = ret_2cd2;
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                      /* 0x002C98 move.l d1,-(a7) */

    r->a[0] = r->a[5] - 0x028Cu;                                   /* 0x002C9A lea.l -$28c(a5),a0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x002C9E moveq #$f,d1 */
    d1w = 0x000Fu;
    for (;;) {
        if (rd32(m, r->a[0]) == 0u) {                              /* 0x002CA0 tst.l (a0) ; 0x002CA2 beq.b $2cac */
            found = 1;
            break;
        }
        r->a[0] += 0x12u;                                          /* 0x002CA4 lea.l $12(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (d1w == 0xFFFFu) {
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
            break;
        }
    }
    r->a[7] += 4u;                                                 /* 0x002CAC rts */

    if (!found) {                                                  /* 0x002CD2 bne.b $2cfa */
        /* 0x002CFA (not run in this copy, not counted here: validated in another file) */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[7] += 4u;
        return 0;
    }

    r->a[1] = 0x00002DE2u;                                         /* 0x002CD4 lea.l $2de2(pc),a1 */
    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002CD8 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Au, rd32(m, r->a[7] + 8u));                /* 0x002CDC move.l $8(a7),$a(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, r->a[7] + 4u));                /* 0x002CE2 move.l $4(a7),$e(a0) */

    push_long(m, r, 0x00002CEAu);                                  /* 0x002CE8 bsr.b $2cae */
    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    {
        uint16_t seq = (uint16_t)(rd16(m, r->a[5] - 0x016Cu) + 1u);/* 0x002CB0..0x002CB4 */
        if (seq == 0u) {                                           /* 0x002CB6 bne.b $2cba */
            r->d[1] = 0x00000001u;                                 /* 0x002CB8 moveq #$1,d1 */
            seq = 1u;
        } else {
            r->d[1] = (r->d[1] & 0xFFFF0000u) | seq;
        }
        wr16(m, r->a[5] - 0x016Cu, seq);                           /* 0x002CBA move.w d1,-$16c(a5) */
        wr16(m, r->a[0], seq);                                     /* 0x002CBE move.w d1,(a0) */
    }
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */

    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002CEA move.l a1,-$4(a0) */
    r->a[7] += 4u;                                                 /* 0x002CF0 addq.l #$4,a7 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002CF2 movea.l (a7)+,a1 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;                     /* 0x002CF4 movem.l (a7)+,d1 */
    r->a[7] += 4u;                                                 /* 0x002CF8 rts */
    return 1;
}

int Kk_002BC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t acc = (int16_t)rd16(m, a2 + 0x16u);
    uint16_t d0w, d2w, d4w;
    uint8_t d3b, d0b;
    uint32_t d7;

    if (r->pc == 0x002CCEu) { if (sKk_002CCE(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    if (acc > 0) {                                                 /* 0x002BC8 tst.w $16(a2) ; 0x002BCC ble.w $2b22 */
        wr16(m, a2 + 0x16u, (uint16_t)(acc - 0x10));               /* 0x002BD0 subi.w #$10,$16(a2) */
        r->a[7] += 4u;                                             /* 0x002BD6 rts */
        return 0;
    }

    d0w = rd16(m, a2 + 8u);                                        /* 0x002B22 move.w $8(a2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr16(m, a2 + 0x16u, (uint16_t)((uint16_t)acc + d0w));          /* 0x002B26 add.w d0,$16(a2) */
    d2w = rd16(m, a2 + 0x0Eu);                                     /* 0x002B2A move.w $e(a2),d2 */
    d3b = rd8(m, a2 + 6u);                                         /* 0x002B2E move.b $6(a2),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    d4w = 3u;                                                      /* 0x002B32 moveq #$3,d4 */
    d7 = 0u;                                                       /* 0x002B34 moveq #$0,d7 */

    for (;;) {
        d2w = (uint16_t)((d2w << 4) | (d2w >> 12));                /* 0x002B36 rol.w #$4,d2 */
        if ((d3b & (1u << d4w)) != 0u) {                           /* 0x002B38 btst.l d4,d3 ; 0x002B3A beq.b $2b60 */
            int changed = 0;
            d0b = (uint8_t)(d2w & 0x0Fu);                          /* 0x002B3C..0x002B3E move.b d2,d0 ; andi.b #$f,d0 */
            if ((int8_t)d3b < 0) {                                 /* 0x002B42 tst.b d3 ; 0x002B44 bmi.b $2b4c */
                d0b = (uint8_t)(d0b + 1u);                         /* 0x002B4C addq.b #$1,d0 */
                if (d0b < 0x10u) {                                 /* 0x002B4E cmpi.b #$10,d0 ; 0x002B52 bcc.b $2b60 */
                    changed = 1;
                }
            } else {
                uint8_t prev = d0b;
                d0b = (uint8_t)(d0b - 1u);                         /* 0x002B46 subq.b #$1,d0 */
                if (prev != 0u) {                                  /* 0x002B48 bcs.b $2b60 */
                    changed = 1;
                }
            }
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            if (changed) {
                d0b &= 0x0Fu;                                      /* 0x002B54 andi.b #$f,d0 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                d2w = (uint16_t)((d2w & 0xFFF0u) | d0b);           /* 0x002B58..0x002B5C andi.b #$f0,d2 ; or.b d0,d2 */
                d7 = 0xFFFFFFFFu;                                  /* 0x002B5E moveq #$ff,d7 */
            }
        }
        d4w = (uint16_t)(d4w - 1u);                                /* 0x002B60 dbra d4,$2b36 */
        if (d4w == 0xFFFFu) {
            break;
        }
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[4] = 0x0000FFFFu;                                         /* moveq cleared the high word, dbra ends at FFFF */
    r->d[7] = d7;

    if ((int8_t)(d7 & 0xFFu) >= 0) {                               /* 0x002B64 tst.b d7 ; 0x002B66 bpl.w $2bd8 */
        wr32(m, a2, 0u);                                           /* 0x002BD8 clr.l (a2) */
        wr16(m, a2 + 4u, 0u);                                      /* 0x002BDA clr.w $4(a2) */
        r->a[7] += 4u;                                             /* 0x002BDE rts */
        return 0;
    }

    wr16(m, a2 + 0x0Eu, d2w);                                      /* 0x002B6A move.w d2,$e(a2) */
    wr32(m, a2, 0x00002B74u);                                      /* 0x002B6E move.l #$2b74,(a2) */
    r->d[0] = 0x000000DFu;                                         /* 0x002B74..0x002B76 moveq #$0,d0 ; move.w #$df,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d2w;                       /* 0x002B7A move.w d2,d1 */
    r->a[1] = rd32(m, a2 + 0x0Au);                                 /* 0x002B7C movea.l $a(a2),a1 */

    push_long(m, r, 0x00002B84u);                                  /* 0x002B80 jsr $2cce.w */
    if (sKk_002CCE(m, r)) {                                        /* 0x002B84 beq.b $2b94 */
        wr32(m, a2 + 0x10u, r->a[0]);                              /* 0x002B94 move.l a0,$10(a2) */
        wr16(m, a2 + 0x14u, rd16(m, r->a[0]));                     /* 0x002B98 move.w (a0),$14(a2) */
        wr32(m, a2, 0x00002BA4u);                                  /* 0x002B9C move.l #$2ba4,(a2) */
        r->a[7] += 4u;                                             /* 0x002BA2 rts */
        return 0;
    }

    /* 0x002B86 (not run in this copy, not counted here: validated in another file) */
    acc = (int16_t)rd16(m, a2 + 0x16u);
    if (acc > 0) {
        wr16(m, a2 + 0x16u, (uint16_t)(acc - 0x10));
    }
    r->a[7] += 4u;
    return 0;
}
