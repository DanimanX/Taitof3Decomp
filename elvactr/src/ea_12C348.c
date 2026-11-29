/* ROM 0x12C348: text-sprite dispatcher. Arg 0 (the string pointer at $8(A6))
 * gates it; arg at $18(A6) & 0x0F picks one of the nine non-null pairs in the
 * 0x12C38A table (three entry points 0x12C40A / 0x12C48C / 0x12C4BE times three
 * font tables 0x12C4EE / 0x12CAEE / 0x12D0EE). The entry is called through
 * A2 with A1 = the string and A0 = the font data. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static void h_12C40A(const f3mem_t *m, f3regs_t *r);

/* 0x12C40A: queue one 18-byte sprite record per character of the string at A1
 * (terminated by 0x00), using the 16-byte glyph entries of the font at A0:
 * +4 is the advance, +8 the y step, +0 the long cell word. D0 and the high word
 * of D0 hold the running 16.16 position. Ends with its own rts. */
static void h_12C40A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a6 = r->a[6];
    const uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint32_t d0 = 0u, d1 = 0u, d2 = 0u, d4 = 0u, d6 = 0u; /* .w writes keep the upper word */

    d0 = 0u;                                       /* 0x12C40A clr.l d0 */
    d1 = 0u;                                       /* 0x12C40C clr.l d1 */
    d0 = wset(d0, rd16(m, a6 + 0x0Cu));            /* 0x12C40E move.w $c(a6),d0 */
    d1 = wset(d1, rd16(m, a6 + 0x0Eu));            /* 0x12C412 move.w $e(a6),d1 */
    d2 = wset(d2, rd16(m, a6 + 0x12u));            /* 0x12C416 move.w $12(a6),d2 */
    d2 = wset(d2, (uint16_t)~d2);                  /* 0x12C41A not.w d2 */
    d2 = wset(d2, (uint16_t)(d2 & 0xFFu));         /* 0x12C41C andi.w #$ff,d2 */
    d2 = wset(d2, (uint16_t)(d2 + 1u));            /* 0x12C420 addq.w #$1,d2 */

    for (;;) {
        d4 = rd8(m, a1);                           /* 0x12C422 move.b (a1)+,d4 */
        a1 += 1u;
        if ((uint8_t)d4 == 0u)                     /* 0x12C424 beq.w $12c48a */
            break;
        d4 = wset(d4, (uint16_t)(int16_t)(int8_t)(uint8_t)d4); /* 0x12C428 ext.w d4 */
        d4 = wset(d4, (uint16_t)((uint16_t)d4 - 0x20u));      /* 0x12C42A subi.w #$20 */
        d4 = wset(d4, (uint16_t)((uint16_t)d4 << 4));         /* 0x12C42E lsl.w #$4 */
        a2 = a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4;   /* 0x12C430 lea (a0,d4.w),a2 */

        d4 = rd16(m, a2 + 0x4u);                   /* 0x12C434 move.w $4(a2),d4 */
        d4 = (uint32_t)((int32_t)(int16_t)d4 * (int32_t)(int16_t)(uint16_t)d2); /* 0x12C438 */
        d4 = (uint32_t)((int32_t)d4 >> 8);         /* 0x12C43A asr.l #$8,d4 */
        d4 = wset(d4, (uint16_t)((uint16_t)d4 + (uint16_t)d0)); /* 0x12C43C add.w d0,d4 */

        d6 = wset(d6, (uint16_t)(rd16(m, a6 + 0x16u) & 7u)); /* 0x12C43E/0x12C442 */
        a3 = a5 + 0x1CF0u + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 2); /* 0x12C446.. */
        if (rd16(m, a3) != 0u) {                   /* 0x12C44E tst.w / 0x12C450 beq.b */
            wr16(m, a3, (uint16_t)(rd16(m, a3) - 1u)); /* 0x12C452 subq.w #$1,(a3) */
            a3 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 4);
            d6 = a3;                               /* 0x12C45C move.l a3,d6 */
            a3 = rd32(m, a3);                      /* 0x12C45E movea.l (a3),a3 */
            a3 -= 2u; wr16(m, a3, 0u);             /* 0x12C460 clr.w -(a3) */
            a3 -= 2u; wr16(m, a3, 0u);             /* 0x12C462 */
            a3 -= 2u; wr16(m, a3, rd16(m, a6 + 0x10u)); /* 0x12C464 move.w $10(a6),-(a3) */
            a3 -= 2u; wr16(m, a3, (uint16_t)d1);   /* 0x12C468 move.w d1,-(a3) */
            a3 -= 2u; wr16(m, a3, (uint16_t)d4);   /* 0x12C46A move.w d4,-(a3) */
            a3 -= 2u; wr16(m, a3, rd16(m, a6 + 0x12u)); /* 0x12C46C */
            a3 -= 2u; wr16(m, a3, rd16(m, a6 + 0x14u)); /* 0x12C470 */
            a3 -= 4u; wr32(m, a3, rd32(m, a2));    /* 0x12C474 move.l (a2),-(a3) */
            wr32(m, d6, a3);                       /* 0x12C476 move.l a3,(d6.l) */
        }

        d4 = rd16(m, a2 + 0x8u);                   /* 0x12C47A move.w $8(a2),d4 */
        d4 = (uint32_t)((int32_t)(int16_t)d4 * (int32_t)(int16_t)(uint16_t)d2); /* 0x12C47E */
        d4 = d4 << 8;                              /* 0x12C480 asl.l #$8,d4 */
        d0 = (d0 << 16) | (d0 >> 16);              /* 0x12C482 swap d0 */
        d0 += d4;                                  /* 0x12C484 add.l d4,d0 */
        d0 = (d0 << 16) | (d0 >> 16);              /* 0x12C486 swap d0 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[4] = d4;
    r->d[6] = d6;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                 /* 0x12C48A rts */
}

