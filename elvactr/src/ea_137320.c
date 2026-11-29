/* ROM 0x137320: refresh the stage-select banner: rewind A4+0x20 to 0 and set
 * it to 0x6800, queue the two mission-title strings (0x137F66), then fill the
 * four sprite queues (0x13807A, 0x13836A, 0x138176, 0x1381DE), ask the sound
 * driver for tune 0x64 through 0x2F3A and release task bit 6 with TRAP #10
 * (mask 0x40). D0/D1 end up as the last 0x1381DE badge position/pointer. */
#include "ea_auto.h"

/* ---- 0x12C348 glyph-string renderer, as verified in ea_137010.c ---- */

static uint16_t glyph_adv(const f3mem_t *m, uint32_t par, uint8_t ch, uint32_t field)
{
    int16_t off = (int16_t)((int16_t)(int8_t)ch - 0x20);
    off = (int16_t)(off << 4);
    return rd16(m, par + field + (uint32_t)(int32_t)off);
}

/* 0x12C40A: emit one sprite-queue record per character of the NUL-terminated
 * string at A1, using the glyph table A0 and the crate at A6. */
static void Sub_12C40A(const f3mem_t *m, uint32_t a1, uint32_t a0,
                       uint16_t arg_c, uint16_t arg_e, uint16_t arg_10,
                       uint16_t arg_12, uint16_t arg_14, uint16_t arg_16)
{
    uint32_t a5 = 0x408000u;                      /* A5 = F3_A5 for this object */
    uint32_t d0 = arg_c, d1 = arg_e;
    uint16_t d2 = (uint16_t)(~(arg_12) & 0xFFu);
    uint32_t d4, d6, a2, a3;

    d2 = (uint16_t)(d2 + 1u);                     /* 0x12C420 addq.w #1,d2 */

    for (;;) {
        uint8_t ch = rd8(m, a1);                  /* 0x12C422 move.b (a1)+,d4 */
        a1 += 1u;
        if (ch == 0u)                             /* 0x12C424 beq $12C48A */
            return;

        d4 = (uint32_t)(int32_t)(int16_t)(int8_t)ch; /* 0x12C428 ext.w d4 */
        d4 = (uint16_t)(d4 - 0x20u);              /* 0x12C42A subi.w #$20 */
        d4 = (uint16_t)(d4 << 4);                 /* 0x12C42E lsl.w #4 */
        a2 = a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4; /* 0x12C430 */

        d4 = rd16(m, a2 + 0x4u);                  /* 0x12C434 move.w $4(a2),d4 */
        d4 = (uint32_t)((int32_t)(int16_t)(uint16_t)d4
                        * (int32_t)(int16_t)d2);  /* 0x12C438 muls.w d2,d4 */
        d4 = (uint32_t)((int32_t)d4 >> 8);        /* 0x12C43A asr.l #8 */
        d4 = (uint16_t)(d4 + (uint16_t)d0);       /* 0x12C43C add.w d0,d4 */

        d6 = (uint32_t)(arg_16 & 7u);             /* 0x12C43E/0x12C442 */
        a3 = a5 + 0x1CF0u + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 2);
        if (rd16(m, a3) != 0u) {                  /* 0x12C44E tst.w/beq */
            wr16(m, a3, (uint16_t)(rd16(m, a3) - 1u)); /* 0x12C452 subq.w */
            a3 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 4);
            d6 = a3;                              /* 0x12C45C move.l a3,d6 */
            a3 = rd32(m, a3);                     /* 0x12C45E movea.l (a3),a3 */
            a3 -= 2u; wr16(m, a3, 0u);            /* 0x12C460 clr.w -(a3) */
            a3 -= 2u; wr16(m, a3, 0u);            /* 0x12C462 */
            a3 -= 2u; wr16(m, a3, arg_10);        /* 0x12C464 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d1);  /* 0x12C468 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d4);  /* 0x12C46A */
            a3 -= 2u; wr16(m, a3, arg_12);        /* 0x12C46C */
            a3 -= 2u; wr16(m, a3, arg_14);        /* 0x12C470 */
            a3 -= 4u; wr32(m, a3, rd32(m, a2));   /* 0x12C474 move.l (a2),-(a3) */
            wr32(m, d6, a3);                      /* 0x12C476 move.l a3,(d6.l) */
        }

        d4 = rd16(m, a2 + 0x8u);                  /* 0x12C47A move.w $8(a2),d4 */
        d4 = (uint32_t)((int32_t)(int16_t)(uint16_t)d4
                        * (int32_t)(int16_t)d2);  /* 0x12C47E muls.w d2,d4 */
        d4 = d4 << 8;                             /* 0x12C480 asl.l #8 */

        /* 0x12C482..0x12C486: swap d0 ; add.l d4,d0 ; swap d0 -> the low word
         * advances and the high word takes the carry's low half. */
        {
            uint32_t t = (d0 << 16) | (d0 >> 16);
            t += d4;
            d0 = (t << 16) | (t >> 16);
        }
    }
}

