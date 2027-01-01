/* ROM 0x008648: service-mode dual-channel Sound Test menu (select/play two sound IDs, tracks, balances, volumes, save prompt). */
#include "pb_auto.h"

static uint32_t rotl32(uint32_t v, uint32_t n)
{
    n &= 31u;
    return (n == 0u) ? v : ((v << n) | (v >> (32u - n)));
}

/* partial 0x0049C8: sprintf(dst, fmt, va_args) supporting %c/%s/%d/%i/%u/%x/%X/%o/%b/%p/%P and width/precision. */
static int sub_0049C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 0x22u - 28u;
    uint32_t a2, a3, a4;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3, d4, d5 = r->d[5];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[3]);
    wr32(m, save_sp + 24u, r->a[4]);

    a2 = rd32(m, a6_frame + 0x0Cu);
    a3 = rd32(m, a6_frame + 0x08u);
    a4 = rd32(m, a6_frame + 0x10u);

    for (;;) {
        uint8_t ch;
        d0 = 0x25u;
        for (;;) {
            ch = rd8(m, a2);
            if (ch == 0x25u) break;
            a2 += 1u;
            wr8(m, a3++, ch);
            if (ch == 0u) {
                a3 -= 1u;
                goto done;
            }
        }
        a2 += 1u;
        d3 = 0u;
        d4 = 0u;
        for (;;) {
            uint8_t d2b = rd8(m, a2++);
            uint16_t off;
            uint32_t target;

            d2 = d2b;
            if (d2b == 0u) {
                wr8(m, a3, 0u);
                goto done;
            }
            d0 = set_word(d0, d2b);
            d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(d2b - 0x20u);
            if ((int8_t)d2b < 0x20) {
                wr8(m, a3++, d2b);
                break;
            }
            d0 = set_word(d0, (uint16_t)(d0 * 2u));
            off = rd16(m, 0x00004A1Au + (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
            target = 0x00004A1Au + (uint32_t)(int32_t)(int16_t)off;

            if (target == 0x00004ADAu) {
                d0 = 0x20u;
                d3 = set_word(d3, (uint16_t)d3 | 0x20u);
                continue;
            } else if (target == 0x00004AE2u) {
                d0 = 0x40u;
                d3 = set_word(d3, (uint16_t)d3 | 0x40u);
                continue;
            } else if (target == 0x00004AEAu) {
                d0 = d3 & 8u;
                if (d0 == 0u) {
                    d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)rd32(m, a4);
                    a4 += 4u;
                    if ((int32_t)d4 < 0) {
                        d4 = 0u - d4;
                        d0 = 4u;
                        d3 = set_word(d3, (uint16_t)d3 ^ 4u);
                    }
                } else if ((int16_t)(uint16_t)d3 >= 0) {
                    d5 = (uint32_t)(int32_t)(int16_t)(uint16_t)rd32(m, a4);
                    a4 += 4u;
                    if ((int32_t)d5 < 0) d5 = 0u;
                } else {
                    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)rd32(m, a4);
                    a4 += 4u;
                    if ((int32_t)d0 < 0) d0 = 0u;
                    wr16(m, a6_frame - 2u, (uint16_t)d0);
                }
                continue;
            } else if (target == 0x00004B24u) {
                d0 = 0x10u;
                d3 = set_word(d3, (uint16_t)d3 | 0x10u);
                continue;
            } else if (target == 0x00004B2Cu) {
                d0 = 4u;
                d3 = set_word(d3, (uint16_t)d3 | 4u);
                continue;
            } else if (target == 0x00004B34u) {
                if ((d3 & 0x0008u) == 0u) {
                    d3 |= 0x0008u;
                    d5 = 0u;
                } else if ((d3 & 0x8000u) == 0u) {
                    d3 |= 0x8000u;
                    wr16(m, a6_frame - 2u, 0u);
                }
                continue;
            } else if (target == 0x00004B50u) {
                d0 = 2u;
                d3 = set_word(d3, (uint16_t)d3 | 2u);
                continue;
            } else if (target == 0x00004B58u) {
                d3 |= 0x80u;
                continue;
            } else if (target == 0x00004B60u || target == 0x00004B64u) {
                continue;
            } else if (target == 0x00004B68u) {
                uint16_t acc = (uint16_t)(d2b - 0x30u);
                for (;;) {
                    uint8_t nd = rd8(m, a2);
                    int8_t d;
                    d2 = (d2 & 0xFFFFFF00u) | nd;
                    if (nd == 0u) {
                        wr8(m, a3, 0u);
                        goto done;
                    }
                    d = (int8_t)(nd - 0x30u);
                    d2 = (d2 & 0xFFFFFF00u) | (uint8_t)d;
                    if (d < 0 || (int16_t)(uint16_t)d2 > 9) break;
                    acc = (uint16_t)(acc * 10u + (uint16_t)d2);
                    a2 += 1u;
                }
                d0 = set_word(d0, acc);
                d1 = d3 & 8u;
                if (d1 == 0u) {
                    d4 = set_word(d4, acc);
                } else if ((int16_t)(uint16_t)d3 >= 0) {
                    d5 = set_word(d5, acc);
                } else {
                    wr16(m, a6_frame - 2u, acc);
                }
                continue;
            } else if (target == 0x00004C5Au) {
                a4 += 4u;
                a0 = a4 - 1u;
                d0 = 1u;
                d1 = 0u;
            } else if (target == 0x00004C68u) {
                d0 = rd32(m, a4);
                a4 += 4u;
                if (d0 == 0u) {
                    d1 = d0;
                    d3 &= ~8u;
                } else {
                    a0 = d0;
                    a1 = a0;
                    if ((d3 & 8u) != 0u) {
                        uint16_t cnt = (uint16_t)d5;
                        d3 &= ~8u;
                        for (;;) {
                            uint8_t c = rd8(m, a1++);
                            if (c == 0u) break;
                            cnt = (uint16_t)(cnt - 1u);
                            if (cnt == 0xFFFFu) break;
                        }
                        d5 = set_word(d5, cnt);
                        a1 -= a0;
                        d0 = set_word(a1, (uint16_t)(a1 - 1u));
                    } else {
                        d3 &= ~8u;
                        while (rd8(m, a1++) != 0u) {}
                        a1 -= a0;
                        d0 = set_word(a1, (uint16_t)(a1 - 1u));
                    }
                    d1 = 0u;
                }
            } else if (target == 0x00004CA2u || target == 0x00004D06u) {
                uint32_t tbl = (target == 0x00004CA2u) ? 0x00004CF4u : 0x00004D58u;
                uint32_t pfx = (target == 0x00004CA2u) ? 0x00004D04u : 0x00004D68u;
                if ((int8_t)d3 < 0) {
                    d1 = rd32(m, a4);
                    a4 += 4u;
                    d2 = (uint16_t)d1;
                } else {
                    d2 = rd32(m, a4);
                    a4 += 4u;
                }
                if (d2 == 0u && (d3 & 8u) != 0u && (uint16_t)d5 == 0u) {
                    d0 = 0u;
                    d1 = 0u;
                    goto call_504e;
                }
                a1 = d2;
                a0 = a6_frame - 2u;
                d0 = a0;
                do {
                    d1 = set_word(d1, (uint16_t)(d2 & 0xFu));
                    wr8(m, --a0, rd8(m, tbl + (uint16_t)d1));
                    d2 >>= 4;
                } while (d2 != 0u);
                d0 = d0 - a0;
                d1 = d3 & 0x40u;
                if (d1 != 0u && a1 != 0u) {
                    d1 = 2u;
                    a1 = pfx;
                } else if (d1 != 0u) {
                    d1 = a1;
                }
            } else if (target == 0x00004DE2u) {
                d2 = rd32(m, a4);
                a4 += 4u;
                if ((int32_t)d2 < 0) {
                    d1 = 1u;
                    a1 = 0x00004E72u;
                    d2 = 0u - d2;
                    if ((int32_t)d2 < 0) {
                        d0 = 0x0Au;
                        a0 = 0x00004E68u;
                        goto call_504e;
                    }
                } else {
                    if (d2 == 0u && (d3 & 8u) != 0u && (uint16_t)d5 == 0u) {
                        d0 = 0u;
                        d1 = 0u;
                        goto call_504e;
                    }
                    d1 = d3 & 0x10u;
                    if (d1 != 0u) {
                        d1 = 1u;
                        a1 = 0x00004E73u;
                    } else {
                        d1 = d3 & 0x20u;
                        if (d1 != 0u) {
                            d1 = 2u;
                            a1 = 0x00004E74u;
                        }
                    }
                }
                a0 = a6_frame - 2u;
                wr32(m, save_sp - 4u, a0);
                d1 = rotl32(d1, 16u);
                while ((int32_t)d2 > 9) {
                    uint32_t hi_div = (d2 >> 16) / 10u;
                    uint16_t hi_rem = (uint16_t)((d2 >> 16) % 10u);
                    uint32_t lo_val = ((uint32_t)hi_rem << 16) | (d2 & 0xFFFFu);
                    uint16_t lo_q = (uint16_t)(lo_val / 10u);
                    uint16_t lo_rem = (uint16_t)(lo_val % 10u);
                    d1 = set_word(d1, (uint16_t)hi_div);
                    wr8(m, --a0, (uint8_t)(lo_rem + 0x30u));
                    d2 = ((uint32_t)(uint16_t)hi_div << 16) | lo_q;
                }
                wr8(m, --a0, (uint8_t)((uint8_t)d2 + 0x30u));
                d1 = rotl32(d1, 16u);
                d0 = rd32(m, save_sp - 4u) - a0;
            } else {
                wr8(m, a3++, d2b);
                break;
            }

        call_504e:
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->d[5] = d5;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[3] = a3;
            if (Pb_00504E(m, r) < 0) return -1;
            d0 = r->d[0];
            d1 = r->d[1];
            d2 = r->d[2];
            d3 = r->d[3];
            d4 = r->d[4];
            d5 = r->d[5];
            a0 = r->a[0];
            a1 = r->a[1];
            a3 = r->a[3];
            break;
        }
    }

