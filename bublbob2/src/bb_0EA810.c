/* ROM 0x0EA810: thunk entry for sound channel D7 = 6 of 0x0EA822: refresh that channel's level from the sound
 * "volume" selector, redraw that level on the debug text line, and re-queue the
 * selected sound's channel levels when it is still waiting for its command.
 *
 *   0EA810  moveq #6,D7 ; bra.w 0EA822
 *   0EA822  D0.b = byte (A5-0x7918) ; lsr.b #2 ; andi.w #$3        (0..3)
 *   0EA82C  D0.b = (s8)byte [0EA98C + D0.w]  (table 00 FF 01 00) ; ext.w
 *   0EA834  D6 = word (A5-0x7E80, D7.w*2 = A5-0x7E80+2*6 = 0x40018C)
 *   0EA83A  D6 += D0 ; if D6 < 0 -> 0 ; if D6 > 0x7F -> 0x7F ; store back
 *   0EA850  bsr.w 0EA8AE   ; Line-A $A00D/$A00E text cursor, see Bb_0EA8AE
 *   0EA854  bsr.w 0EC888   ; Z clear unless bit 4 AND bit 7 of A5-0x791A set
 *   0EA858  beq.b 0EA870
 *   0EA85A  D0 = word (A5-0x7E82) ; A0 = ((long *)(A5-0x7348))[D0.w]
 *   0EA866  if (s8)(A0) < 2 -> bsr.w 0EA872
 *   0EA870  rts
 *
 * Channel D7 = 6 -> the two d16(A5,D7.w*2) operands are assembled as 0x8180 but a d16 index
 * displacement is SIGNED, so they address A5-0x7E80+2*D7 (the eight channel
 * levels at 0x400182..0x400190), not A5+0x8180. */
/* Fixed: SP - the pushed return addresses of the 0x0EA8AE and 0x0EC888 calls are popped.
 * Stack fix: h_0EC888 now performs the 0x0EC888 movem.l d0-d1 save and
 * restore, and the 0x0EA8AE body is inlined (h_0EA8AE) with its
 * 0xA00D/0xA00E Line-A frames, dispatcher frame and handler movem saves. */
#include "bb_auto.h"
/* ROM 0x0EC888: Z flag = (bit 4 and bit 7 of byte A5-0x791A are both set).
 * btst #4 / sne d0, btst #7 / sne d1, or.b d0,d1, tst.b d1; the movem.l keeps
 * D0 and D1 unchanged, so only the flag survives.  Returns "Z is clear". */
static int h_0EC888(const f3mem_t *m, f3regs_t *r)
{
    const uint8_t v = rd8(m, r->a[5] - 0x791Au);
    uint32_t z;

    r->a[7] -= 8u;                              /* 0x0EC888 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    z = ((v & 0x10u) == 0u) || ((v & 0x80u) == 0u); /* 0x0EC88C..0x0EC89E */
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
    wr16(m, r->a[7] + 0u, 0x2700u);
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

int Bb_0EA810(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp0;
    uint16_t d6;
    int z;

    r->d[7] = 6u;                               /* 0x0EA810 moveq #$6,d7 */
    /* 0x0EA81E bra.w $ea822 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7918u); /* 0x0EA822 move.b -$7918(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
        | (uint32_t)((r->d[0] & 0xFFu) >> 2);   /* 0x0EA826 lsr.b #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x3u); /* 0x0EA828 andi.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
        | rd8(m, 0x0EA98Cu + (r->d[0] & 0xFFFFu)); /* 0x0EA82C move.b $15e(a16,d0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
        | (uint32_t)(uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu); /* 0x0EA832 ext.w d0 */
    d6 = rd16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u); /* 0x0EA834 move.w $8180(a5,d7.w*2),d6 */
    d6 = (uint16_t)(d6 + (uint16_t)r->d[0]);    /* 0x0EA83A add.w d0,d6 */
    if ((d6 & 0x8000u) != 0u)                    /* 0x0EA83C bpl.b $ea840 */
        d6 = 0u;                                /* 0x0EA83E clr.w d6 */
    if ((int16_t)d6 > 0x7F)                      /* 0x0EA840 cmpi.w #$7f,d6 ; 0x0EA844 ble */
        d6 = 0x7Fu;                             /* 0x0EA846 move.w #$7f,d6 */
    wr16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u, d6); /* 0x0EA84A move.w d6,$8180(a5,d7.w*2) */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    sp0 = r->a[7];
    push_long(m, r, 0x0EA854u);                 /* 0x0EA850 bsr.w $ea8ae */
    if (h_0EA8AE(m, r) < 0)                     /* ROM 0x0EA8AE inlined with its Line-A frames */
        return -1;
    /* Fixed: the callee's rts pops the return address pushed above, so SP is
     * back at sp0. (The src copy of Bb_0EA8AE forgets its own rts +4; assigning
     * sp0 is exact either way.) */
    r->a[7] = sp0;
    push_long(m, r, 0x0EA858u);                 /* 0x0EA854 bsr.w $ec888 */
    z = h_0EC888(m, r);                         /* 0x0EA858 beq.b $ea870 */
    r->a[7] += 4u;                              /* Fixed: the 0x0EC888 rts pops the
                                                 * pushed return address (the model
                                                 * for it is inlined here) */
    if (z) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EA85A move.w -$7e82(a5),d0 */
        r->a[0] = rd32(m, a5 - 0x7348u);        /* 0x0EA85E movea.l -$7348(a5),a0 */
        r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4)); /* 0x0EA862 */
        if ((int8_t)rd8(m, r->a[0]) < 2) {      /* 0x0EA866 cmpi.b #$2,(a0) ; 0x0EA86A bge */
            push_long(m, r, 0x0EA870u);         /* 0x0EA86C bsr.w $ea872 */
            if (Bb_0EA872(m, r) < 0)
                return -1;
        }
    }
    r->a[7] += 4u;                              /* 0x0EA870 rts */
    return 0;
}
