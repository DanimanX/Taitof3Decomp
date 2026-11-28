/* ROM 0x15D9DA: state step of a "cullable" object. If the object is active
 * (+0x96 word) and its render record (*(A4+4)) exists with a non-zero +0x10
 * word and has bit 4 or bit 6 of that byte set, the object switches to the
 * "stop" handler 0x15D9A6 (frame +0x1C, anim +0x20 = A4+0x34, +0x44 and +0x56
 * cleared) and is detached through 0x0A6954; otherwise its +0x56 counter is
 * decremented and 0x14F2E0 runs the off-screen test (0x14F392/0x14F3F8 -
 * bit 1 and bit 2 of the a4+0x5E bitfield). When both bits are set the object
 * is retired: 0x14FA3C frees the siblings chained at +0x38 and the state
 * handler becomes 0x3B96 (clear (A4)). Every path ends in a tail jump to the
 * common render/despawn step 0x003AAC.
 *
 *   15D9DA  tst.w $96(a4) ; beq 15DA2C
 *   15D9E2  a0 = $4(a4) ; if 0 -> 15DA2C ; tst.w $10(a0) ; beq 15DA2C
 *   15D9F4  btst.b #4,$10(a0) ; bne 15DA10 ; btst.b #6,$10(a0) ; bne 15DA10
 *   15DA08  subq.w #1,$56(a4) ; moveq #0,d0 ; bra 15DA2C
 *   15DA10  move.l #$15D9A6,$1c(a4) ; lea $34(a4),a0 ; move.l a0,$20(a4)
 *           clr.w $44(a4) ; move.w #0,$56(a4) ; moveq #1,d0
 *   15DA2C  bne 15DA3C            (flag from the moveq)
 *   15DA30  jsr 14F2E0 ; jmp 3AAC
 *   15DA3C  jsr 0A6954 ; move.l #0,$4(a4) ; jsr 14F2E0 ; jmp 3AAC */
#include "ea_auto.h"

/* Bit n of the byte bitfield at `addr`, n counted from the MSB (bftst/bfset/
 * bfclr/bclr on memory: bit 0 = 0x80 of the addressed byte). */
static uint8_t bfbit_mask(unsigned n)
{
    return (uint8_t)(0x80u >> (n & 7u));
}

static void bf_set(const f3mem_t *m, uint32_t addr, unsigned n)
{
    uint32_t a = addr + (n >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) | bfbit_mask(n)));
}

static void bf_clr(const f3mem_t *m, uint32_t addr, unsigned n)
{
    uint32_t a = addr + (n >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) & (uint8_t)~bfbit_mask(n)));
}

static int bf_test(const f3mem_t *m, uint32_t addr, unsigned n)
{
    uint32_t a = addr + (n >> 3);
    return (rd8(m, a) & bfbit_mask(n)) != 0u;
}

/* 0x0A6954: put *(A4+4) on the free list at A5-0xAE8, mark its +0x13 byte and
 * clear A4+4. Entered by jsr. */
static void Sub_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1;

    r->d[0] = rd32(m, a4 + 0x04u);                /* 0x0A6954 move.l $4(a4),d0 */
    if (r->d[0] == 0u) {                          /* 0x0A6958 beq.b $0A6974 */
        r->a[7] += 4u;
        return;
    }
    a1 = r->d[0];                                 /* 0x0A695A movea.l d0,a1 */
    a0 = rd32(m, a5 - 0x0AE8u);                   /* 0x0A695C movea.l -$ae8(a5),a0 */
    a0 -= 4u;                                     /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, a1);
    wr32(m, a5 - 0x0AE8u, a0);                    /* 0x0A6962 */
    wr8(m, a1 + 0x13u, 0u);                       /* 0x0A6966 move.b #0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                      /* 0x0A696C */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                /* 0x0A6974 rts */
}

/* 0x14F392: compare the object's tile cell (*(A4+8) = (w,h) words) against the
 * screen window [A5+0x1BC4, A5+0x1BC6] with a 232-px margin: bit 1 of the
 * a4+0x5E field is set when outside, bit 2 + bit 1 cleared when inside. */
