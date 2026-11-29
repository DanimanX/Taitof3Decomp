/* ROM 0x14ED3C: drive the two palette fades. Each call hands 0x14ED7E a
 * counter word (A5+0x373E/+0x3748), a reload word (+0x3740/+0x374A) and a
 * phase word (+0x3742/+0x374C) plus the fade seed words 0x4400/0xE00 and
 * 0x4480/0xE40; 0x14ED7E reseeds the phase, picks the source/target block pair
 * from the 0x14EE00/0x14EE0C tables and queues the fade through 0x000E0E ->
 * 0x000D54 -> 0x000D9C, which writes the F3 0x18-byte memory descriptors at
 * 0x410000. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static void h_000E0E(const f3mem_t *m, f3regs_t *r);
static void h_000D54(const f3mem_t *m, f3regs_t *r);

/* 0x000D9C: expand one 0x18-byte F3 memory descriptor at 0x410000 + D6 + n*0x18
 * from the source longs (A0)+ and the target longs (A1)+, splitting each long
 * into its three bytes and storing the per-line step (difference >> D6.w). */
static void h_000D9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t a2 = 0x00410000u + r->d[6];           /* 0x000D9C/0x000DA2 */
    uint32_t d0, d1, d2, d3, d4, d5;

    r->d[6] = wset(r->d[6], (uint16_t)r->d[1]);    /* 0x000DA4 move.w d1,d6 */
    r->d[7] = wset(r->d[7], (uint16_t)r->d[2]);    /* 0x000DA6 move.w d2,d7 */
    r->d[7] = wset(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u)); /* 0x000DA8 */
    for (;;) {
        d0 = rd32(m, a0);                          /* 0x000DAA move.l (a0)+,d0 */
        a0 += 4u;
        d1 = d0;                                   /* 0x000DAC/0x000DAE */
        d2 = d0;
        d3 = rd32(m, a1);                          /* 0x000DB0 move.l (a1)+,d3 */
        a1 += 4u;
        d4 = d3;                                   /* 0x000DB2/0x000DB4 */
        d5 = d3;

        d0 &= 0x00FF0000u;                         /* 0x000DB6 andi.l #$ff0000 */
        wr32(m, a2, d0);                           /* 0x000DBC move.l d0,(a2) */
        d3 &= 0x00FF0000u;                         /* 0x000DBE */
        d3 -= d0;                                  /* 0x000DC4 sub.l d0,d3 */
        d3 = (uint32_t)((int32_t)d3 >> (r->d[6] & 63u)); /* 0x000DC6 asr.l d6,d3 */
        wr32(m, a2 + 0x0Cu, d3);                   /* 0x000DC8 */

        d1 &= 0x0000FF00u;                         /* 0x000DCC andi.l #$ff00 */
        d1 <<= 8;                                  /* 0x000DD2 lsl.l #$8 */
        wr32(m, a2 + 0x4u, d1);                    /* 0x000DD4 */
        d4 &= 0x0000FF00u;                         /* 0x000DD8 */
        d4 <<= 8;                                  /* 0x000DDE */
        d4 -= d1;                                  /* 0x000DE0 */
        d4 = (uint32_t)((int32_t)d4 >> (r->d[6] & 63u)); /* 0x000DE2 */
        wr32(m, a2 + 0x10u, d4);                   /* 0x000DE4 */

        d2 &= 0x000000FFu;                         /* 0x000DE8 andi.l #$ff */
        d2 = (d2 << 16) | (d2 >> 16);              /* 0x000DEE swap d2 */
        wr32(m, a2 + 0x8u, d2);                    /* 0x000DF0 */
        d5 &= 0x000000FFu;                         /* 0x000DF4 */
        d5 = (d5 << 16) | (d5 >> 16);              /* 0x000DFA swap d5 */
        d5 -= d2;                                  /* 0x000DFC */
        d5 = (uint32_t)((int32_t)d5 >> (r->d[6] & 63u)); /* 0x000DFE */
        wr32(m, a2 + 0x14u, d5);                   /* 0x000E00 */

        a2 += 0x18u;                               /* 0x000E04 lea $18(a2),a2 */
        {
            uint16_t c = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x000E08 dbra d7 */

            r->d[7] = wset(r->d[7], c);
            if (c == 0xFFFFu)
                break;
        }
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[6] = wset(r->d[6], (uint16_t)r->d[6]);
    r->d[7] = wset(r->d[7], (uint16_t)r->d[7]);
    r->a[7] += 4u;                                 /* 0x000E0C rts */
}

/* 0x000D54: take the first free 6-byte slot (of 32) at 0x416180, stamp it with
 * the A0/A1 fade pair and the D0 address, D1 line-bit and D2 line count, then
 * expand it through 0x000D9C. Returns the slot address in A0, or -1 when no
 * slot is free / the count is zero. D0-D7/A1-A3 are saved. Pops its own return
 * address. (The ROM brackets this with SR writes at 0x000D54/0x000D96; the
 * register-level port does not model the status register.) */
