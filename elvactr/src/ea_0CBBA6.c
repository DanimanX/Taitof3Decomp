/* ROM 0x0CBBA6: one frame of the intro/title sequence. When the enable byte
 * A5+0x1C4A is set it stamps the "hold" byte A5-0x60FA to 0xFF and the counter
 * A5-0x60F8 to 0x1C20, ticks the 0x3B-step countdown A5+0x1C5C / A5+0x1C5A
 * every fourth step of A5-0x6108, then runs the segment helpers 0x0CBF66
 * (start the sequence), 0x0CBFA0, 0x0CC17C, 0x0CC1BA, 0x0CC3B4, 0x0CC4E4,
 * 0x0CC684, 0x0CC740 and 0x0CBBF8 (arm the next state pointer A5+0x1C42).
 * With A5+0x1C4A clear it is a bare rts.
 *
 *   0CBBA6  tst.b $1c4a(a5) ; beq -> rts
 *   0CBBAC  st.b -$60fa(a5) ; move.l #$1c20,-$60f8(a5)
 *   0CBBB8  d0 = l[$1c5c - 0x6108] ; andi.w #3,d0 ; beq -> helpers
 *   0CBBC2  --w[$1c5c] ; bpl -> helpers ; --w[$1c5a] ; w[$1c5c] = $3b
 *   0CBBD2  bsr $cbf66 ; bsr $cbfa0 ; bsr $cc17c ; bsr $cc1ba ; bsr $cc3b4
 *   0CBBE6  bsr $cc4e4 ; bsr $cc684 ; bsr $cc740 ; bsr $cbbf8 ; rts
 *
 * 0x0CC1BA and its blit helper 0x0C66BC are translated here rather than taken
 * from ea_auto.h: the accepted Ea_0CC1BA maps an out-of-range row to
 * table[0xFF], but the ROM loads `moveq #$ff,d4` (a sign-extended -1) and
 * indexes `(a4,d4.w*4)`, i.e. table[-1] at 0x0CC2AC (the blank descriptor
 * 0x000975CA).  This routine reaches that path on every frame (row word 0 ->
 * probe -0x1E), so the in-file version is the observable one. */
#include "ea_auto.h"

/* ROM 0x0C66BC: blit one descriptor's tile block into gfx RAM at A1.  Pushed
 * arguments: desc at 0x28(A7), dst at 0x2C(A7), column word at 0x30(A7), row
 * word at 0x32(A7), xor mask word at 0x34(A7).  The descriptor is
 * {word rows}{word cols}{row-major longs}; the destination cell is
 * (row << 8 | column << 2) and every long is XORed with 0x3FF0000-masked arg.
 * D0-D6/A0-A1 are saved and restored by the ROM. */
