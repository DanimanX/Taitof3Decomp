/* ROM 0x0D3CEC: spawn an effect object of class 0x8488. The 12 bytes at the
 * entry are the two `movep.l d6` stores (d6 -> A6+8 and -> A7+8) plus
 * `ori.b #$FF,d0`; then the real body: 0x01BC70 reserves a palette slot for
 * colour 0x14 and returns it (0 -> the object is cleared), the slot goes to
 * +0xE/+0x5E, +4 = 0x14, +0x10 = 0, +0x12 = 0x100 + (A5+0x6E7A++ & 0x3F),
 * +0x18 = 0x8488, then 0x01BE54(A6, 4) and 0x0C95AA pick the animation frame
 * words +0x78/+0x7A, bit 2 of +2 is set and +0x62 reloads from +0x78.
 *
 * SEGMENT: captured to an explicit exit at 0x0D3D80 (the rts) with
 * A6 = a live enemy slot and A0 = the same slot.
 * Fix: 0x01BC70's movem.l d0-d2/a0 frame and restore, its slot-allocation
 * path, the Line-A frame (SR 0x2700, resume PC 0x01BCC4, A0 = $16(a7)), and the d0/a0 saved by 0x0C95AA.
 * Fixed (stack compare): 0x01BC70 movem.l d0-d2/a0 frame + slot-allocation path + Line-A frame (SR 0x2700, resume PC 0x01BCC4, A0 = $16(a7))
 */
#include "bb_auto.h"

/* ROM 0x0EA2BC Line-A 0xA01F dispatcher helper: queue one block copy. The 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already on
 * the stack; the handler returns its result in the dispatcher's D0 slot.
 * Same model as src/bb_09B942.c. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);            /* Line-A frame SR: supervisor, IPL 7 */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* andi.w #$7f,d0 ($a01f) */
    push_long(m, r, 0x000EA2DAu);              /* jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);             /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x01BC70: palette slot for colour SP+4. Word SP+4 is the colour: when
 * its slot byte A5+0x32B+colour is free, take the next slot 0x50 + 2*n
 * (n = byte A5+0x32A, max 7), store it in the table, bump the count and queue
 * a 0x20-byte palette copy from SP+0x16 to 0x444000 + slot*0x80; when 0x32A
 * is already 8 the slot is 0. An already mapped colour returns its slot. The
 * result is written back into the caller's SP+4 word. d0-d2/a0 saved. */
static int h_01BC70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a0;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_a0 = r->a[0];
    uint16_t d1, d2, d0w;

    r->a[7] = sp - 16u;                        /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_a0);
    d1 = rd16(m, r->a[7] + 0x14u);             /* 0x01BC74 move.w $14(a7),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = rd8(m, a5 + 0x32Bu + (uint32_t)d1);   /* 0x01BC78 move.b $32b(a5,d1.w),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    if (d2 != 0u) {                            /* 0x01BC7E bne 0x01BCCA */
        wr16(m, r->a[7] + 0x14u, d2);          /* 0x01BCCA move.w d2,$14(a7) */
    } else {
        r->d[0] = 0u;                          /* 0x01BC80 moveq #$0,d0 */
        d0w = rd8(m, a5 + 0x32Au);             /* 0x01BC82 move.b $32a(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0w;
        if (d0w < 8u) {                        /* 0x01BC86 cmpi.b #$8 ; bpl */
            d0w = (uint16_t)((uint16_t)(d0w + d0w) + 0x50u); /* 0x01BC8C-0x01BC90 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr16(m, r->a[7] + 0x14u, d0w);     /* 0x01BC92 move.w d0,$14(a7) */
            wr8(m, a5 + 0x32Bu + (uint32_t)d1, (uint8_t)d0w); /* 0x01BC96 */
            wr8(m, a5 + 0x32Au, (uint8_t)(rd8(m, a5 + 0x32Au) + 1u)); /* 0x01BC9C */
            a0 = rd32(m, r->a[7] + 0x16u);     /* 0x01BCA0 movea.l $16(a7),a0 */
            r->a[0] = a0;                      /* the Line-A frame saves this A0 */
            d0w = (uint16_t)(d0w << 6);        /* 0x01BCA4 lsl.w #$6,d0 */
            push_long(m, r, a0);               /* 0x01BCA6 pea.l (a0) */
            push_long(m, r, 0x00444000u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x01BCA8 */
            push_word(m, r, 0x0020u);          /* 0x01BCB0 */
            push_word(m, r, 4u);               /* 0x01BCB4 */
            push_word(m, r, 4u);               /* 0x01BCB8 */
            push_word(m, r, 4u);               /* 0x01BCBC */
            queue_copy(m, r, 0x0001BCC4u);     /* 0x01BCC0 dc.w $a01f ; 0x01BCC2 nop: 0x0EA2BC reads the opcode at the saved PC and advances it 4 bytes past the nop */
            r->a[7] += 16u;                    /* 0x01BCC4 adda.w #$10,a7 */
        } else {
            wr16(m, r->a[7] + 0x14u, 0u);      /* 0x01BCD0 move.w #$0,$14(a7) */
        }
    }
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                         /* rts */
    return 0;
}