/* 0x12C48C: measure the string width (glyph +8 words), scale it by the same
 * 0x12C41C factor, halve it and subtract it from the frame's x word at $c(A6),
 * then run 0x12C40A. */
static void h_12C48C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0], a6 = r->a[6];
    uint32_t a2 = r->a[1];
    uint32_t d0 = 0u, d1;

    d0 = wset(d0, 0u);                             /* 0x12C48E clr.w d0 */
    for (;;) {
        d1 = rd8(m, a2);                           /* 0x12C490 move.b (a2)+,d1 */
        a2 += 1u;
        if ((uint8_t)d1 == 0u)                     /* 0x12C492 beq.w $12c4a4 */
            break;
        d1 = wset(d1, (uint16_t)(int16_t)(int8_t)(uint8_t)d1); /* 0x12C496 ext.w d1 */
        d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x20u));      /* 0x12C498 */
        d1 = wset(d1, (uint16_t)((uint16_t)d1 << 4));         /* 0x12C49C */
        d0 = wset(d0, (uint16_t)((uint16_t)d0   /* 0x12C49E add.w $8(a0,d1.w),d0 */
                   + rd16(m, a0 + 0x8u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1)));
    }
    d1 = wset(d1, rd16(m, a6 + 0x12u));            /* 0x12C4A4 move.w $12(a6),d1 */
    d1 = wset(d1, (uint16_t)~d1);                  /* 0x12C4A8 not.w d1 */
    d1 = wset(d1, (uint16_t)(d1 & 0xFFu));         /* 0x12C4AA andi.w #$ff,d1 */
    d1 = wset(d1, (uint16_t)(d1 + 1u));            /* 0x12C4AE addq.w #$1,d1 */
    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)(uint16_t)d1); /* 0x12C4B0 */
    d0 = (uint32_t)((int32_t)d0 >> 8);             /* 0x12C4B2 asr.l #$8,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 1);             /* 0x12C4B4 asr.l #$1,d0 */
    wr16(m, a6 + 0x0Cu, (uint16_t)(rd16(m, a6 + 0x0Cu) - (uint16_t)d0)); /* 0x12C4B6 */
    h_12C40A(m, r);                                /* 0x12C4BA bra.w $12c40a */
}

