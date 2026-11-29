/* ROM 0x0C3ADC: spawn one "hit" record. 0x0C3A08 takes a free 0x20-byte slot
 * from the 16-entry pool at A4+0x214 (its bitmap at A4+0x210); when one is
 * free, 0x0BFA46 turns A4+0x6A and the descriptor at A4+0x9C into an (x, y)
 * offset pair, which is biased by A4+0xA0/+0xA4 into the new record's +0x08/
 * +0x0C, with the A4+0x6A byte at +0x01, +0x1D set to 0xFF and the step
 * routine 0x0C3EE0 at +0x04. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x0C3A08: allocate a record from the 16 slots at A4+0x214 (the free byte at
 * the slot's +0 is non-negative), mark its A4+0x210 cursor and bump the
 * A4+0x14C / A4+0x108 / A4+0x10A counters, then stamp the slot. Returns 1 in
 * the carry/Z sense the caller tests with beq (0 when the A4+0x14C counter
 * reached 0x0F), and leaves the slot in A0. D0-D1/A1 are restored, so the
 * caller's beq reads the flags of the final moveq. Pops its own return
 * address. */
static int h_C3A08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t d0, d1;
    uint32_t a0;

    /* 0x0C3A08 movem.l d0-d1/a1,-(a7): d0 @+0, d1 @+4, a1 @+8 */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    /* 0x0C3A0C bra.b $c3a1a: the 0x0C3A0E entry's $10a test is skipped */
    if ((int16_t)rd16(m, a4 + 0x14Cu) >= 0x0F)     /* 0x0C3A1A cmpi.w #$f / 0x0C3A20 bge.b */
        goto full;

    d0 = rd16(m, a4 + 0x210u);                     /* 0x0C3A22 move.w $210(a4),d0 */
    a0 = a4 + 0x214u;                              /* 0x0C3A26 lea $214(a4),a0 */
    for (;;) {
        d0 = (uint16_t)(d0 + 1u);                  /* 0x0C3A2A addq.w #$1,d0 */
        d0 = (uint16_t)(d0 & 0x0Fu);               /* 0x0C3A2C andi.w #$f,d0 */
        d1 = (uint16_t)(d0 << 5);                  /* 0x0C3A30/0x0C3A32 lsl.w #$5,d1 */
        if ((int8_t)rd8(m, a0 + d1) >= 0)          /* 0x0C3A34 tst.b / 0x0C3A38 bmi.b */
            break;
    }
    wr16(m, a4 + 0x210u, d0);                      /* 0x0C3A3A move.w d0,$210(a4) */
    a0 += (uint32_t)(int32_t)(int16_t)d1;          /* 0x0C3A3E adda.w d1,a0 */
    wr16(m, a4 + 0x14Cu, (uint16_t)(rd16(m, a4 + 0x14Cu) + 1u)); /* 0x0C3A40 */
    wr16(m, a4 + 0x108u, (uint16_t)(rd16(m, a4 + 0x108u) + 1u)); /* 0x0C3A44 */
    wr16(m, a4 + 0x10Au, (uint16_t)(rd16(m, a4 + 0x10Au) + 1u)); /* 0x0C3A48 */

    d0 = rd16(m, a4 + 0x14Cu);                     /* 0x0C3A4C move.w $14c(a4),d0 */
    wr32(m, a4 + 0x150u + (uint32_t)((int32_t)(int16_t)d0 * 4), a0); /* 0x0C3A54 */
    d0 = rd16(m, a4 + 0x108u);                     /* 0x0C3A58 move.w $108(a4),d0 */
    wr32(m, a4 + 0x10Cu + (uint32_t)((int32_t)(int16_t)d0 * 4), a0); /* 0x0C3A60 */

    wr8(m, a0 + 0x1Eu, 0xFFu);                     /* 0x0C3A64 st.b $1e(a0) */
    wr8(m, a0, 0xFFu);                             /* 0x0C3A68 st.b (a0) */
    wr8(m, a0 + 0x1Fu, 0x00u);                     /* 0x0C3A6A sf.b $1f(a0) */
    wr16(m, a0 + 0x1Cu, 0u);                       /* 0x0C3A6E clr.w $1c(a0) */
    wr32(m, a0 + 0x08u, 0x00008000u);              /* 0x0C3A72/0x0C3A78 */
    wr32(m, a0 + 0x0Cu, 0x00008000u);              /* 0x0C3A7C */
    r->a[0] = a0;                                  /* the movem does not save A0 */
    /* 0x0C3A80 moveq #$ff,d0 (Z clear) then the movem restore */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                 /* 0x0C3A86 rts */
    return 1;

full:
    /* 0x0C3A88 moveq #$0,d0 (Z set) then the movem restore */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                 /* 0x0C3A8E rts */
    return 0;
}

/* 0x0BFA46: (x, y) of the cell descriptor A0 for the direction word at SP+8
 * and the flip word at SP+10. The descriptor's +0x0A word is picked by the
 * direction (bit 0 flipped when the object is mirrored), bfexts {16:8} gives
 * the y byte, ext.w the x byte; when the flip word is non-zero y is negated
 * and the descriptor's cell height (the word at the long stored at A0, +2)
 * is added as (h+1)*16-1. Both results are written back over the pushed long
 * at SP+4. D0-D2/A0 are restored. Pops its own return address. */