/* ROM 0x0C95AA: pick the animation frames of object A6. Each of the two
 * counters A5+0x6EC8 / A5+0x6EC9 (wrapped to 0 past 0x14) indexes a word
 * table (0x0C94F4 / 0x0C951E); a word with bit 7 set in its low byte means
 * "end of the sequence": the first table word is used and the counter is
 * cleared. The words go to A6+0x7A and A6+0x78, then both counters advance.
 * d0-d2 are saved and restored. */
static int h_0C95AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint16_t d0w;

    r->a[7] = sp - 12u;                        /* 0x0C95AA movem.l d0-d2,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    r->d[0] = 0u;                              /* 0x0C95AE moveq #$0,d0 */
    r->d[1] = 0u;                              /* 0x0C95B0 moveq #$0,d1 */
    if (rd8(m, a5 + 0x6EC8u) > 0x14u)          /* 0x0C95B2 cmpi.b #$14 ; ble */
        wr8(m, a5 + 0x6EC8u, 0u);              /* 0x0C95BA clr.b $6ec8(a5) */
    if (rd8(m, a5 + 0x6EC9u) > 0x14u)          /* 0x0C95BE cmpi.b #$14 ; ble */
        wr8(m, a5 + 0x6EC9u, 0u);              /* 0x0C95C6 clr.b $6ec9(a5) */
    d0w = rd8(m, a5 + 0x6EC8u);                /* 0x0C95CA move.b $6ec8(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0w;
    d0w = rd16(m, 0x000C94F4u + (uint32_t)d0w * 2u); /* 0x0C95CE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (!(d0w & 0x80u)) {                      /* 0x0C95D4 tst.b ; bpl */
        /* word is a live frame */
    } else {
        d0w = rd16(m, 0x000C94F4u);            /* 0x0C95D8 move.w $c94f4(pc),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        wr8(m, a5 + 0x6EC8u, 0u);              /* 0x0C95DC clr.b $6ec8(a5) */
    }
    wr16(m, a6 + 0x7Au, d0w);                  /* 0x0C95E0 move.w d0,$7a(a6) */
    d0w = rd8(m, a5 + 0x6EC9u);                /* 0x0C95E4 move.b $6ec9(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0w;
    d0w = rd16(m, 0x000C951Eu + (uint32_t)d0w * 2u); /* 0x0C95E8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (!(d0w & 0x80u)) {                      /* 0x0C95EE tst.b ; bpl */
        /* word is a live frame */
    } else {
        d0w = rd16(m, 0x000C951Eu);            /* 0x0C95F2 move.w $c951e(pc),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        wr8(m, a5 + 0x6EC9u, 0u);              /* 0x0C95F6 clr.b $6ec9(a5) */
    }
    wr16(m, a6 + 0x78u, d0w);                  /* 0x0C95FA move.w d0,$78(a6) */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(rd8(m, a5 + 0x6EC8u) + 1u)); /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(rd8(m, a5 + 0x6EC9u) + 1u)); /* 0x0C9602 */
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0C9606 movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                         /* 0x0C960A rts */
    return 0;
}