/* 0x12C4BE: the same width scaling without the halving. */
static void h_12C4BE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0], a6 = r->a[6];
    uint32_t a2 = r->a[1];
    uint32_t d0 = 0u, d1;

    d0 = wset(d0, 0u);                             /* 0x12C4C0 clr.w d0 */
    for (;;) {
        d1 = rd8(m, a2);                           /* 0x12C4C2 move.b (a2)+,d1 */
        a2 += 1u;
        if ((uint8_t)d1 == 0u)                     /* 0x12C4C4 beq.w $12c4d6 */
            break;
        d1 = wset(d1, (uint16_t)(int16_t)(int8_t)(uint8_t)d1); /* 0x12C4C8 ext.w d1 */
        d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x20u));      /* 0x12C4CA */
        d1 = wset(d1, (uint16_t)((uint16_t)d1 << 4));         /* 0x12C4CE */
        d0 = wset(d0, (uint16_t)((uint16_t)d0   /* 0x12C4D0 add.w $8(a0,d1.w),d0 */
                   + rd16(m, a0 + 0x8u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1)));
    }
    d1 = wset(d1, rd16(m, a6 + 0x12u));            /* 0x12C4D6 move.w $12(a6),d1 */
    d1 = wset(d1, (uint16_t)~d1);                  /* 0x12C4DA not.w d1 */
    d1 = wset(d1, (uint16_t)(d1 & 0xFFu));         /* 0x12C4DC andi.w #$ff,d1 */
    d1 = wset(d1, (uint16_t)(d1 + 1u));            /* 0x12C4E0 addq.w #$1,d1 */
    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)(uint16_t)d1); /* 0x12C4E2 */
    d0 = (uint32_t)((int32_t)d0 >> 8);             /* 0x12C4E4 asr.l #$8,d0 */
    wr16(m, a6 + 0x0Cu, (uint16_t)(rd16(m, a6 + 0x0Cu) - (uint16_t)d0)); /* 0x12C4E6 */
    h_12C40A(m, r);                                /* 0x12C4EA bra.w $12c40a */
}

int Ea_12C348(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                             /* 0x12C348 link.w a6,#$0 */
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    /* 0x12C34C movem.l d0-d7/a0-a3,-(a7):
     * d0 @+0 .. d7 @+28, a0 @+32, a1 @+36, a2 @+40, a3 @+44 */
    r->a[7] -= 48u;
    for (unsigned i = 0; i < 8u; ++i)
        wr32(m, r->a[7] + 4u * i, r->d[i]);
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[3]);

    if (rd32(m, r->a[6] + 0x08u) != 0u) {          /* 0x12C350 tst.l / 0x12C354 beq.w */
        uint32_t idx;

        r->a[1] = rd32(m, r->a[6] + 0x08u);        /* 0x12C358 movea.l $8(a6),a1 */
        r->d[0] = wset(r->d[0], (uint16_t)(rd16(m, r->a[6] + 0x18u) & 0x0Fu)); /* 0x12C35C */
        idx = 0x12C38Au + (uint32_t)(r->d[0] & 0x0Fu) * 8u; /* 0x12C364 tst.l / 0x12C370 */
        if (rd32(m, idx) != 0u) {                  /* 0x12C36C beq.w $12c382 */
            r->a[2] = rd32(m, idx);                /* 0x12C370 movea.l ...,a2 */
            r->a[0] = rd32(m, idx + 4u);           /* 0x12C378 movea.l ...,a0 */
            push_long(m, r, 0x12C382u);            /* 0x12C380 jsr (a2) */
            switch (r->a[2]) {
            case 0x0012C40Au: h_12C40A(m, r); break;
            case 0x0012C48Cu: h_12C48C(m, r); break;
            case 0x0012C4BEu: h_12C4BE(m, r); break;
            default: return -1;                    /* handler not decompiled */
            }
        }
    }

    /* 0x12C382 movem.l (a7)+,d0-d7/a0-a3 */
    for (unsigned i = 0; i < 8u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[7] += 48u;
    r->a[7] = r->a[6];                             /* 0x12C386 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x12C388 rts */
    return 0;
}
