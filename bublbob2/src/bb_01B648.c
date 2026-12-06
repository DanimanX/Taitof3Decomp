/* ROM 0x01B648: spawn one wave/enemy record. 0x01B648 is two bytes before the
 * routine's own `movem.l d1/a0-a3/a6` (0x01B64A), so the entry decodes as a
 * short prologue: `ori.b #$E7,d0` (flags), `move.w SR,$6f(a2,d2.w)`,
 * `ori.b #$F9,(a4)+`, `ori.b #$D0,d5`, and execution then continues at the
 * real body 0x01B658: allocate one 0x40-byte slot from the list at A5-0x43B8
 * through 0x0174B2, clear +0/+1/+2/+3/+0xF, set +4 = 0x14, +0x10 = 0, +0x12 =
 * 0x100, +6/+0xA from the two (a0)+ bytes (byte<<3 << 16), then take the third
 * byte as an index into the 8-byte handler table at 0x51BD0: +0x22 = record
 * long 1, and the record long 0 is a pointer to a code pointer (`jsr (a2)`)
 * with a3+4 stored at +0x32. Ends with A0+1 stored at SP+0x1C, then the
 * movem.l (a7)+,d1/a0-a3/a6 epilogue.
 *
 * SEGMENT: captured to an explicit exit at 0x01B6DE (the rts), so the post
 * state is taken before it; the movem pops what the *caller* left on the
 * stack. The table index reached is 0 (handler 0x0BD5A8); the other eleven
 * handlers have no capture (not counted).
 *
 * Fixed (full-register check): 0x01B6C2 is movea.l (a3)+,a2 -- an address
 * register move that leaves D2 alone; the draft also stored D2 and so returned
 * 0x000BD5A8 (the handler pointer) in D2 instead of the entry value.
 * Stack fix: update r->a[0] = a0 after the three (a0)+ reads before 0x01B6C8 jsr (a2). */
#include "bb_auto.h"

/* ROM 0x0174B2: allocate one slot of 0x40-byte records. Arguments: word
 * count at SP+0x18, word stride at SP+0x1A, long base at SP+0x1C (relative to
 * the pushed frame). Scans count+1 slots for bit 7 of its first byte clear,
 * zeroes its +0/+1/+2/+3/+0xF, stores the pointer at SP+0x14 and the slot
 * index (word) at SP+0x18. */
static int h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_a0 = r->a[0];
    uint16_t d0, d1, d2;

    r->a[7] = sp - 16u;                        /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_a0);
    a0 = rd32(m, r->a[7] + 0x1Cu);             /* 0x0174B6 movea.l $1c(a7),a0 */
    d0 = rd16(m, r->a[7] + 0x18u);             /* 0x0174BA move.w $18(a7),d0 */
    d1 = rd16(m, r->a[7] + 0x1Au);             /* 0x0174BE move.w $1a(a7),d1 */
    d2 = 0u;                                   /* 0x0174C2 moveq #$0,d2 */
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst.b #$7,(a0) ; bne */
            wr8(m, a0, 0u);                    /* 0x0174CA move.b #$0,(a0) */
            wr8(m, a0 + 1u, 0u);               /* 0x0174CE move.b #$0,$1(a0) */
            wr8(m, a0 + 2u, 0u);               /* 0x0174D4 move.b #$0,$2(a0) */
            wr8(m, a0 + 3u, 0u);               /* 0x0174DA move.b #$0,$3(a0) */
            wr8(m, a0 + 0x0Fu, 0u);            /* 0x0174E0 move.b #$0,$f(a0) */
            wr32(m, r->a[7] + 0x14u, a0);      /* 0x0174E6 move.l a0,$14(a7) */
            wr16(m, r->a[7] + 0x18u, d2);      /* 0x0174EA move.w d2,$18(a7) */
            break;                             /* 0x0174EE bra $174f8 */
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 = (uint16_t)(d2 + 1u);              /* 0x0174F2 addq.l #$1,d2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra d0,0x0174C4 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0174F8 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                         /* 0x0174FC rts */
    return 0;
}

/* ROM 0x01B6C8 jsr (a2): the record's code pointer. Only the handler of
 * record 0 (0x0BD5A8) is reached by the capture. */
static int h_handler(const f3mem_t *m, f3regs_t *r)
{
    uint32_t tgt = r->a[2];

    switch (tgt) {
    case 0x000BD5A8u: return Bb_0BD5A8(m, r);
    default: return -1;                        /* other records: no capture yet */
    }
}

