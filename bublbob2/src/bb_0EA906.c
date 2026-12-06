/* ROM 0x0EA906: dump the 8 sound-driver slot lines: 0x0EA8F6 clears the 8
 * words at A5-0x7E7E to 0x60, then for D7 = 1..8 the "cursor" of the record
 * list (A5-0x7E82 through A6-0xA, stepping 0xE per line) is printed through
 * 0x0EA8AE. Both A6-0xA and D7 are saved and restored. */
/* Fixed stack: Line-A frames stack the trap SR (0x2700 | CCR), set A0 =
 * opcode PC + 4 and advance the stacked PC to opcode + 4; the bsr return table
 * uses the instruction-after addresses, and 0x0EE478 is inlined because the src
 * copy pushes bsr return 0x0EE494 instead of 0x0EE498. */
#include "bb_auto.h"

/* Line-A dispatcher 0x0EA2BC (index = low 7 bits of the dc.w $A0xx).  SR is
 * the trap SR (supervisor/IPL 7 | CCR); A0 becomes stacked PC + 4 and the
 * stacked PC is advanced to opcode + 4 before the rte. */
static int sLineA(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  uint16_t sr, int (*handler)(const f3mem_t *, f3regs_t *))
{
    uint32_t frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                        /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                   /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = opc_pc + 4u;                           /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                    /* 0x0EA2D4 jsr handler */
    if (handler(m, r) < 0)
        return -1;
    wr32(m, frame + 6u, opc_pc + 4u);                /* 0x0EA2CC stacked PC */
    r->d[0] = rd32(m, frame - 8u);                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                        /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0EA8F6: fill the 8 words at A5-0x7E7E with 0x60. */
static void s_0EA8F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x7E7Eu;
    uint16_t d7 = 7u;

    r->a[0] = a0;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    for (;;) {                                       /* 0x0EA8FC move.w #$60,(a0)+ ; dbra */
        wr16(m, a0, 0x0060u);
        a0 += 2u;
        r->a[0] = a0;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] += 4u;                                   /* 0x0EA904 rts */
}

/* ROM 0x0EE478: Line-A 0xA00E handler (corrected local copy: the src copy
 * pushes bsr return 0x0EE494 instead of 0x0EE498).  link.w a6,#-0x10 reserves
 * 16 local bytes, movem.l d0-d2/d6-d7/a0-a4 saves 40, then bsr 0x0EE4A4
 * pushes 0x0EE498.  Only the literals and the "%<w>.<p>x" conversion are
 * modelled (the only formats this routine is given are "--" and "%2.2x"). */