static void h_000D54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3;

    /* 0x000D58 movem.l d0-d7/a1-a3,-(a7): d0 @+0 .. d7 @+28, a1 @+32, a2 @+36, a3 @+40 */
    r->a[7] = sp - 44u;
    for (unsigned i = 0; i < 8u; ++i)
        wr32(m, r->a[7] + 4u * i, r->d[i]);
    wr32(m, r->a[7] + 32u, r->a[1]);
    wr32(m, r->a[7] + 36u, r->a[2]);
    wr32(m, r->a[7] + 40u, r->a[3]);

    a3 = 0x00416180u;                              /* 0x000D5C lea $416180.l,a3 */
    r->d[7] = 0x1Fu;                               /* 0x000D62 moveq #$1f,d7 */
    r->d[6] = 0u;                                  /* 0x000D64 moveq #$0,d6 */
    for (;;) {
        if (rd16(m, a3) != 0u)                     /* 0x000D66 tst.w (a3) / 0x000D68 bne */
            goto next_slot;

        wr16(m, a3, (uint16_t)r->d[2]);            /* 0x000D6A move.w d2,(a3) */
        if ((uint16_t)r->d[2] == 0u)               /* 0x000D6C beq.b $d8e */
            goto fail;
        r->d[5] = wset(r->d[5], 1u);               /* 0x000D6E moveq #$1,d5 */
        r->d[5] = wset(r->d[5], (uint16_t)(1u << (r->d[1] & 63u))); /* 0x000D70 lsl.w d1,d5 */
        wr16(m, a3 + 0x2u, (uint16_t)r->d[5]);     /* 0x000D72 move.w d5,$2(a3) */
        wr16(m, a3 + 0x4u, (uint16_t)r->d[0]);     /* 0x000D76 move.w d0,$4(a3) */
        push_long(m, r, 0x000D7Eu);                /* 0x000D7A jsr $d9c(pc) */
        h_000D9C(m, r);
        r->a[0] = a3;                              /* 0x000D7E movea.l a3,a0 */
        goto done;
next_slot:
        r->d[6] = wset(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0300u)); /* 0x000D82 */
        a3 += 6u;                                  /* 0x000D86 lea $6(a3),a3 */
        {
            uint16_t c = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x000D8A dbra d7 */

            r->d[7] = wset(r->d[7], c);
            if (c != 0xFFFFu)
                continue;
        }
fail:
        r->a[0] = 0u;                              /* 0x000D8E suba.l a0,a0 */
        r->a[0] = 0xFFFFFFFFu;                     /* 0x000D90 subq.l #$1,a0 */
done:
        /* 0x000D92 movem.l (a7)+ */
        for (unsigned i = 0; i < 8u; ++i)
            r->d[i] = rd32(m, r->a[7] + 4u * i);
        r->a[1] = rd32(m, r->a[7] + 32u);
        r->a[2] = rd32(m, r->a[7] + 36u);
        r->a[3] = rd32(m, r->a[7] + 40u);
        r->a[7] += 44u;
        r->a[7] += 4u;                             /* 0x000D9A rts */
        return;
    }
}

/* 0x000E0E: unwrap the five stack arguments (source A0, target A1, address,
 * line-bit, line count) into the registers 0x000D54 wants and return its slot
 * address in D0. Standard link/unlk frame, pops its own return address. */
static void h_000E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                             /* 0x000E0E link.w a6,#$0 */
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    /* 0x000E12 movem.l d1-d2/a0-a1,-(a7): d1 @+0, d2 @+4, a0 @+8, a1 @+12 */
    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    r->a[0] = rd32(m, r->a[6] + 0x08u);            /* 0x000E16 movea.l $8(a6),a0 */
    r->a[1] = rd32(m, r->a[6] + 0x0Cu);            /* 0x000E1A movea.l $c(a6),a1 */
    r->d[0] = rd32(m, r->a[6] + 0x10u);            /* 0x000E1E move.l $10(a6),d0 */
    r->d[1] = rd32(m, r->a[6] + 0x14u);            /* 0x000E22 move.l $14(a6),d1 */
    r->d[2] = rd32(m, r->a[6] + 0x18u);            /* 0x000E26 move.l $18(a6),d2 */
    push_long(m, r, 0x000E2Eu);                    /* 0x000E2A jsr $d54.w */
    h_000D54(m, r);
    r->d[0] = r->a[0];                             /* 0x000E2E move.l a0,d0 */

    r->d[1] = rd32(m, r->a[7] + 0u);               /* 0x000E30 movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] = r->a[6];                             /* 0x000E34 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x000E36 rts */
}

/* 0x14ED7E: one fade step. Nothing happens while the bit (D2 & 7) of the
 * byte at A5-0x6105 is clear; otherwise the reload word (A1) is counted down
 * and, on zero, the phase word (A2) advances mod 2 and the source/target block
 * pair from 0x14EE00 + phase*4 / 0x14EE04 + phase*4 (counter word (A0) zero) or
 * 0x14EE0C/0x14EE10 is queued through 0x000E0E with 5 or 2 and 16 lines.
 * Ends with its own rts. */
