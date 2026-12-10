/* ROM 0x03BB10: Count down a debris script and spawn fragments from its commands. */
#include "gl_auto.h"

/* ROM 0x0B55EA: Copy the staged sound packet to the DPRAM ring. */
static void flush_packet(const f3mem_t *m, f3regs_t *r, uint16_t *index, uint32_t ret)
{
    push_long(m, r, ret);
    uint32_t packet = r->a[5] + 0x7122u; /* 0x0B55EA */
    unsigned length = rd8(m, packet); /* 0x0B55EE / 0x0B55F0 */
    for (unsigned i = 0; i < length; ++i) {
        wr8(m, 0xC00000u + *index, rd8(m, packet + i)); /* 0x0B55F2 / 0x0B55FA */
        *index = (uint16_t)((*index + 1u) & 0x3FFu); /* 0x0B55FE–0x0B5604 */
    }
    r->a[7] += 4u; /* 0x0B5608 */
}

/* ROM 0x0B574E: Queue an audio channel update and retain the new value. */
static void update_channel(const f3mem_t *m, f3regs_t *r, uint16_t *index)
{
    uint32_t command = r->a[0];
    uint8_t channel = rd8(m, command), key = rd8(m, command + 2u);
    uint16_t offset = (uint16_t)((channel - 1u) * 8u); /* 0x0B574E–0x0B5756 */
    offset = (uint16_t)((offset & 0xFF00u) | ((offset + key) & 0xFFu)); /* 0x0B5758 */
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int32_t)(int16_t)offset; /* 0x0B575C */
    push_long(m, r, cache);
    uint32_t packet = r->a[5] + 0x7122u;
    uint8_t previous = rd8(m, cache); /* 0x0B5762 */
    if (previous != 0u) { /* 0x0B5768 */
        wr16(m, packet, 0x058Fu); /* 0x0B576A / 0x0B576E */
        wr8(m, packet + 2u, channel); /* 0x0B5772 */
        wr8(m, packet + 3u, key); /* 0x0B5774 */
        wr8(m, packet + 4u, previous); /* 0x0B5778 */
        flush_packet(m, r, index, 0x0B577Eu); /* 0x0B577A */
    }
    wr16(m, packet, 0x068Du); /* 0x0B577E / 0x0B5782 */
    wr8(m, packet + 2u, channel); /* 0x0B5786 */
    wr8(m, packet + 3u, key); /* 0x0B5788 */
    wr8(m, packet + 4u, rd8(m, command + 3u)); /* 0x0B578C */
    wr8(m, packet + 5u, rd8(m, command + 4u)); /* 0x0B5790 */
    flush_packet(m, r, index, 0x0B5798u); /* 0x0B5794 */
    wr16(m, packet, 0x068Eu); /* 0x0B5798 / 0x0B579C */
    wr8(m, packet + 2u, channel); /* 0x0B57A0 */
    wr8(m, packet + 3u, key); /* 0x0B57A2 */
    wr8(m, packet + 4u, rd8(m, command + 5u)); /* 0x0B57A6 */
    wr8(m, packet + 5u, rd8(m, command + 1u)); /* 0x0B57AA */
    flush_packet(m, r, index, 0x0B57B2u); /* 0x0B57AE */
    r->a[7] += 4u; /* 0x0B57B2 */
    wr8(m, cache, rd8(m, command + 5u)); /* 0x0B57B4 */
    r->a[7] += 4u; /* 0x0B57B8 */
}

/* ROM 0x0B562A: Gate and dispatch a sound command. */
static int Hw_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0)          /* 0x0B562A tst.b -$5d1c(a5) ; bmi */
        goto deep;
    if ((int8_t)rd8(m, a5 - 0x5D50u) == 0) {       /* 0x0B5630 tst.b -$5d50(a5) ; beq */
        r->a[7] += 4u;                             /* 0x0B563C rts */
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x5CF7u) != 0)         /* 0x0B5636 tst.b -$5cf7(a5) ; bne */
        goto deep;
    r->a[7] += 4u;                                 /* 0x0B563C rts */
    return 0;
