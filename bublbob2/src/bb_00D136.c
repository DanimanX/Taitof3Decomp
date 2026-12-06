/* ROM 0x00D136: upload one player's palette block: pick the player's entry
 * pair from the ROM tables at 0x0000D1EC/0x0000D1F4 (indexed by A5+0xFE & 1),
 * copy the palette data (A5-0xAD8) with 0x01988/0x01B30, then queue three
 * 0x40-byte colour blocks through 0x002186 (0x0021CC -> Line-A 0xA01F) and
 * suspend the task for one frame at 0x00D18A ($A010).
 * PREFIX ONLY: the capture stops at the $A010 yield. */
#include "bb_auto.h"

/* Line-A 0xA01F (0x0EA2BC -> table[0x1F] = 0x0ED85C): queue one copy job; the
 * 16 argument bytes (desc, dst, count, src step, dst step, mode) are pushed.
 * 0x0ED85C stores its result at A6-8, the handler's own D0 save slot. */
static void line_a_1f(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];
    uint16_t sr_trap = (uint16_t)(r->sr & 0xFF00u); /* X=0 from lsl.w #6, N=Z=V=C=0 from move.w #4 */

    r->a[7] -= 8u;                             /* 0x0EA2BC the Line-A frame */
    wr16(m, r->a[7] + 0u, sr_trap);
    wr32(m, r->a[7] + 2u, 0x000021F0u);        /* 0x0EA2C4-CC updates stacked PC past nop */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = 0x000021F0u;                     /* 0x0EA2C4-CA */
    r->d[0] = (sv_d0 & 0xFFFF0000u) | 0x001Fu; /* 0x0EA2C8/D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0) {
        r->a[6] = rd32(m, frame);
        r->a[7] = sp0;
        return;
    }
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->sr = sr_trap;
    r->a[7] = sp0;
}

/* ROM 0x0021CC: queue one 0x40-byte colour block: D0 = block selector, the
 * byte at (A2+D0.w) is the index of the 0x40-byte descriptor at 0x000021FA;
 * A0 is the palette cursor (advanced by 0x40). */
static int c_0021CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t d0w;

    d0w = (uint16_t)rd8(m, r->a[2] + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;  /* 0x0021CC move.b (a2,d0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF00FFu);         /* 0x0021D0 andi.w #$ff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((r->d[0] & 0x00FFu) << 6);        /* 0x0021D4 lsl.w #$6,d0 */
    push_long(m, r, 0x000021FAu + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));
                                               /* 0x0021D6 pea.l $21fa(pc,d0.w) */
    push_long(m, r, a0);                       /* 0x0021DA pea.l (a0) */
    push_word(m, r, 0x0010u);                  /* 0x0021DC move.w #$10,-(a7) */
    push_word(m, r, 4u);                       /* 0x0021E0 move.w #$4,-(a7) */
    push_word(m, r, 4u);                       /* 0x0021E4 move.w #$4,-(a7) */
    push_word(m, r, 4u);                       /* 0x0021E8 move.w #$4,-(a7) */
    line_a_1f(m, r);                           /* 0x0021EC dc.w $a01f ; 0x0021EE nop */
    r->a[7] = sp0;                             /* 0x0021F0 adda.w #$10,a7 (pops the 16 arg bytes) */
    r->a[0] = a0 + 0x40u;                      /* 0x0021F4 adda.w #$40,a0 */
    r->a[7] += 4u;                             /* 0x0021F8 rts */
    return 0;
}

/* ROM 0x002186: three colour-block queues from the ROM table at 0x257A +
 * 0x18*(A5+0x1AC) + 2*(A5-0x3272) + (word arg), writing through A0 (long arg)
 * with selectors 0x0C, 0x04 and 0x14. D0/A0-A2 preserved.
 * Fix (stack/SR pass): 0x002196 is `lea.l $257a(d0.w),a2` with the 8-byte
 * full-format extension (base suppressed, 32-bit displacement 0x257A), so the
 * base is the absolute ROM table, not A5+0x257A. */