static void h_14ED7E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t before, after, d2;
    int n, v;

    /* 0x14ED7E btst.l d2,-$6105(a5) ; 0x14ED82 beq.w $14edfe */
    if ((rd8(m, a5 - 0x6105u) & (uint8_t)(1u << (r->d[2] & 7u))) == 0u)
        goto done;

    before = rd16(m, a1);                          /* 0x14ED86 subq.w #$1,(a1) */
    after = (uint16_t)(before - 1u);
    wr16(m, a1, after);
    n = (int)(after >> 15) & 1;
    v = (before == 0x8000u) ? 1 : 0;
    if (after != 0u && n == v)                     /* 0x14ED88 bgt.w $14edfe */
        goto done;

    wr16(m, a2, (uint16_t)(rd16(m, a2) + 1u));     /* 0x14ED8C addq.w #$1,(a2) */
    d2 = (uint16_t)(rd16(m, a2) & 1u);             /* 0x14ED8E/0x14ED90 andi.w #$1 */
    r->d[2] = wset(r->d[2], d2);

    if (rd16(m, a0) == 0u) {                       /* 0x14ED94 tst.w / 0x14ED96 bne */
        uint32_t d3, d4;

        wr16(m, a1, 0x0020u);                      /* 0x14ED9A move.w #$20,(a1) */
        d3 = rd32(m, 0x14EE00u + (uint32_t)d2 * 4u); /* 0x14ED9E */
        d4 = rd32(m, 0x14EE04u + (uint32_t)d2 * 4u); /* 0x14EDA6 */
        push_long(m, r, 0x00000010u);              /* 0x14EDAE */
        push_long(m, r, 0x00000005u);              /* 0x14EDB4 */
        push_long(m, r, r->d[0]);                  /* 0x14EDBA move.l d0,-(a7) */
        push_long(m, r, d4);                       /* 0x14EDBC */
        push_long(m, r, d3);                       /* 0x14EDBE */
        push_long(m, r, 0x14EDC6u);                /* 0x14EDC0 jsr $e0e.l */
        h_000E0E(m, r);
        r->a[7] += 0x14u;                          /* 0x14EDC6 lea $14(a7),a7 */
    } else {
        uint32_t d3, d4;

        wr16(m, a1, 0x0004u);                      /* 0x14EDCE move.w #$4,(a1) */
        d3 = rd32(m, 0x14EE0Cu + (uint32_t)d2 * 4u); /* 0x14EDD2 */
        d4 = rd32(m, 0x14EE10u + (uint32_t)d2 * 4u); /* 0x14EDDA */
        push_long(m, r, 0x00000010u);              /* 0x14EDE2 */
        push_long(m, r, 0x00000002u);              /* 0x14EDE8 */
        push_long(m, r, r->d[1]);                  /* 0x14EDEE move.l d1,-(a7) */
        push_long(m, r, d4);                       /* 0x14EDF0 */
        push_long(m, r, d3);                       /* 0x14EDF2 */
        push_long(m, r, 0x14EDFAu);                /* 0x14EDF4 jsr $e0e.l */
        h_000E0E(m, r);
        r->a[7] += 0x14u;                          /* 0x14EDFA lea $14(a7),a7 */
    }
done:
    r->a[7] += 4u;                                 /* 0x14EDFE rts */
}

int Ea_14ED3C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x14ED3C movem.l d0-d4/a0-a2,-(a7):
     * d0 @+0, d1 @+4, d2 @+8, d3 @+12, d4 @+16, a0 @+20, a1 @+24, a2 @+28 */
    r->a[7] = sp - 32u;
    for (unsigned i = 0; i < 5u; ++i)
        wr32(m, r->a[7] + 4u * i, r->d[i]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);

    /* 0x14ED40..0x14ED58: fade 1, counters at A5+0x373E/0x3740/0x3742 */
    r->a[0] = a5 + 0x373Eu;
    r->a[1] = a5 + 0x3740u;
    r->a[2] = a5 + 0x3742u;
    r->d[0] = wset(r->d[0], 0x4400u);
    r->d[1] = wset(r->d[1], 0x0E00u);
    r->d[2] = wset(r->d[2], 0x0000u);
    push_long(m, r, 0x14ED5Cu);                    /* 0x14ED58 bsr.w $14ed7e */
    h_14ED7E(m, r);

    /* 0x14ED5C..0x14ED74: fade 2, counters at A5+0x3748/0x374A/0x374C */
    r->a[0] = a5 + 0x3748u;
    r->a[1] = a5 + 0x374Au;
    r->a[2] = a5 + 0x374Cu;
    r->d[0] = wset(r->d[0], 0x4480u);
    r->d[1] = wset(r->d[1], 0x0E40u);
    r->d[2] = wset(r->d[2], 0x0001u);
    push_long(m, r, 0x14ED78u);                    /* 0x14ED74 bsr.w $14ed7e */
    h_14ED7E(m, r);

    /* 0x14ED78 movem.l (a7)+,d0-d4/a0-a2 */
    for (unsigned i = 0; i < 5u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                                 /* 0x14ED7C rts */
    return 0;
}