done:
    r->d[0] = a3 - rd32(m, a6_frame + 0x08u);
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, save_sp + 0u);
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[3] = rd32(m, save_sp + 20u);
    r->a[4] = rd32(m, save_sp + 24u);
    r->a[6] = rd32(m, a6_frame);
    r->a[7] = sp + 4u;
    return 0;
}

/* partial 0x00A124: format printf-style string via sub_0049C8 then emit via Pb_005688. */
static int sub_00A124(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t buf = a6_frame - 0x40u;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = buf;

    push_long(m, r, a6_frame + 0x12u);
    push_long(m, r, rd32(m, a6_frame + 0x0Eu));
    push_long(m, r, buf);
    push_long(m, r, 0x0000A13Au);
    if (sub_0049C8(m, r) < 0) return -1;

    push_word(m, r, rd16(m, a6_frame + 0x0Cu));
    push_long(m, r, rd32(m, a6_frame + 0x08u));
    push_long(m, r, buf);
    push_long(m, r, 0x0000A14Cu);
    if (Pb_005688(m, r) < 0) return -1;

    r->a[6] = rd32(m, a6_frame);
    r->a[7] = sp + 4u;
    return 0;
}

/* Yield task at 0x0010F2 -> 0x001108 with 68020 format-0 exception frame. */
static int yield_10f2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t saved_sr = r->sr;

    push_long(m, r, ret_pc);                        /* jsr $10f2.l */
    wr16(m, r->a[5] - 0x250Cu, saved_sr);           /* 0x0010F2 move.w sr, -$250c(a5) */
    r->sr |= 0x0700u;                               /* 0x0010F6 ori.w #$700, sr */
    wr32(m, r->a[7] - 2u, rd32(m, r->a[7]));        /* 0x0010FA move.l (a7), -$2(a7) */
    wr16(m, r->a[7] + 2u, 0u);                      /* 0x0010FE clr.w $2(a7) */
    r->a[7] -= 2u;                                  /* 0x001102 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x001104 move.w -$250c(a5), -(a7) */
    r->pc = 0x001108u;                              /* 0x001108 trap #5 handler */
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 */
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
        r->a[7] += 4u;                              /* 0x003EAA rts */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* partial 0x00A24C: "SAVE MODIFIED DATA" confirmation prompt up to yield at 0x00A298. */
static int sub_00A24C_entry(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[7] -= 16u;                                 /* 0x00A24C movem.l d2-d3/a2-a3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);

    r->a[2] = 0x00005688u;                          /* 0x00A250 movea.l #$5688, a2 */
    r->a[3] = 0x0061C000u;                          /* 0x00A256 movea.l #$61c000, a3 */
    r->d[2] = 1u;                                   /* 0x00A25C moveq #$1, d2 */
    r->d[3] = 0u;                                   /* 0x00A25E moveq #$0, d3 */

    push_word(m, r, 8u);                            /* 0x00A260 move.w #$8, -(a7) */
    push_long(m, r, 0x0061C51Cu);                   /* 0x00A264 pea.l $51c(a3) */
    push_long(m, r, 0x00031CB0u);                   /* 0x00A268 pea.l $31cb0.l */
    push_long(m, r, 0x0000A270u);                   /* 0x00A26E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 8u);                            /* 0x00A270 move.w #$8, -(a7) */
    push_long(m, r, 0x0061CC94u);                   /* 0x00A274 pea.l $c94(a3) */
    push_long(m, r, 0x00031865u);                   /* 0x00A278 pea.l $31865.l */
    push_long(m, r, 0x0000A280u);                   /* 0x00A27E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 8u);                            /* 0x00A280 move.w #$8, -(a7) */
    push_long(m, r, 0x0061CD94u);                   /* 0x00A284 pea.l $d94(a3) */
    push_long(m, r, 0x0003187Bu);                   /* 0x00A288 pea.l $3187b.l */
    push_long(m, r, 0x0000A290u);                   /* 0x00A28E jsr (a2) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    r->a[7] += 0x1Eu;                               /* 0x00A290 lea.l $1e(a7), a7 */
    /* 0x00A294 bra.w $a34a -> 0x00A34A tst.b d3 (0) -> 0x00A34C beq.w $a298 */
    r->sr = (r->sr & 0xFF00u) | 0x04u;
    return yield_10f2(m, r, 0x0000A29Eu);           /* 0x00A298 jsr $10f2.l */
}

int Pb_008648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1;
    int rc;

    switch (r->pc) {
    case 0x008648u: goto L_008648;
    case 0x008712u: goto L_008712;
    case 0x008F02u: goto L_008F02;
    case 0x008F3Au: goto L_008F3A;
    default: return -1;
    }

L_008648:
    push_long(m, r, r->a[6]);                       /* 0x008648 link.w a6, #$ffa2 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x5Eu;

    r->a[7] -= 36u;                                 /* 0x00864C movem.l d2-d7/a2-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);
    wr32(m, r->a[7] + 32u, r->a[4]);

    r->a[2] = 0x0061C000u;                          /* 0x008650 movea.l #$61c000, a2 */
    r->a[3] = 0x0000A124u;                          /* 0x008656 movea.l #$a124, a3 */
    r->a[4] = 0x000318A4u;                          /* 0x00865C movea.l #$318a4, a4 */
    r->d[0] = 0x00000009u;                          /* 0x008662 moveq #$9, d0 */
    wr32(m, r->a[6] - 0x5Au, r->d[0]);              /* 0x008664 move.l d0, -$5a(a6) */
    r->d[5] = 0u;                                   /* 0x008668 moveq #$0, d5 */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x00866A moveq #$ff, d0 */
    wr32(m, r->a[6] - 0x56u, r->d[0]);              /* 0x00866C move.l d0, -$56(a6) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x008670 moveq #$ff, d0 */
    wr32(m, r->a[6] - 0x52u, r->d[0]);              /* 0x008672 move.l d0, -$52(a6) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x008676 moveq #$ff, d0 */
    wr32(m, r->a[6] - 0x4Eu, r->d[0]);              /* 0x008678 move.l d0, -$4e(a6) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x00867C moveq #$ff, d0 */
    wr32(m, r->a[6] - 0x4Au, r->d[0]);              /* 0x00867E move.l d0, -$4a(a6) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x008682 moveq #$ff, d0 */
    wr32(m, r->a[6] - 0x46u, r->d[0]);              /* 0x008684 move.l d0, -$46(a6) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x008688 moveq #$ff, d0 */
    wr32(m, r->a[6] - 0x42u, r->d[0]);              /* 0x00868A move.l d0, -$42(a6) */
    r->d[0] = 0x0000007Fu;                          /* 0x00868E moveq #$7f, d0 */
    wr32(m, r->a[6] - 0x3Au, r->d[0]);              /* 0x008690 move.l d0, -$3a(a6) */
    r->d[0] = 0x0000007Fu;                          /* 0x008694 moveq #$7f, d0 */
    wr32(m, r->a[6] - 0x36u, r->d[0]);              /* 0x008696 move.l d0, -$36(a6) */
    wr32(m, r->a[6] - 0x2Eu, 0u);                   /* 0x00869A clr.l -$2e(a6) */
    wr32(m, r->a[6] - 0x2Au, 0u);                   /* 0x00869E clr.l -$2a(a6) */
    wr16(m, r->a[6] - 0x08u, 0u);                   /* 0x0086A2 clr.w -$8(a6) */

    push_long(m, r, 0x000086ACu);                   /* 0x0086A6 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    push_long(m, r, 0x000086B2u);                   /* 0x0086AC jsr $a1c6.l */
    if ((rc = Pb_00A1C6(m, r)) < 0) return rc;
    push_word(m, r, 0u);                            /* 0x0086B2 clr.w -(a7) */
    push_long(m, r, 0x000086BAu);                   /* 0x0086B4 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    push_long(m, r, 0x000086C0u);                   /* 0x0086BA jsr $440a.l */
    if ((rc = Pb_00440A(m, r)) < 0) return rc;

    r->d[4] = 1u;                                   /* 0x0086C0 moveq #$1, d4 */
    r->d[3] = 1u;                                   /* 0x0086C2 moveq #$1, d3 */
    r->d[0] = (uint32_t)rd8(m, 0x004079F6u);        /* 0x0086C4..0x0086C6 moveq #$0, d0 ; move.b $4079f6.l, d0 */
    wr32(m, r->a[6] - 0x3Eu, r->d[0]);              /* 0x0086CC move.l d0, -$3e(a6) */
    r->d[0] = (uint32_t)rd8(m, 0x004079F7u);        /* 0x0086D0..0x0086D2 moveq #$0, d0 ; move.b $4079f7.l, d0 */
    r->d[0] += 0x80u;                               /* 0x0086D8 addi.l #$80, d0 */
    wr32(m, r->a[6] - 0x26u, r->d[0]);              /* 0x0086DE move.l d0, -$26(a6) */
    r->d[0] = (uint32_t)rd8(m, 0x004079F8u);        /* 0x0086E2..0x0086E4 moveq #$0, d0 ; move.b $4079f8.l, d0 */
    r->d[0] += 0x80u;                               /* 0x0086EA addi.l #$80, d0 */
    wr32(m, r->a[6] - 0x1Au, r->d[0]);              /* 0x0086F0 move.l d0, -$1a(a6) */

    push_long(m, r, 0x00031851u);                   /* 0x0086F4 pea.l $31851.l */
    push_word(m, r, 5u);                            /* 0x0086FA move.w #$5, -(a7) */
    push_long(m, r, r->a[2] + 0x9Eu);               /* 0x0086FE pea.l $9e(a2) */
    push_long(m, r, 0x00008704u);                   /* 0x008702 jsr (a3) */
    if ((rc = sub_00A124(m, r)) < 0) return rc;
    r->a[7] += 12u;                                 /* 0x008704 lea.l $c(a7), a7 */
    goto L_008ECC;                                  /* 0x008708 bra.w $8ecc */