static void s_66bc(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t d0s = r->d[0], d1s = r->d[1], d2s = r->d[2], d3s = r->d[3];
    uint32_t d4s = r->d[4], d5s = r->d[5], d6s = r->d[6];
    uint32_t a0s = r->a[0], a1s = r->a[1];
    uint32_t a0, a1, d0, d1, d2, d3, d4, d5, d6;

    /* 0x0C66BC movem.l d0-d6/a0-a1,-(a7) */
    r->a[7] = sp - 36u;
    wr32(m, r->a[7] + 0u, d0s);
    wr32(m, r->a[7] + 4u, d1s);
    wr32(m, r->a[7] + 8u, d2s);
    wr32(m, r->a[7] + 12u, d3s);
    wr32(m, r->a[7] + 16u, d4s);
    wr32(m, r->a[7] + 20u, d5s);
    wr32(m, r->a[7] + 24u, d6s);
    wr32(m, r->a[7] + 28u, a0s);
    wr32(m, r->a[7] + 32u, a1s);

    a0 = rd32(m, r->a[7] + 0x28u);                   /* 0x0C66C0 desc */
    a1 = rd32(m, r->a[7] + 0x2Cu);                   /* 0x0C66C4 dst */
    d1 = (d1s & 0xFFFF0000u) | rd16(m, r->a[7] + 0x32u); /* 0x0C66C8 row */
    d6 = rd32(m, r->a[7] + 0x34u) & 0x03FF0000u;     /* 0x0C66CC/0x0C66D0 */
    d3 = (d3s & 0xFFFF0000u) | rd16(m, a0);          /* 0x0C66D6 move.w (a0)+,d3 */
    a0 += 2u;
    d2 = ((uint32_t)rd16(m, a0) << 16) | (uint32_t)rd16(m, a0); /* 0x0C66D8/DA */
    a0 += 2u;
    d2 -= 0x00010001u;                               /* 0x0C66DC subi.l */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u);    /* 0x0C66E2 subq.w #1,d3 */

    for (;;) {                                       /* 0x0C66E4 outer row loop */
        d0 = (d0s & 0xFFFF0000u) | rd16(m, r->a[7] + 0x30u); /* 0x0C66E4 */
        d4 = 0u;                                     /* 0x0C66E8 moveq #0,d4 */
        d4 |= (d1 & 0x1Fu) << 8;                     /* 0x0C66EA bfins {19:5} */
        for (;;) {                                   /* 0x0C66EE column loop */
            d4 = (d4 & ~0x00FCu) | ((d0 & 0x3Fu) << 2); /* 0x0C66EE bfins {24:6} */
            d5 = rd32(m, a0);                        /* 0x0C66F2 move.l (a0)+,d5 */
            a0 += 4u;
            d5 ^= d6;                                /* 0x0C66F4 eor.l */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4, d5); /* 0x0C66F6 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 1u); /* 0x0C66FA addq.w #1,d0 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - 1u); /* 0x0C66FC dbra d2 */
            if ((uint16_t)d2 == 0xFFFFu)
                break;
        }
        d0 = d2;                                     /* 0x0C6700 move.l d2,d0 */
        d0 = (d0 << 16) | (d0 >> 16);                /* 0x0C6702 swap d0 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;      /* 0x0C6704 move.w d0,d2 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + 1u); /* 0x0C6706 addq.w #1,d1 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u); /* 0x0C6708 dbra d3 */
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }

    r->d[0] = d0s;                                   /* 0x0C670C movem.l (a7)+ */
    r->d[1] = d1s;
    r->d[2] = d2s;
    r->d[3] = d3s;
    r->d[4] = d4s;
    r->d[5] = d5s;
    r->d[6] = d6s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[7] = sp + 4u;                               /* 0x0C6710 rts */
}

/* ROM 0x0CC2B0 descriptor of a row word: cmp2.w {0,0x40} at A4-8; a row
 * outside the range loads `moveq #$ff,d4` and indexes (a4,d4.w*4) = A4-4, the
 * blank record 0x000975CA. */
static uint32_t s_row_desc(const f3mem_t *m, uint32_t a4, uint16_t row)
{
    int32_t idx = (int16_t)row;
    int16_t lo = (int16_t)rd16(m, a4 - 8u);
    int16_t hi = (int16_t)rd16(m, a4 - 6u);

    if ((int16_t)row < lo || (int16_t)row > hi)      /* 0x0CC232 cmp2 / bcc */
        idx = -1;                                    /* 0x0CC23A moveq #$ff,d4 */
    return rd32(m, a4 + (uint32_t)(idx * 4));        /* 0x0CC23C */
}

/* ROM 0x0CC240/0x0CC284: push (desc, 0x612000, 0x22, row, 0x5A) and blit. */
static void s_blit_row(const f3mem_t *m, f3regs_t *r, uint32_t desc, uint16_t row,
                       uint32_t ret)
{
    push_word(m, r, 0x005Au);
    push_word(m, r, row);
    push_word(m, r, 0x0022u);
    push_long(m, r, 0x00612000u);
    push_long(m, r, desc);
    push_long(m, r, ret);
    s_66bc(m, r);
    r->a[7] += 0x0Eu;                                /* 0x0CC256 lea $e(a7),a7 */
}

/* ROM 0x0CC1BA: per-frame scroll/row blit.  A5+0x1C4B clear -> bare rts.
 * Every fourth step of A5-0x6108 it advances the slide long A5+0x1C56 by
 * 0x100 (accelerated by >>7 once A5+0x1C52 passes 0x20) and adds it to
 * A5+0x1C52; A5+0xA3E = w[1C52] + (-1 if the byte at A5-0x785E is negative).
 * Then A5-0x7F0A = w[1BC4] + w[A3C], A5-0x7F06 = w[1BC6] + w[A3E] and the
 * eight rows below the camera (w[7F06]>>4 - 1 down) and the eight above
 * (w[7F06]>>4 + 0xE up) are blitted through 0x0C66BC. */