static int h_a00e(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a6, a4, fmt, a1, a2;
    const uint8_t attr = rd8(m, a5 - 0x789Eu);  /* 0x0EE4BC move.b -$789e(a5),d0 */
    uint8_t c;

    push_long(m, r, r->a[6]);                   /* 0x0EE478 link.w a6,#-$10 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 0x10u;                           /* the link displacement */
    r->a[7] -= 40u;                             /* 0x0EE47C movem.l d0-d2/d6-d7/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[6]);
    wr32(m, r->a[7] + 16u, r->d[7]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);
    wr32(m, r->a[7] + 36u, r->a[4]);
    a4 = rd32(m, a6);                           /* 0x0EE480 movea.l (a6),a4 */
    fmt = rd32(m, a4 + 0x0Cu);                  /* 0x0EE482 movea.l $c(a4),a0 */
    a1 = a4 + 0x10u;                            /* 0x0EE486 lea $10(a4),a1 */
    a2 = rd32(m, a5 - 0x78A8u);                 /* 0x0EE48A movea.l -$78a8(a5),a2 */
    wr8(m, a6 - 4u, 2u);                        /* 0x0EE48E move.b #$2,-$4(a6) */
    push_long(m, r, 0x000EE498u);               /* 0x0EE494 bsr.w $ee4a4 */
    while ((c = rd8(m, fmt)) != 0u) {           /* 0x0EE4A4 move.b (a0)+,d0 */
        fmt++;
        if (c == 0x25u) {                       /* 0x0EE4A8 cmpi.b #$25,d0 */
            uint32_t arg = rd32(m, a1);         /* 0x0EE590 move.l (a1)+,d0 */
            uint32_t prec = 0u;
            unsigned n = 0;
            uint8_t digits[8];

            a1 += 4u;
            while (rd8(m, fmt) >= 0x30u && rd8(m, fmt) <= 0x39u) /* width */
                fmt++;
            if (rd8(m, fmt) == 0x2Eu) {         /* 0x0EE4DE cmpi.b #$2e,d0 */
                fmt++;
                while (rd8(m, fmt) >= 0x30u && rd8(m, fmt) <= 0x39u) {
                    prec = prec * 10u + (uint32_t)(rd8(m, fmt) - 0x30u);
                    fmt++;
                }
            }
            if (rd8(m, fmt) == 0x78u) {         /* 0x0EE4EE cmpi.b #$78,d0 */
                do {
                    digits[n++] = (uint8_t)"0123456789abcdef"[arg & 0xFu];
                    arg >>= 4;
                } while (arg != 0u);
                while ((uint32_t)n < (prec != 0u ? prec : 1u))
                    digits[n++] = 0x30u;
            }
            fmt++;                              /* the conversion letter */
            while (n > 0u) {
                wr16(m, a2, (uint16_t)((uint32_t)attr << 8 | digits[--n])); /* 0x0EE4C2 */
                a2 += 2u;
            }
        } else {                                /* 0x0EE4B6..0x0EE4C2 move.w d0,(a2)+ */
            wr16(m, a2, (uint16_t)((uint32_t)attr << 8 | c));
            a2 += 2u;
        }
    }
    r->a[7] += 4u;                              /* 0x0EE4A4 rts */
    wr32(m, a5 - 0x78A8u, a2);                  /* 0x0EE498 move.l a2,-$78a8(a5) */
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0EE49C movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 40u;
    r->a[6] = rd32(m, r->a[7]);                 /* 0x0EE4A0 unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0EE4A2 rts */
    return 0;
}

/* ROM 0x0EA8AE: one sound-slot line. Line-A 0xA00D (0x0EE83C cursor) with the
 * position of the records at A6+8 and A6-0xA from 0x0EC830 (D0 += 0xD, D1 =
 * row), then Line-A 0xA00E (0x0EE478): "--" when the record's first byte is
 * >= 2, else "%2.2x" with the word A5-0x7E80+D7*2. */
