/* ROM 0x153EC0: on-screen check, footstep/impact sound and state entry for the
 * object at A4 — if the object's (A4+0x46, A4+0x4A) origin is inside the view
 * box, look the cell up through 0x0BDE8C, map the nibble through the 8-word
 * table at 0x153EFA and queue sound 0x14+table[nibble] (0x002F3A).  Both
 * paths then meet at 0x153F0E: the frame is popped and the object's shared
 * per-frame body runs (clear +0x10, +0x96, kick +0x64 by +-0x500, restart the
 * state at 0x153A10 when +0x56 <= 0, mirror the +0xBA side into A5+0x3795,
 * run the hit scan 0x0A66EC with (X, Y-2, +0xCC) and the sprite refresh
 * 0x14F316) before tail-jumping to 0x003AAC.
 *
 *   153EC0  movem.l {D0 D1 A0},-(SP)
 *   153EC4  jsr 0x150B26 ; bne 0x153F0A (offscreen: skip the sound)
 *   153ECE  D1.w = (A4+0x4A) ; D0.w = (A4+0x46) ; jsr 0x0BDE8C
 *   153EDC  D1.w = 0x14 + 0x153EFA[D0.w] ; push.w D1 ; jsr 0x2F3A ; lea 2(SP)
 *   153EF8  bra 0x153F0E          (over the 8-word table at 0x153EFA)
 *   153F0A  tst.w #$14            (4-byte filler; flags only)
 *   153F0E  movem.l (SP)+,{D0 D1 A0} ; ... object body ... ; jmp 0x003AAC
 *
 * The body is entered from two places and has no rts of its own: the tail jmp
 * 0x003AAC returns to this routine's caller. */
#include "ea_auto.h"

/* CMP2.W: signed compare of v with the bounds pair {lo,hi} at addr; the carry
 * (bcs taken) is set when v is outside the pair. */
static int s_cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr) ||
           (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

/* BFEXTU (ea){off:width} on memory: the field starts at bit `off` counted from
 * the MSB of the byte at ea. */
static uint16_t s_bfextu_mem(const f3mem_t *m, uint32_t ea, uint32_t off,
                             unsigned width)
{
    uint32_t v = 0;
    unsigned i;

    for (i = 0; i < width; ++i) {
        uint32_t o = off + i;
        uint8_t b = rd8(m, ea + (o >> 3));
        v = (v << 1) | ((uint32_t)(b >> (7u - (o & 7u))) & 1u);
    }
    return (uint16_t)v;
}

/* 0x150B26: the object's (X, Y) relative to the camera (A5+0x1BC4/0x1BC6) must
 * be inside {-16..336} x {-16..239}; returns D0.l = 0 when it is, 0xFFFFFFFF
 * when it is not.  Only D0 changes. */
static void s_150B26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u)); /* 0x150B26 */
    if (s_cmp2_out(m, 0x150B52u, d0)) {                           /* 0x150B2E */
        r->d[0] = 0xFFFFFFFFu;                                    /* 0x150B4E */
        return;
    }
    d0 = (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u)); /* 0x150B38 */
    if (s_cmp2_out(m, 0x150B56u, d0)) {                           /* 0x150B40 */
        r->d[0] = 0xFFFFFFFFu;                                    /* 0x150B4E */
        return;
    }
    r->d[0] = 0u;                                                 /* 0x150B4A */
}

/* 0x0BDE8C: cell (D1.w row, D0.w column) -> the 4-bit tile nibble of the row
 * long at A5+0x9A0[row]; D0.w gets the nibble and A0 the row record, or both
 * stay out of range (D0.w = 0) when the cell is outside A5+0x9A8/0x9AA. */
static uint16_t s_BDE8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1 = (uint16_t)r->d[1], d0 = (uint16_t)r->d[0];
    uint32_t a0, off;

    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x09A6u));       /* 0x0BDE8C sub.w */
    d1 = (uint16_t)((int16_t)d1 >> 3);                 /* 0x0BDE90 asr.w #3 */
    if (d1 >= rd16(m, a5 + 0x09AAu))                   /* 0x0BDE92 bcc */
        return 0u;
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x09A4u));       /* 0x0BDE98 */
    d0 = (uint16_t)((int16_t)d0 >> 3);                 /* 0x0BDE9C */
    if (d0 >= rd16(m, a5 + 0x09A8u))                   /* 0x0BDE9E bcc */
        return 0u;
    off = (uint32_t)(int32_t)(int16_t)d0 << 2;         /* 0x0BDEA4/0x0BDEA6 */
    a0 = rd32(m, rd32(m, a5 + 0x09A0u) +
                 (uint32_t)((int32_t)(int16_t)d1 * 4)); /* 0x0BDEA8 */
    r->a[0] = a0;
    return s_bfextu_mem(m, a0, off, 4u);               /* 0x0BDEAE */
}

