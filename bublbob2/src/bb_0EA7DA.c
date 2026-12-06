/* ROM 0x0EA7DA: "sound test" channel-level ramp. First time through it runs
 * the sound init chain (0x0F4580, 0x0EA906, 0x0EA872) and sets the done flag
 * A5-0x7E6E; then it steps the volume of channel D7 (1) toward the ROM table
 * value at 0x0EA98C indexed by bits 2-3 of A5-0x7918, clamps it to 0..0x7F,
 * redraws the level field (0x0EA8AE) and, when neither sound-status bit is
 * clear and the selected command type is < 2, queues the channel levels
 * (0x0EA872).
 * Fix: the d16 in `$8180(a5,d7.w*2)` is SIGNED, so D6/index 1 read and wrote
 * 0x410182 instead of the channel level at A5-0x7E80+2 -> D6 came out 0; and
 * Bb_0EA8AE returns without its rts pop, so its push is cancelled here.
 * Stack fix: h_0EC888 now performs the 0x0EC888 movem.l d0-d1 save and
 * restore, and 0x0EA8AE/0x0EA906 are inlined (h_0EA8AE/h_0EA906) with
 * their Line-A frames, dispatcher frames and handler movem saves. */
#include "bb_auto.h"

/* ROM 0x0EC888: Z flag = both bit 4 and bit 7 of A5-0x791A are clear.
 * Saves and restores D0/D1 with movem.l d0-d1, so only the condition code matters. */
static int h_0EC888(const f3mem_t *m, f3regs_t *r)
{
    const uint8_t v = rd8(m, r->a[5] - 0x791Au);
    uint32_t z;

    r->a[7] -= 8u;                              /* 0x0EC888 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    z = (v & 0x90u) == 0u;                      /* 0x0EC88C-0x0EC89E */
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0EC8A0 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return z;
}

/* 0x0EA2BC Line-A dispatcher for one 0x0EA8AE service: CPU frame (SR 0x2700,
 * stacked PC = trap opcode + 4, vector 0x28), link A6, movem.l d0/a0, then
 * A0 = new PC and D0 = opcode & 0x7F for the handler, and the jsr return
 * 0x0EA2DA.  The rte leaves SP at frame+12. */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *), uint32_t *jslot)
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* exception frame */
    wr16(m, r->a[7] + 0u, 0x2000u);             /* SR at the trap: supervisor, IPL 0 */
    wr32(m, r->a[7] + 2u, opc_pc + 4u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    r->a[0] = opc_pc + 4u;                      /* 0x0EA2C8/0x0EA2CA: A0 = new PC */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr table[opc&0x7f] */
    *jslot = r->a[7];
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0EA8AE: redraw the "sound level" debug field of one sound channel.
 * Push D7, measure the current object pair (0x0EC830), hand (D0.w+0xD) and
 * D1.w to Line-A 0xA00D (0x0EE83C), pop D7, then draw "--" (0xA00E, 0x0EE478)
 * when the selected sound's command type is >= 2, else the channel level. */
static int h_0EA8AE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t j;

    push_long(m, r, r->d[7]);                   /* 0x0EA8AE move.l d7,-(a7) */
    push_long(m, r, 0x000EA8B4u);               /* 0x0EA8B0 bsr.w $ec830 */
    (void)Bb_0EC830(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
        | (uint16_t)((r->d[0] & 0xFFFFu) + 0x0Du); /* 0x0EA8B4 addi.w #$d,d0 */
    push_word(m, r, (uint16_t)r->d[0]);        /* 0x0EA8B8 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);        /* 0x0EA8BA move.w d1,-(a7) */
    if (line_a(m, r, 0x000EA8BCu, 0xA00Du, Bb_0EE83C, &j) < 0) /* 0x0EA8BC */
        return -1;
    r->a[7] += 4u;                              /* 0x0EA8C0 addq.l #$4,a7 */
    r->d[7] = rd32(m, r->a[7]);                 /* 0x0EA8C2 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EA8C4 */
    r->a[0] = rd32(m, a5 - 0x7348u);            /* 0x0EA8C8 movea.l -$7348(a5),a0 */
    r->a[0] = rd32(m, r->a[0]
                   + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4)); /* 0x0EA8CC */
    if ((int8_t)rd8(m, r->a[0]) >= 2) {         /* 0x0EA8D0 cmpi.b #$2,(a0) ; blt */
        push_long(m, r, 0x000EA988u);           /* 0x0EA8D6 pea.l $ea988(pc) ("--") */
        if (line_a(m, r, 0x000EA8DAu, 0xA00Eu, Bb_0EE478, &j) < 0) /* 0x0EA8DA */
            return -1;
        wr32(m, j - 0x40u, 0x000EE498u);        /* 0x0EE494 bsr.w $ee4a4 return */
        r->a[7] += 4u;                          /* 0x0EA8DE addq.l #$4,a7 */
    } else {
        r->d[6] = (r->d[6] & 0xFFFF0000u)
            | rd16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u); /* 0x0EA8E2 */
        push_long(m, r, r->d[6]);               /* 0x0EA8E8 move.l d6,-(a7) */
        push_long(m, r, 0x000EA982u);           /* 0x0EA8EA pea.l $ea982(pc) */
        if (line_a(m, r, 0x000EA8EEu, 0xA00Eu, Bb_0EE478, &j) < 0) /* 0x0EA8EE */
            return -1;
        wr32(m, j - 0x40u, 0x000EE498u);        /* 0x0EE494 bsr.w $ee4a4 return */
        r->a[7] += 8u;                          /* 0x0EA8F2 addq.l #$8,a7 */
    }
    r->a[7] += 4u;                              /* 0x0EA8E0 / 0x0EA8F4 rts */
    return 0;
}