int Bb_0D3CEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint16_t d0w;

    /* 0x0D3CEC movep.l d6,$8(a6): d6 bytes at +8, +0xA, +0xC, +0xE */
    wr8(m, a6 + 8u, (uint8_t)(r->d[6] >> 24));
    wr8(m, a6 + 0xAu, (uint8_t)(r->d[6] >> 16));
    wr8(m, a6 + 0xCu, (uint8_t)(r->d[6] >> 8));
    wr8(m, a6 + 0xEu, (uint8_t)r->d[6]);
    /* 0x0D3CF0 movep.l d6,$8(a7): same bytes into the caller's frame */
    wr8(m, sp + 8u, (uint8_t)(r->d[6] >> 24));
    wr8(m, sp + 0xAu, (uint8_t)(r->d[6] >> 16));
    wr8(m, sp + 0xCu, (uint8_t)(r->d[6] >> 8));
    wr8(m, sp + 0xEu, (uint8_t)r->d[6]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] & 0xFFu) | 0xFFu); /* 0x0D3CF4 */
    push_long(m, r, r->a[0]);                  /* 0x0D3CF8 movem.l d0/a0,-(a7) */
    push_long(m, r, r->d[0]);                  /* (predecrement: a0 first, d0 lowest) */
    push_long(m, r, 0x000D3D82u);              /* 0x0D3CFC pea.l $d3d82(pc) */
    push_word(m, r, 0x0014u);                  /* 0x0D3D00 move.w #$14,-(a7) */
    push_long(m, r, 0x000D3D0Au);              /* 0x0D3D04 jsr 0x01BC70 */
    if (h_01BC70(m, r) < 0)
        return -1;
    d0w = rd16(m, r->a[7]);                    /* 0x0D3D0A move.w (a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->a[7] += 6u;                             /* 0x0D3D0C adda.w #$6,a7 */
    if (d0w == 0u) {                           /* 0x0D3D10 tst.w d0 ; bne.w */
        wr32(m, a6, 0u);                       /* 0x0D3D16 clr.l (a6) */
        goto out;                              /* 0x0D3D18 bra 0x0D3D7C */
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)d0w);          /* 0x0D3D1A move.b d0,$e(a6) */
    wr8(m, a6 + 0x5Eu, (uint8_t)d0w);          /* 0x0D3D1E move.b d0,$5e(a6) */
    wr16(m, a6 + 4u, 0x0014u);                 /* 0x0D3D22 move.w #$14,$4(a6) */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0D3D28 move.w #$0,$10(a6) */
    wr16(m, a6 + 0x12u, 0x0100u);              /* 0x0D3D2E move.w #$100,$12(a6) */
    wr16(m, a6 + 0x18u, 0x8488u);              /* 0x0D3D34 move.w #$8488,$18(a6) */
    d0w = (uint16_t)(rd16(m, a5 + 0x6E7Au) & 0x003Fu); /* 0x0D3D3A-0x0D3D3E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + d0w)); /* 0x0D3D42 */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(rd16(m, a5 + 0x6E7Au) + 2u)); /* 0x0D3D46 */
    push_long(m, r, a6);                       /* 0x0D3D4A pea.l (a6) */
    push_word(m, r, 4u);                       /* 0x0D3D4C move.w #$4,-(a7) */
    push_long(m, r, 0x000D3D56u);              /* 0x0D3D50 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0D3D56 adda.w #$6,a7 */
    push_long(m, r, 0x000D3D60u);              /* 0x0D3D5A jsr 0x0C95AA */
    if (h_0C95AA(m, r) < 0)
        return -1;
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x04u)); /* 0x0D3D60 bset.b #2 */
    wr16(m, a6 + 0x76u, 0u);                   /* 0x0D3D66 clr.w $76(a6) */
    wr8(m, a6 + 0x66u, 0u);                    /* 0x0D3D6A clr.b $66(a6) */
    wr8(m, a6 + 0x60u, 0u);                    /* 0x0D3D6E clr.b $60(a6) */
    wr8(m, a6 + 0x61u, 0u);                    /* 0x0D3D72 clr.b $61(a6) */
    wr16(m, a6 + 0x62u, rd16(m, a6 + 0x78u));  /* 0x0D3D76 move.w $78(a6),$62(a6) */
out:
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0D3D7C movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return 0;                                  /* 0x0D3D80 rts (capture exit) */
}