static void Sub_14F392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0;
    uint16_t w0, w1;

    r->d[0] = rd32(m, a4 + 0x08u);                /* 0x14F392 move.l $8(a4),d0 */
    if ((int32_t)r->d[0] <= 0) {                  /* 0x14F396 ble.w $14F3F6 */
        r->a[7] += 4u;
        return;
    }
    a0 = r->d[0];                                 /* 0x14F39A movea.l d0,a0 */

    w0 = (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u)); /* 0x14F39C */
    w1 = (uint16_t)(rd16(m, a0 + 0x0u) + 1u);     /* 0x14F3A4 addq.w */
    w1 = (uint16_t)(w1 << 4);                     /* 0x14F3A8 asl.w #4 */
    if ((int16_t)w0 < (int16_t)0xFF18)            /* 0x14F3AA cmpi/blt */
        goto fail;
    w0 = (uint16_t)(w0 + w1);                     /* 0x14F3B2 */
    if ((int16_t)w0 > (int16_t)0x01D0)            /* 0x14F3B4 bgt */
        goto fail;

    w0 = (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u)); /* 0x14F3BC */
    w1 = (uint16_t)(rd16(m, a0 + 0x2u) + 1u);     /* 0x14F3C4 addq.w */
    w1 = (uint16_t)(w1 << 3);                     /* 0x14F3CA asl.w #3 */
    w0 = (uint16_t)(w0 - w1);                     /* 0x14F3CC */
    if ((int16_t)w0 < (int16_t)0xFF18)            /* 0x14F3CE blt */
        goto fail;
    w0 = (uint16_t)(w0 + w1);                     /* 0x14F3D6 */
    w0 = (uint16_t)(w0 + w1);                     /* 0x14F3D8 */
    if ((int16_t)w0 > (int16_t)0x0228)            /* 0x14F3DA bgt */
        goto fail;

    bf_clr(m, a4 + 0x005Eu, 1u);                  /* 0x14F3E2 bfclr {1:1} */
    bf_set(m, a4 + 0x005Eu, 2u);                  /* 0x14F3E8 bfset {2:1} */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w1;
    r->a[0] = a0;
    r->a[7] += 4u;
    return;

fail:
    bf_set(m, a4 + 0x005Eu, 1u);                  /* 0x14F3F0 bfset {1:1} */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w1;
    r->a[0] = a0;
    r->a[7] += 4u;                                /* 0x14F3F6 rts */
}

/* 0x14F3F8: when the +0x1BD9 lock byte is clear and the object's +0xD2 word
 * plus 0x200 stays below A5+0x1BAC, set bit 1 and bit 2 of the a4+0x5E field. */
static void Sub_14F3F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w0;

    if (rd8(m, a5 + 0x1BD9u) != 0u) {             /* 0x14F3F8 tst.b/bne */
        r->a[7] += 4u;
        return;
    }
    w0 = (uint16_t)(rd16(m, a4 + 0x00D2u) + 0x0200u); /* 0x14F400 addi.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w0;       /* 0x14F400 move.w $d2(a4),d0 */
    if ((int16_t)w0 >= (int16_t)rd16(m, a5 + 0x1BACu)) { /* 0x14F408 cmp/bge */
        r->a[7] += 4u;
        return;
    }
    bf_set(m, a4 + 0x005Eu, 1u);                  /* 0x14F410 bfset {1:1} */
    bf_set(m, a4 + 0x005Eu, 2u);                  /* 0x14F416 bfset {2:1} */
    r->a[7] += 4u;                                /* 0x14F41C rts */
}

/* 0x15073C: clear the long word the object keeps at +0xD6 (when set). Saves
 * D0-D2/A0-A1 around the write, so only memory changes. */
static void Sub_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = rd32(m, r->a[4] + 0x00D6u);

    if (p != 0u)                                  /* 0x150740 tst.l/beq */
        wr32(m, p, 0u);                            /* 0x15074C clr.l (a0) */
    r->a[7] += 4u;                                /* 0x150752 rts */
}

/* 0x0039F0: unlink the object from the sibling chain (+0x34 back / +0x38
 * forward links), park it on the A5-0x60EE list, release its render record
 * through 0x0A6954 and decrement the A5-0x60F0 count. Entered by jsr. */