static void s_cc1ba(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = 0x000CC2B0u;                       /* 0x0CC21C lea.l $cc2b0(pc) */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];

    if (rd8(m, a5 + 0x1C4Bu) == 0u) {                /* 0x0CC1BA tst.b ; beq.w */
        r->a[7] += 4u;
        return;
    }
    wr16(m, a5 + 0x0A24u, 0u);                       /* 0x0CC1C2 clr.w */

    d0 = (d0 & 0xFFFF0000u) | (rd32(m, a5 - 0x6108u) & 0x0003u); /* 0x0CC1C6..CC */
    if ((uint16_t)d0 != 0u) {
        wr32(m, a5 + 0x1C56u, rd32(m, a5 + 0x1C56u) + 0x00000100u); /* 0x0CC1D0 */
        if ((int16_t)rd16(m, a5 + 0x1C52u) > 0x0020) {  /* 0x0CC1D8/DE ble */
            d0 = rd32(m, a5 + 0x1C56u) >> 7;         /* 0x0CC1E0/0x0CC1E4 lsr.l */
            wr32(m, a5 + 0x1C56u, rd32(m, a5 + 0x1C56u) + d0); /* 0x0CC1E6 */
        }
        d0 = rd32(m, a5 + 0x1C56u);                  /* 0x0CC1EA */
        wr32(m, a5 + 0x1C52u, rd32(m, a5 + 0x1C52u) + d0); /* 0x0CC1EE */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 - 0x785Eu); /* 0x0CC1F2 move.w */
        /* 0x0CC1F6 tst.b d0 ; 0x0CC1F8 smi.b d0 ; 0x0CC1FA ext.w d0 */
        if ((int8_t)(d0 & 0xFFu) < 0)
            d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
        else
            d0 = (d0 & 0xFFFF0000u);
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x1C52u)); /* 0x0CC1FC */
        wr16(m, a5 + 0x0A3Eu, (uint16_t)d0);         /* 0x0CC200 */
    }

    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a5 + 0x1BC4u) + rd16(m, a5 + 0x0A3Cu)); /* 0x0CC204-08 */
    wr16(m, a5 - 0x7F0Au, (uint16_t)d0);             /* 0x0CC20C */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a5 + 0x1BC6u) + rd16(m, a5 + 0x0A3Eu)); /* 0x0CC210-14 */
    wr16(m, a5 - 0x7F06u, (uint16_t)d0);             /* 0x0CC218 */
    r->a[4] = a4;                                    /* 0x0CC21C */

    d7 = (d7 & 0xFFFF0000u) | rd16(m, a5 - 0x7F06u); /* 0x0CC220 */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d7 >> 4); /* 0x0CC224 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)d7;          /* 0x0CC226 */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u);   /* 0x0CC228 subq.w #1 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 - 0x001Eu); /* 0x0CC22A subi.w */
    d5 = 7u;                                         /* 0x0CC22E moveq #7,d5 */
    for (;;) {
        d4 = s_row_desc(m, a4, (uint16_t)d6);        /* 0x0CC230..0x0CC23C */
        s_blit_row(m, r, d4, (uint16_t)d7, 0x0CC256u);
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 - 1u); /* 0x0CC25A */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u); /* 0x0CC25C */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 - 1u); /* 0x0CC25E dbra */
        if ((uint16_t)d5 == 0xFFFFu)
            break;
    }

    d7 = (d7 & 0xFFFF0000u) | rd16(m, a5 - 0x7F06u); /* 0x0CC262 */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d7 >> 4); /* 0x0CC266 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)d7;          /* 0x0CC268 */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 + 0x000Eu); /* 0x0CC26A addi.w */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 - 0x000Fu); /* 0x0CC26E subi.w */
    d5 = 7u;                                         /* 0x0CC272 moveq #7,d5 */
    for (;;) {
        d4 = s_row_desc(m, a4, (uint16_t)d6);        /* 0x0CC274..0x0CC280 */
        s_blit_row(m, r, d4, (uint16_t)d7, 0x0CC29Au);
        d6 = (d6 & 0xFFFF0000u) | (uint16_t)(d6 + 1u); /* 0x0CC29E */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 + 1u); /* 0x0CC2A0 */
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)(d5 - 1u); /* 0x0CC2A2 dbra */
        if ((uint16_t)d5 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;                                    /* 0x0CC2A6 rts */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[7] += 4u;
}