static int s_0EA8AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7;
    uint32_t a0;

    push_long(m, r, r->d[7]);                        /* 0x0EA8AE move.l d7,-(a7) */
    push_long(m, r, 0x0000EA8B4u);                   /* 0x0EA8B0 bsr.w $ec830 */
    Bb_0EC830(m, r);
    {
        uint16_t d0lo = (uint16_t)r->d[0];
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(d0lo + 0x000Du); /* 0x0EA8B4 */
        r->sr = (uint16_t)((r->sr & ~0x10u) | ((d0lo > 0xFFF2u) ? 0x10u : 0u));
    }
    push_word(m, r, (uint16_t)r->d[0]);              /* 0x0EA8B8 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);              /* 0x0EA8BA move.w d1,-(a7) */
    /* the last move.w before the trap sets N/Z of the pushed D1 word */
    if (sLineA(m, r, 0x0000EA8BCu, 0xA00Du,
               (uint16_t)(0x2700u | (r->sr & 0x10u)
                          | (((r->d[1] & 0xFFFFu) == 0u) ? 0x04u : 0u)
                          | (((r->d[1] & 0x8000u) != 0u) ? 0x08u : 0u)),
               Bb_0EE83C) < 0)                       /* 0x0EA8BC dc.w $a00d */
        return -1;
    r->a[7] += 4u;                                   /* 0x0EA8C0 addq.l #$4,a7 */
    r->d[7] = rd32(m, r->a[7]);                      /* 0x0EA8C2 move.l (a7)+,d7 */
    r->a[7] += 4u;
    d7 = (uint16_t)r->d[7];
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EA8C4 */
    r->a[0] = rd32(m, a5 - 0x7348u);                 /* 0x0EA8C8 */
    a0 = r->a[0];
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u); /* 0x0EA8CC */
    r->a[0] = a0;
    if ((int8_t)rd8(m, a0) < 2) {                    /* 0x0EA8D0 cmpi.b #2,(a0) ; blt */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a5 - 0x7E80u + (uint32_t)d7 * 2u); /* 0x0EA8E2 */
        push_long(m, r, r->d[6]);                    /* 0x0EA8E8 move.l d6,-(a7) */
        push_long(m, r, 0x0000EA982u);               /* 0x0EA8EA pea.l $ea982(pc) "%2.2x" */
        if (sLineA(m, r, 0x0000EA8EEu, 0xA00Eu,
                   (uint16_t)(0x2700u | (r->sr & 0x10u)
                              | ((r->d[6] == 0u) ? 0x04u : 0u)
                              | ((r->d[6] & 0x80000000u) ? 0x08u : 0u)),
                   h_a00e) < 0)                   /* 0x0EA8EE dc.w $a00e */
            return -1;
        r->a[7] += 8u;                               /* 0x0EA8F2 addq.l #$8,a7 */
    } else {
        push_long(m, r, 0x0000EA988u);               /* 0x0EA8D6 pea.l $ea988(pc) "--" */
        if (sLineA(m, r, 0x0000EA8DAu, 0xA00Eu,
                   (uint16_t)(0x2700u | (r->sr & 0x10u)
                              | ((r->d[7] == 0u) ? 0x04u : 0u)
                              | ((r->d[7] & 0x80000000u) ? 0x08u : 0u)),
                   h_a00e) < 0)                   /* 0x0EA8DA dc.w $a00e */
            return -1;
        r->a[7] += 4u;                               /* 0x0EA8DE addq.l #$4,a7 */
    }
    r->a[7] += 4u;                                   /* rts */
    return 0;
}

int Bb_0EA906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t sv_d7 = r->d[7];
    uint32_t sv_list = rd32(m, a6 - 0x0Au);
    static const uint32_t ret[8] = { 0x0000EA91Au, 0x0000EA926u, 0x0000EA934u,
                                     0x0000EA942u, 0x0000EA950u, 0x0000EA95Eu,
                                     0x0000EA96Cu, 0x0000EA97Au };
    unsigned i;

    push_long(m, r, 0x0000EA908u);                   /* 0x0EA906 bsr.b $ea8f6 */
    s_0EA8F6(m, r);
    push_long(m, r, sv_list);                        /* 0x0EA908 move.l -$a(a6),-(a7) */
    push_long(m, r, sv_d7);                          /* 0x0EA90C move.l d7,-(a7) */
    r->d[7] = 1u;                                    /* 0x0EA90E moveq #$1,d7 */
    wr32(m, a6 - 0x0Au, 0x000EA758u);                /* 0x0EA910 move.l #$ea758,-$a(a6) */
    for (i = 0; i < 8u; i++) {
        if (i != 0u) {
            r->d[7] = (uint32_t)(i + 1u);            /* 0x0EA91A .. 0x0EA96C moveq #$n,d7 */
            wr32(m, a6 - 0x0Au, rd32(m, a6 - 0x0Au) + 0x0Eu); /* addi.l #$e,-$a(a6) */
        }
        push_long(m, r, ret[i]);                     /* bsr.w $ea8ae */
        if (s_0EA8AE(m, r) < 0)
            return -1;
    }
    r->d[7] = rd32(m, r->a[7]);                      /* 0x0EA97A move.l (a7)+,d7 */
    r->a[7] += 4u;
    wr32(m, a6 - 0x0Au, rd32(m, r->a[7]));           /* 0x0EA97C move.l (a7)+,-$a(a6) */
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* 0x0EA980 rts */
    return 0;
}
