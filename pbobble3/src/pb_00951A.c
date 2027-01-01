/* ROM 0x00951A: service mode configuration menu; displays and edits 10 DIP/bookkeeping settings and exits via 0x0010F2 yield and Pb_00A24C confirmation. */
#include "pb_auto.h"

/* Yield via 0x0010F2 (builds 68020 exception frame and stops at 0x001108). */
static int yield_0010F2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint8_t ccr)
{
    uint16_t saved_sr = (r->sr & 0xFF00u) | ccr;
    uint32_t sp;

    r->sr = saved_sr;
    push_long(m, r, ret_pc);
    sp = r->a[7];
    wr16(m, r->a[5] - 0x250Cu, saved_sr);          /* 0x0010F2 move.w sr, -$250c(a5) */
    r->sr |= 0x0700u;                               /* 0x0010F6 ori.w #$700, sr */
    wr32(m, sp - 2u, rd32(m, sp));                  /* 0x0010FA move.l (a7), -$2(a7) */
    wr16(m, sp + 2u, 0u);                           /* 0x0010FE clr.w $2(a7) */
    r->a[7] = sp - 2u;                              /* 0x001102 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x001104 move.w -$250c(a5), -(a7) */
    r->pc = 0x001108u;                              /* exit at 0x001108 */
    return 0;
}

/* 0x00A124 helper calling Pb_0049C8 (pb_00A124.c's local sub_0049C8 lacks %c). */
static int sPb_00A124(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t buf = a6_frame - 0x40u;
    int rc;

    wr32(m, a6_frame, r->a[6]);                     /* 0x00A124 link.w a6, #$ffc0 */
    r->a[6] = a6_frame;
    r->a[7] = buf;

    push_long(m, r, a6_frame + 0x12u);              /* 0x00A128 pea.l $12(a6) */
    push_long(m, r, rd32(m, a6_frame + 0x0Eu));     /* 0x00A12C move.l $e(a6), -(a7) */
    push_long(m, r, buf);                           /* 0x00A130 pea.l -$40(a6) */
    push_long(m, r, 0x0000A13Au);                   /* 0x00A134 jsr $49c8.l */
    if ((rc = Pb_0049C8(m, r)) < 0) return rc;

    push_word(m, r, rd16(m, a6_frame + 0x0Cu));     /* 0x00A13A move.w $c(a6), -(a7) */
    push_long(m, r, rd32(m, a6_frame + 0x08u));     /* 0x00A13E move.l $8(a6), -(a7) */
    push_long(m, r, buf);                           /* 0x00A142 pea.l -$40(a6) */
    push_long(m, r, 0x0000A14Cu);                   /* 0x00A146 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    /* 0x00A14C lea.l $16(a7), a7 */
    r->a[6] = rd32(m, a6_frame);                    /* 0x00A150 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00A152 rts */
    return 0;
}

/* 0x00A24C (no capture reaches past first yield, not counted) */
static int sPb_00A24C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x00005688u;
    uint32_t a3 = 0x0061C000u;
    uint32_t d2 = 1u;
    uint8_t d3 = 0u;
    int rc;

    r->a[7] -= 16u;                                 /* 0x00A24C movem.l d2-d3/a2-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    r->a[2] = a2;                                   /* 0x00A250 */
    r->a[3] = a3;                                   /* 0x00A256 */
    r->d[2] = d2;                                   /* 0x00A25C */
    r->d[3] = d3;                                   /* 0x00A25E */

    push_word(m, r, 8u);                            /* 0x00A260 */
    push_long(m, r, a3 + 0x051Cu);                  /* 0x00A264 */
    push_long(m, r, 0x00031CB0u);                   /* 0x00A268 */
    push_long(m, r, 0x0000A270u);                   /* 0x00A26E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 8u);                            /* 0x00A270 */
    push_long(m, r, a3 + 0x0C94u);                  /* 0x00A274 */
    push_long(m, r, 0x00031865u);                   /* 0x00A278 */
    push_long(m, r, 0x0000A280u);                   /* 0x00A27E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 8u);                            /* 0x00A280 */
    push_long(m, r, a3 + 0x0D94u);                  /* 0x00A284 */
    push_long(m, r, 0x0003187Bu);                   /* 0x00A288 */
    push_long(m, r, 0x0000A290u);                   /* 0x00A28E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    r->a[7] += 30u;                                 /* 0x00A290 lea.l $1e(a7), a7 */
    return yield_0010F2(m, r, 0x0000A29Eu, 0x04u);  /* 0x00A294..0x00A298 bra.w $a34a -> jsr $10f2 */
}

static int call_5688_item(const f3mem_t *m, f3regs_t *r, uint16_t col,
                          uint32_t vram_off, uint32_t str_addr, uint32_t ret_pc)
{
    int rc;

    push_word(m, r, col);
    push_long(m, r, 0x0061C000u + vram_off);
    push_long(m, r, str_addr);
    push_long(m, r, ret_pc);
    rc = Pb_005688(m, r);
    if (rc < 0) return rc;
    r->a[7] += 10u;
    return 0;
}