/* 0x0A6954: give the block at A4+4 back to the free list at A5-0xAE8, clear
 * its +0x13 flag and A4+4.  D0, A0 and A1 change. */
static void s_A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);                 /* 0x0A6954 */
    uint32_t a1, a0;

    if (d0 == 0u)                                      /* 0x0A6958 beq */
        return;
    a1 = d0;                                           /* 0x0A695A */
    a0 = rd32(m, a5 - 0x0AE8u);                        /* 0x0A695C */
    a0 -= 4u;                                          /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, a1);
    wr32(m, a5 - 0x0AE8u, a0);                         /* 0x0A6962 */
    wr8(m, a1 + 0x13u, 0u);                            /* 0x0A6966 */
    wr32(m, a4 + 0x04u, 0u);                           /* 0x0A696C */
    r->a[0] = a0;
    r->a[1] = a1;
}

/* 0x0A67CC: test the 0x18-byte slot at A0 against (D0.w, D1.w) with both of
 * its boxes; on a hit set the +0x10 flag bits, copy the +0x12 byte to A2+0x1C
 * and return 0xFFFF, else 0.  Also writes D2.w in the ROM. */
static uint16_t s_A67CC(const f3mem_t *m, uint32_t a0, uint32_t a2,
                        uint16_t d0w, uint16_t d1w, uint16_t d4w)
{
    if (!s_cmp2_out(m, a0 + 0x00u, d0w) &&            /* 0x0A67CE bcs */
        !s_cmp2_out(m, a0 + 0x04u, d1w)) {            /* 0x0A67D4 bcs */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u)); /* 0x0A67DC */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & (uint8_t)~0x01u));
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & (uint8_t)~0x02u));
        if (d4w != 0u)                                /* 0x0A67EE tst.w d4 */
            wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));
        wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));       /* 0x0A67F8 */
        if (rd8(m, a2 + 0x01u) != 0u)                 /* 0x0A6802 beq */
            wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u));
        return 0xFFFFu;                               /* 0x0A67FE */
    }
    if (s_cmp2_out(m, a0 + 0x08u, d0w) ||             /* 0x0A6810 bcs */
        s_cmp2_out(m, a0 + 0x0Cu, d1w))               /* 0x0A6818 bcs */
        return 0u;
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u));     /* 0x0A6820 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x01u));     /* 0x0A6826 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & (uint8_t)~0x02u));
    if (d4w != 0u)                                    /* 0x0A6832 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));
    wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));           /* 0x0A683C */
    if (rd8(m, a2 + 0x01u) != 0u)                     /* 0x0A6846 beq */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u));
    return 0xFFFFu;                                   /* 0x0A6842 */
}

/* 0x0A6746: walk the 96 0x18-byte slots at A5-0x1568 (skipping dead ones and
 * the one at D3), stopping at the first slot 0x0A67CC reports, and store
 * (D0.w, D1.w) into its +0x14/+0x16.  D0, D1, D2, D7 and A0 change. */
static void s_A6746(const f3mem_t *m, f3regs_t *r, uint32_t d3)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                        /* 0x0A6746 lea */
    uint16_t d7 = 0x005Fu;                             /* 0x0A674A */
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];

    for (;;) {
        if (rd8(m, a0 + 0x13u) != 0u &&                /* 0x0A674C tst.b */
            d3 != a0) {                                /* 0x0A6754 cmp.l */
            d2 = s_A67CC(m, a0, r->a[2], d0w, d1w, (uint16_t)r->d[4]); /* 0x0A675A */
            if ((int16_t)d2 < 0) {                     /* 0x0A675E tst.w d2 */
                wr16(m, a0 + 0x14u, d0w);              /* 0x0A676C */
                wr16(m, a0 + 0x16u, d1w);              /* 0x0A6770 */
                break;
            }
        }
        a0 += 0x18u;                                   /* 0x0A6762 lea */
        if (d7 == 0u)                                  /* 0x0A6766 dbra d7 */
            break;
        d7--;
    }
    r->d[2] = set_word(r->d[2], d2);
    r->d[7] = set_word(r->d[7], d7);
    r->a[0] = a0;
}

