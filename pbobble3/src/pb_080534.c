/* ROM 0x080534: attract/title task coroutine (spawned from 080360); clears buffers, runs legal/title intro and attract/insert-coin loop, and yields via trap #$5. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x003E00: stop/release sound entry arg0 via table A5-0x1B5C and C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a0;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7), d0 */
    r->a[1] = a1;                                   /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);   /* 0x003E0E..0x003E12 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 movea.l (a0, d0.w*4), a0 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 move.w $3e38(pc, d0.w*2), d0 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint32_t a2 = a5 - 0x1B54u;
        uint8_t d2b = rd8(m, a2 + ch);

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {
            wr8(m, a2 + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            wr8(m, a2, 0u);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    case 0x00003EAAu:
        if ((rc = Pb_003EAA(m, r)) < 0) return rc;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                    /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* Local helper for 0x003F14 (counted in Pb_080486): flush sound channels and FM notes to C00480 ring. */
static int sub_003F14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);
    uint16_t d3w = 0u;
    uint16_t d2w = 0x007Fu;
    uint16_t d4w;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->d[0] = 0u;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;
        uint8_t val = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w);
        if (val != 0u) {
            uint32_t pkt = a5 - 0x1AD4u;
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u);
            wr16(m, pkt, 0x0486u);
            wr8(m, pkt + 2u, val);
            wr8(m, pkt + 3u, 0u);
            r->a[2] = pkt + 4u;
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | val;
            push_long(m, r, 0x00003F4Au);
            if (Pb_003C32(m, r) < 0) return -1;

            wr16(m, pkt, 0x0382u);
            wr8(m, pkt + 2u, val);
            r->a[2] = pkt + 3u;
            push_long(m, r, 0x00003F58u);
            if (Pb_003C32(m, r) < 0) return -1;
        }
        d3w = (uint16_t)(d3w + 1u);
        if (d2w == 0u) break;
        d2w--;
    }

    d2w = 1u;
    d4w = 2u;
    for (;;) {
        if (d4w == 0u) break;
        d4w--;
        d3w = 1u;
        do {
            uint16_t idx = (uint16_t)((uint16_t)(d2w - 1u) << 3);
            uint8_t val;
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + (uint8_t)d3w));
            val = rd8(m, a5 - 0x04A1u + (uint32_t)(int32_t)(int16_t)idx);
            if (val != 0u) {
                uint32_t pkt = a5 - 0x1AD4u;
                wr16(m, pkt, 0x058Fu);
                wr8(m, pkt + 2u, (uint8_t)d2w);
                wr8(m, pkt + 3u, (uint8_t)d3w);
                wr8(m, pkt + 4u, val);
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | val;
                r->a[2] = pkt + 5u;
                push_long(m, r, 0x00003F90u);
                if (Pb_003C32(m, r) < 0) return -1;
            }
            d3w = (uint16_t)(d3w + 1u);
        } while (d3w <= 8u);
        d2w = (uint16_t)(d2w + 1u);
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
    wr16(m, a1 + 0x0480u, d1w);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_080534(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x080534u: goto L_080534;
    case 0x080542u: goto L_080542;
    case 0x080554u: goto L_080554;
    case 0x080560u: goto L_080560;
    case 0x080564u: goto L_080564;
    case 0x080568u: goto L_080568;
    case 0x08057Au: goto L_08057A;
    case 0x080582u: goto L_080582;
    case 0x080590u: goto L_080590;
    case 0x0805A0u: goto L_0805A0;
    case 0x0805A4u: goto L_0805A4;
    default: return -1;
    }

L_080534:
    push_long(m, r, 0x0008053Au);                   /* 0x080534 jsr $294c.l */
    if ((rc = Pb_00294C(m, r)) < 0) return rc;
    push_long(m, r, 0x00080540u);                   /* 0x08053A jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    r->pc = 0x00080540u;                            /* 0x080540 trap #$5 */
    return 0;