/* ROM 0x0C76EA: claim one 4-byte slot of the A5+0x1B1C ring (16 probes from
 * the cursor A5+0x1CAC in steps of 4 inside a 0x40-byte table).  On a hit the
 * cursor is stored, the slot pointer goes to A5+0x1ADC[counter] (counter
 * A5+0x1CAE pre-incremented) and A0 = the slot; on failure D0 = 0 and
 * A0 = A5+0x1B1C.  D0/D1/A1 survive.  Returns 1 when the caller's `beq`
 * after the bsr is taken (Z set). */
static int s_c76ea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x1B1Cu;                        /* 0x0C76F0 lea.l $1b1c(a5),a0 */
    uint16_t d0 = 0x000Fu;                             /* 0x0C76EE moveq #$f,d0 */
    uint16_t d1 = rd16(m, a5 + 0x1CACu);               /* 0x0C76F4 */
    uint16_t cnt;

    for (;;) {
        d1 = (uint16_t)((uint16_t)(d1 + 4u) & 0x003Cu); /* 0x0C76F8/0x0C76FA */
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1) == 0u) /* 0x0C76FE */
            break;
        d0 = (uint16_t)(d0 - 1u);                      /* 0x0C7704 dbra d0 */
        if (d0 == 0xFFFFu) {
            r->a[0] = a0;                              /* A0 is not saved */
            r->d[0] = 0u;                              /* 0x0C770C moveq #$0,d0 */
            r->a[7] += 4u;                             /* 0x0C770E rts */
            return 1;                                  /* Z set */
        }
    }

    wr16(m, a5 + 0x1CACu, d1);                         /* 0x0C7710 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;              /* 0x0C7714 lea.l (a0,d1.w),a0 */
    cnt = (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u);      /* 0x0C7718 addq.w #1 */
    wr16(m, a5 + 0x1CAEu, cnt);
    wr32(m, a5 + 0x1ADCu + (uint32_t)(int32_t)(int16_t)cnt * 4u, a0); /* 0x0C7724 */
    r->a[0] = a0;
    /* 0x0C7728 movem.l (a7)+,{d0 d1 a1}: D0/D1/A1 keep their entry values and
     * MOVEM leaves the CCR alone, so the caller sees the flags of 0x0C7724
     * move.l a0,(a1,d0.w*4): Z is set only when the slot address itself is 0. */
    r->a[7] += 4u;                                     /* 0x0C772C rts */
    return a0 == 0u;                                   /* Z from 0x0C7724 */
}

/* ROM 0x0CBF66: start the sequence once the trigger word A5+0x1C34 is set, or
 * when the countdown A5+0x1C5A has run out and a ring slot is free. */
static void s_cbf66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C4Bu) != 0u) {                  /* 0x0CBF66 bne 0xCBF9E */
        r->a[7] += 4u;
        return;
    }
    if (rd16(m, a5 + 0x1C34u) != 0u) {                 /* 0x0CBF6C beq 0xCBF80 */
        wr8(m, a5 + 0x1C4Bu, 0xFFu);                   /* 0x0CBF72 st.b */
        wr8(m, a5 + 0x1C32u, 0xFFu);                   /* 0x0CBF76 st.b */
        wr8(m, a5 + 0x1C30u, 0xFFu);                   /* 0x0CBF7A st.b */
        r->a[7] += 4u;
        return;
    }
    if ((int16_t)rd16(m, a5 + 0x1C5Au) >= 0) {         /* 0x0CBF84 bpl 0xCBF9E */
        r->a[7] += 4u;
        return;
    }
    wr8(m, a5 + 0x1C4Bu, 0xFFu);                       /* 0x0CBF86 st.b */
    wr8(m, a5 + 0x1C30u, 0xFFu);                       /* 0x0CBF8A st.b */
    push_long(m, r, 0x0CBF92u);                        /* 0x0CBF8E bsr.w $c76ea */
    if (!s_c76ea(m, r)) {                              /* 0x0CBF92 beq 0xCBF9E */
        wr16(m, r->a[0] + 2u, 0x00ADu);                /* 0x0CBF94 move.w #$ad,2(a0) */
        wr16(m, r->a[0], 0x0078u);                     /* 0x0CBF9A move.w #$78,(a0) */
    }
    r->a[7] += 4u;                                     /* 0x0CBF9E rts */
}

