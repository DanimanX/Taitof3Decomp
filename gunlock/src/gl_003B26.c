/* ROM 0x003B26: clear coin-lockout bits via 0x00391A/0x00393C/0x00396A and reset display/sound/tilemap/palette state via 0x000D00. */
#include "gl_auto.h"

/* ROM 0x00391A: clear coin-lockout bits 0 and 1 in -$5D87(A5). */
static int sGl_00391A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x5D87u;

    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x01u)); /* 0x00391A bclr.b #$0, -$5d87(a5) */
    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x02u)); /* 0x003920 bclr.b #$1, -$5d87(a5) */
    r->a[7] += 4u;                              /* 0x003926 rts */
    return 0;
}

/* ROM 0x00393C: clear coin-lockout bits 2 and 3 in -$5D87(A5). */
static int sGl_00393C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x5D87u;

    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x04u)); /* 0x00393C bclr.b #$2, -$5d87(a5) */
    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x08u)); /* 0x003942 bclr.b #$3, -$5d87(a5) */
    r->a[7] += 4u;                              /* 0x003948 rts */
    return 0;
}

/* ROM 0x00396A: clear bits 0 and 1 of output ports 0x4A0004 and 0x4A0014. */
static int sGl_00396A(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, 0x004A0004u, (uint8_t)(rd8(m, 0x004A0004u) & 0xFCu)); /* 0x00396A andi.b #$fc, $4a0004.l */
    wr8(m, 0x004A0014u, (uint8_t)(rd8(m, 0x004A0014u) & 0xFCu)); /* 0x003972 andi.b #$fc, $4a0014.l */
    r->a[7] += 4u;                              /* 0x00397A rts */
    return 0;
}

/* ROM 0x0B55EA: write packet from A5+0x7122 into sound DPRAM ring at (A1, D1.w) wrapping at 0x3FF. */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x7122u;            /* 0x0B55EA lea.l $7122(a5), a2 */
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d0;
    uint8_t len;

    len = rd8(m, a2++);                         /* 0x0B55EE moveq #0, d0 ; 0x0B55F0 move.b (a2)+, d0 */
    wr8(m, a1 + (uint32_t)(int16_t)d1, len);    /* 0x0B55F2 move.b d0, (a1, d1.w) */
    d0 = (uint16_t)((uint16_t)len - 1u);        /* 0x0B55F6 subq.w #$1, d0 */
    d1 = (uint16_t)((d1 + 1u) & 0x03FFu);       /* 0x0B55F8 bra.b $b55fe -> addq.w #1, d1 ; andi.w #$3ff, d1 */
    while ((d0 = (uint16_t)(d0 - 1u)) != 0xFFFFu) { /* 0x0B5604 dbra d0, $b55fa */
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++)); /* 0x0B55FA move.b (a2)+, (a1, d1.w) */
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);   /* 0x0B55FE..0x0B5600 */
    }

    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;                              /* 0x0B5608 rts */
    return 0;
}

