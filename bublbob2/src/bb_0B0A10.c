/* ROM 0x0B0A10: draw one stage's object list: bump the 0x0B2AE8 counter, spawn
 * the 0xFC marker, emit every triple of the per-index table at 0x0B0C56, spawn
 * the cursor sparkle 0x8A, then the selected icon 0x136 with its palette copy
 * (Line-A 0xA01F) and the closing sparkle 0x148. */
/* Fixed (stack check): write the entry movem.l d0-d3/a1,-(a7) 20-byte frame and pop it at exit, compute live CCR for 0xA01F, and update A1/D2. */
#include "bb_auto.h"

/* Line-A 0xA01F (handler 0x0ED85C, palette copy job queue), see bb_0004F6.c. */
static int sLineA_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr & 0xFFF0u)); /* 0x0EA2BC frame (after move.w #4,-(a7)) */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x0000001Fu;
    r->a[0] = ret_pc;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0B2AE8: if A5-0x326B == 2, add 3 to A5+0x6D3C and clamp it to 0x1E. */
static void s0B2AE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x326Bu) == 2u) {            /* 0x0B2AE8 cmpi.b ; 0x0B2AEE bne */
        uint16_t v = (uint16_t)(rd16(m, a5 + 0x6D3Cu) + 3u); /* 0x0B2AF0 addq.w #3 */
        wr16(m, a5 + 0x6D3Cu, v);
        if ((int16_t)v > 0x1E)                   /* 0x0B2B02 cmpi.w #$1e ; 0x0B2B08 ble */
            wr16(m, a5 + 0x6D3Cu, 0x001Eu);      /* 0x0B2B0A */
    }
    r->a[7] += 4u;                               /* 0x0B2B10 rts */
}

