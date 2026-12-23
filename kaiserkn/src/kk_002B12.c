/* ROM 0x002B12: palette nibble-fade state: once the queued copy is done (sequence word changed), step every selected
 * nibble of the colour at A2+0xE by one, then queue the fill of the new colour (0x002CCE). Entered again at 0x002B74
 * while the DMA queue is full. */
#include "kk_auto.h"

/* ROM 0x002CCE: queue a 0x002DE2 word fill of D1 to A1, count D0; returns 1 if queued (Z=1), 0 if the queue is full. */
static int queue_fill(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[1]);                                      /* 0x002CCE move.l d1,-(a7) */
    push_long(m, r, 0x002CD2u);                                    /* 0x002CD0 bsr.b $2c92 */

    r->a[7] += 4u;                                                 /* 0x002C92 move.l (a7)+,d1 */
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1,-(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x002CD2u);                                    /* 0x002C98 move.l d1,-(a7) */
    r->a[0] = r->a[5] - 0x028Cu;                                   /* 0x002C9A lea.l -$28c(a5),a0 */
    r->d[1] = 0x0Fu;                                               /* 0x002C9E moveq #$f,d1 */
    while (rd32(m, r->a[0]) != 0u) {                               /* 0x002CA0, 0x002CA2 */
        r->a[0] += 0x12u;                                          /* 0x002CA4 lea.l $12(a0),a0 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));     /* 0x002CA8 dbra d1,$2ca0 */
        if ((uint16_t)r->d[1] == 0xFFFFu) {
            r->a[7] += 4u;                                         /* 0x002CAC rts */
            r->a[0] = rd32(m, r->a[7]);                            /* 0x002CD2 bne.b $2cfa ; 0x002CFA movem.l (a7)+,a0-a1 */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->d[1] = rd32(m, r->a[7] + 8u);                       /* 0x002CFE movem.l (a7)+,d1 */
            r->a[7] += 16u;                                        /* 0x002D02 rts */
            return 0;
        }
    }
    r->a[7] += 4u;                                                 /* 0x002CAC rts */
    r->a[1] = 0x002DE2u;                                           /* 0x002CD4 lea.l $2de2(pc),a1 */
    return Kk_002CD8(m, r) < 0 ? -1 : 1;                           /* 0x002CD8..0x002CF8 */
}