/* ROM 0x0B5890: flush pending sound queues at A5+0x70A2 and A5+0x7075 to sound DPRAM 0xC00000. */
static int sGl_0B5890(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a2;
    uint16_t d1, d2, d3;

    r->a[7] = sp - 32u;                         /* 0x0B5890 movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->d[3]);
    wr32(m, r->a[7] + 0x10u, r->d[4]);
    wr32(m, r->a[7] + 0x14u, r->a[0]);
    wr32(m, r->a[7] + 0x18u, r->a[1]);
    wr32(m, r->a[7] + 0x1Cu, r->a[2]);

    r->a[1] = 0x00C00000u;                      /* 0x0B5894 lea.l $c00000.l, a1 */
    d1 = (uint16_t)(rd16(m, 0x00C00480u) >> 1); /* 0x0B589A..0x0B589E */
    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = 0u;                               /* 0x0B58A2 */
    d3 = 0u;                                    /* 0x0B58A0 */
    d2 = 0x7Fu;                                 /* 0x0B58A4 */
    do {
        a2 = a5 + 0x70A2u;                      /* 0x0B58A6 lea.l $70a2(a5), a2 */
        uint8_t d4 = rd8(m, a2 + (uint32_t)(int16_t)d3); /* 0x0B58AA */
        if (d4 != 0u) {                         /* 0x0B58AE beq.b $b58d4 */
            wr8(m, a2 + (uint32_t)(int16_t)d3, 0u); /* 0x0B58B0 clr.b (a2, d3.w) */
            a2 = a5 + 0x7122u;                  /* 0x0B58B4 */
            wr16(m, a2, 0x0486u);               /* 0x0B58B8 */
            wr8(m, a2 + 2u, d4);                /* 0x0B58BC */
            wr8(m, a2 + 3u, 0u);                /* 0x0B58BE */
            push_long(m, r, 0x000B58C6u);       /* 0x0B58C2 bsr.w $b55ea */
            sGl_0B55EA(m, r);

            a2 = a5 + 0x7122u;                  /* 0x0B58C6 */
            wr16(m, a2, 0x0382u);               /* 0x0B58CA */
            wr8(m, a2 + 2u, d4);                /* 0x0B58CE */
            push_long(m, r, 0x000B58D4u);       /* 0x0B58D0 bsr.w $b55ea */
            sGl_0B55EA(m, r);
        }
        d3 = (uint16_t)(d3 + 1u);               /* 0x0B58D4 addq.w #$1, d3 */
        d2 = (uint16_t)(d2 - 1u);               /* 0x0B58D6 dbra d2, $b58a6 */
    } while (d2 != 0xFFFFu);

    for (d2 = 1u; d2 <= 4u; d2++) {             /* 0x0B58DA..0x0B5916 */
        for (d3 = 1u; d3 <= 8u; d3++) {         /* 0x0B58E4..0x0B5912 */
            uint16_t idx = (uint16_t)(((d2 - 1u) << 3) & 0xFFFFu);
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + (uint8_t)d3));
            uint8_t v = rd8(m, a5 + 0x7075u + (uint32_t)(int16_t)idx); /* 0x0B58F0..0x0B58F6 */
            if (v != 0u) {                      /* 0x0B58F8 beq.b $b590c */
                a2 = a5 + 0x7122u;              /* 0x0B58FA lea.l $7122(a5), a2 */
                wr16(m, a2, 0x058Fu);           /* 0x0B58FE */
                wr8(m, a2 + 2u, (uint8_t)d2);   /* 0x0B5902 */
                wr8(m, a2 + 3u, (uint8_t)d3);   /* 0x0B5904 */
                wr8(m, a2 + 4u, v);             /* 0x0B5906 */
                push_long(m, r, 0x000B590Cu);   /* 0x0B5908 bsr.w $b55ea */
                sGl_0B55EA(m, r);
            }
        }
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);                   /* 0x0B591A add.w d1, d1 */
    wr16(m, 0x00C00480u, d1);                   /* 0x0B591C move.w d1, $480(a1) */

    r->d[0] = rd32(m, r->a[7] + 0x00u);         /* 0x0B5920 movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->d[2] = rd32(m, r->a[7] + 0x08u);
    r->d[3] = rd32(m, r->a[7] + 0x0Cu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->a[0] = rd32(m, r->a[7] + 0x14u);
    r->a[1] = rd32(m, r->a[7] + 0x18u);
    r->a[2] = rd32(m, r->a[7] + 0x1Cu);
    r->a[7] = sp + 4u;                          /* 0x0B5924 rts */
    return 0;
}