static int call_a124_cursor(const f3mem_t *m, f3regs_t *r, uint32_t a6, uint32_t vram_off)
{
    int32_t ch = (int8_t)rd8(m, a6 - 0x2Au);
    int rc;

    r->d[0] = (uint32_t)ch;
    push_long(m, r, (uint32_t)ch);
    push_long(m, r, 0x000318A4u);
    push_word(m, r, 8u);
    push_long(m, r, 0x0061C000u + vram_off);
    r->a[0] = r->d[6];                              /* 0x009DBE movea.l d6, a0 */
    push_long(m, r, 0x00009DC2u);                   /* 0x009DC0 jsr (a0) */
    if ((rc = sPb_00A124(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x009DC2 lea.l $e(a7), a7 */
    return 0;
}

static uint32_t edit_val_a154(const f3mem_t *m, f3regs_t *r, uint16_t max_v, uint16_t cur_v, uint32_t ret_pc)
{
    uint32_t inp = rd8(m, 0x00407954u);
    int rc;

    push_word(m, r, 1u);
    push_word(m, r, max_v);
    push_word(m, r, 0u);
    push_word(m, r, cur_v);
    r->d[0] = inp;
    push_word(m, r, (uint16_t)inp);
    push_long(m, r, ret_pc);
    rc = Pb_00A154(m, r);
    if (rc < 0) return 0x80000000u;
    r->a[7] += 10u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    return r->d[0];
}

int Pb_00951A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x0061C000u;
    uint32_t a3 = 0x00005688u;
    uint32_t a4 = 0x004079E8u;
    uint32_t d6 = 0x0000A124u;
    uint32_t a6;
    uint32_t d2, d3, d4, d5, d7;
    uint32_t nv;
    int rc;

    switch (r->pc) {
    case 0x00951Au: goto L_00951A;
    case 0x009628u: goto L_009628;
    case 0x009BD0u:
    case 0x009BE2u:
    case 0x009CB2u:
        /* Impossible test: 0x001FFFFE is ROM (0x0003 != 2), so the game never gets here. */
        a6 = r->a[6];
        a2 = r->a[2];
        a3 = r->a[3];
        a4 = r->a[4];
        d2 = r->d[2];
        d3 = r->d[3];
        d4 = r->d[4];
        d5 = r->d[5];
        d6 = r->d[6];
        d7 = r->d[7];
        if (r->pc == 0x009BE2u) goto L_009BE2;
        if (r->pc == 0x009CB2u) goto L_009CB2;
        goto L_009BD0;
    case 0x009DEAu: goto L_009DEA;
    default: return -1;
    }

L_00951A:
    push_long(m, r, r->a[6]);                       /* 0x00951A link.w a6, #$ffc0 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x40u - 36u;                     /* 0x00951E movem.l d2-d7/a2-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);
    wr32(m, r->a[7] + 32u, r->a[4]);

    r->a[2] = a2;                                   /* 0x009522 */
    r->a[3] = a3;                                   /* 0x009528 */
    r->a[4] = a4;                                   /* 0x00952E */
    r->d[6] = d6;                                   /* 0x009534 */
    wr32(m, a6 - 0x38u, 0x0Bu);                     /* 0x00953A..0x00953C */
    d3 = 0u;                                        /* 0x009540 */
    r->d[3] = 0u;
    wr32(m, a6 - 0x34u, 0u);                        /* 0x009542 */
    wr8(m, a6 - 0x30u, 0u);                         /* 0x009546 */

    push_long(m, r, 0x00009550u);                   /* 0x00954A jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    push_long(m, r, 0x00009556u);                   /* 0x009550 jsr $a1c6.l */
    if ((rc = Pb_00A1C6(m, r)) < 0) return rc;

    wr32(m, a6 - 0x28u, (rd16(m, a4 + 0x0Au) >> 2) & 7u); /* 0x009556..0x00955C bfextu $a(a4){11:3}, d0 */
    wr32(m, a6 - 0x24u, ((rd8(m, a4 + 0x0Au) & 0x80u) != 0u) ? 1u : 0u); /* 0x009560..0x00956C */
    wr32(m, a6 - 0x1Cu, ((rd8(m, a4 + 0x0Au) & 0x40u) != 0u) ? 1u : 0u); /* 0x009570..0x00957C */
    wr32(m, a6 - 0x18u, rd16(m, a4 + 0x0Au) & 3u); /* 0x009580..0x009586 bfextu $a(a4){14:2}, d0 */
    wr32(m, a6 - 0x14u, ((rd8(m, a4 + 0x0Au) & 0x20u) != 0u) ? 1u : 0u); /* 0x00958A..0x009596 */
    wr32(m, a6 - 0x10u, rd8(m, a4 + 0x16u));        /* 0x00959A..0x0095A0 */
    wr32(m, a6 - 0x08u, rd8(m, a4 + 0x15u));        /* 0x0095A4..0x0095AA */
    wr32(m, a6 - 0x0Cu, rd8(m, a4 + 0x14u));        /* 0x0095AE..0x0095B4 */
    wr32(m, a6 - 0x04u, rd8(m, a4 + 0x17u));        /* 0x0095B8..0x0095BE */

    {
        uint32_t hi = (rd8(m, a4 + 0x0Cu) >> 4) & 0x0Fu; /* 0x0095C2..0x0095C8 */
        uint32_t lo = rd8(m, a4 + 0x0Cu) & 0x0Fu;   /* 0x0095CA */
        d7 = (uint32_t)((int32_t)hi + (int32_t)(lo * 4u) - 5); /* 0x0095D0..0x0095D4 */
        r->d[7] = d7;
    }
    {
        uint32_t hi = (rd8(m, a4 + 0x0Du) >> 4) & 0x0Fu; /* 0x0095D6..0x0095DC */
        uint32_t lo = rd8(m, a4 + 0x0Du) & 0x0Fu;   /* 0x0095DE */
        d5 = (uint32_t)((int32_t)hi + (int32_t)(lo * 4u) - 5); /* 0x0095E4..0x0095E8 */
        r->d[5] = d5;
        r->a[0] = d5;
    }

    push_word(m, r, 5u);                            /* 0x0095EA */
    push_long(m, r, a2 + 0x019Cu);                  /* 0x0095EE */
    push_long(m, r, 0x000319A8u);                   /* 0x0095F2 */
    push_long(m, r, 0x000095FAu);                   /* 0x0095F8 jsr (a3) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 8u);                            /* 0x0095FA */
    push_long(m, r, a2 + 0x0C94u);                  /* 0x0095FE */
    push_long(m, r, 0x00031865u);                   /* 0x009602 */
    push_long(m, r, 0x0000960Au);                   /* 0x009608 jsr (a3) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 8u);                            /* 0x00960A */
    push_long(m, r, a2 + 0x0D94u);                  /* 0x00960E */
    push_long(m, r, 0x0003187Bu);                   /* 0x009612 */
    push_long(m, r, 0x0000961Au);                   /* 0x009618 jsr (a3) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 30u;                                 /* 0x00961A lea.l $1e(a7), a7 */
    goto L_009DD6;                                  /* 0x00961E bra.w $9dd6 */

L_009622:
    return yield_0010F2(m, r, 0x00009628u, 0x04u);  /* 0x009622 jsr $10f2.l */

L_009628:
    a6 = r->a[6];
    a2 = r->a[2];
    a3 = r->a[3];
    a4 = r->a[4];
    d2 = r->d[2];
    d3 = r->d[3];
    d4 = r->d[4];
    d5 = r->d[5];
    d6 = r->d[6];
    d7 = r->d[7];

    {
        uint8_t b0 = rd8(m, 0x00407955u) & 2u;      /* 0x009628..0x00962E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b0;
        if (b0 != 0u) {                             /* 0x009632 */
            d3 = (uint32_t)((int32_t)d3 + 1);       /* 0x009634 */
            if ((int32_t)d3 >= (int32_t)rd32(m, a6 - 0x38u)) { /* 0x009636..0x00963A */
                d3 = 0u;                            /* 0x00963C */
            }
        }
    }
    {
        uint8_t b1 = rd8(m, 0x00407955u) & 1u;      /* 0x00963E..0x009644 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b1;
        if (b1 != 0u) {                             /* 0x009648 */
            d3 = (uint32_t)((int32_t)d3 - 1);       /* 0x00964A */
            if ((int32_t)d3 < 0) {                  /* 0x00964C */
                d3 = (uint32_t)(-1 + (int32_t)rd32(m, a6 - 0x38u)); /* 0x00964E..0x009650 */
            }
        }
    }
    r->d[3] = d3;
    wr32(m, a6 - 0x40u, 0u);                        /* 0x009654 clr.l -$40(a6) */
    goto L_009DCA;                                  /* 0x009658 bra.w $9dca */

L_00965C:
    if (d3 == rd32(m, a6 - 0x40u)) {                /* 0x00965C..0x009660 */
        d2 = 2u;                                    /* 0x009662 */
        wr8(m, a6 - 0x2Au, 0x3Eu);                  /* 0x009664..0x00966A */
    } else {
        d2 = 8u;                                    /* 0x00966C */
        wr8(m, a6 - 0x2Au, 0x20u);                  /* 0x00966E */
    }
    r->d[2] = d2;

    /* 0x009674..0x009688 switch on -$40(a6) (DATA 0x00968C-0x0096A1: 11-entry word offset table) */
    switch (rd32(m, a6 - 0x40u)) {
    case 0u:
        if (d3 == 0u) {                             /* 0x0096A2..0x0096A6 */
            d4 = rd32(m, a6 - 0x28u);               /* 0x0096A8 */
            r->d[4] = d4;
            nv = edit_val_a154(m, r, 1u, (uint16_t)d4, 0x000096C8u); /* 0x0096AC..0x0096CC */
            if (nv == 0x80000000u) return -1;
            wr32(m, a6 - 0x28u, nv);               /* 0x0096CE */
            if (nv != d4) wr32(m, a6 - 0x34u, 0xFFFFFFFFu); /* 0x0096D2..0x0096D8 */
        }
        if (call_5688_item(m, r, (uint16_t)d2, 0x028Cu, 0x000319B6u, 0x000096EAu) < 0) return -1; /* 0x0096DC..0x0096EA */
        /* DATA 0x009702-0x009705: word offset table for case 0 */
        {
            uint32_t v = rd32(m, a6 - 0x28u);       /* 0x0096EE 0x0096F2 0x0096F4 */
            if (v == 1u) {
                /* 0x0096F8 0x0096FC 0x0096FE */
                if (call_5688_item(m, r, (uint16_t)d2, 0x02ACu, 0x000319C7u, 0x00009726u) < 0) return -1; /* 0x009706 0x009708 0x00970C 0x009712 0x009724 0x009726 */
            } else {
                wr32(m, a6 - 0x28u, 0u);            /* 0x009714 */
                if (call_5688_item(m, r, (uint16_t)d2, 0x02ACu, 0x000319D3u, 0x00009726u) < 0) return -1; /* 0x009718 0x00971A 0x00971E 0x009724 0x009726 */
            }
        }
        if (call_a124_cursor(m, r, a6, 0x0288u) < 0) return -1; /* 0x00972A..0x009740 */
        break;
    case 1u:
        if (d3 == 1u) {                             /* 0x009744..0x009748 */
            d4 = rd32(m, a6 - 0x24u);               /* 0x00974A */
            r->d[4] = d4;
            nv = edit_val_a154(m, r, 1u, (uint16_t)d4, 0x0000976Au); /* 0x00974E..0x00976E */
            if (nv == 0x80000000u) return -1;
            wr32(m, a6 - 0x24u, nv);               /* 0x009770 */
            if (nv != d4) wr32(m, a6 - 0x34u, 0xFFFFFFFFu); /* 0x009774..0x00977A */
        }
        if (call_5688_item(m, r, (uint16_t)d2, 0x030Cu, 0x000319DFu, 0x0000978Cu) < 0) return -1; /* 0x00977E..0x00978C */
        if (rd32(m, a6 - 0x24u) == 0u) {           /* 0x009790 0x009794 */
            if (call_5688_item(m, r, (uint16_t)d2, 0x032Cu, 0x000319F0u, 0x000097B8u) < 0) return -1; /* 0x009796 0x009798 0x00979C 0x0097A2 0x0097B6 0x0097B8 */
        } else {
            wr32(m, a6 - 0x24u, 1u);               /* 0x0097A4 0x0097A6 */
            if (call_5688_item(m, r, (uint16_t)d2, 0x032Cu, 0x000319F8u, 0x000097B8u) < 0) return -1; /* 0x0097AA 0x0097AC 0x0097B0 0x0097B6 0x0097B8 */
        }
        if (call_a124_cursor(m, r, a6, 0x0308u) < 0) return -1; /* 0x0097BC..0x0097D2 */
        break;
    case 2u:
        if (d3 == 2u) {                             /* 0x0097D6..0x0097DA */
            d4 = rd32(m, a6 - 0x1Cu);               /* 0x0097DC */
            r->d[4] = d4;
            nv = edit_val_a154(m, r, 1u, (uint16_t)d4, 0x000097FCu); /* 0x0097E0..0x009800 */
            if (nv == 0x80000000u) return -1;
            wr32(m, a6 - 0x1Cu, nv);               /* 0x009802 */
            if (nv != d4) wr32(m, a6 - 0x34u, 0xFFFFFFFFu); /* 0x009806..0x00980C */
        }
        if (call_5688_item(m, r, (uint16_t)d2, 0x040Cu, 0x00031A00u, 0x0000981Eu) < 0) return -1; /* 0x009810..0x00981E */
        if (rd32(m, a6 - 0x1Cu) == 0u) {           /* 0x009822 0x009826 */
            if (call_5688_item(m, r, (uint16_t)d2, 0x042Cu, 0x00031A11u, 0x0000984Au) < 0) return -1; /* 0x009828 0x00982A 0x00982E 0x009834 0x009848 0x00984A */
        } else {
            wr32(m, a6 - 0x1Cu, 1u);               /* 0x009836 0x009838 */
            if (call_5688_item(m, r, (uint16_t)d2, 0x042Cu, 0x00031A19u, 0x0000984Au) < 0) return -1; /* 0x00983C 0x00983E 0x009842 0x009848 0x00984A */
        }
        if (call_a124_cursor(m, r, a6, 0x0408u) < 0) return -1; /* 0x00984E..0x009864 */
        break;
    case 3u:
        wr32(m, a6 - 0x18u, rd32(m, a6 - 0x18u) & 3u); /* 0x009868..0x00986A */
        if (d3 == 3u) {                             /* 0x00986E..0x009872 */
            d4 = rd32(m, a6 - 0x18u);               /* 0x009874 */
            r->d[4] = d4;
            nv = edit_val_a154(m, r, 3u, (uint16_t)d4, 0x00009894u); /* 0x009878..0x009898 */
            if (nv == 0x80000000u) return -1;
            wr32(m, a6 - 0x18u, nv);               /* 0x00989A */
            if (nv != d4) wr32(m, a6 - 0x34u, 0xFFFFFFFFu); /* 0x00989E..0x0098A4 */
        }
        if (call_5688_item(m, r, (uint16_t)d2, 0x050Cu, 0x00031A21u, 0x000098B6u) < 0) return -1; /* 0x0098A8..0x0098B6 */
        /* DATA 0x0098CE-0x0098D5: 4-entry word offset table for case 3 */
        {
            uint32_t v = rd32(m, a6 - 0x18u);       /* 0x0098BA 0x0098BE 0x0098C0 0x0098C4 0x0098C8 0x0098CA */
            switch (v) {
            case 0u:
                if (call_5688_item(m, r, (uint16_t)d2, 0x052Cu, 0x00031A32u, 0x0000990Eu) < 0) return -1; /* 0x0098D6 0x0098D8 0x0098DC 0x0098E2 0x00990C 0x00990E */
                break;
            case 1u:
                if (call_5688_item(m, r, (uint16_t)d2, 0x052Cu, 0x00031A3Cu, 0x0000990Eu) < 0) return -1; /* 0x0098E4 0x0098E6 0x0098EA 0x0098F0 0x00990C 0x00990E */
                break;
            case 2u:
                if (call_5688_item(m, r, (uint16_t)d2, 0x052Cu, 0x00031A46u, 0x0000990Eu) < 0) return -1; /* 0x0098F2 0x0098F4 0x0098F8 0x0098FE 0x00990C 0x00990E */
                break;
            case 3u:
                if (call_5688_item(m, r, (uint16_t)d2, 0x052Cu, 0x00031A50u, 0x0000990Eu) < 0) return -1; /* 0x009900 0x009902 0x009906 0x00990C 0x00990E */
                break;
            default:
                break;
            }
        }
        if (call_a124_cursor(m, r, a6, 0x0508u) < 0) return -1; /* 0x009912..0x009928 */
        break;
    case 4u:
        if (d3 == 4u) {                             /* 0x00992C..0x009930 */
            d4 = rd32(m, a6 - 0x14u);               /* 0x009932 */
            r->d[4] = d4;
            wr32(m, a6 - 0x14u, (d4 == 0u) ? 1u : 0u); /* 0x009936..0x009942 */
            nv = edit_val_a154(m, r, 1u, (uint16_t)rd32(m, a6 - 0x14u), 0x00009966u); /* 0x009946..0x00996C */
            if (nv == 0x80000000u) return -1;
            nv = (nv == 0u) ? 1u : 0u;              /* 0x009970..0x00997C */
            wr32(m, a6 - 0x14u, nv);               /* 0x00997E */
            if (nv != d4) wr32(m, a6 - 0x34u, 0xFFFFFFFFu); /* 0x009982..0x009988 */
        }
        if (call_5688_item(m, r, (uint16_t)d2, 0x060Cu, 0x00031A5Au, 0x0000999Au) < 0) return -1; /* 0x00998C..0x00999A */
        if (rd32(m, a6 - 0x14u) == 0u) {           /* 0x00999E 0x0099A2 */
            if (call_5688_item(m, r, (uint16_t)d2, 0x062Cu, 0x00031A19u, 0x000099C6u) < 0) return -1; /* 0x0099A4 0x0099A6 0x0099AA 0x0099B0 0x0099C4 0x0099C6 */
        } else {
            wr32(m, a6 - 0x14u, 1u);               /* 0x0099B2 0x0099B4 */
            if (call_5688_item(m, r, (uint16_t)d2, 0x062Cu, 0x00031A11u, 0x000099C6u) < 0) return -1; /* 0x0099B8 0x0099BA 0x0099BE 0x0099C4 0x0099C6 */
        }
        if (call_a124_cursor(m, r, a6, 0x0608u) < 0) return -1; /* 0x0099CA..0x0099E0 */
        break;
    case 5u:
        if (d3 == 5u) {                             /* 0x0099E4..0x0099E8 */
            d4 = rd32(m, a6 - 0x08u);               /* 0x0099EA */
            r->d[4] = d4;
            wr32(m, a6 - 0x08u, (d4 == 0u) ? 1u : 0u); /* 0x0099EE..0x0099FA */
            nv = edit_val_a154(m, r, 1u, (uint16_t)rd32(m, a6 - 0x08u), 0x00009A1Eu); /* 0x0099FE..0x009A24 */
            if (nv == 0x80000000u) return -1;
            nv = (nv == 0u) ? 1u : 0u;              /* 0x009A28..0x009A34 */
            wr32(m, a6 - 0x08u, nv);               /* 0x009A36 */
            if (nv != d4) wr32(m, a6 - 0x34u, 0xFFFFFFFFu); /* 0x009A3A..0x009A40 */
        }
        if (call_5688_item(m, r, (uint16_t)d2, 0x068Cu, 0x00031A6Bu, 0x00009A52u) < 0) return -1; /* 0x009A44..0x009A52 */
        {
            uint32_t v = rd32(m, a6 - 0x08u) & 1u;  /* 0x009A56 0x009A58 */
            wr32(m, a6 - 0x08u, v);
            if (v == 0u) {                          /* 0x009A5C */
                if (call_5688_item(m, r, (uint16_t)d2, 0x06ACu, 0x00031A19u, 0x00009A7Au) < 0) return -1; /* 0x009A5E 0x009A60 0x009A64 0x009A6A 0x009A78 0x009A7A */
            } else {
                if (call_5688_item(m, r, (uint16_t)d2, 0x06ACu, 0x00031A11u, 0x00009A7Au) < 0) return -1; /* 0x009A6C 0x009A6E 0x009A72 0x009A78 0x009A7A */
            }
        }
        if (call_a124_cursor(m, r, a6, 0x0688u) < 0) return -1; /* 0x009A7E..0x009A94 */
        break;
    case 6u:
        if (d3 == 6u) {                             /* 0x009A98..0x009A9C */
            d4 = rd32(m, a6 - 0x0Cu);               /* 0x009A9E */
            r->d[4] = d4;
            nv = edit_val_a154(m, r, 2u, (uint16_t)d4, 0x00009ABEu); /* 0x009AA2..0x009AC2 */
            if (nv == 0x80000000u) return -1;
            wr32(m, a6 - 0x0Cu, nv);               /* 0x009AC4 */
            if (nv != d4) wr32(m, a6 - 0x34u, 0xFFFFFFFFu); /* 0x009AC8..0x009ACE */
        }
        {
            uint32_t a0v = rd32(m, a6 - 0x0Cu);     /* 0x009AD2 */
            uint32_t val = (uint32_t)((int32_t)a0v + (int16_t)(uint16_t)a0v + 1); /* 0x009AD6 pea.l $1(a0, a0.w) */
            push_long(m, r, val);
            push_long(m, r, 0x00031A7Cu);           /* 0x009ADA */
            push_word(m, r, (uint16_t)d2);          /* 0x009AE0 */
            push_long(m, r, a2 + 0x078Cu);          /* 0x009AE2 */
            r->a[0] = d6;                           /* 0x009AE6 */
            push_long(m, r, 0x00009AEAu);           /* 0x009AE8 jsr (a0) */
            if ((rc = sPb_00A124(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x009AEA */
        }
        if (call_a124_cursor(m, r, a6, 0x0788u) < 0) return -1; /* 0x009AEE..0x009B04 */
        break;
    case 7u:
        if (d3 == 7u) {                             /* 0x009B08..0x009B0C */
            nv = edit_val_a154(m, r, 1u, (uint16_t)rd32(m, a6 - 0x04u), 0x00009B2Eu); /* 0x009B0E..0x009B32 */
            if (nv == 0x80000000u) return -1;
            wr32(m, a6 - 0x04u, nv);               /* 0x009B34 */
        }
        if (call_5688_item(m, r, (uint16_t)d2, 0x088Cu, 0x00031A90u, 0x00009B46u) < 0) return -1; /* 0x009B38..0x009B46 */
        if (rd32(m, a6 - 0x04u) == 0u) {           /* 0x009B4A 0x009B4E */
            if (call_5688_item(m, r, (uint16_t)d2, 0x08ACu, 0x00031A19u, 0x00009B72u) < 0) return -1; /* 0x009B50 0x009B52 0x009B56 0x009B5C 0x009B70 0x009B72 */
        } else {
            wr32(m, a6 - 0x04u, 1u);               /* 0x009B5E 0x009B60 */
            if (call_5688_item(m, r, (uint16_t)d2, 0x08ACu, 0x00031A11u, 0x00009B72u) < 0) return -1; /* 0x009B64 0x009B66 0x009B6A 0x009B70 0x009B72 */
        }
        if (call_a124_cursor(m, r, a6, 0x0888u) < 0) return -1; /* 0x009B76..0x009B8C */
        break;
    case 8u:
        if (d3 == 8u) {                             /* 0x009B90..0x009B94 */
            d4 = d7;                                /* 0x009B96 */
            r->d[4] = d4;
            nv = edit_val_a154(m, r, 0x17u, (uint16_t)d7, 0x00009BB4u); /* 0x009B98..0x009BB8 */
            if (nv == 0x80000000u) return -1;
            d7 = nv;                                /* 0x009BBA */
            r->d[7] = d7;
            if (d4 != d7) {                         /* 0x009BBC..0x009BBE */
                wr32(m, a6 - 0x34u, 0xFFFFFFFFu);   /* 0x009BC0..0x009BC2 */
                if (rd16(m, 0x001FFFFEu) == 2u) {   /* 0x009BC6..0x009BCE */
L_009BD0:
                    d5 = 0u;                        /* 0x009BD0 */
                    r->d[5] = 0u;
                }
            }
        }
        /* DATA 0x009BEC-0x009BED: 1-entry word offset table for region == 2 */
        {
            uint32_t reg_off = (uint32_t)((int32_t)(int16_t)rd16(m, 0x001FFFFEu) - 2); /* 0x009BD2..0x009BE0 */
            int32_t c0, c1;
            uint32_t fmt;

            if (reg_off == 0u) {
L_009BE2:
                /* Impossible test: 0x001FFFFE is ROM (0x0003 != 2), so the game never gets here. */
                c1 = (int16_t)rd16(m, 0x001FFFA0u + d7 * 4u); /* 0x009BE2 0x009BE6 0x009BE8 0x009BEE 0x009BF6 */
                c0 = (int16_t)rd16(m, 0x001FFF9Eu + d7 * 4u); /* 0x009BF8 0x009C00 */
                fmt = 0x00031AA1u;                  /* 0x009C02 0x009C08 */
            } else {
                c1 = (int16_t)rd16(m, 0x001FFFA0u + d7 * 4u); /* 0x009C0A 0x009C12 */
                c0 = (int16_t)rd16(m, 0x001FFF9Eu + d7 * 4u); /* 0x009C14 0x009C1C */
                fmt = 0x00031ACAu;                  /* 0x009C1E */
            }

            push_long(m, r, (uint32_t)c1);
            push_long(m, r, (uint32_t)c0);
            push_long(m, r, fmt);
            push_word(m, r, (uint16_t)d2);          /* 0x009C24 */
            push_long(m, r, a2 + 0x090Cu);          /* 0x009C26 */
            r->a[0] = d6;                           /* 0x009C2A */
            push_long(m, r, 0x00009C2Eu);           /* 0x009C2C jsr (a0) */
            if ((rc = sPb_00A124(m, r)) < 0) return rc;
            r->a[7] += 18u;                         /* 0x009C2E */
            if (c0 > 1) {                           /* 0x009C32..0x009C3C */
                if (call_5688_item(m, r, (uint16_t)d2, 0x0938u, 0x00031AC8u, 0x00009C4Cu) < 0) return -1; /* 0x009C3E..0x009C4C */
            }
        }
        if (call_a124_cursor(m, r, a6, 0x0908u) < 0) return -1; /* 0x009C50..0x009C66 */
        break;
    case 9u:
        if (d3 == 9u) {                             /* 0x009C6A..0x009C6E */
            d4 = d5;                                /* 0x009C70 */
            r->d[4] = d4;
            nv = edit_val_a154(m, r, 0x17u, (uint16_t)d5, 0x00009C8Eu); /* 0x009C72..0x009C92 */
            if (nv == 0x80000000u) return -1;
            d5 = nv;                                /* 0x009C94 */
            r->d[5] = d5;
            if (d4 != d5) wr32(m, a6 - 0x34u, 0xFFFFFFFFu); /* 0x009C96..0x009C9C */
        }
        /* DATA 0x009CBC-0x009CBD: 1-entry word offset table for region == 2 */
        {
            uint32_t reg_off = (uint32_t)((int32_t)(int16_t)rd16(m, 0x001FFFFEu) - 2); /* 0x009CA0..0x009CAE */
            if (reg_off == 0u) {
L_009CB2:
                /* Impossible test: 0x001FFFFE is ROM (0x0003 != 2), so the game never gets here. */
                {
                    int16_t lim = (int16_t)rd16(m, 0x001FFF9Eu + d7 * 4u);
                    r->a[0] = d5;                   /* 0x009CB2 0x009CB6 0x009CB8 0x009CBE */
                    if ((int32_t)d5 >= (int32_t)lim) { /* 0x009CC0 0x009CC8 */
                        d5 = (uint32_t)((int32_t)lim - 1); /* 0x009CCA 0x009CD2 0x009CD4 */
                        r->d[5] = d5;
                    }
                    if ((int16_t)rd16(m, 0x001FFFA0u + d7 * 4u) > 1) { /* 0x009CD6 0x009CE0 */
                        d5 = 0u;                    /* 0x009CE2 */
                        r->d[5] = 0u;
                    }
                    if (d5 == 0u) {                 /* 0x009CE4 0x009CE6 */
                        push_long(m, r, 0x00031AF1u); /* 0x009CE8 */
                        push_word(m, r, (uint16_t)d2); /* 0x009CEE */
                        push_long(m, r, a2 + 0x098Cu); /* 0x009CF0 */
                        r->a[0] = d6;               /* 0x009CF4 */
                        push_long(m, r, 0x00009D58u); /* 0x009CF6 */
                        if ((rc = sPb_00A124(m, r)) < 0) return rc;
                        r->a[7] += 10u;             /* 0x009CF8 0x009D58 */
                    } else {
                        push_long(m, r, d5);        /* 0x009CFA */
                        push_long(m, r, 0x00031B14u); /* 0x009CFC */
                        push_word(m, r, (uint16_t)d2); /* 0x009D02 */
                        push_long(m, r, a2 + 0x098Cu); /* 0x009D04 */
                        r->a[0] = d6;               /* 0x009D08 */
                        push_long(m, r, 0x00009D0Cu); /* 0x009D0A */
                        if ((rc = sPb_00A124(m, r)) < 0) return rc;
                        r->a[7] += 14u;             /* 0x009D0C */
                        r->d[0] = d5 - 1u;          /* 0x009D10 0x009D12 */
                        if ((int32_t)d5 > 1) {      /* 0x009D14 0x009D48 */
                            if (call_5688_item(m, r, (uint16_t)d2, 0x09B8u, 0x00031AC8u, 0x00009D58u) < 0) return -1; /* 0x009D4A..0x009D58 */
                        }
                    }
                }
            } else {
                int32_t c0 = (int16_t)rd16(m, 0x001FFF9Eu + d5 * 4u);
                int32_t c1 = (int16_t)rd16(m, 0x001FFFA0u + d5 * 4u);

                push_long(m, r, (uint32_t)c1);     /* 0x009D16 0x009D1E */
                push_long(m, r, (uint32_t)c0);     /* 0x009D20 0x009D28 */
                push_long(m, r, 0x00031B38u);      /* 0x009D2A */
                push_word(m, r, (uint16_t)d2);     /* 0x009D30 */
                push_long(m, r, a2 + 0x098Cu);     /* 0x009D32 */
                r->a[0] = d6;                      /* 0x009D36 */
                push_long(m, r, 0x00009D3Au);      /* 0x009D38 */
                if ((rc = sPb_00A124(m, r)) < 0) return rc;
                r->a[7] += 18u;                    /* 0x009D3A */
                if (c0 > 1) {                      /* 0x009D3E 0x009D48 */
                    if (call_5688_item(m, r, (uint16_t)d2, 0x09B8u, 0x00031AC8u, 0x00009D58u) < 0) return -1; /* 0x009D4A..0x009D58 */
                }
            }
        }
        if (call_a124_cursor(m, r, a6, 0x0988u) < 0) return -1; /* 0x009D5C..0x009D72 */
        break;
    case 10u:
        if (call_5688_item(m, r, (uint16_t)d2, 0x0A8Cu, 0x000318C8u, 0x00009D82u) < 0) return -1; /* 0x009D74..0x009D82 */
        if (d3 == 10u) {                            /* 0x009D86..0x009D8A */
            uint16_t b1 = rd8(m, 0x00407955u);      /* 0x009D8C..0x009D9E */
            uint16_t t0 = b1 & 0x10u;
            uint16_t t1 = b1 & 0x80u;
            r->d[1] = b1;
            r->d[0] = t0 | t1;
            if ((t0 | t1) != 0u) {                  /* 0x009DA0 */
                wr8(m, a6 - 0x30u, 1u);             /* 0x009DA2 */
            }
        }
        if (call_a124_cursor(m, r, a6, 0x0A88u) < 0) return -1; /* 0x009DA8..0x009DC2 */
        break;
    default:
        break;
    }

    wr32(m, a6 - 0x40u, rd32(m, a6 - 0x40u) + 1u);  /* 0x009DC6 addq.l #$1, -$40(a6) */
L_009DCA:
    {
        uint32_t idx = rd32(m, a6 - 0x40u);         /* 0x009DCA move.l -$40(a6), d0 */
        r->d[0] = idx;
        if ((int32_t)idx < (int32_t)rd32(m, a6 - 0x38u)) { /* 0x009DCE..0x009DD2 cmp.l -$38(a6), d0 ; blt.w $965c */
            goto L_00965C;
        }
    }
L_009DD6:
    if (rd8(m, a6 - 0x30u) == 0u) {                 /* 0x009DD6..0x009DDA tst.b -$30(a6) ; beq.w $9622 */
        goto L_009622;
    }

    push_long(m, r, 0x00009DE4u);                   /* 0x009DDE jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    return yield_0010F2(m, r, 0x00009DEAu, 0x04u);  /* 0x009DE4 jsr $10f2.l */

L_009DEA:
    a6 = r->a[6];
    a2 = r->a[2];
    a3 = r->a[3];
    a4 = r->a[4];
    d5 = r->d[5];
    d7 = r->d[7];

    push_word(m, r, 8u);                            /* 0x009DEA move.w #$8, -(a7) */
    push_long(m, r, a2 + 0x0318u);                  /* 0x009DEE pea.l $318(a2) */
    push_long(m, r, 0x000318CDu);                   /* 0x009DF2 pea.l $318cd.l */
    push_long(m, r, 0x00009DFAu);                   /* 0x009DF8 jsr (a3) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 5u);                            /* 0x009DFA */
    push_long(m, r, a2 + 0x019Cu);                  /* 0x009DFE (pea -$5556(a2) -> capstone note: 0x0061C000 + 0x19C? Let's verify!) */
    push_long(m, r, 0x000319A8u);                   /* 0x009E02 */
    push_long(m, r, 0x00009E0Au);                   /* 0x009E08 jsr (a3) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 20u;                                 /* 0x009E0A lea.l $14(a7), a7 */

    push_long(m, r, 0x00009E14u);                   /* 0x009E0E jsr $a24c.l */
    return sPb_00A24C(m, r);
}