L_080542:
    push_long(m, r, 0x00080548u);                   /* 0x080542 jsr $8cae0.l */
    if ((rc = Pb_08CAE0(m, r)) < 0) return rc;
    push_long(m, r, 0x0008054Eu);                   /* 0x080548 jsr $b647c.l */
    if ((rc = Pb_0B647C(m, r)) < 0) return rc;
    push_long(m, r, 0x00080554u);                   /* 0x08054E jsr $8d828.l */
    if ((rc = Pb_08D828(m, r)) < 0) return rc;
    r->pc = 0x0008D8A8u;                            /* 0x08D8A8 trap #$4 -> 0010C0/001404 */
    return 0;

L_080554:
    push_long(m, r, 0x00080558u);                   /* 0x080554 bsr.w $805a6 */
    r->pc = 0x000805A6u;
    if ((rc = Pb_0805A6(m, r)) < 0) return rc;
    if (r->pc != 0x00080558u) return 0;

    push_long(m, r, 0x0008055Cu);                   /* 0x080558 bsr.w $80640 */
    if ((rc = Pb_080640(m, r)) < 0) return rc;
    {
        /* Pb_080640 (0x003EF6 add.w d1,d1 ; 0x003EF8 move.w d1,$480(a1)) clears X/V/C and sets N/Z. */
        uint16_t sr_d1 = rd16(m, 0x00C00480u);
        r->sr = (uint16_t)((r->sr & 0xFFE0u) | ((sr_d1 == 0u) ? 0x04u : 0u) | ((sr_d1 & 0x8000u) ? 0x08u : 0u));
    }

    push_long(m, r, 0x00080560u);                   /* 0x08055C bsr.w $8064c */
    r->pc = 0x0008064Cu;
    if ((rc = Pb_08064C(m, r)) < 0) return rc;
    if (r->pc != 0x00080560u) return 0;

L_080560:
    push_long(m, r, 0x00080564u);                   /* 0x080560 bsr.w $80694 */
    r->pc = 0x00080694u;
    if ((rc = Pb_080694(m, r)) < 0) return rc;
    if (r->pc != 0x00080564u) return 0;

L_080564:
    push_long(m, r, 0x00080568u);                   /* 0x080564 bsr.w $80744 */
    r->pc = 0x00080744u;
    if ((rc = Pb_080744(m, r)) < 0) return rc;
    if (r->pc != 0x00080568u) return 0;

L_080568:
    push_word(m, r, 0x0019u);                       /* 0x080568 move.w #$19, -(a7) */
    push_long(m, r, 0x00080572u);                   /* 0x08056C jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x080572 lea.l $2(a7), a7 */

    push_long(m, r, 0x0008057Au);                   /* 0x080576 bsr.w $80844 */
    r->pc = 0x00080844u;
    if ((rc = Pb_080844(m, r)) < 0) return rc;
    if (r->pc != 0x0008057Au) return 0;

L_08057A:
    push_long(m, r, 0x00080580u);                   /* 0x08057A jsr $3f14.l */
    if ((rc = sub_003F14(m, r)) < 0) return rc;
    r->pc = 0x00080580u;                            /* 0x080580 trap #$5 */
    return 0;

L_080582:
    push_word(m, r, 0u);                            /* 0x080582 move.w #$0, -(a7) */
    push_long(m, r, 0x0008058Cu);                   /* 0x080586 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08058C addq.l #$2, a7 */
    r->pc = 0x0008058Eu;                            /* 0x08058E trap #$5 */
    return 0;

L_080590:
    push_word(m, r, 0u);                            /* 0x080590 move.w #$0, -(a7) */
    push_long(m, r, 0x0008059Au);                   /* 0x080594 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08059A lea.l $2(a7), a7 */
    r->pc = 0x0008059Eu;                            /* 0x08059E trap #$5 */
    return 0;

L_0805A0:
    push_long(m, r, 0x000805A4u);                   /* 0x0805A0 bsr.w $8064c */
    {
        /* 0x08064C trap #$5: push 68020 format-0 exception frame and stop at 0x001108 */
        uint16_t saved_sr = r->sr;
        push_word(m, r, 0x0094u);
        push_long(m, r, 0x0008064Eu);
        push_word(m, r, saved_sr);
        r->pc = 0x00001108u;
        return 0;
    }

L_0805A4:
    goto L_080554;                                  /* 0x0805A4 bra.b $80554 */
}