static int c_002186(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint16_t d0w;
    uint32_t a2;

    r->a[7] -= 16u;                            /* 0x002186 movem.l d0/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    wr32(m, r->a[7] + 8u, sv_a1);
    wr32(m, r->a[7] + 12u, sv_a2);

    r->a[0] = rd32(m, sp + 4u);                /* 0x00218A movea.l $14(a7),a0 (A7 = sp-16) */
    d0w = (uint16_t)(rd16(m, r->a[5] + 0x1ACu) * 0x18u); /* 0x00218E-0x002192 mulu.w #$18 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    a2 = 0x0000257Au + (uint32_t)(int32_t)(int16_t)d0w; /* 0x002196 lea.l $257a(d0.w),a2 */
    d0w = rd16(m, r->a[5] - 0x3272u);          /* 0x00219E move.w -$3272(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    a2 += (uint32_t)(int32_t)(int16_t)d0w * 2u; /* 0x0021A2 lea.l (a2,d0.w*2),a2 */
    d0w = rd16(m, sp + 8u);                    /* 0x0021A6 move.w $18(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    a2 += (uint32_t)(int32_t)(int16_t)d0w;      /* 0x0021AA lea.l (a2,d0.w),a2 */
    r->a[2] = a2;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Cu; /* 0x0021AE move.w #$c,d0 */
    push_long(m, r, 0x000021B6u);              /* 0x0021B2 bsr.w $21cc */
    if (c_0021CC(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0004u; /* 0x0021B6 move.w #$4,d0 */
    push_long(m, r, 0x000021BEu);              /* 0x0021BA bsr.w $21cc */
    if (c_0021CC(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0014u; /* 0x0021BE move.w #$14,d0 */
    push_long(m, r, 0x000021C6u);              /* 0x0021C2 bsr.w $21cc */
    if (c_0021CC(m, r) < 0)
        return -1;

    r->d[0] = sv_d0;                           /* 0x0021C6 movem.l (a7)+,d0/a0-a2 */
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[7] = sp + 4u;                         /* 0x0021CA rts */
    return 0;
}

int Bb_00D136(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t sel;
    uint32_t a1, a3, a0;

    sel = (uint16_t)(rd16(m, a5 + 0x00FEu) & 1u);        /* 0x00D136-0x00D13A */
    sel = (uint16_t)(sel << 4);                           /* 0x00D13E lsl.w #$4,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | sel;
    a1 = rd32(m, 0x0000D1ECu + (uint32_t)sel);            /* 0x00D140 movea.l $d1ec(d0.w),a1 */
    r->a[1] = a1;
    a3 = rd32(m, 0x0000D1F4u + (uint32_t)sel);            /* 0x00D148 movea.l $d1f4(d0.w),a3 */
    r->a[3] = a3;
    a0 = rd32(m, a5 + 0x0154u);                           /* 0x00D150 movea.l $154(a5),a0 */
    a0 = rd32(m, a0);                                     /* 0x00D154 movea.l (a0),a0 */
    r->a[0] = a0;

    push_long(m, r, a0);                                  /* 0x00D156 pea.l (a0) */
    push_long(m, r, a5 - 0x0AD8u);                        /* 0x00D158 pea.l -$ad8(a5) */
    push_long(m, r, 0x0000D162u);                         /* 0x00D15C jsr $1988.l */
    if (Bb_001988(m, r) < 0)
        return -1;
    r->a[7] += 8u;                                        /* 0x00D162 adda.w #$8,a7 */

    push_long(m, r, a5 - 0x0AD8u);                        /* 0x00D166 pea.l -$ad8(a5) */
    push_long(m, r, a1);                                  /* 0x00D16A pea.l (a1) */
    push_long(m, r, 0x0000D172u);                         /* 0x00D16C jsr $1b30.l */
    if (Bb_001B30(m, r) < 0)
        return -1;
    r->a[7] += 8u;                                        /* 0x00D172 adda.w #$8,a7 */

    push_word(m, r, 0u);                                  /* 0x00D176 move.w #$0,-(a7) */
    push_long(m, r, a3);                                  /* 0x00D17A pea.l (a3) */
    push_long(m, r, 0x0000D182u);                         /* 0x00D17C jsr $2186.l */
    if (c_002186(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x00D182 adda.w #$6,a7 */

    push_word(m, r, 1u);                                  /* 0x00D186 move.w #$1,-(a7) */
    r->sr = (uint16_t)(r->sr & 0xFF00u);
    /* 0x00D18A dc.w $a010 -> 0x0E9716: suspend the task for one frame; the
     * capture ends here with SP = entry SP - 2. */
    return 0;
}