/* ROM 0x0CBBF8: arm the follow-up state pointer once the sequence is over. */
static void s_cbbf8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C4Bu) == 0u) {                  /* 0x0CBBF8 beq 0xCBC2E */
        r->a[7] += 4u;
        return;
    }
    if (rd32(m, a5 + 0x1C42u) != 0u) {                 /* 0x0CBBFE bne 0xCBC2E */
        r->a[7] += 4u;
        return;
    }
    r->d[0] = rd32(m, a5 - 0x6108u);                   /* 0x0CBC04 move.l -$6108(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00000003u); /* 0x0CBC08 andi.w #3 */
    if ((r->d[0] & 0xFFFFu) == 0u) {                   /* 0x0CBC0C beq 0xCBC2E */
        r->a[7] += 4u;
        return;
    }
    if (rd8(m, a5 + 0x1C32u) == 0u) {                  /* 0x0CBC0E bne 0xCBC1E */
        wr32(m, a5 + 0x1C42u, 0x000CBC30u);            /* 0x0CBC14 */
    } else if ((int16_t)rd16(m, a5 + 0x1C4Cu) > 0x0101) { /* 0x0CBC1E ble */
        wr32(m, a5 + 0x1C42u, 0x000CBD6Cu);            /* 0x0CBC26 */
    }
    r->a[7] += 4u;                                     /* 0x0CBC2E rts */
}

int Ea_0CBBA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C4Au) == 0u) {                  /* 0x0CBBA6 tst.b ; beq */
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a5 - 0x60FAu, 0xFFu);                       /* 0x0CBBAC st.b -$60fa(a5) */
    wr32(m, a5 - 0x60F8u, 0x00001C20u);                /* 0x0CBBB0 */

    r->d[0] = rd32(m, a5 - 0x6108u);                   /* 0x0CBBB8 move.l -$6108 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00000003u); /* 0x0CBBBC andi.w */
    if ((r->d[0] & 0xFFFFu) != 0u) {                   /* 0x0CBBC0 beq 0xCBBd2 */
        uint16_t v = (uint16_t)(rd16(m, a5 + 0x1C5Cu) - 1u);
        wr16(m, a5 + 0x1C5Cu, v);                      /* 0x0CBBC2 subq.w #1 */
        if ((int16_t)v < 0) {                          /* 0x0CBBC6 bpl 0xCBBd2 */
            wr16(m, a5 + 0x1C5Au, (uint16_t)(rd16(m, a5 + 0x1C5Au) - 1u)); /* 0x0CBBC8 */
            wr16(m, a5 + 0x1C5Cu, 0x003Bu);            /* 0x0CBBCC */
        }
    }

    push_long(m, r, 0x0CBBD6u);                        /* 0x0CBBD2 bsr.w $cbf66 */
    s_cbf66(m, r);
    push_long(m, r, 0x0CBBDAu);                        /* 0x0CBBD6 bsr.w $cbfa0 */
    Ea_0CBFA0(m, r);
    push_long(m, r, 0x0CBBDEu);                        /* 0x0CBBDA bsr.w $cc17c */
    Ea_0CC17C(m, r);
    push_long(m, r, 0x0CBBE2u);                        /* 0x0CBBDE bsr.w $cc1ba */
    s_cc1ba(m, r);
    push_long(m, r, 0x0CBBE6u);                        /* 0x0CBBE2 bsr.w $cc3b4 */
    Ea_0CC3B4(m, r);
    push_long(m, r, 0x0CBBEAu);                        /* 0x0CBBE6 bsr.w $cc4e4 */
    Ea_0CC4E4(m, r);
    push_long(m, r, 0x0CBBEEu);                        /* 0x0CBBEA bsr.w $cc684 */
    Ea_0CC684(m, r);
    push_long(m, r, 0x0CBBF2u);                        /* 0x0CBBEE bsr.w $cc740 */
    Ea_0CC740(m, r);
    push_long(m, r, 0x0CBBF6u);                        /* 0x0CBBF2 bsr.w $cbbf8 */
    s_cbbf8(m, r);

    r->a[7] += 4u;                                     /* 0x0CBBF6 rts */
    return 0;
}