deep:
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {        /* 0x0B563E tst.b -$7f5c(a5) ; bmi 0x0B563C */
        r->a[7] += 4u;                             /* rts */
        return 0;
    }
    uint32_t saved_sp = r->a[7];
    r->a[7] -= 24u; /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    for (unsigned i = 0; i < 3u; ++i) {
        wr32(m, r->a[7] + 4u * i, r->d[i]);
        wr32(m, r->a[7] + 12u + 4u * i, r->a[i]);
    }
    int16_t command = (int16_t)rd16(m, saved_sp + 4u); /* 0x0B564E */
    if (rd8(m, a5 + 0x70A0u) == 0 && command >= 0 && /* 0x0B5648 / 0x0B564C / 0x0B5652 */
        command <= (int16_t)rd16(m, 0x0B5EB4u)) { /* 0x0B5654–0x0B565C */
        r->a[1] = 0xC00000u; /* 0x0B565E */
        uint16_t index = (uint16_t)(rd16(m, 0xC00480u) >> 1); /* 0x0B5664 / 0x0B5668 */
        r->d[1] = set_word(r->d[1], index);
        uint32_t table = rd32(m, a5 + 0x709Cu); /* 0x0B566A */
        r->a[0] = rd32(m, table + (uint32_t)command * 4u); /* 0x0B566E */
        uint8_t kind = rd8(m, r->a[0]++); /* 0x0B5672 / 0x0B5674 */
        int16_t offset = (int16_t)rd16(m, 0x0B568Eu + 2u * kind); /* 0x0B5676 */
        r->d[0] = (uint16_t)offset;
        push_long(m, r, 0x0B5682u); /* 0x0B567E */
        uint32_t handler = 0x0B568Eu + (uint32_t)(int32_t)offset;
        if (handler == 0x0B574Eu) {
            update_channel(m, r, &index);
        } else if (handler == 0x0B5698u) {
            if (Gl_0B5698(m, r) < 0)
                return -1;
            index = (uint16_t)r->d[1];
        } else {
            return -1; /* 0x0B570A / 0x0B57BA / 0x0B57D0: no capture reaches these handlers yet. */
        }
        wr16(m, 0xC00480u, (uint16_t)(2u * index)); /* 0x0B5682 / 0x0B5684 */
    }
    r->a[7] = saved_sp;
    for (unsigned i = 0; i < 3u; ++i) { /* 0x0B5688 */
        r->d[i] = rd32(m, saved_sp - 24u + 4u * i);
        r->a[i] = rd32(m, saved_sp - 12u + 4u * i);
    }
    r->a[7] += 4u; /* 0x0B568C */
    return 0;
}

/* ROM 0x03A606: allocate one object slot (48 slots, 0x80 bytes each, forward
 * from 0x41C608 or backward from 0x41DE08 depending on the byte at A5+0x620D)
 * and seed it with D3 (type), the ROM table 0x394B4[type], D0-D2, D4 and some
 * zeros. A1 = the slot, or 0 if none is free. Called with the return address
 * already pushed. */