/* 0x0A66EC: D3 = A4+4 then run the hit scan, keeping D2, D3 and D7. */
static void s_A66EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2 = r->d[2], d3 = r->d[3], d7 = r->d[7];

    s_A6746(m, r, rd32(m, r->a[4] + 0x04u));           /* 0x0A66F0 / 0x0A66F4 bsr */
    r->d[2] = d2;                                      /* 0x0A66F8 movem.l (SP)+,d2-d3/d7 */
    r->d[3] = d3;
    r->d[7] = d7;
}

/* 0x15073C: clear the long at *(A4+0xD6) when it is set.  D0-D2/A0-A1 saved. */
static void s_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    if (rd32(m, r->a[4] + 0x0D6u) == 0u)               /* 0x150740 tst.l */
        return;
    a0 = rd32(m, r->a[4] + 0x0D6u);                    /* 0x150748 */
    wr32(m, a0, 0u);                                   /* 0x15074C clr.l (a0) */
}

/* 0x14F392: project the box record at A4+8 (half width at (A0), half height at
 * (A0)+2) onto the camera and set/clear the +0x5E view bits.  D0, D1 and A0
 * change. */
static void s_14F392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x08u);                 /* 0x14F392 move.l $8(a4),d0 */
    uint32_t d1 = r->d[1];
    uint32_t a0, rec;
    uint16_t t, bit;

    r->d[0] = d0;
    if ((int32_t)d0 <= 0)                              /* 0x14F396 ble.w */
        return;                                        /* (A4+8 holds no box) */
    rec = d0;
    a0 = rec;                                          /* 0x14F39A movea.l d0,a0 */
    r->a[0] = a0;
    t = (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u)); /* 0x14F39C */
    d1 = set_word(d1, (uint16_t)(uint16_t)(rd16(m, a0) + 1u));   /* 0x14F3A4 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4));            /* 0x14F3A8 */
    if ((int16_t)t < -0x00E8)                          /* 0x14F3AA cmpi.w #$ff18 */
        goto out;
    t = (uint16_t)(t + (uint16_t)d1);                  /* 0x14F3B2 add.w d1,d0 */
    if ((int16_t)t > 0x01D0)                           /* 0x14F3B4 cmpi.w #$1d0 */
        goto out;
    t = (uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u)); /* 0x14F3BC */
    d1 = set_word(d1, (uint16_t)(uint16_t)(rd16(m, a0 + 2u) + 1u)); /* 0x14F3C4 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 3));               /* 0x14F3CA */
    t = (uint16_t)(t - (uint16_t)d1);                  /* 0x14F3CC sub.w d1,d0 */
    if ((int16_t)t < -0x00E8)                          /* 0x14F3CE */
        goto out;
    t = (uint16_t)(t + (uint16_t)d1);                  /* 0x14F3D6 */
    t = (uint16_t)(t + (uint16_t)d1);                  /* 0x14F3D8 */
    if ((int16_t)t > 0x0228)                           /* 0x14F3DA */
        goto out;
    bit = rd16(m, a4 + 0x005Eu);
    wr16(m, a4 + 0x005Eu, (uint16_t)(bit & (uint16_t)~0x4000u)); /* 0x14F3E2 */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x2000u)); /* 0x14F3E8 */
    goto done;
out:
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x4000u)); /* 0x14F3F0 */
done:
    r->d[0] = set_word(d0, t);
    r->d[1] = d1;
}

/* 0x0039F0: unlink the object at A4 from the doubly-linked list at A4+0x34/
 * A4+0x38 (A5-0x60E6/A5-0x60E2 hold the head), push it on the free list at
 * A5-0x60EE, release A4+4 through 0x0A6954 and drop the A5-0x60F0 count. */