int Kk_002B12(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    uint16_t d2, d4;
    uint8_t d3;
    int queued;

    if (r->pc == 0x002B74u) {
        r->pc = rd32(m, r->a[7]);                                  /* where every rts below goes */
        goto L_002B74;
    }

    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2 + 0x10u)));     /* 0x002B12 move.w ([$10,a2]),d0 */
    if ((uint16_t)r->d[0] == rd16(m, a2 + 0x14u)) {                /* 0x002B18 cmp.w $14(a2),d0 ; 0x002B1C beq.b $2b10 */
        r->a[7] += 4u;                                             /* 0x002B10 rts */
        return 0;
    }
    wr16(m, a2 + 0x16u, 0u);                                       /* 0x002B1E clr.w $16(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));              /* 0x002B22 move.w $8(a2),d0 */
    wr16(m, a2 + 0x16u, (uint16_t)(rd16(m, a2 + 0x16u) + r->d[0])); /* 0x002B26 add.w d0,$16(a2) */
    d2 = rd16(m, a2 + 0x0Eu);                                      /* 0x002B2A move.w $e(a2),d2 */
    d3 = rd8(m, a2 + 0x06u);                                       /* 0x002B2E move.b $6(a2),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    d4 = 3u;                                                       /* 0x002B32 moveq #$3,d4 */
    r->d[7] = 0u;                                                  /* 0x002B34 moveq #$0,d7 */
    do {
        d2 = (uint16_t)((d2 << 4) | (d2 >> 12));                   /* 0x002B36 rol.w #$4,d2 */
        if (d3 & (1u << d4)) {                                     /* 0x002B38 btst.l d4,d3 ; 0x002B3A beq.b $2b60 */
            uint8_t n = (uint8_t)(d2 & 0x0Fu);                     /* 0x002B3C move.b d2,d0 ; 0x002B3E andi.b #$f,d0 */
            int step;
            if ((d3 & 0x80u) == 0u) {                              /* 0x002B42 tst.b d3 ; 0x002B44 bmi.b $2b4c */
                step = n != 0u;                                    /* 0x002B48 bcs.b $2b60 */
                n = (uint8_t)(n - 1u);                             /* 0x002B46 subq.b #$1,d0 ; 0x002B4A bra.b $2b54 */
            } else {
                n = (uint8_t)(n + 1u);                             /* 0x002B4C addq.b #$1,d0 */
                step = n < 0x10u;                                  /* 0x002B4E cmpi.b #$10,d0 ; 0x002B52 bcc.b $2b60 */
            }
            if (step) {
                n &= 0x0Fu;                                        /* 0x002B54 andi.b #$f,d0 */
                d2 = (uint16_t)((d2 & 0xFFF0u) | n);               /* 0x002B58 andi.b #$f0,d2 ; 0x002B5C or.b d0,d2 */
                r->d[7] = 0xFFFFFFFFu;                             /* 0x002B5E moveq #$ff,d7 */
            }
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | n;
        }
        d4 = (uint16_t)(d4 - 1u);                                  /* 0x002B60 dbra d4,$2b36 */
    } while (d4 != 0xFFFFu);
    r->d[2] = set_word(r->d[2], d2);
    r->d[4] = 0x0000FFFFu;
    if (r->d[7] == 0u) {                                           /* 0x002B64 tst.b d7 ; 0x002B66 bpl.w $2bd8 */
        wr32(m, a2, 0u);                                           /* 0x002BD8 clr.l (a2) */
        wr16(m, a2 + 4u, 0u);                                      /* 0x002BDA clr.w $4(a2) */
        r->a[7] += 4u;                                             /* 0x002BDE rts */
        return 0;
    }
    wr16(m, a2 + 0x0Eu, d2);                                       /* 0x002B6A move.w d2,$e(a2) */
    wr32(m, a2, 0x002B74u);                                        /* 0x002B6E move.l #$2b74,(a2) */

L_002B74:
    r->d[0] = 0xDFu;                                               /* 0x002B74 moveq #$0,d0 ; 0x002B76 move.w #$df,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                /* 0x002B7A move.w d2,d1 */
    r->a[1] = rd32(m, a2 + 0x0Au);                                 /* 0x002B7C movea.l $a(a2),a1 */
    push_long(m, r, 0x002B84u);                                    /* 0x002B80 jsr $2cce.w */
    queued = queue_fill(m, r);
    if (queued < 0) return -1; /* passes on the failure of a callee */
    if (queued == 0) {                                             /* 0x002B84 beq.b $2b94 */
        if ((int16_t)rd16(m, a2 + 0x16u) > 0)                      /* 0x002B86 tst.w $16(a2) ; 0x002B8A ble.b $2b92 */
            wr16(m, a2 + 0x16u, (uint16_t)(rd16(m, a2 + 0x16u) - 0x10u)); /* 0x002B8C subi.w #$10,$16(a2) */
        r->a[7] += 4u;                                             /* 0x002B92 rts */
        return 0;
    }
    wr32(m, a2 + 0x10u, r->a[0]);                                  /* 0x002B94 move.l a0,$10(a2) */
    wr16(m, a2 + 0x14u, rd16(m, r->a[0]));                         /* 0x002B98 move.w (a0),$14(a2) */
    wr32(m, a2, 0x002BA4u);                                        /* 0x002B9C move.l #$2ba4,(a2) */
    r->a[7] += 4u;                                                 /* 0x002BA2 rts */
    return 0;
}