static void h_BFA46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, d0, d1, d2;

    /* 0x0BFA46 movem.l d0-d2/a0,-(a7): d0 @+0, d1 @+4, d2 @+8, a0 @+12 */
    r->a[7] = sp - 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    a0 = rd32(m, r->a[7] + 0x14u);                 /* 0x0BFA4A movea.l $14(a7),a0 */
    d0 = 0u;                                       /* 0x0BFA4E moveq #$0,d0 */
    d1 = 0u;                                       /* 0x0BFA50 moveq #$0,d1 */
    d2 = rd16(m, r->a[7] + 0x18u);                 /* 0x0BFA52 move.w $18(a7),d2 */
    if ((int16_t)d2 >= 0) {                        /* 0x0BFA56 bmi.b $bfa72 */
        if ((uint16_t)d2 <= 3u) {                  /* 0x0BFA58 cmpi.w #$3 / 0x0BFA5C bhi.b */
            if (rd16(m, r->a[7] + 0x1Au) != 0u)    /* 0x0BFA5E tst.w / 0x0BFA62 beq.b */
                d2 = (uint16_t)(d2 ^ 1u);          /* 0x0BFA64 eori.w #$1,d2 */
        }
        d1 = rd16(m, a0 + 0x0Au                       /* 0x0BFA68 move.w $a(a0,d2.w),d1 */
                  + (uint32_t)((int32_t)(int16_t)(uint16_t)d2 * 2));
        d0 = (uint32_t)(int32_t)(int8_t)((d1 >> 8) & 0xFFu); /* 0x0BFA6C bfexts d1{16:8},d0 */
        d1 = (uint32_t)(int32_t)(int16_t)(int8_t)(d1 & 0xFFu); /* 0x0BFA70 ext.w d1 */
    }
    if (rd16(m, r->a[7] + 0x1Au) != 0u) {          /* 0x0BFA72 tst.w / 0x0BFA76 beq.b */
        d0 = (uint16_t)(0u - (uint16_t)d0);        /* 0x0BFA78 neg.w d0 */
        d2 = rd16(m, rd32(m, a0) + 2u);            /* 0x0BFA7A move.w ([a0],$2),d2 */
        d2 = (uint16_t)(d2 + 1u);                  /* 0x0BFA80 addq.w #$1,d2 */
        d2 = (uint16_t)(d2 << 4);                  /* 0x0BFA82 lsl.w #$4,d2 */
        d2 = (uint16_t)(d2 - 1u);                  /* 0x0BFA84 subq.w #$1,d2 */
        d0 = (uint16_t)((uint16_t)d0 + d2);        /* 0x0BFA86 add.w d2,d0 */
    }
    wr16(m, r->a[7] + 0x14u, (uint16_t)d0);        /* 0x0BFA88 move.w d0,$14(a7) */
    wr16(m, r->a[7] + 0x16u, (uint16_t)d1);        /* 0x0BFA8C move.w d1,$16(a7) */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x0BFA90 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                 /* 0x0BFA94 rts */
}

int Ea_0C3ADC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t d2;
    uint32_t a0;

    push_long(m, r, 0x0C3AE0u);                    /* 0x0C3ADC bsr.w $c3a08 */
    if (!h_C3A08(m, r)) {                          /* 0x0C3AE0 beq.b $c3b1c */
        r->a[7] += 4u;                             /* 0x0C3B1C rts */
        return 0;
    }

    d2 = rd16(m, a4 + 0x6Au);                      /* 0x0C3AE2 move.w $6a(a4),d2 */
    r->d[2] = wset(r->d[2], d2);
    push_word(m, r, d2);                           /* 0x0C3AE6 move.w d2,-(a7) */
    push_word(m, r, 0x0005u);                      /* 0x0C3AE8 move.w #$5,-(a7) */
    push_long(m, r, rd32(m, a4 + 0x9Cu));          /* 0x0C3AEC move.l $9c(a4),-(a7) */
    push_long(m, r, 0x0C3AF6u);                    /* 0x0C3AF0 jsr $bfa46.l */
    h_BFA46(m, r);

    r->d[0] = wset(r->d[0], rd16(m, r->a[7]));     /* 0x0C3AF6 move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->d[1] = wset(r->d[1], rd16(m, r->a[7]));     /* 0x0C3AF8 move.w (a7)+,d1 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                 /* 0x0C3AFA addq.w #$4,a7 */

    r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] /* 0x0C3AFC add.w $a0(a4),d0 */
                     + rd16(m, a4 + 0xA0u)));
    r->d[1] = wset(r->d[1], (uint16_t)((uint16_t)r->d[1] /* 0x0C3B00 add.w $a4(a4),d1 */
                     + rd16(m, a4 + 0xA4u)));

    a0 = r->a[0];                                  /* the record 0x0C3A08 left */
    wr16(m, a0 + 0x08u, (uint16_t)r->d[0]);        /* 0x0C3B04 move.w d0,$8(a0) */
    wr16(m, a0 + 0x0Cu, (uint16_t)r->d[1]);        /* 0x0C3B08 move.w d1,$c(a0) */
    wr8(m, a0 + 0x01u, (uint8_t)d2);               /* 0x0C3B0C move.b d2,$1(a0) */
    wr8(m, a0 + 0x1Du, 0xFFu);                     /* 0x0C3B10 st.b $1d(a0) */
    wr32(m, a0 + 0x04u, 0x000C3EE0u);              /* 0x0C3B14 move.l #$c3ee0,$4(a0) */
    r->a[7] += 4u;                                 /* 0x0C3B1C rts */
    return 0;
}