static void Sub_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, d1 = r->d[1];

    r->a[7] -= 4u;                                /* 0x0039F0 movem.l d1,-(a7) */
    wr32(m, r->a[7], d1);

    r->d[0] = rd32(m, a4 + 0x0034u);              /* 0x0039F4 move.l $34(a4),d0 */
    if (r->d[0] != 0u) {                          /* 0x0039F8 bne.b $3A0A */
        a0 = r->d[0];
        wr32(m, a0 + 0x0038u, rd32(m, a4 + 0x0038u)); /* 0x003A0C */
    } else {
        r->d[0] = rd32(m, a4 + 0x0038u);          /* 0x0039FA */
        wr32(m, a5 - 0x60E6u, r->d[0]);           /* 0x0039FE */
        if (r->d[0] == 0u)                        /* 0x003A02 bne.b $3A12 */
            wr32(m, a5 - 0x60E2u, 0u);            /* 0x003A04 clr.l */
    }

    r->d[0] = rd32(m, a4 + 0x0038u);              /* 0x003A12 move.l $38(a4),d0 */
    if (r->d[0] != 0u) {                          /* 0x003A16 beq.b $3A22 */
        a0 = r->d[0];
        wr32(m, a0 + 0x0034u, rd32(m, a4 + 0x0034u)); /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x0034u)); /* 0x003A22 */
    }

    a0 = rd32(m, a5 - 0x60EEu);                   /* 0x003A28 movea.l */
    a0 -= 4u;                                     /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a0, a4);
    wr32(m, a5 - 0x60EEu, a0);                    /* 0x003A2E */

    r->a[0] = a0;
    if (rd32(m, a4 + 0x04u) != 0u) {              /* 0x003A32 tst.l/beq */
        push_long(m, r, 0x003A40u);               /* 0x003A3A jsr $A6954 */
        Sub_0A6954(m, r);
    }

    wr16(m, a5 - 0x60F0u,                        /* 0x003A40 subq.w #1 */
         (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));
    r->d[1] = d1;                                 /* 0x003A44 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x003A48 rts */
}

static void Sub_14FA3C(const f3mem_t *m, f3regs_t *r);

/* 0x14F41E: run the discard pass for the object passed as stack argument:
 * switch A4 to it, recurse into 0x14FA3C, then stop it (0x3B96) and unlink it
 * (0x0039F0). Standard link/unlk frame. */
static void Sub_14F41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    r->a[7] -= 4u;                                /* 0x14F41E link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];

    r->a[7] -= 4u;                                /* 0x14F422 move.l a4,-(a7) */
    wr32(m, r->a[7], r->a[4]);
    r->a[4] = rd32(m, a6 + 0x08u);                /* 0x14F424 movea.l $8(a6),a4 */

    push_long(m, r, 0x14F42Cu);                   /* 0x14F428 jsr $14FA3C */
    Sub_14FA3C(m, r);
    push_long(m, r, 0x14F434u);                   /* 0x14F42E jsr $3B96 */
    Ea_003B96(m, r);
    push_long(m, r, 0x14F43Au);                   /* 0x14F434 jsr $39F0 */
    Sub_0039F0(m, r);

    r->a[4] = rd32(m, r->a[7]);                   /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[7] = a6;                                 /* 0x14F43C unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x14F43E rts */
}

/* 0x14FA3C: walk the +0x38 sibling chain of A4 (each node pointing back at
 * A4 through +0x3C, live when (A0) is set and bit 14 of its +0x5E field is
 * set) and discard each one via 0x14F41E; a non-zero +0x40 first clears the
 * long it points at (0x15073C). D0/A0/A1 are preserved across each discard. */
static void Sub_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint32_t d0, a1;

    if (rd32(m, r->a[4] + 0x0040u) != 0u) {       /* 0x14FA3C tst.l/beq */
        push_long(m, r, 0x14FA48u);               /* 0x14FA44 jsr $15073C */
        Sub_15073C(m, r);
    }

    a0 = rd32(m, r->a[4] + 0x0038u);              /* 0x14FA4A movea.l $38(a4),a0 */
    for (;;) {
        if (a0 == 0u)                             /* 0x14FA4E tst.l/beq */
            break;
        if (rd32(m, a0 + 0x003Cu) != r->a[4])     /* 0x14FA54 cmpa.l bne */
            break;
        if (rd32(m, a0) == 0u)                    /* 0x14FA5C tst.l/beq */
            break;
        if (!bf_test(m, a0 + 0x005Eu, 14u))       /* 0x14FA62 bftst {14:1} */
            break;

        d0 = r->d[0];                             /* 0x14FA6C movem.l d0/a0-a1 */
        a1 = r->a[1];
        push_long(m, r, a0);                      /* 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, 0x14FA76u);               /* 0x14FA72 jsr $14F41E */
        Sub_14F41E(m, r);
        r->a[7] += 4u;                            /* 0x14FA76 lea $4(a7),a7 */
        r->d[0] = d0;                             /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        r->a[1] = a1;
        r->a[0] = a0;

        a0 = rd32(m, r->a[0] + 0x0038u);          /* 0x14FA7E movea.l $38(a0),a0 */
    }

    r->a[0] = a0;                                 /* A0 holds the walked node */
    r->a[7] += 4u;                                /* 0x14FA84 rts */
}

