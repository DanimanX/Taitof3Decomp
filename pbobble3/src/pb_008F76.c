/* ROM 0x008F76: service-mode Sound Test menu (select/play sound IDs, tracks, main volume, save prompt). */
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

int Pb_008F76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2;
    int rc;

    switch (r->pc) {
    case 0x008F76u: goto L_008F76;
    case 0x008FFEu: goto L_008FFE;
    case 0x009494u: goto L_009494;
    case 0x0094CCu: goto L_0094CC;
    default: return -1;
    }

L_008F76:
    push_long(m, r, r->a[6]);                       /* 0x008F76 link.w a6, #$ffd6 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x2Au;

    r->a[7] -= 36u;                                 /* 0x008F7A movem.l d2-d7/a2-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);
    wr32(m, r->a[7] + 32u, r->a[4]);

    r->a[2] = 0x0061C000u;                          /* 0x008F7E movea.l #$61c000, a2 */
    r->a[4] = 0x0000A124u;                          /* 0x008F84 movea.l #$a124, a4 */
    r->d[0] = 0x0000000Cu;                          /* 0x008F8A moveq #$c, d0 */
    wr32(m, r->a[6] - 0x2Au, 0x0000000Cu);          /* 0x008F8C move.l d0, -$2a(a6) */
    r->d[4] = 0u;                                   /* 0x008F90 moveq #$0, d4 */
    r->d[3] = 0u;                                   /* 0x008F92 moveq #$0, d3 */
    r->d[7] = 0xFFFFFFFFu;                          /* 0x008F94 moveq #$ff, d7 */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x008F96 moveq #$ff, d0 */
    wr32(m, r->a[6] - 0x26u, 0xFFFFFFFFu);          /* 0x008F98 move.l d0, -$26(a6) */
    wr32(m, r->a[6] - 0x22u, 0u);                   /* 0x008F9C clr.l -$22(a6) */
    wr32(m, r->a[6] - 0x1Eu, 0u);                   /* 0x008FA0 clr.l -$1e(a6) */
    wr16(m, r->a[6] - 0x08u, 0u);                   /* 0x008FA4 clr.w -$8(a6) */

    push_long(m, r, 0x00008FAEu);                   /* 0x008FA8 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    push_long(m, r, 0x00008FB4u);                   /* 0x008FAE jsr $a1c6.l */
    if ((rc = Pb_00A1C6(m, r)) < 0) return rc;
    push_word(m, r, 0u);                            /* 0x008FB4 clr.w -(a7) */
    push_long(m, r, 0x00008FBCu);                   /* 0x008FB6 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x008FBC addq.l #$2, a7 */
    push_long(m, r, 0x00008FC4u);                   /* 0x008FBE jsr $440a.l */
    if ((rc = Pb_00440A(m, r)) < 0) return rc;

    r->d[0] = (uint32_t)rd8(m, 0x004079F6u);        /* 0x008FC4..0x008FC6 */
    wr32(m, r->a[6] - 0x1Eu, r->d[0]);              /* 0x008FCC move.l d0, -$1e(a6) */
    r->d[3] = 1u;                                   /* 0x008FD0 moveq #$1, d3 */

    for (d2 = 0u; (int32_t)d2 < 8; d2 += 1u) {      /* 0x008FD2..0x008FDE */
        wr16(m, r->a[6] - 0x1Au + d2 * 2u, 0u);     /* 0x008FD4 clr.w -$1a(a6, d2.l*2) */
    }
    r->d[2] = 8u;                                   /* 0x008FD8 */
    r->d[0] = 0u;                                   /* 0x008FDA..0x008FDC */

    push_long(m, r, 0x00031851u);                   /* 0x008FE0 pea.l $31851.l */
    push_word(m, r, 5u);                            /* 0x008FE6 move.w #$5, -(a7) */
    push_long(m, r, r->a[2] + 0x19Eu);              /* 0x008FEA pea.l $19e(a2) */
    push_long(m, r, 0x00008FF0u);                   /* 0x008FEE jsr (a4) */
    if ((rc = sub_00A124(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x008FF0 lea.l $a(a7), a7 */
    goto L_009476;                                  /* 0x008FF4 bra.w $9476 */

L_008FFE:
    d0 = (uint32_t)rd8(m, 0x00407955u);             /* 0x008FFE move.b $407955.l, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0x02u); /* 0x009004 andi.b #$2, d0 */
    if ((d0 & 0x02u) != 0u) {                       /* 0x009008 beq.b $9030 */
        r->d[4] += 1u;                              /* 0x00900A addq.l #$1, d4 */
        if ((int32_t)r->d[4] >= (int32_t)rd32(m, r->a[6] - 0x2Au)) { /* 0x00900C..0x009010 */
            r->d[4] = 0u;                           /* 0x009012 moveq #$0, d4 */
        }
        r->a[3] = rd32(m, 0x0040654Cu + (uint32_t)((int32_t)r->d[3] * 4)); /* 0x009014 */
        if ((int8_t)rd8(m, r->a[3]) > 1) {          /* 0x00901C..0x009020 cmpi.b #$1, (a3) ; ble */
            r->d[0] = r->d[4] - 2u;                 /* 0x009022..0x009024 */
            if ((int32_t)r->d[0] >= 0) {            /* 0x009026 blt.b $9030 */
                r->d[0] = 9u;                       /* 0x009028 moveq #$9, d0 */
                if ((int32_t)r->d[4] <= 9) {        /* 0x00902A..0x00902C cmp.l d4, d0 ; blt */
                    r->d[4] = 0x0Au;                /* 0x00902E moveq #$a, d4 */
                }
            }
        }
    }

    d0 = (uint32_t)rd8(m, 0x00407955u);             /* 0x009030 move.b $407955.l, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0x01u); /* 0x009036 andi.b #$1, d0 */
    if ((d0 & 0x01u) != 0u) {                       /* 0x00903A beq.b $9062 */
        r->d[4] -= 1u;                              /* 0x00903C subq.l #$1, d4 */
        if ((int32_t)r->d[4] < 0) {                 /* 0x00903E bpl.b $9046 */
            r->d[4] = 0xFFFFFFFFu + rd32(m, r->a[6] - 0x2Au); /* 0x009040..0x009042 */
        }
        r->a[3] = rd32(m, 0x0040654Cu + (uint32_t)((int32_t)r->d[3] * 4)); /* 0x009046 */
        if ((int8_t)rd8(m, r->a[3]) > 1) {          /* 0x00904E..0x009052 */
            r->d[0] = r->d[4] - 2u;                 /* 0x009054..0x009056 */
            if ((int32_t)r->d[0] >= 0) {            /* 0x009058 blt.b $9062 */
                r->d[0] = 9u;                       /* 0x00905A moveq #$9, d0 */
                if ((int32_t)r->d[4] <= 9) {        /* 0x00905C..0x00905E */
                    r->d[4] = 1u;                   /* 0x009060 moveq #$1, d4 */
                }
            }
        }
    }

    r->d[2] = 0u;                                   /* 0x009062 moveq #$0, d2 */
    while ((int32_t)r->d[2] < (int32_t)rd32(m, r->a[6] - 0x2Au)) { /* 0x009064..0x00942C */
        if (r->d[2] == r->d[4]) {                   /* 0x009068..0x00906A */
            r->d[5] = 2u;                           /* 0x00906C moveq #$2, d5 */
            wr8(m, r->a[6] - 2u, 0x3Eu);            /* 0x00906E move.b #$3e, -$2(a6) */
        } else {                                    /* 0x009074 bra.b $907e */
            r->d[5] = 8u;                           /* 0x009076 moveq #$8, d5 */
            wr8(m, r->a[6] - 2u, 0x20u);            /* 0x009078 move.b #$20, -$2(a6) */
        }

        d0 = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 2u); /* 0x00907E..0x009082 */
        push_long(m, r, d0);                        /* 0x009084 move.l d0, -(a7) */
        push_long(m, r, 0x000318A4u);               /* 0x009086 pea.l $318a4.l */
        push_word(m, r, 8u);                        /* 0x00908C move.w #$8, -(a7) */
        d0 = (r->d[2] + r->d[2]) << 7;              /* 0x009090..0x009094 */
        r->d[0] = d0;
        push_long(m, r, r->a[2] + 0x204u + d0);     /* 0x009096 pea.l $204(a2, d0.l) */
        push_long(m, r, 0x0000909Eu);               /* 0x00909C jsr (a4) */
        if ((rc = sub_00A124(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* 0x00909E lea.l $e(a7), a7 */

        r->d[0] = r->d[2];                          /* 0x0090A2 move.l d2, d0 */
        if (r->d[0] <= 11u) {                       /* 0x0090A4..0x0090AA cmpi.l #$b, d0 ; bhi */
            switch (r->d[0]) {                      /* 0x0090AE..0x0090B4 */
            case 0u:
                if (r->d[2] == r->d[4]) {           /* 0x0090D0..0x0090D2 cmp.l d4, d2 ; bne */
                    push_word(m, r, 1u);            /* 0x0090D6 move.w #$1, -(a7) */
                    push_word(m, r, rd16(m, 0x00407B54u)); /* 0x0090DC move.w $407b54.l, -(a7) */
                    push_word(m, r, 1u);            /* 0x0090E2 move.w #$1, -(a7) */
                    push_word(m, r, (uint16_t)r->d[3]); /* 0x0090E6 move.w d3, -(a7) */
                    r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x0090DA..0x0090E8 */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x0090EE move.w d0, -(a7) */
                    push_long(m, r, 0x000090F6u);   /* 0x0090F0 jsr $a154.l */
                    if ((rc = Pb_00A154(m, r)) < 0) return rc;
                    r->a[7] += 10u;                 /* 0x0090F6 lea.l $a(a7), a7 */
                    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0]; /* 0x0090FA ext.l d0 */
                    r->d[3] = r->d[0];              /* 0x0090FC move.l d0, d3 */

                    d1 = (uint32_t)rd8(m, 0x00407955u); /* 0x0090FE..0x009100 */
                    d0 = (d1 & 0x0010u);            /* 0x009106..0x009108 */
                    d1 &= 0x0080u;                  /* 0x00910C */
                    d0 |= d1;                       /* 0x009110 or.l d1, d0 */
                    r->d[0] = d0;
                    r->d[1] = d1;
                    if (d0 != 0u) {                 /* 0x009112 beq.b $9130 */
                        r->d[0] = r->d[7] + 1u;     /* 0x009114..0x009116 */
                        if (r->d[0] != 0u) {        /* 0x009118 beq.b $9124 */
                            push_word(m, r, (uint16_t)r->d[7]); /* 0x00911A */
                            push_long(m, r, 0x00009122u); /* 0x00911C jsr $3e00.l */
                            if ((rc = sub_003E00(m, r)) < 0) return rc;
                            r->a[7] += 2u;          /* 0x009122 addq.l #$2, a7 */
                        }
                        push_word(m, r, (uint16_t)r->d[3]); /* 0x009124 */
                        push_long(m, r, 0x0000912Cu); /* 0x009126 jsr $3c72.l */
                        if ((rc = Pb_003C72(m, r)) < 0) return rc;
                        r->a[7] += 2u;              /* 0x00912C addq.l #$2, a7 */
                        r->d[7] = r->d[3];          /* 0x00912E move.l d3, d7 */
                    }

                    if (r->d[3] != rd32(m, r->a[6] - 0x26u)) { /* 0x009130..0x009134 */
                        wr32(m, r->a[6] - 0x26u, r->d[3]); /* 0x009136 */
                        r->a[3] = rd32(m, 0x0040654Cu + (uint32_t)((int32_t)r->d[3] * 4)); /* 0x00913A */
                        if ((int8_t)rd8(m, r->a[3]) <= 1) { /* 0x009142..0x009146 */
                            for (uint32_t d6 = 0u; (int32_t)d6 < 8; d6 += 1u) { /* 0x009148..0x009156 */
                                wr16(m, r->a[6] - 0x1Au + d6 * 2u, 0x007Fu); /* 0x00914A */
                            }
                            r->d[6] = 8u;
                            r->d[0] = 0u;
                        } else {                    /* 0x009158 bra.b $9168 */
                            for (uint32_t d6 = 0u; (int32_t)d6 < 8; d6 += 1u) { /* 0x00915A..0x009166 */
                                wr16(m, r->a[6] - 0x1Au + d6 * 2u, 0u); /* 0x00915C */
                            }
                            r->d[6] = 8u;
                            r->d[0] = 0u;
                        }
                    }
                }
                push_long(m, r, r->d[3]);           /* 0x009168 move.l d3, -(a7) */
                push_long(m, r, 0x000318E0u);       /* 0x00916A pea.l $318e0.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x009170 move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x009172..0x009176 */
                r->d[0] = d0;
                push_long(m, r, r->a[2] + 0x208u + d0); /* 0x009178 pea.l $208(a2, d0.l) */
                push_long(m, r, 0x00009180u);       /* 0x00917E jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x009180 lea.l $e(a7), a7 */
                break;                              /* 0x009184 bra.w $9426 */

            case 1u:
                r->a[3] = rd32(m, 0x0040654Cu + (uint32_t)((int32_t)r->d[3] * 4)); /* 0x009188 */
                if ((int8_t)rd8(m, r->a[3]) <= 2) { /* 0x009190..0x009194 */
                    d0 = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[3] + 2u); /* 0x009196..0x00919A */
                    r->d[0] = d0;
                    wr32(m, r->a[6] - 0x22u, d0);   /* 0x00919C */
                } else {                            /* 0x0091A0 bra.b $91a6 */
                    wr32(m, r->a[6] - 0x22u, 0u);   /* 0x0091A2 clr.l -$22(a6) */
                }
                if (r->d[2] == r->d[4]) {           /* 0x0091A6..0x0091A8 */
                    push_word(m, r, 1u);            /* 0x0091AA move.w #$1, -(a7) */
                    push_word(m, r, 0x007Fu);       /* 0x0091AE move.w #$7f, -(a7) */
                    push_word(m, r, 0u);            /* 0x0091B2 clr.w -(a7) */
                    push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x22u)); /* 0x0091B4..0x0091B8 */
                    r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x0091BA..0x0091BC */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x0091C2 */
                    push_long(m, r, 0x000091CAu);   /* 0x0091C4 jsr $a154.l */
                    if ((rc = Pb_00A154(m, r)) < 0) return rc;
                    r->a[7] += 10u;                 /* 0x0091CA lea.l $a(a7), a7 */
                    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0]; /* 0x0091CE ext.l d0 */
                    wr32(m, r->a[6] - 0x22u, r->d[0]); /* 0x0091D0 */

                    d1 = (uint32_t)rd8(m, 0x00407955u); /* 0x0091D4..0x0091D6 */
                    d0 = (d1 & 0x0010u);            /* 0x0091DC..0x0091DE */
                    d1 &= 0x0080u;                  /* 0x0091E2 */
                    d0 |= d1;                       /* 0x0091E6 */
                    r->d[0] = d0;
                    r->d[1] = d1;
                    if (d0 != 0u) {                 /* 0x0091E8 beq.b $9206 */
                        r->d[0] = r->d[7] + 1u;     /* 0x0091EA..0x0091EC */
                        if (r->d[0] != 0u) {        /* 0x0091EE beq.b $91fa */
                            push_word(m, r, (uint16_t)r->d[7]); /* 0x0091F0 */
                            push_long(m, r, 0x000091F8u); /* 0x0091F2 jsr $3e00.l */
                            if ((rc = sub_003E00(m, r)) < 0) return rc;
                            r->a[7] += 2u;          /* 0x0091F8 addq.l #$2, a7 */
                        }
                        push_word(m, r, (uint16_t)r->d[3]); /* 0x0091FA */
                        push_long(m, r, 0x00009202u); /* 0x0091FC jsr $3c72.l */
                        if ((rc = Pb_003C72(m, r)) < 0) return rc;
                        r->a[7] += 2u;              /* 0x009202 addq.l #$2, a7 */
                        r->d[7] = r->d[3];          /* 0x009204 move.l d3, d7 */
                    }
                }
                push_long(m, r, 0x00031979u);       /* 0x009206 pea.l $31979.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x00920C move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x00920E..0x009212 */
                push_long(m, r, r->a[2] + 0x1A2u + d0); /* 0x009214 pea.l $1a2(a2, d0.l) */
                push_long(m, r, 0x0000921Cu);       /* 0x00921A jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                push_long(m, r, 0x0003198Au);       /* 0x00921C pea.l $3198a.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x009222 move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x009224..0x009228 */
                push_long(m, r, r->a[2] + 0x208u + d0); /* 0x00922A pea.l $208(a2, d0.l) */
                push_long(m, r, 0x00009232u);       /* 0x009230 jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                push_long(m, r, rd32(m, r->a[6] - 0x22u)); /* 0x009232 move.l -$22(a6), -(a7) */
                push_long(m, r, 0x000318C0u);       /* 0x009236 pea.l $318c0.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x00923C move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x00923E..0x009242 */
                push_long(m, r, r->a[2] + 0x242u + d0); /* 0x009244 pea.l $242(a2, d0.l) */
                push_long(m, r, 0x0000924Cu);       /* 0x00924A jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                push_word(m, r, (uint16_t)r->d[5]); /* 0x00924C move.w d5, -(a7) */
                push_long(m, r, 0x00000010u);       /* 0x00924E pea.l $10.w */
                push_long(m, r, rd32(m, r->a[6] - 0x22u)); /* 0x009252 move.l -$22(a6), -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x009256..0x00925A */
                r->d[0] = d0;
                push_long(m, r, r->a[2] + 0x222u + d0); /* 0x00925C pea.l $222(a2, d0.l) */
                push_long(m, r, 0x00009268u);       /* 0x009262 jsr $a1e0.l */
                if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
                r->a[7] += 0x30u;                   /* 0x009268 lea.l $30(a7), a7 */

                if ((int8_t)rd8(m, r->a[3]) <= 2) { /* 0x00926C..0x009270 */
                    r->d[0] = rd32(m, r->a[6] - 0x22u); /* 0x009272 */
                    wr8(m, r->a[3] + 2u, (uint8_t)r->d[0]); /* 0x009276 */
                } else {                            /* 0x00927A bra.w $9426 */
                    wr32(m, r->a[6] - 0x22u, 0u);   /* 0x00927E */
                }
                break;                              /* 0x009282 bra.w $9426 */

            case 2u: case 3u: case 4u: case 5u:
            case 6u: case 7u: case 8u: case 9u:
                if (r->d[2] == r->d[4]) {           /* 0x009286..0x009288 */
                    push_word(m, r, 1u);            /* 0x00928A */
                    push_word(m, r, 0x007Fu);       /* 0x00928E */
                    push_word(m, r, 0u);            /* 0x009292 */
                    push_word(m, r, rd16(m, r->a[6] - 0x1Eu + (uint32_t)((int32_t)r->d[2] * 2))); /* 0x009294 */
                    r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x009298..0x00929A */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x0092A0 */
                    push_long(m, r, 0x000092A8u);   /* 0x0092A2 jsr $a154.l */
                    if ((rc = Pb_00A154(m, r)) < 0) return rc;
                    r->a[7] += 10u;                 /* 0x0092A8 lea.l $a(a7), a7 */
                    wr16(m, r->a[6] - 0x1Eu + (uint32_t)((int32_t)r->d[2] * 2), (uint16_t)r->d[0]); /* 0x0092AC */

                    d1 = (uint32_t)rd8(m, 0x00407955u); /* 0x0092B0..0x0092B2 */
                    d0 = (d1 & 0x0010u);            /* 0x0092B8..0x0092BA */
                    d1 &= 0x0080u;                  /* 0x0092BE */
                    d0 |= d1;                       /* 0x0092C2 */
                    r->d[0] = d0;
                    r->d[1] = d1;
                    if (d0 != 0u) {                 /* 0x0092C4 beq.b $92e2 */
                        r->d[0] = r->d[7] + 1u;     /* 0x0092C6..0x0092C8 */
                        if (r->d[0] != 0u) {        /* 0x0092CA beq.b $92d6 */
                            push_word(m, r, (uint16_t)r->d[7]); /* 0x0092CC */
                            push_long(m, r, 0x000092D4u); /* 0x0092CE jsr $3e00.l */
                            if ((rc = sub_003E00(m, r)) < 0) return rc;
                            r->a[7] += 2u;          /* 0x0092D4 addq.l #$2, a7 */
                        }
                        push_word(m, r, (uint16_t)r->d[3]); /* 0x0092D6 */
                        push_long(m, r, 0x000092DEu); /* 0x0092D8 jsr $3c72.l */
                        if ((rc = Pb_003C72(m, r)) < 0) return rc;
                        r->a[7] += 2u;              /* 0x0092DE addq.l #$2, a7 */
                        r->d[7] = r->d[3];          /* 0x0092E0 move.l d3, d7 */
                    }
                }
                push_long(m, r, 0x00031979u);       /* 0x0092E2 pea.l $31979.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x0092E8 move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x0092EA..0x0092EE */
                push_long(m, r, r->a[2] + 0x1A2u + d0); /* 0x0092F0 */
                push_long(m, r, 0x000092F8u);       /* 0x0092F6 jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                r->a[0] = r->d[2];                  /* 0x0092F8 movea.l d2, a0 */
                push_long(m, r, r->a[0] - 1u);      /* 0x0092FA pea.l -$1(a0) */
                push_long(m, r, 0x00031998u);       /* 0x0092FE pea.l $31998.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x009304 move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x009306..0x00930A */
                push_long(m, r, r->a[2] + 0x208u + d0); /* 0x00930C */
                push_long(m, r, 0x00009314u);       /* 0x009312 jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                r->a[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] - 0x1Eu + (uint32_t)((int32_t)r->d[2] * 2)); /* 0x009314 */
                push_long(m, r, r->a[0]);           /* 0x009318 move.l a0, -(a7) */
                push_long(m, r, 0x000318C0u);       /* 0x00931A pea.l $318c0.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x009320 move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x009322..0x009326 */
                push_long(m, r, r->a[2] + 0x242u + d0); /* 0x009328 */
                push_long(m, r, 0x00009330u);       /* 0x00932E jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                push_word(m, r, (uint16_t)r->d[5]); /* 0x009330 move.w d5, -(a7) */
                push_long(m, r, 0x00000010u);       /* 0x009332 pea.l $10.w */
                r->a[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] - 0x1Eu + (uint32_t)((int32_t)r->d[2] * 2)); /* 0x009336 */
                push_long(m, r, r->a[0]);           /* 0x00933A move.l a0, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x00933C..0x009340 */
                r->d[0] = d0;
                push_long(m, r, r->a[2] + 0x222u + d0); /* 0x009342 */
                push_long(m, r, 0x0000934Eu);       /* 0x009348 jsr $a1e0.l */
                if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
                r->a[7] += 0x34u;                   /* 0x00934E lea.l $34(a7), a7 */
                break;                              /* 0x009352 bra.w $9426 */

            case 10u:
                if (r->d[2] == r->d[4]) {           /* 0x009356..0x009358 */
                    push_word(m, r, 1u);            /* 0x00935A */
                    push_word(m, r, 0x003Fu);       /* 0x00935E */
                    push_word(m, r, 0u);            /* 0x009362 */
                    push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x1Eu)); /* 0x009364..0x009368 */
                    r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x00936A..0x00936C */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x009372 */
                    push_long(m, r, 0x0000937Au);   /* 0x009374 jsr $a154.l */
                    if ((rc = Pb_00A154(m, r)) < 0) return rc;
                    r->a[7] += 10u;                 /* 0x00937A lea.l $a(a7), a7 */
                    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0]; /* 0x00937E ext.l d0 */
                    wr32(m, r->a[6] - 0x1Eu, r->d[0]); /* 0x009380 */
                }
                push_long(m, r, 0x0003185Cu);       /* 0x009384 pea.l $3185c.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x00938A move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x00938C..0x009390 */
                push_long(m, r, r->a[2] + 0x1A2u + d0); /* 0x009392 */
                push_long(m, r, 0x0000939Au);       /* 0x009398 jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                push_long(m, r, 0x000318F9u);       /* 0x00939A pea.l $318f9.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x0093A0 move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x0093A2..0x0093A6 */
                push_long(m, r, r->a[2] + 0x208u + d0); /* 0x0093A8 */
                push_long(m, r, 0x000093B0u);       /* 0x0093AE jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                push_long(m, r, rd32(m, r->a[6] - 0x1Eu)); /* 0x0093B0 move.l -$1e(a6), -(a7) */
                push_long(m, r, 0x000318C0u);       /* 0x0093B4 pea.l $318c0.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x0093BA move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x0093BC..0x0093C0 */
                push_long(m, r, r->a[2] + 0x232u + d0); /* 0x0093C2 */
                push_long(m, r, 0x000093CAu);       /* 0x0093C8 jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                push_word(m, r, (uint16_t)r->d[5]); /* 0x0093CA move.w d5, -(a7) */
                push_long(m, r, 0x00000008u);       /* 0x0093CC pea.l $8.w */
                push_long(m, r, rd32(m, r->a[6] - 0x1Eu)); /* 0x0093D0 move.l -$1e(a6), -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x0093D4..0x0093D8 */
                r->d[0] = d0;
                push_long(m, r, r->a[2] + 0x222u + d0); /* 0x0093DA */
                push_long(m, r, 0x000093E6u);       /* 0x0093E0 jsr $a1e0.l */
                if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
                r->a[7] += 0x30u;                   /* 0x0093E6 lea.l $30(a7), a7 */
                break;                              /* 0x0093EA bra.b $9426 */

            case 11u:
                if (r->d[2] == r->d[4]) {           /* 0x0093EC..0x0093EE */
                    d1 = (uint32_t)rd8(m, 0x00407955u); /* 0x0093F0..0x0093F2 */
                    d0 = (d1 & 0x0010u);            /* 0x0093F8..0x0093FA */
                    d1 &= 0x0080u;                  /* 0x0093FE */
                    d0 |= d1;                       /* 0x009402 */
                    r->d[0] = d0;
                    r->d[1] = d1;
                    if (d0 != 0u) {                 /* 0x009404 beq.b $940c */
                        wr16(m, r->a[6] - 0x08u, 1u); /* 0x009406 move.w #$1, -$8(a6) */
                    }
                }
                push_long(m, r, 0x000318C8u);       /* 0x00940C pea.l $318c8.l */
                push_word(m, r, (uint16_t)r->d[5]); /* 0x009412 move.w d5, -(a7) */
                d0 = (r->d[2] + r->d[2]) << 7;      /* 0x009414..0x009418 */
                r->d[0] = d0;
                push_long(m, r, r->a[2] + 0x208u + d0); /* 0x00941A */
                push_long(m, r, 0x00009422u);       /* 0x009420 jsr (a4) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x009422 lea.l $a(a7), a7 */
                break;
            }
        }
        r->d[2] += 1u;                              /* 0x009426..0x00942C */
    }

    r->d[0] = r->d[3] + 1u;                         /* 0x009430..0x009432 */
    if (r->d[0] != 0u) {                            /* 0x009434 beq.b $9462 */
        r->a[3] = rd32(m, 0x0040654Cu + (uint32_t)((int32_t)r->d[3] * 4)); /* 0x009436 */
        if ((int8_t)rd8(m, r->a[3]) <= 1) {         /* 0x00943E..0x009442 */
            for (uint32_t d6 = 0u; (int32_t)d6 < 8; d6 += 1u) { /* 0x009444..0x009460 */
                r->d[6] = d6;
                push_word(m, r, rd16(m, r->a[6] - 0x1Au + d6 * 2u)); /* 0x009446 */
                r->d[0] = set_word(1u, (uint16_t)(1u + (uint16_t)d6)); /* 0x00944A..0x00944C */
                push_word(m, r, (uint16_t)r->d[0]); /* 0x00944E */
                push_word(m, r, (uint16_t)r->d[3]); /* 0x009450 */
                push_long(m, r, 0x00009458u);       /* 0x009452 jsr $42c8.l */
                if ((rc = Pb_0042C8(m, r)) < 0) return rc;
                r->a[7] += 6u;                      /* 0x009458 addq.l #$6, a7 */
            }
            r->d[6] = 8u;
            r->d[0] = 0u;
        }
    }

    r->d[0] = rd32(m, r->a[6] - 0x1Eu);             /* 0x009462 move.l -$1e(a6), d0 */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x009466 */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x009468 */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x00946A */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x00946C */
    push_long(m, r, 0x00009474u);                   /* 0x00946E jsr $3faa.l */
    if ((rc = Pb_003FAA(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x009474 addq.l #$8, a7 */

L_009476:
    if (rd16(m, r->a[6] - 0x08u) == 0u) {           /* 0x009476..0x00947A tst.w -$8(a6) ; beq */
        r->sr = (r->sr & 0xFF00u) | 0x04u;
        return yield_10f2(m, r, 0x00008FFEu);       /* 0x008FF8 jsr $10f2.l */
    }

    r->d[0] = r->d[7] + 1u;                         /* 0x00947E..0x009480 */
    if (r->d[0] != 0u) {                            /* 0x009482 beq.b $948e */
        push_word(m, r, (uint16_t)r->d[7]);         /* 0x009484 */
        push_long(m, r, 0x0000948Cu);               /* 0x009486 jsr $3e00.l */
        if ((rc = sub_003E00(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x00948C addq.l #$2, a7 */
        r->sr = (r->sr & 0xFF00u);                  /* 0x003E2C..0x003E2E add.w d1, d1 ; move.w d1, $480(a1) */
    } else {
        r->sr = (r->sr & 0xFF00u) | 0x15u;          /* 0x009480 addq.l #$1, d0 (0xFFFFFFFF -> 0) */
    }
    return yield_10f2(m, r, 0x00009494u);           /* 0x00948E jsr $10f2.l */

L_009494:
    push_long(m, r, 0x0000949Au);                   /* 0x009494 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    push_word(m, r, 5u);                            /* 0x00949A move.w #$5, -(a7) */
    push_long(m, r, r->a[2] + 0x19Eu);              /* 0x00949E pea.l $19e(a2) */
    push_long(m, r, 0x00031851u);                   /* 0x0094A2 pea.l $31851.l */
    push_long(m, r, 0x000094AEu);                   /* 0x0094A8 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    push_word(m, r, 8u);                            /* 0x0094AE move.w #$8, -(a7) */
    push_long(m, r, r->a[2] + 0x318u);              /* 0x0094B2 pea.l $318(a2) */
    push_long(m, r, 0x000318CDu);                   /* 0x0094B6 pea.l $318cd.l */
    push_long(m, r, 0x000094C2u);                   /* 0x0094BC jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 20u;                                 /* 0x0094C2 lea.l $14(a7), a7 */
    push_long(m, r, 0x000094CCu);                   /* 0x0094C6 jsr $a24c.l */
    return sub_00A24C_entry(m, r);

L_0094CC:
    if (r->d[0] == 0u) {                            /* 0x0094CC..0x0094CE tst.l d0 ; bne */
        r->d[0] = rd32(m, r->a[6] - 0x1Eu);         /* 0x0094D0 move.l -$1e(a6), d0 */
        wr8(m, 0x004079F6u, (uint8_t)r->d[0]);      /* 0x0094D4 move.b d0, $4079f6.l */
        wr16(m, 0x00407B58u, 1u);                   /* 0x0094DA move.w #$1, $407b58.l */
    }
    push_long(m, r, 0x000094E8u);                   /* 0x0094E2 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x0094E8 movem.l (a7)+, d2-d7/a2-a4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[4] = rd32(m, r->a[7] + 32u);
    r->a[7] = r->a[6];                              /* 0x0094EC unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = 0x000094EEu;                            /* 0x0094EE rts */
    return 0;
}