/* 0x12C48C / 0x12C4BE: sum the string's +8 advance, scale it by the +0x12
 * blend word and subtract (half of) it from the +0x0C start column, then run
 * 0x12C40A. */
static void Sub_12C48C(const f3mem_t *m, uint32_t a1, uint32_t a0, int halve,
                       uint16_t arg_c, uint16_t arg_e, uint16_t arg_10,
                       uint16_t arg_12, uint16_t arg_14, uint16_t arg_16)
{
    uint32_t a2 = a1;
    uint16_t d0 = 0u;
    uint16_t d1;
    uint32_t t;

    for (;;) {
        uint8_t ch = rd8(m, a2);                  /* 0x12C490 move.b (a2)+,d1 */
        a2 += 1u;
        if (ch == 0u)                             /* 0x12C492 beq */
            break;
        d1 = (uint16_t)(int16_t)(int8_t)ch;       /* 0x12C496 ext.w */
        d1 = (uint16_t)(d1 - 0x20u);              /* 0x12C498 subi.w #$20 */
        d1 = (uint16_t)(d1 << 4);                 /* 0x12C49C lsl.w #4 */
        d0 = (uint16_t)(d0 + glyph_adv(m, a0, ch, 0x8u)); /* 0x12C49E add.w */
    }

    d1 = (uint16_t)(~(arg_12) & 0xFFu);           /* 0x12C4A4..0x12C4AE */
    d1 = (uint16_t)(d1 + 1u);
    t = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x12C4B0 */
    t = (uint32_t)((int32_t)t >> 8);              /* 0x12C4B2 asr.l #8 */
    if (halve)
        t = (uint32_t)((int32_t)t >> 1);          /* 0x12C4B4 asr.l #1 */
    arg_c = (uint16_t)(arg_c - (uint16_t)t);      /* 0x12C4B6 sub.w d0,$c(a6) */

    Sub_12C40A(m, a1, a0, arg_c, arg_e, arg_10, arg_12, arg_14, arg_16);
}

/* 0x12C348: glyph-string queue dispatcher. Mode & 0xF picks a {routine, table}
 * pair from the 8-byte records at 0x12C38A (indices 9-15 are null). All of
 * D0-D7/A0-A3 are saved and restored, so only memory changes. */
static void Sub_12C348(const f3mem_t *m, uint32_t src, uint16_t arg_c,
                       uint16_t arg_e, uint16_t arg_10, uint16_t arg_12,
                       uint16_t arg_14, uint16_t arg_16, uint16_t mode)
{
    static const uint32_t code[16] = {
        0x12C40Au, 0x12C48Cu, 0x12C4BEu, 0x12C40Au, 0x12C48Cu, 0x12C4BEu,
        0x12C40Au, 0x12C48Cu, 0x12C4BEu, 0u, 0u, 0u, 0u, 0u, 0u, 0u
    };
    unsigned idx = (unsigned)(mode & 0xFu);
    uint32_t par = 0x12C4EEu + 0x600u * (uint32_t)(idx / 3u);

    if (src == 0u)                                /* 0x12C350 tst.l/beq */
        return;
    if (code[idx] == 0u)                          /* 0x12C364 tst.l/beq */
        return;

    if (code[idx] == 0x12C40Au)
        Sub_12C40A(m, src, par, arg_c, arg_e, arg_10, arg_12, arg_14, arg_16);
    else
        Sub_12C48C(m, src, par, code[idx] == 0x12C48Cu, arg_c, arg_e,
                   arg_10, arg_12, arg_14, arg_16);
}

/* 0x137F66: queue the two banner strings through the 0x12C348 dispatcher.
 * Bails out when the sprite queue lock A5+0x34FE is set. */