static void Alloc_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    int found = 0;

    push_long(m, r, r->d[7]);                      /* 0x03A606 move.l d7,-(a7) */
    wr8(m, a5 + 0x620Du, (uint8_t)~rd8(m, a5 + 0x620Du)); /* 0x03A608 not.b $620d(a5) */

    if ((int8_t)rd8(m, a5 + 0x620Du) < 0) {        /* 0x03A60C bmi.b $3a62c */
        a1 = 0x41DE08u;                            /* 0x03A62C lea.l $41de08.l,a1 */
        d7 = 0x002Fu;                              /* 0x03A632 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x80u;                           /* 0x03A636 lea.l -$80(a1),a1 */
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A63A tst.w (a1) ; beq */
            d7--;                                  /* 0x03A63E dbra */
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x41C608u;                            /* 0x03A60E lea.l $41c608.l,a1 */
        d7 = 0x002Fu;                              /* 0x03A614 move.w #$2f,d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A618 tst.w (a1) ; beq */
            a1 += 0x80u;                           /* 0x03A61C lea.l $80(a1),a1 */
            d7--;                                  /* 0x03A620 dbra */
            if (d7 == 0xFFFFu)
                break;
        }
    }

    if (!found) {
        r->d[7] = rd32(m, r->a[7]);                /* 0x03A624/0x03A642 move.l (a7)+,d7 */
        r->a[7] += 4u;
        r->a[1] = 0u;                              /* 0x03A626/0x03A644 suba.l a1,a1 */
        r->a[7] += 4u;                             /* 0x03A648/0x03A62A rts */
        return;
    }

    wr16(m, a1 + 0x00u, (uint16_t)r->d[3]);        /* 0x03A64A move.w d3,(a1) */
    /* 0x03A64C move.l $ee66(a16,d3.w*4),$4(a1) -- table base 0x394B4 */
    wr32(m, a1 + 0x04u, rd32(m, 0x394B4u + (r->d[3] & 0xFFu) * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                  /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                  /* 0x03A65A move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                       /* 0x03A65E clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                       /* 0x03A662 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                       /* 0x03A666 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                  /* 0x03A66A move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                  /* 0x03A670 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A676 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                                  /* 0x03A678 tst.l a1 */
    r->a[7] += 4u;                                 /* 0x03A67A rts */
}

int Gl_03BB10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t ptr, h;
    uint16_t v;
    int8_t sb;

    goto at_3BB10;

loop:
    /* 0x03BADC move.b ([$64,a4]),$68(a4) */
    ptr = rd32(m, a4 + 0x64u);
    sb = (int8_t)rd8(m, ptr);
    wr8(m, a4 + 0x68u, (uint8_t)sb);
    if (sb == 0)                                   /* 0x03BAE4 beq.b $3bb18 */
        goto at_3BB18;
    if (rd8(m, a4 + 0x68u) != 0xFFu)               /* 0x03BAE6 cmpi.b #$ff,$68(a4) ; bne.b $3bb10 */
        goto at_3BB10;

    v = rd8(m, ptr + 1u);                          /* 0x03BAEE move.b ([$64,a4],$1),d0 */
    if (v == 0xFFu) {                              /* 0x03BAF6 cmpi.b #$ff,d0 ; beq.b $3baa2 */
        wr16(m, a4, 0u);                           /* 0x03BAA2 clr.w (a4) */
        r->a[7] += 4u;                             /* 0x03BAA4 rts */
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;         /* 0x03BAFC andi.w #$ff,d0 */
    push_word(m, r, (uint16_t)r->d[0]);            /* 0x03BB00 move.w d0,-(a7) */
    push_long(m, r, 0x03BB08u);                    /* 0x03BB02 jsr $b562a.l */
    if (Hw_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                 /* 0x03BB08 addq.l #$2,a7 */
    wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 2u); /* 0x03BB0A addq.l #$2,$64(a4) */
    goto loop;                                     /* 0x03BB0E bra.b $3badc */

at_3BB10:
    /* 0x03BB10 subq.b #1,$68(a4) ; 0x03BB14 bmi.b $3bb18 */
    {
        uint8_t c = (uint8_t)(rd8(m, a4 + 0x68u) - 1u);
        wr8(m, a4 + 0x68u, c);
        if ((int8_t)c >= 0) {
            r->a[7] += 4u;                         /* 0x03BB16 rts */
            return 0;
        }
    }

at_3BB18:
    r->a[3] = rd32(m, a4 + 0x64u);                 /* 0x03BB18 movea.l $64(a4),a3 */
    {   /* 0x03BB1C movem.l ([$60,a4]),d0-d2 */
        uint32_t p = rd32(m, a4 + 0x60u);
        r->d[0] = rd32(m, p);
        r->d[1] = rd32(m, p + 4u);
        r->d[2] = rd32(m, p + 8u);
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[3]); /* 0x03BB24 move.w (a3)+,d3 */
    r->a[3] += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[3] & 0xFFu); /* 0x03BB26 andi.w #$ff,d3 */
    r->d[4] = rd32(m, a4 + 0x40u);                 /* 0x03BB2A move.l $40(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, r->a[3]); /* 0x03BB2E move.w (a3)+,d4 */
    r->a[3] += 2u;
    push_long(m, r, 0x03BB36u);                    /* 0x03BB30 jsr $3a606.l */
    Alloc_03A606(m, r);
    if (r->a[1] == 0u) {                           /* 0x03BB36 bne.b $3bb42 */
        r->a[3] += 0x0Cu;                          /* 0x03BB38 lea.l $c(a3),a3 */
        wr32(m, a4 + 0x64u, r->a[3]);              /* 0x03BB3C move.l a3,$64(a4) */
        goto loop;                                 /* 0x03BB40 bra.b $3badc */
    }

    /* 0x03BB42 movem.w (a3)+,d0-d5 (sign extended) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[4] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); r->a[3] += 2u;
    r->d[0] = r->d[0] << 8;   /* 0x03BB46 ext.l d0 ; 0x03BB48 asl.l #8,d0 */
    r->d[1] = r->d[1] << 8;   /* 0x03BB4A ext.l d1 ; 0x03BB4C asl.l #8,d1 */
    r->d[2] = r->d[2] << 8;   /* 0x03BB4E ext.l d2 ; 0x03BB50 asl.l #8,d2 */
    /* 0x03BB52..0x03BB56 ext.l d3,d4,d5 (already sign extended by movem.w) */

    /* 0x03BB58 jmp ([$6c,a4]) -- the handler tables at 0x3BAA6 / 0x3BAAE */
    h = rd32(m, a4 + 0x6Cu);
    if (h == 0x3BB5Eu) {                           /* neg.l d0/d1/d3/d4 */
        r->d[0] = 0u - r->d[0];
        r->d[1] = 0u - r->d[1];
        r->d[3] = 0u - r->d[3];
        r->d[4] = 0u - r->d[4];
    } else if (h == 0x3BB68u) {                    /* neg.l d0/d3 */
        r->d[0] = 0u - r->d[0];
        r->d[3] = 0u - r->d[3];
    } else if (h == 0x3BB6Eu) {                    /* neg.l d1/d4 */
        r->d[1] = 0u - r->d[1];
        r->d[4] = 0u - r->d[4];
    } else if (h == 0x3BB74u) {                    /* neg.l d0/d1/d3/d4 then bias */
        r->d[0] = 0u - r->d[0];
        r->d[1] = 0u - r->d[1];
        r->d[3] = 0u - r->d[3];
        r->d[4] = 0u - r->d[4];
        goto bias;
    } else if (h == 0x3BB7Eu) {                    /* neg.l d0/d3 then bias */
        r->d[0] = 0u - r->d[0];
        r->d[3] = 0u - r->d[3];
        goto bias;
    } else if (h == 0x3BB84u) {                    /* neg.l d1/d4 then bias */
        r->d[1] = 0u - r->d[1];
        r->d[4] = 0u - r->d[4];
        goto bias;
    } else if (h == 0x3BB88u) {
        goto bias;
    } else if (h != 0x3BB90u) {
        return -1;                                 /* unknown handler */
    }
    goto apply;

bias:
    r->d[4] -= rd32(m, a5 - 0x2954u);              /* 0x03BB88 sub.l -$2954(a5),d4 */
    r->d[5] -= rd32(m, a5 - 0x2950u);              /* 0x03BB8C sub.l -$2950(a5),d5 */

apply:
    /* 0x03BB90 add.l d0,$8(a1) ... */
    wr32(m, r->a[1] + 0x08u, rd32(m, r->a[1] + 0x08u) + r->d[0]);
    wr32(m, r->a[1] + 0x0Cu, rd32(m, r->a[1] + 0x0Cu) + r->d[1]);
    wr32(m, r->a[1] + 0x10u, rd32(m, r->a[1] + 0x10u) + r->d[2]);
    wr32(m, r->a[1] + 0x18u, r->d[3]);             /* 0x03BB9C movem.l d3-d5,$18(a1) */
    wr32(m, r->a[1] + 0x1Cu, r->d[4]);
    wr32(m, r->a[1] + 0x20u, r->d[5]);
    wr32(m, a4 + 0x64u, r->a[3]);                  /* 0x03BBA2 move.l a3,$64(a4) */
    goto loop;                                     /* 0x03BBA6 bra.w $3badc */
}