int Bb_01B648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6, a0 = r->a[0], a1 = r->a[1], a3;
    uint32_t sp = r->a[7];
    uint16_t d1w;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)((r->d[0] & 0xFFu) | 0xE7u); /* 0x01B648 ori.b #$e7,d0 */
    /* 0x01B64C move.w SR,$6f(a2,d2.w): flags from the ori above (N=1, Z=0),
     * X/mask as the caller left them */
    wr16(m, r->a[2] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2] + 0x6Fu,
         (uint16_t)((r->sr & 0xFFF0u) | 0x0008u));
    wr8(m, r->a[4], (uint8_t)(rd8(m, r->a[4]) | 0xF9u)); /* 0x01B650 ori.b #$f9,(a4)+ */
    r->a[4] += 1u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)((r->d[5] & 0xFFu) | 0xD0u);   /* 0x01B654 ori.b #$d0,d5 */
    push_long(m, r, a5 - 0x43B8u);             /* 0x01B658 pea.l -$43b8(a5) */
    push_word(m, r, 0x0040u);                  /* 0x01B65C move.w #$40,-(a7) */
    push_word(m, r, 0x0003u);                  /* 0x01B660 move.w #$3,-(a7) */
    push_long(m, r, 0u);                       /* 0x01B664 move.l #$0,-(a7) */
    push_long(m, r, 0x0001B670u);              /* 0x01B66A jsr 0x0174B2 */
    if (h_0174B2(m, r) < 0)
        return -1;
    a6 = rd32(m, r->a[7]);                     /* 0x01B670 movea.l (a7),a6 */
    r->a[6] = a6;
    r->a[7] += 12u;                            /* 0x01B672 adda.w #$c,a7 */
    if (a6 != 0u) {                            /* 0x01B676 cmpa.l #0,a6 ; beq.w */
        wr32(m, a6, 0u);                       /* 0x01B680 move.l #$0,(a6) */
        wr8(m, a6, 0x8Cu);                     /* 0x01B686 move.b #$8c,(a6) */
        wr16(m, a6 + 4u, 0x0014u);             /* 0x01B68A move.w #$14,$4(a6) */
        wr16(m, a6 + 0x10u, 0u);               /* 0x01B690 move.w #$0,$10(a6) */
        wr16(m, a6 + 0x12u, 0x0100u);          /* 0x01B696 move.w #$100,$12(a6) */
        r->d[1] = 0u;                          /* 0x01B69C moveq #$0,d1 */
        d1w = rd8(m, a0); a0 += 1u;            /* 0x01B69E move.b (a0)+,d1 */
        r->d[1] = ((uint32_t)(uint16_t)(d1w << 3)) << 16; /* 0x01B6A0 lsl.w #3 ; swap */
        wr32(m, a6 + 6u, r->d[1]);             /* 0x01B6A4 move.l d1,$6(a6) */
        r->d[1] = 0u;                          /* 0x01B6A8 moveq #$0,d1 */
        d1w = rd8(m, a0); a0 += 1u;            /* 0x01B6AA move.b (a0)+,d1 */
        r->d[1] = ((uint32_t)(uint16_t)(d1w << 3)) << 16; /* 0x01B6AC lsl.w #3 ; swap */
        wr32(m, a6 + 0x0Au, r->d[1]);          /* 0x01B6B0 move.l d1,$a(a6) */
        r->d[1] = 0u;                          /* 0x01B6B4 moveq #$0,d1 */
        d1w = rd8(m, a0); a0 += 1u;            /* 0x01B6B6 move.b (a0)+,d1 */
        r->a[0] = a0;
        r->d[1] = (uint32_t)d1w;
        wr32(m, a6 + 0x22u, rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d1w * 8u + 4u)); /* 0x01B6B8 */
        a3 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d1w * 8u); /* 0x01B6BE movea.l (a1,d1.w*8),a3 */
        r->a[2] = rd32(m, a3);                 /* 0x01B6C2 movea.l (a3)+,a2 (an address
                                                * register move: D2 is untouched) */
        a3 += 4u;
        r->a[3] = a3;
        wr32(m, a6 + 0x32u, a3);               /* 0x01B6C4 move.l a3,$32(a6) */
        push_long(m, r, 0x0001B6CAu);          /* 0x01B6C8 jsr (a2) */
        if (h_handler(m, r) < 0)
            return -1;
        a0 += 1u;                              /* 0x01B6CA adda.w #$1,a0 */
        r->a[0] = a0;
        wr32(m, a6 + 0x40u, 0u);               /* 0x01B6CE move.l #$0,$40(a6) */
    }
    r->a[0] = a0;
    wr32(m, sp + 0x1Cu, a0);                   /* 0x01B6D6 move.l a0,$1c(a7) */
    r->d[1] = rd32(m, sp + 0u);                /* 0x01B6DA movem.l (a7)+,d1/a0-a3/a6 */
    r->a[0] = rd32(m, sp + 4u);
    r->a[1] = rd32(m, sp + 8u);
    r->a[2] = rd32(m, sp + 12u);
    r->a[3] = rd32(m, sp + 16u);
    r->a[6] = rd32(m, sp + 20u);
    r->a[7] = sp + 24u;
    return 0;                                  /* 0x01B6DE rts (capture exit) */
}