/* ROM 0x009A16: reset scroll/layer control flags and compute playfield RAM plane pointers in A5. */
static int sGl_009A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2, a3;
    uint16_t d5;
    uint8_t d6;
    int nonneg;

    wr8(m, a5 - 0x5CD0u, 0u);                  /* 0x009A16 */
    wr8(m, a5 - 0x5CCFu, 0u);                  /* 0x009A1A */
    wr8(m, a5 - 0x5CCEu, 0u);                  /* 0x009A1E */
    wr8(m, a5 - 0x5CCDu, 0u);                  /* 0x009A22 */

    wr16(m, a5 - 0x5CCCu, 0x0F00u);            /* 0x009A2A */
    wr16(m, a5 - 0x5CCAu, 0x0F00u);            /* 0x009A2E */
    wr16(m, a5 - 0x5CC8u, 0x0F00u);            /* 0x009A32 */

    wr16(m, a5 - 0x5C9Cu, 0u);                 /* 0x009A38 */
    wr16(m, a5 - 0x5C9Au, 0u);                 /* 0x009A3C */

    wr16(m, a5 - 0x5C98u, 0x003Fu);            /* 0x009A44 */
    wr16(m, a5 - 0x5C96u, 0x003Fu);            /* 0x009A48 */
    wr16(m, a5 - 0x5C94u, 0x003Fu);            /* 0x009A4C */
    wr16(m, a5 - 0x5C92u, 0x003Fu);            /* 0x009A50 */

    wr16(m, a5 - 0x7F34u, 0x0080u);            /* 0x009A58 */
    wr16(m, a5 - 0x7F32u, 0x0080u);            /* 0x009A5C */
    wr16(m, a5 - 0x7F30u, 0x0080u);            /* 0x009A60 */
    wr16(m, a5 - 0x7F2Eu, 0x0080u);            /* 0x009A64 */

    if ((rd8(m, a5 - 0x5CCDu) & 0x80u) == 0u) { /* 0x009A6C */
        wr8(m, a5 - 0x5CCEu, (uint8_t)~rd8(m, a5 - 0x5CCEu)); /* 0x009A72 */
    }
    d5 = (rd8(m, a5 - 0x5D51u) == 0u) ? 0x003Eu : 0x0002u; /* 0x009A76..0x009A82 */
    r->d[5] = set_word(r->d[5], d5);
    nonneg = rd8(m, a5 - 0x5CCEu) != 0u;

    d6 = rd8(m, a5 - 0x5CCCu);                 /* 0x009A86 */
    a2 = 0x00624400u; a3 = 0x00624600u;
    if (nonneg) {                              /* 0x009A96 */
        if (d6 & 0x40u) a2 += 0x800u;
        if (d6 & 0x80u) a3 += 0x800u;
    }
    a2 += d5; a3 += d5;
    wr32(m, a5 - 0x5CC4u, a2);
    wr32(m, a5 - 0x5CC0u, a3);

    d6 = rd8(m, a5 - 0x5CCAu);                 /* 0x009ABC */
    a0 = 0x0062A000u; a1 = 0x0062A200u;
    a2 = 0x0062A400u; a3 = 0x0062A600u;
    if (nonneg) {                              /* 0x009AD8 */
        if (d6 & 0x10u) a0 += 0x800u;
        if (d6 & 0x20u) a1 += 0x800u;
        if (d6 & 0x40u) a2 += 0x800u;
        if (d6 & 0x80u) a3 += 0x800u;
    }
    a0 += d5; a1 += d5; a2 += d5; a3 += d5;
    wr32(m, a5 - 0x5CBCu, a0);
    wr32(m, a5 - 0x5CB8u, a1);
    wr32(m, a5 - 0x5CB4u, a2);
    wr32(m, a5 - 0x5CB0u, a3);

    d6 = rd8(m, a5 - 0x5CC8u);                 /* 0x009B1E */
    a0 = 0x00628000u; a1 = 0x00628200u;
    a2 = 0x00628400u; a3 = 0x00628600u;
    if (nonneg) {                              /* 0x009B3A */
        if (d6 & 0x10u) a0 += 0x800u;
        if (d6 & 0x20u) a1 += 0x800u;
        if (d6 & 0x40u) a2 += 0x800u;
        if (d6 & 0x80u) a3 += 0x800u;
    }
    a0 += d5; a1 += d5; a2 += d5; a3 += d5;
    wr32(m, a5 - 0x5CACu, a0);
    wr32(m, a5 - 0x5CA8u, a1);
    wr32(m, a5 - 0x5CA4u, a2);
    wr32(m, a5 - 0x5CA0u, a3);

    if (rd8(m, a5 - 0x5CD0u) != 0u) {          /* 0x009B80 (no capture reaches it yet, not counted) */
        wr32(m, a5 - 0x5CC4u, 0x00402374u);
        wr32(m, a5 - 0x5CB4u, 0x00402538u);
        wr32(m, a5 - 0x5CA4u, 0x004026FCu);
    }

    r->d[0] = 0x00000080u;
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;
    r->a[7] += 4u;                             /* 0x009B9E rts */
    return 0;
}