L_008712:
    d0 = (uint32_t)rd8(m, 0x00407955u);             /* 0x008712 move.b $407955.l, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0x02u); /* 0x008718 andi.b #$2, d0 */
    if ((d0 & 0x02u) != 0u) {                       /* 0x00871C beq.b $8728 */
        r->d[5] += 1u;                              /* 0x00871E addq.l #$1, d5 */
        if ((int32_t)r->d[5] >= (int32_t)rd32(m, r->a[6] - 0x5Au)) { /* 0x008720..0x008724 */
            r->d[5] = 0u;                           /* 0x008726 moveq #$0, d5 */
        }
    }
    d0 = (uint32_t)rd8(m, 0x00407955u);             /* 0x008728 move.b $407955.l, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0x01u); /* 0x00872E andi.b #$1, d0 */
    if ((d0 & 0x01u) != 0u) {                       /* 0x008732 beq.b $873e */
        r->d[5] -= 1u;                              /* 0x008734 subq.l #$1, d5 */
        if ((int32_t)r->d[5] < 0) {                 /* 0x008736 bpl.b $873e */
            r->d[5] = 0xFFFFFFFFu + rd32(m, r->a[6] - 0x5Au); /* 0x008738..0x00873A */
        }
    }
    wr32(m, r->a[6] - 0x5Eu, 0u);                   /* 0x00873E clr.l -$5e(a6) */
    goto L_008E08;                                  /* 0x008742 bra.w $8e08 */