static void Sub_137F66(const f3mem_t *m)
{
    if (rd16(m, 0x408000u + 0x34FEu) != 0u)       /* 0x137F66 tst.w/beq */
        return;
    Sub_12C348(m, 0x00138890u, 0x00A0u, 0x0040u, 0x001Cu, 0x0000u,
               0x0080u, 0x0000u, 0x0001u);        /* 0x137F70..0x137F92 */
    Sub_12C348(m, 0x0013889Au, 0x00A0u, 0x0060u, 0x001Cu, 0x0000u,
               0x0000u, 0x0000u, 0x0001u);        /* 0x137F9C..0x137FBE */
}



/* ROM 0x1381DE: queue the active players' badge records on the A5+0x1D08
 * list - the ROM pointer picked by the badge index (A5-0x7F4 / A5+0xE8 after
 * the table at 0x138292) and the frame at A4+0x36 / A4+0x40, at y = 0xFE48 -
 * A4+0xC and x = A4+0x32 / A4+0x3C. */
static void s_1381de(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    const uint8_t flags = rd8(m, a5 - 0x6105u);
    uint32_t a0, a1;
    uint16_t d0;

    if (rd16(m, a5 + 0x34FEu) != 0u)                 /* 0x1381DE tst.w ; beq */
        return;

    if ((flags & 0x01u) != 0u &&                     /* 0x1381E8 btst.b #$0 */
        (int16_t)rd16(m, a5 - 0x0842u) < 0) {        /* 0x1381F2 tst.w ; bge */
        d0 = rd16(m, a5 - 0x07F4u);                  /* 0x1381FA */
        a0 = rd32(m, 0x00138292u + (uint32_t)(int32_t)(int16_t)d0 * 4u);
        d0 = rd16(m, a4 + 0x0036u);                  /* 0x138206 */
        a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u);
        d0 = (uint16_t)(0xFE48u - rd16(m, a4 + 0x000Cu)); /* 0x13820E/0x138212 */
        r->d[0] = set_word(r->d[0], d0);
        r->a[0] = a0;
        if (rd16(m, a5 + 0x1CF4u) != 0u) {           /* 0x138216 tst.w ; beq */
            a1 = rd32(m, a5 + 0x1D08u);              /* 0x13821C */
            a1 -= 2u; wr16(m, a1, 0u);               /* 0x138220 clr.w -(a1) */
            a1 -= 2u; wr16(m, a1, 0u);               /* 0x138222 */
            a1 -= 2u; wr16(m, a1, 0x0040u);          /* 0x138224 */
            a1 -= 2u; wr16(m, a1, d0);               /* 0x138228 */
            a1 -= 2u; wr16(m, a1, rd16(m, a4 + 0x0032u)); /* 0x13822A */
            a1 -= 2u; wr16(m, a1, 0u);               /* 0x13822E */
            a1 -= 2u; wr16(m, a1, 0u);               /* 0x138230 */
            a1 -= 4u; wr32(m, a1, a0);               /* 0x138232 move.l a0,-(a1) */
            wr16(m, a5 + 0x1CF4u,                    /* 0x138234 subq.w #1 */
                 (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
            wr32(m, a5 + 0x1D08u, a1);               /* 0x138238 */
            r->a[1] = a1;
        }
    }

    if ((flags & 0x02u) == 0u ||                     /* 0x13823C btst.b #$1 */
        (int16_t)rd16(m, a5 + 0x009Au) >= 0)         /* 0x138246 tst.w ; bge */
        return;

    d0 = rd16(m, a5 + 0x00E8u);                      /* 0x13824E */
    a0 = rd32(m, 0x00138292u + (uint32_t)(int32_t)(int16_t)d0 * 4u);
    d0 = rd16(m, a4 + 0x0040u);                      /* 0x13825A */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u);
    d0 = (uint16_t)(0xFE48u - rd16(m, a4 + 0x000Cu)); /* 0x138262/0x138266 */
    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = a0;
    if (rd16(m, a5 + 0x1CF4u) == 0u)                 /* 0x13826A tst.w ; beq */
        return;

    a1 = rd32(m, a5 + 0x1D08u);                      /* 0x138270 */
    a1 -= 2u; wr16(m, a1, 0u);                       /* 0x138274 */
    a1 -= 2u; wr16(m, a1, 0u);                       /* 0x138276 */
    a1 -= 2u; wr16(m, a1, 0x0042u);                  /* 0x138278 */
    a1 -= 2u; wr16(m, a1, d0);                       /* 0x13827C */
    a1 -= 2u; wr16(m, a1, rd16(m, a4 + 0x003Cu));    /* 0x13827E */
    a1 -= 2u; wr16(m, a1, 0u);                       /* 0x138282 */
    a1 -= 2u; wr16(m, a1, 0u);                       /* 0x138284 */
    a1 -= 4u; wr32(m, a1, a0);                       /* 0x138286 */
    wr16(m, a5 + 0x1CF4u,                            /* 0x138288 subq.w #1 */
         (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
    wr32(m, a5 + 0x1D08u, a1);                       /* 0x13828C */
    r->a[1] = a1;
}

/* ROM 0x001700, TRAP #10: drop the caller's own bit from the mask, then walk
 * the 16 task slots at A5-0x7D00 clearing that same bit from every slot whose
 * entry is waiting on us (bit 30 set). A slot that empties is either reset to
 * the free marker (id << 16) or, when bit 29 was set, has its +0x40 long
 * cleared first. Registers survive the trap (0x1704 movem / 0x1750 rte). */
static void trap10_release(const f3mem_t *m, f3regs_t *r, uint32_t mask)
{
    const uint32_t a5 = r->a[5];
    const uint32_t id = rd16(m, a5 - 0x7D0Eu);
    const uint32_t bit = 1u << (id & 31u);           /* bclr/bclr.b on a Dn: bit n mod 32 */
    uint32_t d0, d1, a4;

    if (id > 15u)                                    /* 0x00170C cmpi/bhi */
        return;
    d0 = mask & ~bit;                                /* 0x001718 bclr.b d2,d0 */
    a4 = a5 - 0x7D00u;                               /* 0x00171A */
    for (;;) {
        const uint32_t c = d0 & 1u;                   /* lsr.l #$1,d0: C = old bit 0 */
        d0 >>= 1;                                    /* 0x00171E */
        if (c == 0u) {                               /* 0x001720 bcs */
            if (d0 == 0u)                            /* 0x001722 beq */
                return;
        } else {
            d1 = rd32(m, a4);                        /* 0x001726 move.l (a4),d1 */
            if ((d1 & 0x40000000u) != 0u) {          /* 0x001728 btst.b #$1e */
                /* 0x00172E bclr.b d2,d1: Z says whether the bit was already
                 * clear, and 0x001730 beq skips the slot in that case. */
                if ((d1 & bit) != 0u) {
                    d1 &= ~bit;
                    if ((uint16_t)d1 != 0u) {        /* 0x001732 tst.w ; bne */
                        wr32(m, a4, d1);             /* 0x001746 */
                    } else {
                        if ((d1 & 0x20000000u) != 0u) /* 0x001736 btst.b #$1d */
                            wr32(m, a4 + 0x0040u, 0u); /* 0x00173C */
                        wr32(m, a4, (uint32_t)id << 16); /* 0x001740..0x001746 */
                    }
                }
            }
        }
        a4 += 4u;                                    /* 0x001748 addq.l #$4,a4 */
    }
}

int Ea_137320(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t entry_sp = r->a[7];

    wr32(m, a4 + 0x0020u, 0u);                       /* 0x137320 move.l #$0 */
    wr32(m, a4 + 0x0020u, 0x00006800u);              /* 0x137328 move.l #$6800 */

    push_long(m, r, 0x137334u);                      /* 0x137330 bsr.w $137f66 */
    Sub_137F66(m);
    r->a[7] = entry_sp;

    push_long(m, r, 0x137338u);                      /* 0x137334 bsr.w $13807a */
    (void)Ea_13807A(m, r);
    r->a[7] = entry_sp;

    push_long(m, r, 0x13733Cu);                      /* 0x137338 bsr.w $13836a */
    (void)Ea_13836A(m, r);
    r->a[7] = entry_sp;

    push_long(m, r, 0x137340u);                      /* 0x13733C bsr.w $138176 */
    (void)Ea_138176(m, r);
    r->a[7] = entry_sp;

    push_long(m, r, 0x137344u);                      /* 0x137340 bsr.w $1381de */
    s_1381de(m, r);
    r->a[7] = entry_sp;

    wr16(m, entry_sp - 2u, 0x0064u);                 /* 0x137344 move.w #$64,-(a7) */
    r->a[7] = entry_sp - 2u;
    push_long(m, r, 0x13734Eu);                      /* 0x137348 jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] = entry_sp;                              /* 0x13734E addq.l #$2,a7 */

    wr32(m, entry_sp - 4u, 0x00000040u);             /* 0x137350 move.l #$40,-(a7) */
    r->a[7] = entry_sp - 4u;
    trap10_release(m, r, 0x00000040u);               /* 0x137356 trap #$a */
    r->a[7] = entry_sp + 4u;                         /* 0x137358 addq.l #$4 ; 0x13735A rts */
    return 0;
}