int Bb_0B0A10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_d3 = r->d[3], sv_a1 = r->a[1];

    r->a[7] -= 20u;                              /* 0x0B0A10 movem.l d0-d3/a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_d3);
    wr32(m, r->a[7] + 16u, sv_a1);

    wr8(m, a5 + 0x6D0Bu, 0u);                    /* 0x0B0A14 clr.b $6d0b(a5) */
    wr8(m, a5 + 0x6CEEu, 0u);                    /* 0x0B0A18 clr.b $6cee(a5) */
    wr8(m, a5 + 0x6CEFu, 0u);                    /* 0x0B0A1C clr.b $6cef(a5) */
    push_long(m, r, 0x000B0A26u);                /* 0x0B0A20 jsr $b2ae8 */
    s0B2AE8(m, r);
    push_word(m, r, 0x00FCu);                    /* 0x0B0A26 move.w #$fc,-(a7) */
    push_word(m, r, 0x00A0u);                    /* 0x0B0A2A move.w #$a0,-(a7) */
    push_word(m, r, 0x00D0u);                    /* 0x0B0A2E move.w #$d0,-(a7) */
    push_long(m, r, 0x000B0A36u);                /* 0x0B0A32 jsr $afc24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x0B0A36 lea $6(a7),a7 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 4u;      /* 0x0B0A3A move.w #$4,d0 */
    for (;;) {
        uint16_t d0 = (uint16_t)r->d[0];
        uint32_t a1 = rd32(m, 0x000B0C56u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0B0A3E */
        uint16_t d1 = rd16(m, a1);               /* 0x0B0A44 move.w (a1)+,d1 */
        a1 += 2u;
        r->a[1] = a1;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        for (;;) {
            uint16_t d2 = rd16(m, a1);           /* 0x0B0A46 move.w (a1)+,d2 */
            a1 += 2u;
            r->a[1] = a1;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
            if (d2 & 0x8000u)                    /* 0x0B0A48 bmi.b $b0a66 */
                break;
            d2 = (uint16_t)(d2 << 3);            /* 0x0B0A4A lsl.w #3,d2 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
            {
                uint16_t d3 = (uint16_t)(rd16(m, a1) << 3); /* 0x0B0A4C-0x0B0A4E */
                a1 += 2u;
                r->a[1] = a1;
                r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
                push_word(m, r, d1);             /* 0x0B0A50 */
                push_word(m, r, d2);             /* 0x0B0A52 */
                push_word(m, r, d3);             /* 0x0B0A54 */
            }
            push_long(m, r, 0x000B0A5Au);        /* 0x0B0A56 jsr $afc24 */
            if (Bb_0AFC24(m, r) < 0)
                return -1;
            r->a[7] += 6u;                       /* 0x0B0A5A lea $6(a7),a7 */
            if (r->sr & 1u)                      /* 0x0B0A5E bcs.b $b0a66 */
                break;
            wr8(m, a5 + 0x6D0Bu, (uint8_t)(rd8(m, a5 + 0x6D0Bu) + 1u)); /* 0x0B0A60 */
            /* 0x0B0A64 bra.b $b0a46: back to the y/type pair read */
        }
        d0--;                                    /* 0x0B0A66 dbra d0,$b0a3e */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)
            break;
    }
    {
        uint16_t d0 = (uint16_t)(rd16(m, a5 + 0x6CB2u) & 7u); /* 0x0B0A6A-0x0B0A6E */
        if (rd16(m, a5 + 0x00F6u) == 0x10u && rd8(m, a5 + 0x6CF2u) != 0u) /* 0x0B0A72-0x0B0A7E */
            d0 = 7u;                             /* 0x0B0A80 */
        d0 = rd16(m, 0x000B0C76u + d0 * 2u);     /* 0x0B0A84 move.w $1f0(pc,d0.w*2),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        push_word(m, r, d0);                     /* 0x0B0A8A */
    }
    push_word(m, r, 0x00A0u);                    /* 0x0B0A8C */
    push_word(m, r, 0x008Au);                    /* 0x0B0A90 */
    push_long(m, r, 0x000B0A98u);                /* 0x0B0A94 jsr $afc24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x0B0A98 lea $6(a7),a7 */
    if ((int16_t)rd16(m, a5 + 0x00FAu) < 0x000B) /* 0x0B0A9C cmpi.w #$b ; 0x0B0AA2 blt */
        goto tail;
    if ((int16_t)rd16(m, a5 + 0x00FAu) > 0x0010) /* 0x0B0AA6 cmpi.w #$10 ; 0x0B0AAC bgt */
        goto tail;
    push_word(m, r, 0x0136u);                    /* 0x0B0AB0 */
    push_word(m, r, 0x00A0u);                    /* 0x0B0AB4 */
    push_word(m, r, 0x008Au);                    /* 0x0B0AB8 */
    push_long(m, r, 0x000B0AC0u);                /* 0x0B0ABC jsr $afc24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x0B0AC0 lea $6(a7),a7 */
    if (r->sr & 1u)                              /* 0x0B0AC4 bcs.b $b0b3c */
        goto tail;
    wr16(m, r->a[3] + 0x12u, 0x07D0u);           /* 0x0B0AC6 move.w #$7d0,$12(a3) */
    wr8(m, r->a[3] + 0x0Eu, 0xAAu);              /* 0x0B0ACC move.b #$aa,$e(a3) */
    if (rd16(m, a5 + 0x00FAu) != 0x0010u) {      /* 0x0B0AD2 cmpi.w #$10 ; 0x0B0AD8 beq */
        wr16(m, r->a[3] + 0x0Au, 0x009Cu);       /* 0x0B0ADA move.w #$9c,$a(a3) */
        wr16(m, r->a[3] + 0x2Cu, 5u);            /* 0x0B0AE0 move.w #5,$2c(a3) */
        push_long(m, r, 0x000B0BD6u);            /* 0x0B0AE6 pea.l $b0bd6(pc) */
    } else {
        wr16(m, r->a[3] + 0x0Au, 0x008Au);       /* 0x0B0B0C move.w #$8a,$a(a3) */
        wr16(m, r->a[3] + 0x2Cu, 4u);            /* 0x0B0B12 move.w #4,$2c(a3) */
        push_long(m, r, 0x000B0B56u);            /* 0x0B0B18 pea.l $b0b56(pc) */
    }
    push_long(m, r, 0x00446A80u);                /* 0x0B0AEC / 0x0B0B1E pea.l $446a80 */
    push_word(m, r, 0x0020u);                    /* 0x0B0AF2 / 0x0B0B24 */
    push_word(m, r, 4u);                         /* 0x0B0AF6 / 0x0B0B28 */
    push_word(m, r, 4u);                         /* 0x0B0AFA / 0x0B0B2C */
    push_word(m, r, 4u);                         /* 0x0B0AFE / 0x0B0B30 */
    if (sLineA_a01f(m, r, (rd16(m, a5 + 0x00FAu) != 0x0010u) ? 0x000B0B06u : 0x000B0B38u) < 0)
        return -1;
    r->a[7] += 0x10u;                            /* 0x0B0B06 / 0x0B0B38 adda.w #$10,a7 */
tail:
    push_word(m, r, 0x0148u);                    /* 0x0B0B3C move.w #$148,-(a7) */
    push_word(m, r, 0u);                         /* 0x0B0B40 */
    push_word(m, r, 0u);                         /* 0x0B0B44 */
    push_long(m, r, 0x000B0B4Cu);                /* 0x0B0B48 jsr $afc24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                               /* 0x0B0B4C lea $6(a7),a7 */
    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2; r->d[3] = sv_d3; r->a[1] = sv_a1;
    r->a[7] += 20u;                              /* 0x0B0B50 movem.l (a7)+,d0-d3/a1 */
    r->a[7] += 4u;                               /* 0x0B0B54 rts */
    return 0;
}