/* ROM 0x0EA906: dump the 8 sound-driver slot lines.  0x0EA8F6 fills the 8
 * words at A5-0x7E7E with 0x60, then for D7 = 1..8 the "cursor" at A6-0xA is
 * printed through 0x0EA8AE (h_0EA8AE); A6-0xA and D7 are saved/restored. */
static int h_0EA906(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a6 = r->a[6];
    const uint32_t sv_d7 = r->d[7];
    const uint32_t sv_list = rd32(m, a6 - 0x0Au);
    static const uint32_t ret[8] = { 0x0000EA91Au, 0x0000EA926u, 0x0000EA934u,
                                     0x0000EA942u, 0x0000EA950u, 0x0000EA95Eu,
                                     0x0000EA96Cu, 0x0000EA97Au };
    uint32_t a0 = r->a[5] - 0x7E7Eu;
    uint16_t d7 = 7u;
    unsigned i;

    /* 0x0EA906 bsr.b $ea8f6: fill 8 words with 0x60 */
    r->a[0] = a0;
    for (;;) {
        wr16(m, a0, 0x0060u);
        a0 += 2u;
        r->a[0] = a0;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

    push_long(m, r, sv_list);                   /* 0x0EA908 move.l -$a(a6),-(a7) */
    push_long(m, r, sv_d7);                     /* 0x0EA90C move.l d7,-(a7) */
    r->d[7] = 1u;                               /* 0x0EA90E moveq #$1,d7 */
    wr32(m, a6 - 0x0Au, 0x000EA758u);           /* 0x0EA910 move.l #$ea758,-$a(a6) */
    for (i = 0; i < 8u; i++) {
        if (i != 0u) {
            r->d[7] = i + 1u;                   /* 0x0EA91A .. 0x0EA96C moveq #$n,d7 */
            wr32(m, a6 - 0x0Au, rd32(m, a6 - 0x0Au) + 0x0Eu); /* addi.l #$e,-$a(a6) */
        }
        push_long(m, r, ret[i]);                /* 0x0EA918/0x0EA924/... bsr $ea8ae */
        if (h_0EA8AE(m, r) < 0)
            return -1;
    }
    r->d[7] = rd32(m, r->a[7]);                 /* 0x0EA97A move.l (a7)+,d7 */
    r->a[7] += 4u;
    wr32(m, a6 - 0x0Au, rd32(m, r->a[7]));      /* 0x0EA97C move.l (a7)+,-$a(a6) */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0EA980 rts */
    return 0;
}

int Bb_0EA7DA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, d6;

    if (rd8(m, a5 - 0x7E6Eu) == 0u) {          /* 0x0EA7DA tst.b -$7e6e(a5) ; bne */
        push_long(m, r, 0x0EA7E6u);            /* 0x0EA7E0 jsr 0x0F4580 */
        Bb_0F4580(m, r);
        push_long(m, r, 0x0EA7EAu);            /* 0x0EA7E6 bsr 0x0EA906 */
        if (h_0EA906(m, r) < 0)
            return -1;
        push_long(m, r, 0x0EA7EEu);            /* 0x0EA7EA bsr 0x0EA872 */
        Bb_0EA872(m, r);
    }
    wr8(m, a5 - 0x7E6Eu, 0xFFu);               /* 0x0EA7EE st.b -$7e6e(a5) */
    r->d[7] = 1u;                              /* 0x0EA7F2 moveq #1,d7 */
    /* 0x0EA7F4 bra.w 0x0EA822 (shared tail of 0x0EA81C) */
    d0 = (uint16_t)(rd8(m, a5 - 0x7918u) >> 2); /* 0x0EA822 move.b -$7918(a5),d0 */
    d0 &= 3u;                                  /* 0x0EA826-0x0EA828 lsr.b #2 ; andi.w #3 */
    d0 = (uint16_t)(uint8_t)rd8(m, 0x0EA98Cu + d0); /* 0x0EA82C move.b 0x15e(PC,D0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = (uint16_t)(int16_t)(int8_t)d0;        /* 0x0EA832 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = a5 - 0x7E80u + (uint32_t)((int32_t)(int16_t)r->d[7] * 2); /* 0x0EA834 */
    d6 = rd16(m, a0);                          /* 0x0EA834 move.w (d16,a5,d7.w*2),d6 */
    d6 = (uint16_t)(d6 + d0);                  /* 0x0EA83A add.w d0,d6 */
    if (d6 & 0x8000u)                          /* 0x0EA83C bpl */
        d6 = 0u;                               /* 0x0EA83E clr.w d6 */
    if ((int16_t)d6 > 0x7F)                    /* 0x0EA840-0x0EA844 cmpi.w #$7f,d6 ; ble */
        d6 = 0x7Fu;                            /* 0x0EA846 move.w #$7f,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    wr16(m, a0, d6);                           /* 0x0EA84A move.w d6,$8180(a5,d7.w*2) */
    push_long(m, r, 0x0EA854u);                /* 0x0EA850 bsr 0x0EA8AE */
    if (h_0EA8AE(m, r) < 0)                     /* ROM 0x0EA8AE inlined with its Line-A frames */
        return -1;
    push_long(m, r, 0x0EA858u);                 /* 0x0EA854 bsr.w $ec888 */
    const int z888 = h_0EC888(m, r);
    r->a[7] += 4u;                              /* 0x0EC8A2 rts */
    if (z888)                                    /* 0x0EA858 beq */
        goto ret;
    d0 = rd16(m, a5 - 0x7E82u);                /* 0x0EA85A move.w -$7e82(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = rd32(m, a5 - 0x7348u);                /* 0x0EA85E movea.l -$7348(a5),a0 */
    r->a[0] = a0;
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0EA862 */
    r->a[0] = a0;
    if ((int8_t)rd8(m, a0) < 2) {              /* 0x0EA866-0x0EA86A cmpi.b #2,(a0) ; bge */
        push_long(m, r, 0x0EA870u);            /* 0x0EA86C bsr 0x0EA872 */
        Bb_0EA872(m, r);
    }
ret:
    r->a[7] += 4u;                             /* 0x0EA870 rts */
    return 0;
}