static void s_39F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, a0;

    d0 = rd32(m, a4 + 0x34u);                          /* 0x0039F4 */
    if (d0 != 0u) {                                    /* 0x0039F8 bne */
        a0 = d0;
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));      /* 0x003A0C */
    } else {
        d0 = rd32(m, a4 + 0x38u);                      /* 0x0039FA */
        wr32(m, a5 - 0x60E6u, d0);                     /* 0x0039FE */
        if (d0 == 0u)                                  /* 0x003A02 bne */
            wr32(m, a5 - 0x60E2u, 0u);                 /* 0x003A04 clr.l */
    }
    d0 = rd32(m, a4 + 0x38u);                          /* 0x003A12 */
    if (d0 != 0u) {                                    /* 0x003A16 beq */
        a0 = d0;
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));      /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u));    /* 0x003A22 */
    }
    a0 = rd32(m, a5 - 0x60EEu);                        /* 0x003A28 */
    a0 -= 4u;                                          /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a0, a4);
    wr32(m, a5 - 0x60EEu, a0);                         /* 0x003A2E */
    if (rd32(m, a4 + 0x04u) != 0u) {                   /* 0x003A32 tst.l ; beq */
        push_long(m, r, 0x003A40u);                    /* 0x003A3A jsr $a6954 */
        s_A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u,                              /* 0x003A40 subq.w #1 */
         (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));
}

/* forward declaration: 0x14F41E calls 0x14FA3C and vice versa. */
static void s_14FA3C(const f3mem_t *m, f3regs_t *r);

/* 0x14F41E: run 0x14FA3C on the object passed as the stack argument (its A4),
 * then 0x003B96 and 0x0039F0 on it; A4 is restored. */
static void s_14F41E(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    uint32_t a4 = r->a[4];

    r->a[4] = obj;                                     /* 0x14F424 movea.l $8(a6),a4 */
    s_14FA3C(m, r);                                    /* 0x14F428 jsr $14fa3c */
    push_long(m, r, 0x14F42Eu);
    Ea_003B96(m, r);                                   /* 0x14F42E jsr $3b96 */
    push_long(m, r, 0x14F434u);
    s_39F0(m, r);                                      /* 0x14F434 jsr $39f0 */
    r->a[4] = a4;                                      /* 0x14F43A movea.l (a7)+,a4 */
}

/* 0x14FA3C: walk the A4+0x38 chain, running 0x14F41E on every entry that is
 * owned by A4 (+0x3C), is live ((A0) != 0) and has +0x5E bit 14 set. */
static void s_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd32(m, a4 + 0x40u) != 0u) {                   /* 0x14FA3C tst.l ! beq */
        push_long(m, r, 0x14FA48u);
        s_15073C(m, r);                                /* 0x14FA44 jsr $15073c */
    }
    for (;;) {
        a0 = rd32(m, a4 + 0x38u);                      /* 0x14FA4A */
        r->a[0] = a0;
        if (a0 == 0u)                                  /* 0x14FA4E beq */
            break;
        if (rd32(m, a0 + 0x3Cu) != a4)                 /* 0x14FA54 cmpa.l */
            break;
        if (rd32(m, a0) == 0u)                         /* 0x14FA5C tst.l (a0) */
            break;
        if (rd16(m, a0 + 0x005Eu) & 0x0002u) {         /* 0x14FA62 bftst {14:1} */
            s_14F41E(m, r, a0);                        /* 0x14FA72 jsr $14f41e */
            r->a[0] = a0;                              /* 0x14FA7A movem.l (SP)+ */
        } else {
            break;
        }
        a4 = r->a[4];
    }
}

/* 0x14F316: when the object is visible (+0x5E bits 1 and 2) hand it over to
 * the sprite driver 0x14FA3C and switch its state to 0x3B96 with +0x44 = 1. */
static void s_14F316(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    s_14F392(m, r);                                    /* 0x14F316 bsr $14f392 */
    if (!(rd16(m, a4 + 0x005Eu) & 0x4000u))            /* 0x14F31A bftst {1:1} */
        return;
    if (!(rd16(m, a4 + 0x005Eu) & 0x2000u))            /* 0x14F322 bftst {2:1} */
        return;
    s_14FA3C(m, r);                                    /* 0x14F32C bsr $14fa3c */
    wr32(m, a4 + 0x0Cu, 0x00003B96u);                  /* 0x14F330 */
    wr32(m, a4 + 0x20u, a4 + 0x34u);                   /* 0x14F338/0x14F33C */
    wr16(m, a4 + 0x44u, 1u);                           /* 0x14F340 */
}