/* 0x14F2E0: off-screen bookkeeping for the +0x5E flags; when both bit 1 and
 * bit 2 are set the siblings are discarded (0x14FA3C) and the state handler
 * becomes 0x3B96 with anim pointer A4+0x34 and +0x44 = 1. */
static void Sub_14F2E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x14F2E4u);                   /* 0x14F2E0 bsr.w $14F392 */
    Sub_14F392(m, r);
    push_long(m, r, 0x14F2E8u);                   /* 0x14F2E4 bsr.w $14F3F8 */
    Sub_14F3F8(m, r);

    if (!bf_test(m, a4 + 0x005Eu, 1u)) {          /* 0x14F2E8 bftst/beq */
        r->a[7] += 4u;
        return;
    }
    if (!bf_test(m, a4 + 0x005Eu, 2u)) {          /* 0x14F2F0 bftst/beq */
        r->a[7] += 4u;
        return;
    }

    push_long(m, r, 0x14F300u);                   /* 0x14F2FA bsr.w $14FA3C */
    Sub_14FA3C(m, r);

    wr32(m, a4 + 0x000Cu, 0x00003B96u);           /* 0x14F2FE move.l #$3B96,$c(a4) */
    r->a[0] = a4 + 0x0034u;                       /* 0x14F306 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);               /* 0x14F30A move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 1u);                    /* 0x14F30E move.w #1,$44(a4) */
    r->a[7] += 4u;                                /* 0x14F314 rts */
}

int Ea_15D9DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    int retire = 0;

    if (rd16(m, a4 + 0x0096u) != 0u) {            /* 0x15D9DA beq.w $15DA2C */
        a0 = rd32(m, a4 + 0x04u);                 /* 0x15D9E2 movea.l $4(a4),a0 */
        r->a[0] = a0;
        if (a0 != 0u &&                          /* 0x15D9E6 beq.w */
            rd16(m, a0 + 0x0010u) != 0u) {        /* 0x15D9EC beq.w */
            uint8_t flags = rd8(m, a0 + 0x0010u);
            if ((flags & 0x10u) != 0u || (flags & 0x40u) != 0u) {
                /* 0x15DA10: switch to the stop handler 0x15D9A6 */
                wr32(m, a4 + 0x001Cu, 0x0015D9A6u);
                r->a[0] = a4 + 0x0034u;           /* 0x15DA18 lea $34(a4),a0 */
                wr32(m, a4 + 0x0020u, r->a[0]);   /* 0x15DA1C */
                wr16(m, a4 + 0x0044u, 0u);        /* 0x15DA20 clr.w */
                wr16(m, a4 + 0x0056u, 0u);        /* 0x15DA24 move.w #0 */
                retire = 1;                       /* 0x15DA2A moveq #1,d0 */
            } else {
                wr16(m, a4 + 0x0056u,             /* 0x15DA08 subq.w #1 */
                     (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
                /* 0x15DA0C moveq #0,d0 -> the 15DA2C bne is not taken */
            }
        }
    }

    if (retire) {                                 /* 0x15DA2C bne.w $15DA3C */
        push_long(m, r, 0x15DA42u);               /* 0x15DA3C jsr $0A6954 */
        Sub_0A6954(m, r);
        wr32(m, a4 + 0x04u, 0u);                  /* 0x15DA42 move.l #0,$4(a4) */
        push_long(m, r, 0x15DA50u);               /* 0x15DA4A jsr $14F2E0 */
    } else {
        push_long(m, r, 0x15DA36u);               /* 0x15DA30 jsr $14F2E0 */
    }
    Sub_14F2E0(m, r);

    return Ea_003AAC(m, r);                       /* 0x15DA36/15DA50 jmp $3AAC */
}