/* ROM 0x002914: clear D1/2 words starting at A0. */
static int sGl_002914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d1 = (uint16_t)((r->d[1] >> 1) - 1u); /* 0x002916..0x002918 */

    do {
        wr16(m, a0, 0u);                       /* 0x00291A move.w d0, (a0)+ */
        a0 += 2u;
        d1 = (uint16_t)(d1 - 1u);              /* 0x00291C dbra d1, $291a */
    } while (d1 != 0xFFFFu);

    r->d[0] &= 0xFFFF0000u;                    /* 0x002914 clr.w d0 */
    r->d[1] = (r->d[1] >> 1);
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x002920 rts */
    return 0;
}

/* ROM 0x00274A: clear tile planes 0..4 and attribute strips. */
static int sGl_00274A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000274Eu);              /* 0x00274A jsr $26aa(pc) */
    Gl_0026AA(m, r);
    push_long(m, r, 0x00002752u);              /* 0x00274E jsr $26c8(pc) */
    Gl_0026C8(m, r);
    push_long(m, r, 0x00002756u);              /* 0x002752 jsr $26e6(pc) */
    Gl_0026E6(m, r);
    push_long(m, r, 0x0000275Au);              /* 0x002756 jsr $2710(pc) */
    Gl_002710(m, r);

    r->a[0] = 0x0061C000u;                     /* 0x00273A lea.l $61c000.l, a0 */
    r->d[1] = 0x00002000u;                     /* 0x002740 move.l #$2000, d1 */
    return sGl_002914(m, r);                   /* 0x002746 jmp $2914.w */
}

/* ROM 0x00275C: reset tile planes, scroll/layer state, and controller staging. */
static int sGl_00275C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00002760u);              /* 0x00275C jsr $274a(pc) */
    sGl_00274A(m, r);
    push_long(m, r, 0x00002766u);              /* 0x002760 jsr $9a16.l */
    sGl_009A16(m, r);
    return Gl_0028D0(m, r);                    /* 0x002766 bra.w $28d0 */
}

/* ROM 0x00269C: fill (D0+1)*16 bytes starting at A0 with D1.l. */
static int sGl_00269C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d1 = r->d[1];
    uint16_t d0 = (uint16_t)r->d[0];

    do {
        wr32(m, a0 + 0x0u, d1);                /* 0x00269C */
        wr32(m, a0 + 0x4u, d1);                /* 0x00269E */
        wr32(m, a0 + 0x8u, d1);                /* 0x0026A0 */
        wr32(m, a0 + 0xCu, d1);                /* 0x0026A2 */
        a0 += 16u;
        d0 = (uint16_t)(d0 - 1u);              /* 0x0026A4 dbra d0, $269c */
    } while (d0 != 0xFFFFu);

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x0026A8 rts */
    return 0;
}