L_008746:
    if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) {      /* 0x008746..0x00874A cmp.l -$5e(a6), d5 ; bne */
        r->d[2] = 2u;                               /* 0x00874C moveq #$2, d2 */
        wr16(m, r->a[6] - 0x0Eu, 2u);               /* 0x00874E move.w #$2, -$e(a6) */
        wr8(m, r->a[6] - 0x02u, 0x3Eu);             /* 0x008754 move.b #$3e, -$2(a6) */
    } else {                                        /* 0x00875A bra.b $876a */
        r->d[2] = 8u;                               /* 0x00875C moveq #$8, d2 */
        wr16(m, r->a[6] - 0x0Eu, 5u);               /* 0x00875E move.w #$5, -$e(a6) */
        wr8(m, r->a[6] - 0x02u, 0x20u);             /* 0x008764 move.b #$20, -$2(a6) */
    }

    d0 = rd32(m, r->a[6] - 0x5Eu);                  /* 0x00876A move.l -$5e(a6), d0 */
    r->d[0] = d0;
    if (d0 <= 8u) {                                 /* 0x00876E..0x008770 subq.l #$8, d0 ; bhi.w $8e04 */
        switch (d0) {                               /* 0x008774..0x00877A */
        case 0u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x008790..0x008794 */
                push_word(m, r, 1u);                /* 0x008798 move.w #$1, -(a7) */
                push_word(m, r, rd16(m, 0x00407B54u)); /* 0x00879C move.w $407b54.l, -(a7) */
                push_word(m, r, 1u);                /* 0x0087A2 move.w #$1, -(a7) */
                push_word(m, r, (uint16_t)r->d[4]); /* 0x0087A6 move.w d4, -(a7) */
                r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x0087A8..0x0087AA */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x0087B0 move.w d0, -(a7) */
                push_long(m, r, 0x000087B8u);       /* 0x0087B2 jsr $a154.l */
                if ((rc = Pb_00A154(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x0087B8 lea.l $a(a7), a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x0087BC ext.l d0 */
                r->d[4] = r->d[0];                  /* 0x0087BE move.l d0, d4 */

                d1 = (uint32_t)rd8(m, 0x00407955u); /* 0x0087C0..0x0087C2 */
                d0 = d1 & 0x10u;                    /* 0x0087CA andi.w #$10, d0 */
                d1 &= 0x80u;                        /* 0x0087CE andi.w #$80, d1 */
                d0 |= d1;                           /* 0x0087D2 or.l d1, d0 */
                r->d[1] = d1;
                r->d[0] = d0;
                if (d0 != 0u) {                     /* 0x0087D4 beq.b $8830 */
                    d1 = rd32(m, r->a[6] - 0x56u);  /* 0x0087D6 move.l -$56(a6), d1 */
                    r->d[1] = d1;
                    r->d[0] = d1 + 1u;              /* 0x0087DA..0x0087DC */
                    if (r->d[0] != 0u) {            /* 0x0087DE beq.b $87ea */
                        push_word(m, r, (uint16_t)d1); /* 0x0087E0 move.w d1, -(a7) */
                        push_long(m, r, 0x000087E8u); /* 0x0087E2 jsr $3e00.l */
                        if ((rc = sub_003E00(m, r)) < 0) return rc;
                        r->a[7] += 2u;              /* 0x0087E8 addq.l #$2, a7 */
                    }
                    push_word(m, r, (uint16_t)r->d[4]); /* 0x0087EA move.w d4, -(a7) */
                    push_long(m, r, 0x000087F2u);   /* 0x0087EC jsr $3c72.l */
                    if ((rc = Pb_003C72(m, r)) < 0) return rc;
                    wr32(m, r->a[6] - 0x56u, r->d[4]); /* 0x0087F2 move.l d4, -$56(a6) */
                    r->d[0] = rd32(m, r->a[6] - 0x2Au); /* 0x0087F6 move.l -$2a(a6), d0 */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x0087FA move.w d0, -(a7) */
                    push_word(m, r, (uint16_t)r->d[4]); /* 0x0087FC move.w d4, -(a7) */
                    push_long(m, r, 0x00008804u);   /* 0x0087FE jsr $420e.l */
                    if ((rc = Pb_00420E(m, r)) < 0) return rc;
                    wr32(m, r->a[6] - 0x46u, rd32(m, r->a[6] - 0x2Au)); /* 0x008804 move.l -$2a(a6), -$46(a6) */
                    r->d[0] = rd32(m, r->a[6] - 0x22u); /* 0x00880A move.l -$22(a6), d0 */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x00880E move.w d0, -(a7) */
                    push_word(m, r, (uint16_t)r->d[4]); /* 0x008810 move.w d4, -(a7) */
                    push_long(m, r, 0x00008818u);   /* 0x008812 jsr $414e.l */
                    if ((rc = Pb_00414E(m, r)) < 0) return rc;
                    wr32(m, r->a[6] - 0x42u, rd32(m, r->a[6] - 0x22u)); /* 0x008818 move.l -$22(a6), -$42(a6) */
                    push_word(m, r, (uint16_t)r->d[7]); /* 0x00881E move.w d7, -(a7) */
                    push_word(m, r, (uint16_t)r->d[4]); /* 0x008820 move.w d4, -(a7) */
                    push_long(m, r, 0x00008828u);   /* 0x008822 jsr $40f0.l */
                    if ((rc = Pb_0040F0(m, r)) < 0) return rc;
                    r->a[7] += 14u;                 /* 0x008828 lea.l $e(a7), a7 */
                    wr32(m, r->a[6] - 0x4Eu, r->d[7]); /* 0x00882C move.l d7, -$4e(a6) */
                }
            }
            push_long(m, r, r->d[4]);               /* 0x008830 move.l d4, -(a7) */
            push_long(m, r, 0x000318E0u);           /* 0x008832 pea.l $318e0.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008838 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x18Eu);      /* 0x00883A pea.l $18e(a2) */
            push_long(m, r, 0x00008840u);           /* 0x00883E jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_long(m, r, r->d[4]);               /* 0x008840 move.l d4, -(a7) */
            push_long(m, r, 0x000318F3u);           /* 0x008842 pea.l $318f3.l */
            push_word(m, r, 5u);                    /* 0x008848 move.w #$5, -(a7) */
            push_long(m, r, r->a[2] + 0x7A6u);      /* 0x00884C pea.l $7a6(a2) */
            push_long(m, r, 0x00008852u);           /* 0x008850 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 28u;                         /* 0x008852 lea.l $1c(a7), a7 */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x008856..0x00885A */
            push_long(m, r, r->d[0]);               /* 0x00885C move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x00885E move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x008860 move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0x18Au);      /* 0x008864 pea.l $18a(a2) */
            goto L_008DFE;                          /* 0x008868 bra.w $8dfe */

        case 1u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x00886C..0x008870 */
                push_word(m, r, 1u);                /* 0x008872 move.w #$1, -(a7) */
                push_word(m, r, 0x3Fu);             /* 0x008876 move.w #$3f, -(a7) */
                push_word(m, r, 0u);                /* 0x00887A clr.w -(a7) */
                push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x3Eu)); /* 0x00887C..0x008880 */
                r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x008882..0x008884 */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x00888A move.w d0, -(a7) */
                push_long(m, r, 0x00008892u);       /* 0x00888C jsr $a154.l */
                if ((rc = Pb_00A154(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x008892 lea.l $a(a7), a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x008896 ext.l d0 */
                wr32(m, r->a[6] - 0x3Eu, r->d[0]);  /* 0x008898 move.l d0, -$3e(a6) */
            }
            push_long(m, r, 0x0003185Cu);           /* 0x00889C pea.l $3185c.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0088A2 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x2A8u);      /* 0x0088A4 pea.l $2a8(a2) */
            push_long(m, r, 0x000088AAu);           /* 0x0088A8 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_long(m, r, 0x000318F9u);           /* 0x0088AA pea.l $318f9.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0088B0 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x30Eu);      /* 0x0088B2 pea.l $30e(a2) */
            push_long(m, r, 0x000088B8u);           /* 0x0088B6 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0088B8 move.w d2, -(a7) */
            push_long(m, r, 8u);                    /* 0x0088BA pea.l $8.w */
            push_long(m, r, rd32(m, r->a[6] - 0x3Eu)); /* 0x0088BE move.l -$3e(a6), -(a7) */
            push_long(m, r, r->a[2] + 0x328u);      /* 0x0088C2 pea.l $328(a2) */
            push_long(m, r, 0x000088CCu);           /* 0x0088C6 jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            push_long(m, r, rd32(m, r->a[6] - 0x3Eu)); /* 0x0088CC move.l -$3e(a6), -(a7) */
            push_long(m, r, 0x000318C0u);           /* 0x0088D0 pea.l $318c0.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0088D6 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x338u);      /* 0x0088D8 pea.l $338(a2) */
            push_long(m, r, 0x000088DEu);           /* 0x0088DC jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 48u;                         /* 0x0088DE lea.l $30(a7), a7 */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x0088E2..0x0088E6 */
            push_long(m, r, r->d[0]);               /* 0x0088E8 move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x0088EA move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x0088EC move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0x30Au);      /* 0x0088F0 pea.l $30a(a2) */
            goto L_008DFE;                          /* 0x0088F4 bra.w $8dfe */

        case 2u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x0088F8..0x0088FC */
                push_word(m, r, 1u);                /* 0x0088FE move.w #$1, -(a7) */
                push_word(m, r, 0x7Fu);             /* 0x008902 move.w #$7f, -(a7) */
                push_word(m, r, 0u);                /* 0x008906 clr.w -(a7) */
                push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x2Eu)); /* 0x008908..0x00890C */
                r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x00890E..0x008910 */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x008916 move.w d0, -(a7) */
                push_long(m, r, 0x0000891Eu);       /* 0x008918 jsr $a154.l */
                if ((rc = Pb_00A154(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x00891E lea.l $a(a7), a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x008922 ext.l d0 */
                wr32(m, r->a[6] - 0x2Eu, r->d[0]);  /* 0x008924 move.l d0, -$2e(a6) */
            }
            push_long(m, r, 0x0003185Cu);           /* 0x008928 pea.l $3185c.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x00892E move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x428u);      /* 0x008930 pea.l $428(a2) */
            push_long(m, r, 0x00008936u);           /* 0x008934 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_long(m, r, 0x00031907u);           /* 0x008936 pea.l $31907.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x00893C move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x48Eu);      /* 0x00893E pea.l $48e(a2) */
            push_long(m, r, 0x00008944u);           /* 0x008942 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 20u;                         /* 0x008944 lea.l $14(a7), a7 */
            d0 = rd32(m, r->a[6] - 0x2Eu);          /* 0x008948 move.l -$2e(a6), d0 */
            if ((int32_t)d0 < 0) {                  /* 0x00894C bpl.b $8950 */
                d0 += 1u;                           /* 0x00894E addq.l #$1, d0 */
            }
            r->d[0] = (uint32_t)((int32_t)d0 >> 1); /* 0x008950 asr.l #$1, d0 */
            wr32(m, r->a[6] - 0x2Au, r->d[0]);      /* 0x008952 move.l d0, -$2a(a6) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008956 move.w d2, -(a7) */
            push_long(m, r, 8u);                    /* 0x008958 pea.l $8.w */
            push_long(m, r, rd32(m, r->a[6] - 0x2Au)); /* 0x00895C move.l -$2a(a6), -(a7) */
            push_long(m, r, r->a[2] + 0x4A8u);      /* 0x008960 pea.l $4a8(a2) */
            push_long(m, r, 0x0000896Au);           /* 0x008964 jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            wr32(m, r->a[6] - 0x2Au, rd32(m, r->a[6] - 0x2Eu)); /* 0x00896A move.l -$2e(a6), -$2a(a6) */
            push_long(m, r, rd32(m, r->a[6] - 0x2Au)); /* 0x008970 move.l -$2a(a6), -(a7) */
            push_long(m, r, 0x000318C0u);           /* 0x008974 pea.l $318c0.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x00897A move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x4B8u);      /* 0x00897C pea.l $4b8(a2) */
            push_long(m, r, 0x00008982u);           /* 0x008980 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 28u;                         /* 0x008982 lea.l $1c(a7), a7 */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x008986..0x00898A */
            push_long(m, r, r->d[0]);               /* 0x00898C move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x00898E move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x008990 move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0x48Au);      /* 0x008994 pea.l $48a(a2) */
            goto L_008DFE;                          /* 0x008998 bra.w $8dfe */

        case 3u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x00899C..0x0089A0 */
                push_word(m, r, 1u);                /* 0x0089A2 move.w #$1, -(a7) */
                push_word(m, r, 0xFFu);             /* 0x0089A6 move.w #$ff, -(a7) */
                push_word(m, r, 0u);                /* 0x0089AA clr.w -(a7) */
                push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x26u)); /* 0x0089AC..0x0089B0 */
                r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x0089B2..0x0089B4 */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x0089BA move.w d0, -(a7) */
                push_long(m, r, 0x000089C2u);       /* 0x0089BC jsr $a154.l */
                if ((rc = Pb_00A154(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x0089C2 lea.l $a(a7), a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x0089C6 ext.l d0 */
                wr32(m, r->a[6] - 0x26u, r->d[0]);  /* 0x0089C8 move.l d0, -$26(a6) */
            }
            push_long(m, r, 0x00031915u);           /* 0x0089CC pea.l $31915.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0089D2 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x5A8u);      /* 0x0089D4 pea.l $5a8(a2) */
            push_long(m, r, 0x000089DAu);           /* 0x0089D8 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_long(m, r, 0x0003191Eu);           /* 0x0089DA pea.l $3191e.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0089E0 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x60Eu);      /* 0x0089E2 pea.l $60e(a2) */
            push_long(m, r, 0x000089E8u);           /* 0x0089E6 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 20u;                         /* 0x0089E8 lea.l $14(a7), a7 */
            d0 = rd32(m, r->a[6] - 0x26u);          /* 0x0089EC move.l -$26(a6), d0 */
            if ((int32_t)d0 < 0) {                  /* 0x0089F0 bpl.b $89f4 */
                d0 += 3u;                           /* 0x0089F2 addq.l #$3, d0 */
            }
            r->d[0] = (uint32_t)((int32_t)d0 >> 2); /* 0x0089F4 asr.l #$2, d0 */
            wr32(m, r->a[6] - 0x22u, r->d[0]);      /* 0x0089F6 move.l d0, -$22(a6) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0089FA move.w d2, -(a7) */
            push_long(m, r, 8u);                    /* 0x0089FC pea.l $8.w */
            push_long(m, r, rd32(m, r->a[6] - 0x22u)); /* 0x008A00 move.l -$22(a6), -(a7) */
            push_long(m, r, r->a[2] + 0x628u);      /* 0x008A04 pea.l $628(a2) */
            push_long(m, r, 0x00008A0Eu);           /* 0x008A08 jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x008A0E lea.l $e(a7), a7 */
            d0 = 0xFFFFFF80u + rd32(m, r->a[6] - 0x26u); /* 0x008A12..0x008A14 moveq #$80, d0 ; add.l -$26(a6), d0 */
            wr32(m, r->a[6] - 0x1Eu, d0);           /* 0x008A18 move.l d0, -$1e(a6) */
            wr32(m, r->a[6] - 0x22u, d0);           /* 0x008A1C move.l d0, -$22(a6) */
            if ((int32_t)rd32(m, r->a[6] - 0x1Eu) < 0) { /* 0x008A20..0x008A24 */
                wr32(m, r->a[6] - 0x1Eu, rd32(m, r->a[6] - 0x1Eu) + 0x100u); /* 0x008A26 addi.l #$100, -$1e(a6) */
            }
            push_long(m, r, rd32(m, r->a[6] - 0x1Eu)); /* 0x008A2E move.l -$1e(a6), -(a7) */
            push_long(m, r, 0x000318C0u);           /* 0x008A32 pea.l $318c0.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008A38 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x638u);      /* 0x008A3A pea.l $638(a2) */
            push_long(m, r, 0x00008A40u);           /* 0x008A3E jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x008A40 lea.l $e(a7), a7 */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x008A44..0x008A48 */
            push_long(m, r, r->d[0]);               /* 0x008A4A move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x008A4C move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x008A4E move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0x60Au);      /* 0x008A52 pea.l $60a(a2) */
            goto L_008DFE;                          /* 0x008A56 bra.w $8dfe */

        case 4u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x008A5A..0x008A5E */
                push_word(m, r, 1u);                /* 0x008A60 move.w #$1, -(a7) */
                push_word(m, r, 0x7Fu);             /* 0x008A64 move.w #$7f, -(a7) */
                push_word(m, r, 0u);                /* 0x008A68 clr.w -(a7) */
                push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x3Au)); /* 0x008A6A..0x008A6E */
                r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x008A70..0x008A72 */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x008A78 move.w d0, -(a7) */
                push_long(m, r, 0x00008A80u);       /* 0x008A7A jsr $a154.l */
                if ((rc = Pb_00A154(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x008A80 lea.l $a(a7), a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x008A84 ext.l d0 */
                wr32(m, r->a[6] - 0x3Au, r->d[0]);  /* 0x008A86 move.l d0, -$3a(a6) */
            }
            push_long(m, r, r->d[4]);               /* 0x008A8A move.l d4, -(a7) */
            push_long(m, r, 0x0003192Cu);           /* 0x008A8C pea.l $3192c.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008A92 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x78Eu);      /* 0x008A94 pea.l $78e(a2) */
            push_long(m, r, 0x00008A9Au);           /* 0x008A98 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_long(m, r, 0x0003185Cu);           /* 0x008A9A pea.l $3185c.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008AA0 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x828u);      /* 0x008AA2 pea.l $828(a2) */
            push_long(m, r, 0x00008AA8u);           /* 0x008AA6 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_long(m, r, 0x00031940u);           /* 0x008AA8 pea.l $31940.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008AAE move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x88Eu);      /* 0x008AB0 pea.l $88e(a2) */
            push_long(m, r, 0x00008AB6u);           /* 0x008AB4 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 34u;                         /* 0x008AB6 lea.l $22(a7), a7 */
            d0 = rd32(m, r->a[6] - 0x3Au);          /* 0x008ABA move.l -$3a(a6), d0 */
            if ((int32_t)d0 < 0) {                  /* 0x008ABE bpl.b $8ac2 */
                d0 += 1u;                           /* 0x008AC0 addq.l #$1, d0 (no capture reaches it yet, not counted) */
            }
            r->d[0] = (uint32_t)((int32_t)d0 >> 1); /* 0x008AC2 asr.l #$1, d0 */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008AC4 move.w d2, -(a7) */
            push_long(m, r, 8u);                    /* 0x008AC6 pea.l $8.w */
            push_long(m, r, r->d[0]);               /* 0x008ACA move.l d0, -(a7) */
            push_long(m, r, r->a[2] + 0x8A8u);      /* 0x008ACC pea.l $8a8(a2) */
            push_long(m, r, 0x00008AD6u);           /* 0x008AD0 jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            r->d[7] = rd32(m, r->a[6] - 0x3Au);     /* 0x008AD6 move.l -$3a(a6), d7 */
            push_long(m, r, r->d[7]);               /* 0x008ADA move.l d7, -(a7) */
            push_long(m, r, 0x000318C0u);           /* 0x008ADC pea.l $318c0.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008AE2 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0x8B8u);      /* 0x008AE4 pea.l $8b8(a2) */
            push_long(m, r, 0x00008AEAu);           /* 0x008AE8 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 28u;                         /* 0x008AEA lea.l $1c(a7), a7 */
            wr16(m, r->a[6] - 0x0Cu, (uint16_t)r->d[2]); /* 0x008AEE move.w d2, -$c(a6) */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x008AF2..0x008AF6 */
            push_long(m, r, r->d[0]);               /* 0x008AF8 move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x008AFA move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x008AFC move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0x88Au);      /* 0x008B00 pea.l $88a(a2) */
            goto L_008DFE;                          /* 0x008B04 bra.w $8dfe */

        case 5u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x008B08..0x008B0C */
                push_word(m, r, 1u);                /* 0x008B10 move.w #$1, -(a7) */
                push_word(m, r, rd16(m, 0x00407B54u)); /* 0x008B14 move.w $407b54.l, -(a7) */
                push_word(m, r, 1u);                /* 0x008B1A move.w #$1, -(a7) */
                push_word(m, r, (uint16_t)r->d[3]); /* 0x008B1E move.w d3, -(a7) */
                r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x008B20..0x008B22 */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x008B28 move.w d0, -(a7) */
                push_long(m, r, 0x00008B30u);       /* 0x008B2A jsr $a154.l */
                if ((rc = Pb_00A154(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x008B30 lea.l $a(a7), a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x008B34 ext.l d0 */
                r->d[3] = r->d[0];                  /* 0x008B36 move.l d0, d3 */

                d1 = (uint32_t)rd8(m, 0x00407955u); /* 0x008B38..0x008B3A */
                d0 = d1 & 0x10u;                    /* 0x008B42 andi.w #$10, d0 */
                d1 &= 0x80u;                        /* 0x008B46 andi.w #$80, d1 */
                d0 |= d1;                           /* 0x008B4A or.l d1, d0 */
                r->d[1] = d1;
                r->d[0] = d0;
                if (d0 != 0u && r->d[4] != r->d[3]) { /* 0x008B4C..0x008B52 */
                    d1 = rd32(m, r->a[6] - 0x52u);  /* 0x008B54 move.l -$52(a6), d1 */
                    r->d[1] = d1;
                    r->d[0] = d1 + 1u;              /* 0x008B58..0x008B5A */
                    if (r->d[0] != 0u) {            /* 0x008B5C beq.b $8b68 */
                        push_word(m, r, (uint16_t)d1); /* 0x008B5E move.w d1, -(a7) */
                        push_long(m, r, 0x00008B66u); /* 0x008B60 jsr $3e00.l */
                        if ((rc = sub_003E00(m, r)) < 0) return rc;
                        r->a[7] += 2u;              /* 0x008B66 addq.l #$2, a7 */
                    }
                    push_word(m, r, (uint16_t)r->d[3]); /* 0x008B68 move.w d3, -(a7) */
                    push_long(m, r, 0x00008B70u);   /* 0x008B6A jsr $3c72.l */
                    if ((rc = Pb_003C72(m, r)) < 0) return rc;
                    wr32(m, r->a[6] - 0x52u, r->d[3]); /* 0x008B70 move.l d3, -$52(a6) */
                    r->d[0] = rd32(m, r->a[6] - 0x2Au); /* 0x008B74 move.l -$2a(a6), d0 */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x008B78 move.w d0, -(a7) */
                    push_word(m, r, (uint16_t)r->d[3]); /* 0x008B7A move.w d3, -(a7) */
                    push_long(m, r, 0x00008B82u);   /* 0x008B7C jsr $420e.l */
                    if ((rc = Pb_00420E(m, r)) < 0) return rc;
                    wr32(m, r->a[6] - 0x46u, rd32(m, r->a[6] - 0x2Au)); /* 0x008B82 move.l -$2a(a6), -$46(a6) */
                    r->d[0] = rd32(m, r->a[6] - 0x22u); /* 0x008B88 move.l -$22(a6), d0 */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x008B8C move.w d0, -(a7) */
                    push_word(m, r, (uint16_t)r->d[3]); /* 0x008B8E move.w d3, -(a7) */
                    push_long(m, r, 0x00008B96u);   /* 0x008B90 jsr $414e.l */
                    if ((rc = Pb_00414E(m, r)) < 0) return rc;
                    wr32(m, r->a[6] - 0x42u, rd32(m, r->a[6] - 0x22u)); /* 0x008B96 move.l -$22(a6), -$42(a6) */
                    push_word(m, r, (uint16_t)r->d[6]); /* 0x008B9C move.w d6, -(a7) */
                    push_word(m, r, (uint16_t)r->d[3]); /* 0x008B9E move.w d3, -(a7) */
                    push_long(m, r, 0x00008BA6u);   /* 0x008BA0 jsr $40f0.l */
                    if ((rc = Pb_0040F0(m, r)) < 0) return rc;
                    r->a[7] += 14u;                 /* 0x008BA6 lea.l $e(a7), a7 */
                    wr32(m, r->a[6] - 0x4Eu, r->d[6]); /* 0x008BAA move.l d6, -$4e(a6) */
                }
            }
            push_long(m, r, r->d[3]);               /* 0x008BAE move.l d3, -(a7) */
            push_long(m, r, 0x0003194Eu);           /* 0x008BB0 pea.l $3194e.l */
            push_word(m, r, rd16(m, r->a[6] - 0x0Eu)); /* 0x008BB6 move.w -$e(a6), -(a7) */
            push_long(m, r, r->a[2] + 0x98Eu);      /* 0x008BBA pea.l $98e(a2) */
            push_long(m, r, 0x00008BC0u);           /* 0x008BBE jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x008BC0 lea.l $e(a7), a7 */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x008BC4..0x008BC8 */
            push_long(m, r, r->d[0]);               /* 0x008BCA move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x008BCC move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x008BCE move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0x98Au);      /* 0x008BD2 pea.l $98a(a2) */
            goto L_008DFE;                          /* 0x008BD6 bra.w $8dfe */

        case 6u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x008BDA..0x008BDE */
                push_word(m, r, 1u);                /* 0x008BE0 move.w #$1, -(a7) */
                push_word(m, r, 0x7Fu);             /* 0x008BE4 move.w #$7f, -(a7) */
                push_word(m, r, 0u);                /* 0x008BE8 clr.w -(a7) */
                push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x36u)); /* 0x008BEA..0x008BEE */
                r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x008BF0..0x008BF2 */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x008BF8 move.w d0, -(a7) */
                push_long(m, r, 0x00008C00u);       /* 0x008BFA jsr $a154.l */
                if ((rc = Pb_00A154(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x008C00 lea.l $a(a7), a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x008C04 ext.l d0 */
                wr32(m, r->a[6] - 0x36u, r->d[0]);  /* 0x008C06 move.l d0, -$36(a6) */
            }
            push_long(m, r, 0x0003185Cu);           /* 0x008C0A pea.l $3185c.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008C10 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0xA28u);      /* 0x008C12 pea.l $a28(a2) */
            push_long(m, r, 0x00008C18u);           /* 0x008C16 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_long(m, r, 0x00031940u);           /* 0x008C18 pea.l $31940.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008C1E move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0xA8Eu);      /* 0x008C20 pea.l $a8e(a2) */
            push_long(m, r, 0x00008C26u);           /* 0x008C24 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 20u;                         /* 0x008C26 lea.l $14(a7), a7 */
            d0 = rd32(m, r->a[6] - 0x36u);          /* 0x008C2A move.l -$36(a6), d0 */
            if ((int32_t)d0 < 0) {                  /* 0x008C2E bpl.b $8c32 */
                d0 += 1u;                           /* 0x008C30 addq.l #$1, d0 (no capture reaches it yet, not counted) */
            }
            r->d[0] = (uint32_t)((int32_t)d0 >> 1); /* 0x008C32 asr.l #$1, d0 */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008C34 move.w d2, -(a7) */
            push_long(m, r, 8u);                    /* 0x008C36 pea.l $8.w */
            push_long(m, r, r->d[0]);               /* 0x008C3A move.l d0, -(a7) */
            push_long(m, r, r->a[2] + 0xAA8u);      /* 0x008C3C pea.l $aa8(a2) */
            push_long(m, r, 0x00008C46u);           /* 0x008C40 jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            r->d[6] = rd32(m, r->a[6] - 0x36u);     /* 0x008C46 move.l -$36(a6), d6 */
            push_long(m, r, r->d[6]);               /* 0x008C4A move.l d6, -(a7) */
            push_long(m, r, 0x000318C0u);           /* 0x008C4C pea.l $318c0.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008C52 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0xAB8u);      /* 0x008C54 pea.l $ab8(a2) */
            push_long(m, r, 0x00008C5Au);           /* 0x008C58 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 28u;                         /* 0x008C5A lea.l $1c(a7), a7 */
            wr16(m, r->a[6] - 0x0Au, (uint16_t)r->d[2]); /* 0x008C5E move.w d2, -$a(a6) */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x008C62..0x008C66 */
            push_long(m, r, r->d[0]);               /* 0x008C68 move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x008C6A move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x008C6C move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0xA8Au);      /* 0x008C70 pea.l $a8a(a2) */
            goto L_008DFE;                          /* 0x008C74 bra.w $8dfe */

        case 7u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x008C78..0x008C7C */
                push_word(m, r, 1u);                /* 0x008C7E move.w #$1, -(a7) */
                push_word(m, r, 0xFFu);             /* 0x008C82 move.w #$ff, -(a7) */
                push_word(m, r, 0u);                /* 0x008C86 clr.w -(a7) */
                push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x1Au)); /* 0x008C88..0x008C8C */
                r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x008C8E..0x008C90 */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x008C96 move.w d0, -(a7) */
                push_long(m, r, 0x00008C9Eu);       /* 0x008C98 jsr $a154.l */
                if ((rc = Pb_00A154(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x008C9E lea.l $a(a7), a7 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x008CA2 ext.l d0 */
                wr32(m, r->a[6] - 0x1Au, r->d[0]);  /* 0x008CA4 move.l d0, -$1a(a6) */
            }
            push_long(m, r, 0x00031962u);           /* 0x008CA8 pea.l $31962.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008CAE move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0xBA8u);      /* 0x008CB0 pea.l $ba8(a2) */
            push_long(m, r, 0x00008CB6u);           /* 0x008CB4 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            push_long(m, r, 0x0003196Bu);           /* 0x008CB6 pea.l $3196b.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008BBC move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0xC0Eu);      /* 0x008CBE pea.l $c0e(a2) */
            push_long(m, r, 0x00008CC4u);           /* 0x008CC2 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 20u;                         /* 0x008CC4 lea.l $14(a7), a7 */
            d0 = rd32(m, r->a[6] - 0x1Au);          /* 0x008CC8 move.l -$1a(a6), d0 */
            if ((int32_t)d0 < 0) {                  /* 0x008CCC bpl.b $8cd0 */
                d0 += 3u;                           /* 0x008CCE addq.l #$3, d0 */
            }
            r->d[0] = (uint32_t)((int32_t)d0 >> 2); /* 0x008CD0 asr.l #$2, d0 */
            wr32(m, r->a[6] - 0x16u, r->d[0]);      /* 0x008CD2 move.l d0, -$16(a6) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008CD6 move.w d2, -(a7) */
            push_long(m, r, 8u);                    /* 0x008CD8 pea.l $8.w */
            push_long(m, r, rd32(m, r->a[6] - 0x16u)); /* 0x008CDC move.l -$16(a6), -(a7) */
            push_long(m, r, r->a[2] + 0xC28u);      /* 0x008CE0 pea.l $c28(a2) */
            push_long(m, r, 0x00008CEAu);           /* 0x008CE4 jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x008CEA lea.l $e(a7), a7 */
            d0 = 0xFFFFFF80u + rd32(m, r->a[6] - 0x1Au); /* 0x008CEE..0x008CF0 */
            wr32(m, r->a[6] - 0x12u, d0);           /* 0x008CF4 move.l d0, -$12(a6) */
            wr32(m, r->a[6] - 0x16u, d0);           /* 0x008CF8 move.l d0, -$16(a6) */
            if ((int32_t)rd32(m, r->a[6] - 0x12u) < 0) { /* 0x008CFC..0x008D00 */
                wr32(m, r->a[6] - 0x12u, rd32(m, r->a[6] - 0x12u) + 0x100u); /* 0x008D02 addi.l #$100, -$12(a6) */
                r->d[7] += rd32(m, r->a[6] - 0x16u); /* 0x008D0A add.l -$16(a6), d7 */
                if ((int32_t)r->d[7] < 0) {         /* 0x008D0E bpl.b $8d1c */
                    r->d[7] = 0u;                   /* 0x008D10 moveq #$0, d7 */
                }
            } else {                                /* 0x008D12 bra.b $8d1c */
                r->d[6] -= rd32(m, r->a[6] - 0x16u); /* 0x008D14 sub.l -$16(a6), d6 */
                if ((int32_t)r->d[6] < 0) {         /* 0x008D18 bpl.b $8d1c */
                    r->d[6] = 0u;                   /* 0x008D1A moveq #$0, d6 */
                }
            }
            push_long(m, r, rd32(m, r->a[6] - 0x12u)); /* 0x008D1C move.l -$12(a6), -(a7) */
            push_long(m, r, 0x000318C0u);           /* 0x008D20 pea.l $318c0.l */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x008D26 move.w d2, -(a7) */
            push_long(m, r, r->a[2] + 0xC38u);      /* 0x008D28 pea.l $c38(a2) */
            push_long(m, r, 0x00008D2Eu);           /* 0x008D2C jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x008D2E lea.l $e(a7), a7 */
            d0 = r->d[7];                           /* 0x008D32 move.l d7, d0 */
            if ((int32_t)d0 < 0) {                  /* 0x008D34 bpl.b $8d38 */
                d0 += 1u;                           /* 0x008D36 addq.l #$1, d0 (no capture reaches it yet, not counted) */
            }
            r->d[0] = (uint32_t)((int32_t)d0 >> 1); /* 0x008D38 asr.l #$1, d0 */
            wr32(m, r->a[6] - 0x32u, r->d[0]);      /* 0x008D3A move.l d0, -$32(a6) */
            push_word(m, r, rd16(m, r->a[6] - 0x0Cu)); /* 0x008D3E move.w -$c(a6), -(a7) */
            push_long(m, r, 8u);                    /* 0x008D42 pea.l $8.w */
            push_long(m, r, rd32(m, r->a[6] - 0x32u)); /* 0x008D46 move.l -$32(a6), -(a7) */
            push_long(m, r, r->a[2] + 0x8A8u);      /* 0x008D4A pea.l $8a8(a2) */
            push_long(m, r, 0x00008D54u);           /* 0x008D4E jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            push_long(m, r, r->d[7]);               /* 0x008D54 move.l d7, -(a7) */
            push_long(m, r, 0x000318C0u);           /* 0x008D56 pea.l $318c0.l */
            push_word(m, r, rd16(m, r->a[6] - 0x0Cu)); /* 0x008D5C move.w -$c(a6), -(a7) */
            push_long(m, r, r->a[2] + 0x8B8u);      /* 0x008D60 pea.l $8b8(a2) */
            push_long(m, r, 0x00008D66u);           /* 0x008D64 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 28u;                         /* 0x008D66 lea.l $1c(a7), a7 */
            d0 = r->d[6];                           /* 0x008D6A move.l d6, d0 */
            if ((int32_t)d0 < 0) {                  /* 0x008D6C bpl.b $8d70 */
                d0 += 1u;                           /* 0x008D6E addq.l #$1, d0 (no capture reaches it yet, not counted) */
            }
            r->d[0] = (uint32_t)((int32_t)d0 >> 1); /* 0x008D70 asr.l #$1, d0 */
            wr32(m, r->a[6] - 0x32u, r->d[0]);      /* 0x008D72 move.l d0, -$32(a6) */
            push_word(m, r, rd16(m, r->a[6] - 0x0Au)); /* 0x008D76 move.w -$a(a6), -(a7) */
            push_long(m, r, 8u);                    /* 0x008D7A pea.l $8.w */
            push_long(m, r, rd32(m, r->a[6] - 0x32u)); /* 0x008D7E move.l -$32(a6), -(a7) */
            push_long(m, r, r->a[2] + 0xAA8u);      /* 0x008D82 pea.l $aa8(a2) */
            push_long(m, r, 0x00008D8Cu);           /* 0x008D86 jsr $a1e0.l */
            if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
            push_long(m, r, r->d[6]);               /* 0x008D8C move.l d6, -(a7) */
            push_long(m, r, 0x000318C0u);           /* 0x008D8E pea.l $318c0.l */
            push_word(m, r, rd16(m, r->a[6] - 0x0Au)); /* 0x008D94 move.w -$a(a6), -(a7) */
            push_long(m, r, r->a[2] + 0xAB8u);      /* 0x008D98 pea.l $ab8(a2) */
            push_long(m, r, 0x00008D9Eu);           /* 0x008D9C jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 28u;                         /* 0x008D9E lea.l $1c(a7), a7 */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x008DA2..0x008DA6 */
            push_long(m, r, r->d[0]);               /* 0x008DA8 move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x008DAA move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x008DAC move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0xC0Au);      /* 0x008DB0 pea.l $c0a(a2) */
            goto L_008DFE;                          /* 0x008DB4 bra.b $8dfe */

        case 8u:
            if (r->d[5] == rd32(m, r->a[6] - 0x5Eu)) { /* 0x008DB6..0x008DBA */
                d1 = (uint32_t)rd8(m, 0x00407955u); /* 0x008DBC..0x008BBE */
                d0 = d1 & 0x10u;                    /* 0x008DC6 andi.w #$10, d0 */
                d1 &= 0x80u;                        /* 0x008DCA andi.w #$80, d1 */
                d0 |= d1;                           /* 0x008DCE or.l d1, d0 */
                r->d[1] = d1;
                r->d[0] = d0;
                if (d0 != 0u) {                     /* 0x008DD0 beq.b $8dd8 */
                    wr16(m, r->a[6] - 0x08u, 1u);   /* 0x008DD2 move.w #$1, -$8(a6) */
                }
            }
            push_long(m, r, 0x000318C8u);           /* 0x008DD8 pea.l $318c8.l */
            push_word(m, r, rd16(m, r->a[6] - 0x0Eu)); /* 0x008DDE move.w -$e(a6), -(a7) */
            push_long(m, r, r->a[2] + 0xD8Eu);      /* 0x008DE2 pea.l $d8e(a2) */
            push_long(m, r, 0x00008DE8u);           /* 0x008DE6 jsr (a3) */
            if ((rc = sub_00A124(m, r)) < 0) return rc;
            r->a[7] += 10u;                         /* 0x008DE8 lea.l $a(a7), a7 */
            r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 0x02u); /* 0x008DEC..0x008DF0 */
            push_long(m, r, r->d[0]);               /* 0x008DF2 move.l d0, -(a7) */
            push_long(m, r, r->a[4]);               /* 0x008DF4 move.l a4, -(a7) */
            push_word(m, r, 8u);                    /* 0x008DF6 move.w #$8, -(a7) */
            push_long(m, r, r->a[2] + 0xD8Au);      /* 0x008DFA pea.l $d8a(a2) */
            goto L_008DFE;
        }
    } else {
        goto L_008E04;
    }

L_008DFE:
    push_long(m, r, 0x00008E00u);                   /* 0x008DFE jsr (a3) */
    if ((rc = sub_00A124(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x008E00 lea.l $e(a7), a7 */

L_008E04:
    wr32(m, r->a[6] - 0x5Eu, rd32(m, r->a[6] - 0x5Eu) + 1u); /* 0x008E04 addq.l #$1, -$5e(a6) */

L_008E08:
    d0 = rd32(m, r->a[6] - 0x5Eu);                  /* 0x008E08 move.l -$5e(a6), d0 */
    r->d[0] = d0;
    if ((int32_t)d0 < (int32_t)rd32(m, r->a[6] - 0x5Au)) { /* 0x008E0C..0x008E10 cmp.l -$5a(a6), d0 ; blt */
        goto L_008746;
    }

    d0 = rd32(m, r->a[6] - 0x3Eu);                  /* 0x008E14 move.l -$3e(a6), d0 */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                  /* 0x008E18 move.w d0, -(a7) */
    push_word(m, r, (uint16_t)d0);                  /* 0x008E1A move.w d0, -(a7) */
    push_word(m, r, (uint16_t)d0);                  /* 0x008E1C move.w d0, -(a7) */
    push_word(m, r, (uint16_t)d0);                  /* 0x008E1E move.w d0, -(a7) */
    push_long(m, r, 0x00008E26u);                   /* 0x008E20 jsr $3faa.l */
    if ((rc = Pb_003FAA(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x008E26 addq.l #$8, a7 */

    d0 = rd32(m, r->a[6] - 0x46u);                  /* 0x008E28 move.l -$46(a6), d0 */
    r->d[0] = d0;
    if (d0 != rd32(m, r->a[6] - 0x2Au)) {           /* 0x008E2C..0x008E30 cmp.l -$2a(a6), d0 ; beq */
        if (r->d[3] != 0u && r->d[3] != r->d[4]) {  /* 0x008E32..0x008E38 */
            r->d[0] = rd32(m, r->a[6] - 0x2Au);     /* 0x008E3A move.l -$2a(a6), d0 */
            push_word(m, r, (uint16_t)r->d[0]);     /* 0x008E3E move.w d0, -(a7) */
            push_word(m, r, (uint16_t)r->d[3]);     /* 0x008E40 move.w d3, -(a7) */
            push_long(m, r, 0x00008E48u);           /* 0x008E42 jsr $420e.l */
            if ((rc = Pb_00420E(m, r)) < 0) return rc;
            r->a[7] += 4u;                          /* 0x008E48 addq.l #$4, a7 */
        }
        r->d[0] = rd32(m, r->a[6] - 0x2Au);         /* 0x008E4A move.l -$2a(a6), d0 */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x008E4E move.w d0, -(a7) */
        push_word(m, r, (uint16_t)r->d[4]);         /* 0x008E50 move.w d4, -(a7) */
        push_long(m, r, 0x00008E58u);               /* 0x008E52 jsr $420e.l */
        if ((rc = Pb_00420E(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x008E58 addq.l #$4, a7 */
        wr32(m, r->a[6] - 0x46u, rd32(m, r->a[6] - 0x2Au)); /* 0x008E5A move.l -$2a(a6), -$46(a6) */
    }

    d0 = rd32(m, r->a[6] - 0x42u);                  /* 0x008E60 move.l -$42(a6), d0 */
    r->d[0] = d0;
    if (d0 != rd32(m, r->a[6] - 0x22u)) {           /* 0x008E64..0x008E68 cmp.l -$22(a6), d0 ; beq */
        if (r->d[3] != 0u && r->d[3] != r->d[4]) {  /* 0x008E6A..0x008E70 */
            r->d[0] = rd32(m, r->a[6] - 0x22u);     /* 0x008E72 move.l -$22(a6), d0 */
            push_word(m, r, (uint16_t)r->d[0]);     /* 0x008E76 move.w d0, -(a7) */
            push_word(m, r, (uint16_t)r->d[3]);     /* 0x008E78 move.w d3, -(a7) */
            push_long(m, r, 0x00008E80u);           /* 0x008E7A jsr $414e.l */
            if ((rc = Pb_00414E(m, r)) < 0) return rc;
            r->a[7] += 4u;                          /* 0x008E80 addq.l #$4, a7 */
        }
        r->d[0] = rd32(m, r->a[6] - 0x22u);         /* 0x008E82 move.l -$22(a6), d0 */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x008E86 move.w d0, -(a7) */
        push_word(m, r, (uint16_t)r->d[4]);         /* 0x008E88 move.w d4, -(a7) */
        push_long(m, r, 0x00008E90u);               /* 0x008E8A jsr $414e.l */
        if ((rc = Pb_00414E(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x008E90 addq.l #$4, a7 */
        wr32(m, r->a[6] - 0x42u, rd32(m, r->a[6] - 0x22u)); /* 0x008E92 move.l -$22(a6), -$42(a6) */
    }

    if (r->d[7] != rd32(m, r->a[6] - 0x4Eu)) {      /* 0x008E98..0x008E9C cmp.l -$4e(a6), d7 ; beq */
        push_word(m, r, (uint16_t)r->d[7]);         /* 0x008E9E move.w d7, -(a7) */
        push_word(m, r, (uint16_t)r->d[4]);         /* 0x008EA0 move.w d4, -(a7) */
        push_long(m, r, 0x00008EA8u);               /* 0x008EA2 jsr $40f0.l */
        if ((rc = Pb_0040F0(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x008EA8 addq.l #$4, a7 */
        wr32(m, r->a[6] - 0x4Eu, r->d[7]);          /* 0x008EAA move.l d7, -$4e(a6) */
    }

    if (r->d[6] != rd32(m, r->a[6] - 0x4Au)) {      /* 0x008EAE..0x008EB2 cmp.l -$4a(a6), d6 ; beq */
        if (r->d[3] != 0u && r->d[3] != r->d[4]) {  /* 0x008EB4..0x008EBA */
            push_word(m, r, (uint16_t)r->d[6]);     /* 0x008EBC move.w d6, -(a7) */
            push_word(m, r, (uint16_t)r->d[3]);     /* 0x008EBE move.w d3, -(a7) */
            push_long(m, r, 0x00008EC6u);           /* 0x008EC0 jsr $40f0.l */
            if ((rc = Pb_0040F0(m, r)) < 0) return rc;
            r->a[7] += 4u;                          /* 0x008EC6 addq.l #$4, a7 */
        }
        wr32(m, r->a[6] - 0x4Au, r->d[6]);          /* 0x008EC8 move.l d6, -$4a(a6) */
    }

L_008ECC:
    if (rd16(m, r->a[6] - 0x08u) == 0u) {           /* 0x008ECC..0x008ED0 tst.w -$8(a6) ; beq.w $870c */
        r->sr = (r->sr & 0xFF00u) | 0x04u;
        return yield_10f2(m, r, 0x00008712u);       /* 0x00870C jsr $10f2.l */
    }

    d1 = rd32(m, r->a[6] - 0x56u);                  /* 0x008ED4 move.l -$56(a6), d1 */
    r->d[1] = d1;
    r->d[0] = d1 + 1u;                              /* 0x008ED8..0x008EDA */
    if (r->d[0] != 0u) {                            /* 0x008EDC beq.b $8ee8 */
        push_word(m, r, (uint16_t)d1);              /* 0x008EDE move.w d1, -(a7) */
        push_long(m, r, 0x00008EE6u);               /* 0x008EE0 jsr $3e00.l */
        if ((rc = sub_003E00(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x008EE6 addq.l #$2, a7 */
    }

    d1 = rd32(m, r->a[6] - 0x52u);                  /* 0x008EE8 move.l -$52(a6), d1 */
    r->d[1] = d1;
    r->d[0] = d1 + 1u;                              /* 0x008EEC..0x008EEE */
    if (r->d[0] != 0u) {                            /* 0x008EF0 beq.b $8efc */
        push_word(m, r, (uint16_t)d1);              /* 0x008EF2 move.w d1, -(a7) */
        push_long(m, r, 0x00008EFAu);               /* 0x008EF4 jsr $3e00.l */
        if ((rc = sub_003E00(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x008EFA addq.l #$2, a7 */
        r->sr = (r->sr & 0xFF00u);                  /* 0x003E2C..0x003E2E add.w d1, d1 ; move.w d1, $480(a1) */
    } else {
        r->sr = (r->sr & 0xFF00u) | 0x15u;          /* 0x008EEE addq.l #$1, d0 (0xFFFFFFFF -> 0) */
    }
    return yield_10f2(m, r, 0x00008F02u);           /* 0x008EFC jsr $10f2.l */

L_008F02:
    push_long(m, r, 0x00008F08u);                   /* 0x008F02 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    push_word(m, r, 5u);                            /* 0x008F08 move.w #$5, -(a7) */
    push_long(m, r, r->a[2] + 0x19Eu);              /* 0x008F0C pea.l $19e(a2) */
    push_long(m, r, 0x00031851u);                   /* 0x008F10 pea.l $31851.l */
    push_long(m, r, 0x00008F16u);                   /* 0x008F16 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    push_word(m, r, 8u);                            /* 0x008F1C move.w #$8, -(a7) */
    push_long(m, r, r->a[2] + 0x318u);              /* 0x008F20 pea.l $318(a2) */
    push_long(m, r, 0x000318CDu);                   /* 0x008F24 pea.l $318cd.l */
    push_long(m, r, 0x00008F2Au);                   /* 0x008F2A jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 20u;                                 /* 0x008F30 lea.l $14(a7), a7 */
    push_long(m, r, 0x00008F3Au);                   /* 0x008F34 jsr $a24c.l */
    return sub_00A24C_entry(m, r);

L_008F3A:
    if (r->d[0] == 0u) {                            /* 0x008F3A..0x008F3C tst.l d0 ; bne.b $8f68 */
        d0 = rd32(m, r->a[6] - 0x3Eu);              /* 0x008F3E move.l -$3e(a6), d0 */
        wr8(m, 0x004079F6u, (uint8_t)d0);           /* 0x008F42 move.b d0, $4079f6.l */
        d0 = 0xFFFFFF80u + rd32(m, r->a[6] - 0x26u); /* 0x008F48..0x008F4A moveq #$80, d0 ; add.l -$26(a6), d0 */
        wr8(m, 0x004079F7u, (uint8_t)d0);           /* 0x008F4E move.b d0, $4079f7.l */
        d0 = 0xFFFFFF80u + rd32(m, r->a[6] - 0x1Au); /* 0x008F54..0x008F56 moveq #$80, d0 ; add.l -$1a(a6), d0 */
        r->d[0] = d0;
        wr8(m, 0x004079F8u, (uint8_t)d0);           /* 0x008F5A move.b d0, $4079f8.l */
        wr16(m, 0x00407B58u, 1u);                   /* 0x008F60 move.w #$1, $407b58.l */
    }
    push_long(m, r, 0x00008F6Eu);                   /* 0x008F68 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x008F6E movem.l (a7)+, d2-d7/a2-a4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[4] = rd32(m, r->a[7] + 32u);
    r->a[7] = r->a[6];                              /* 0x008F72 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = 0x00008F74u;                            /* 0x008F74 rts */
    return 0;
}