int Ea_153EC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x153EC0 movem.l d0-d1/a0,-(a7): A0 at sp-4, D1 at sp-8, D0 at sp-12 */
    r->a[7] = sp - 12u;
    wr32(m, sp - 4u, r->a[0]);
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 12u, r->d[0]);

    s_150B26(m, r);                                    /* 0x153EC4 jsr $150b26 */
    if (r->d[0] != 0u)
        goto epilogue;                                 /* 0x153ECA bne.w $153f0a */

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au)); /* 0x153ECE */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u)); /* 0x153ED2 */
    {
        uint16_t nib = s_BDE8C(m, r);                  /* 0x153ED6 jsr $0bde8c */
        r->d[0] = set_word(r->d[0], nib);
    }
    r->d[1] = set_word(r->d[1], 0x0014u);              /* 0x153EDC move.w #$14,d1 */
    /* 0x153EE0 lea.l $153efa(pc),a0 ; 0x153EE6 move.w (a0,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0],
                       rd16(m, 0x153EFAu +
                            (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)));
    r->d[1] = set_word(r->d[1],                            /* 0x153EEA add.w d0,d1 */
                       (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0]));
    push_word(m, r, (uint16_t)r->d[1]);                    /* 0x153EEC */
    push_long(m, r, 0x153EF4u);                            /* 0x153EEE jsr $2f3a */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                         /* 0x153EF4 lea 2(a7),a7 */

epilogue:
    /* 0x153F0A tst.w #$14 -- 4-byte filler the offscreen branch lands on */
    r->d[0] = rd32(m, sp - 12u);                       /* 0x153F0E movem.l (SP)+ */
    r->d[1] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp;

    wr16(m, r->a[0] + 0x10u, 0u);                      /* 0x153F12 move.w #0,$10(a0) */
    wr16(m, a4 + 0x96u, 0u);                           /* 0x153F18 */
    if ((int16_t)rd16(m, a4 + 0xBAu) != 0)             /* 0x153F1E tst.w ; beq */
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) - 0x0500u); /* 0x153F26 */
    else
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 0x0500u); /* 0x153F30 */
    if ((int16_t)rd16(m, a4 + 0x56u) <= 0) {           /* 0x153F38 tst.w ; bgt */
        wr32(m, a4 + 0x64u, 0u);                       /* 0x153F40 */
        wr32(m, a4 + 0x1Cu, 0x00153A10u);              /* 0x153F48 */
        wr32(m, a4 + 0x20u, a4 + 0x34u);               /* 0x153F50/0x153F54 */
        wr16(m, a4 + 0x44u, 0u);                       /* 0x153F58 */
        push_long(m, r, 0x153F62u);                    /* 0x153F5C jsr $a6954 */
        s_A6954(m, r);
        r->a[7] += 4u;                                 /* the helper's rts */
        wr32(m, a4 + 0x04u, 0u);                       /* 0x153F62 */
    }
    r->a[2] = a5 + 0x3794u;                            /* 0x153F6A lea $3794(a5),a2 */
    /* 0x153F6E move.w $ba(a4),d0 ; 0x153F72 eori.w #$ffff,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0xBAu) ^ 0xFFFFu));
    wr16(m, r->a[2] + 1u, (uint16_t)r->d[0]);          /* 0x153F76 move.w d0,$1(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x153F7A */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x153F7E */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 2u)); /* 0x153F82 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0xCCu));  /* 0x153F84 */
    push_long(m, r, 0x153F8Eu);                        /* 0x153F88 jsr $a66ec */
    s_A66EC(m, r);
    r->a[7] += 4u;                                 /* the helper's rts */
    r->a[0] = rd32(m, a4 + 0x04u);                     /* 0x153F8E movea.l $4(a4),a0 */
    if (r->a[0] != 0u)                                 /* 0x153F92 tst.l ; beq */
        wr16(m, r->a[0] + 0x10u, 0u);                  /* 0x153F98 */
    push_long(m, r, 0x153FA4u);                        /* 0x153F9E jsr $14f316 */
    s_14F316(m, r);
    r->a[7] += 4u;                                 /* the helper's rts */
    return Ea_003AAC(m, r);                            /* 0x153FA4 jmp $3aac */
}