/* ROM 0x002678: clear sprite RAM at 0x600000 and 0x608000, then init layer headers via 0x00083E. */
static int sGl_002678(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 0u;                              /* 0x002678 moveq #$0, d1 */
    r->a[0] = 0x00600000u;                     /* 0x00267A lea.l $600000.l, a0 */
    r->d[0] = set_word(r->d[0], 0x03FFu);      /* 0x002680 move.w #$3ff, d0 */
    push_long(m, r, 0x00002688u);              /* 0x002684 jsr $269c(pc) */
    sGl_00269C(m, r);

    r->a[0] = 0x00608000u;                     /* 0x002688 lea.l $608000.l, a0 */
    r->d[0] = set_word(r->d[0], 0x03FFu);      /* 0x00268E move.w #$3ff, d0 */
    push_long(m, r, 0x00002696u);              /* 0x002692 jsr $269c(pc) */
    sGl_00269C(m, r);

    return Gl_00083E(m, r);                    /* 0x002696 jmp $83e.l */
}

/* ROM 0x000D00: reset sound queues, VRAM/sprite/tilemap planes, scroll, palette, and 0x61E000 font/gfx. */
static int sGl_000D00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;
    uint16_t d0, d1;

    push_long(m, r, 0x00000D06u);              /* 0x000D00 jsr $b5890.l */
    sGl_0B5890(m, r);
    push_long(m, r, 0x00000D0Au);              /* 0x000D06 jsr $275c.w */
    sGl_00275C(m, r);
    push_long(m, r, 0x00000D0Eu);              /* 0x000D0A jsr $2678.w */
    sGl_002678(m, r);
    push_long(m, r, 0x00000D12u);              /* 0x000D0E jsr $8d6.w */
    Gl_0008D6(m, r);

    wr16(m, a5 - 0x7F36u, 0u);                 /* 0x000D12 clr.w -$7f36(a5) */
    wr16(m, a5 - 0x7F38u, 0u);                 /* 0x000D16 clr.w -$7f38(a5) */

    push_long(m, r, 0x00000D1Eu);              /* 0x000D1A jsr $da6(pc) */
    Gl_000DA6(m, r);

    wr32(m, 0x00440000u, 0u);                  /* 0x000D1E clr.l $440000.l */
    a1 = 0x00440044u;                          /* 0x000D24 lea.l $440044.l, a1 */
    a2 = 0x00000D3Au;                          /* 0x000D2A lea.l $d3a(pc), a2 */
    d1 = 0x000Eu;                              /* 0x000D2E moveq #$e, d1 */
    do {
        wr32(m, a1, rd32(m, a2));              /* 0x000D30 move.l (a2)+, (a1)+ */
        a2 += 4u;
        a1 += 4u;
        d1 = (uint16_t)(d1 - 1u);              /* 0x000D32 dbra d1, $d30 */
    } while (d1 != 0xFFFFu);

    /* 0x000D36 jmp $824.w */
    a0 = rd32(m, r->a[7]);                     /* 0x000824 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    a2 = 0x000D857Cu;                          /* 0x000826 movea.l #$d857c, a2 */
    a1 = 0x0061E000u;                          /* 0x00082C movea.l #$61e000, a1 */
    d0 = 0x07FFu;                              /* 0x000832 move.w #$7ff, d0 */
    do {
        wr32(m, a1, rd32(m, a2));              /* 0x000836 move.l (a2)+, (a1)+ */
        a2 += 4u;
        a1 += 4u;
        d0 = (uint16_t)(d0 - 1u);              /* 0x000838 dbra d0, $836 */
    } while (d0 != 0xFFFFu);

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->d[1] = 0x0000FFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    return 0;                                  /* 0x00083C jmp (a0) */
}

int Gl_003B26(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00003B2Au);              /* 0x003B26 jsr $391a(pc) */
    sGl_00391A(m, r);

    push_long(m, r, 0x00003B2Eu);              /* 0x003B2A jsr $393c(pc) */
    sGl_00393C(m, r);

    push_long(m, r, 0x00003B32u);              /* 0x003B2E jsr $396a(pc) */
    sGl_00396A(m, r);

    push_long(m, r, 0x00003B36u);              /* 0x003B32 jsr $d00.w */
    sGl_000D00(m, r);

    r->a[7] += 4u;                             /* 0x003B36 rts */
    return 0;
}
