/* ROM 0x008312: service-mode Sound Test loop and exit (4-item menu: SOUND NO, SOUND STOP, MAIN VOLUME, EXIT). */
#include "pb_auto.h"

static uint32_t rotl32(uint32_t v, uint32_t n)
{
    n &= 31u;
    return (n == 0u) ? v : ((v << n) | (v >> (32u - n)));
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
    r->sr = (r->sr & 0xFF00u) | 0x04u;
    return yield_10f2(m, r, 0x0000A29Eu);           /* 0x00A298 jsr $10f2.l */
}

int Pb_008312(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1;
    int rc;

    switch (r->pc) {
    case 0x008312u: goto L_008312;
    case 0x008318u: goto L_008318;
    case 0x0085F6u: goto L_0085F6;
    case 0x008628u: goto L_008628;
    default: return -1;
    }

L_008312:
    return yield_10f2(m, r, 0x00008318u);           /* 0x008312 jsr $10f2.l */

L_008318:
    r->a[0] = r->d[6];                              /* 0x008318 movea.l d6, a0 */
    d0 = (uint32_t)rd8(m, r->a[0]);                 /* 0x00831A move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0x02u); /* 0x00831C andi.b #$2, d0 */
    if ((d0 & 0x02u) != 0u) {                       /* 0x008320 beq.w $836c */
        r->d[4] += 1u;                              /* 0x008324 addq.l #$1, d4 */
        if ((int32_t)r->d[4] >= (int32_t)rd32(m, r->a[6] - 0x1Cu)) { /* 0x008326..0x00832A */
            r->d[4] = 0u;                           /* 0x00832C moveq #$0, d4 */
        }
        r->d[0] = r->d[4];                          /* 0x00832E..0x008334 */
        if (r->d[4] == 2u) {                        /* 0x008338..0x008342 -> 0x008346 */
            r->d[0] = r->d[3] + 1u;                 /* 0x008346..0x008348 */
            if (r->d[0] != 0u) {                    /* 0x00834A beq.b $8354 */
                push_word(m, r, (uint16_t)r->d[3]); /* 0x00834C move.w d3, -(a7) */
                push_long(m, r, 0x00008350u);       /* 0x00834E jsr (a4) */
                if ((rc = sub_003E00(m, r)) < 0) return rc;
                r->a[7] += 2u;                      /* 0x008350 addq.l #$2, a7 */
                r->d[3] = 0xFFFFFFFFu;              /* 0x008352 moveq #$ff, d3 */
            }
            push_word(m, r, rd16(m, 0x00407B56u));  /* 0x008354 move.w $407b56.l, -(a7) */
            push_long(m, r, 0x00008360u);           /* 0x00835A jsr $3c72.l */
            if ((rc = Pb_003C72(m, r)) < 0) return rc;
            r->a[7] += 2u;                          /* 0x008360..0x00836A bra.b $836a ; addq.l #$2, a7 */
        } else if (r->d[4] == 3u) {                 /* 0x008338..0x008344 -> 0x008362 */
            push_word(m, r, rd16(m, 0x00407B56u));  /* 0x008362 move.w $407b56.l, -(a7) */
            push_long(m, r, 0x0000836Au);           /* 0x008368 jsr (a4) */
            if ((rc = sub_003E00(m, r)) < 0) return rc;
            r->a[7] += 2u;                          /* 0x00836A addq.l #$2, a7 */
        }
    }

    r->a[0] = r->d[6];                              /* 0x00836C movea.l d6, a0 */
    d0 = (uint32_t)rd8(m, r->a[0]);                 /* 0x00836E move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0x01u); /* 0x008370 andi.b #$1, d0 */
    if ((d0 & 0x01u) != 0u) {                       /* 0x008374 beq.w $83c0 */
        r->d[4] -= 1u;                              /* 0x008378 subq.l #$1, d4 */
        if ((int32_t)r->d[4] < 0) {                 /* 0x00837A bpl.b $8382 */
            r->d[4] = 0xFFFFFFFFu + rd32(m, r->a[6] - 0x1Cu); /* 0x00837C..0x00837E */
        }
        r->d[0] = r->d[4];                          /* 0x008382..0x008388 */
        if (r->d[4] == 2u) {                        /* 0x00838C..0x008398 -> 0x00839A */
            r->d[0] = r->d[3] + 1u;                 /* 0x00839A..0x00839C */
            if (r->d[0] != 0u) {                    /* 0x00839E beq.b $83a8 */
                push_word(m, r, (uint16_t)r->d[3]); /* 0x0083A0 */
                push_long(m, r, 0x000083A4u);       /* 0x0083A2 jsr (a4) */
                if ((rc = sub_003E00(m, r)) < 0) return rc;
                r->a[7] += 2u;                      /* 0x0083A4 addq.l #$2, a7 */
                r->d[3] = 0xFFFFFFFFu;              /* 0x0083A6 moveq #$ff, d3 */
            }
            push_word(m, r, rd16(m, 0x00407B56u));  /* 0x0083A8 */
            push_long(m, r, 0x000083B4u);           /* 0x0083AE jsr $3c72.l */
            if ((rc = Pb_003C72(m, r)) < 0) return rc;
            r->a[7] += 2u;                          /* 0x0083B4..0x0083BE bra.b $83be ; addq.l #$2, a7 */
        } else if (r->d[4] == 1u) {                 /* 0x00838C..0x008396 -> 0x0083B6 */
            push_word(m, r, rd16(m, 0x00407B56u));  /* 0x0083B6 */
            push_long(m, r, 0x000083BEu);           /* 0x0083BC jsr (a4) */
            if ((rc = sub_003E00(m, r)) < 0) return rc;
            r->a[7] += 2u;                          /* 0x0083BE addq.l #$2, a7 */
        }
    }

    r->d[5] = 0u;                                   /* 0x0083C0 moveq #$0, d5 */
    while ((int32_t)r->d[5] < (int32_t)rd32(m, r->a[6] - 0x1Cu)) { /* 0x0083C2..0x0085B2 */
        if (r->d[5] == r->d[4]) {                   /* 0x0083C6..0x0083C8 */
            r->d[7] = 2u;                           /* 0x0083CA moveq #$2, d7 */
            wr8(m, r->a[6] - 2u, 0x3Eu);            /* 0x0083CC move.b #$3e, -$2(a6) */
        } else {                                    /* 0x0083D2 bra.b $83dc */
            r->d[7] = 8u;                           /* 0x0083D4 moveq #$8, d7 */
            wr8(m, r->a[6] - 2u, 0x20u);            /* 0x0083D6 move.b #$20, -$2(a6) */
        }

        r->d[0] = r->d[5];                          /* 0x0083DC move.l d5, d0 */
        if (r->d[0] <= 3u) {                        /* 0x0083DE..0x0083E0 */
            /* DATA 0x0083EE-0x0083F5: 4-word switch table read by 0x0083E4 move.w $83f4(pc,d0.w),d0 */
            switch (r->d[0]) {                      /* 0x0083E4..0x0083EA */
            case 0u:
                if (r->d[5] == r->d[4]) {           /* 0x0083F6..0x0083F8 */
                    push_word(m, r, 1u);            /* 0x0083FA */
                    push_word(m, r, rd16(m, 0x00407B54u)); /* 0x0083FE */
                    push_word(m, r, 1u);            /* 0x008404 */
                    push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x18u)); /* 0x008408..0x00840C */
                    r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x00840E..0x008410 */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x008416 */
                    push_long(m, r, 0x0000841Eu);   /* 0x008418 jsr $a154.l */
                    if ((rc = Pb_00A154(m, r)) < 0) return rc;
                    r->a[7] += 10u;                 /* 0x00841E lea.l $a(a7), a7 */
                    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0]; /* 0x008422 ext.l d0 */
                    wr32(m, r->a[6] - 0x18u, r->d[0]); /* 0x008424 */

                    r->a[0] = r->d[6];              /* 0x008428 */
                    d1 = (uint32_t)rd8(m, r->a[0]); /* 0x00842A..0x00842C */
                    d0 = d1 & 0x0010u;              /* 0x00842E..0x008430 */
                    d1 &= 0x0080u;                  /* 0x008434 */
                    d0 |= d1;                       /* 0x008438 */
                    r->d[0] = d0;
                    r->d[1] = d1;
                    if (d0 != 0u) {                 /* 0x00843A beq.b $845a */
                        r->d[0] = r->d[3] + 1u;     /* 0x00843C..0x00843E */
                        if (r->d[0] != 0u) {        /* 0x008440 beq.b $8448 */
                            push_word(m, r, (uint16_t)r->d[3]); /* 0x008442 */
                            push_long(m, r, 0x00008446u); /* 0x008444 jsr (a4) */
                            if ((rc = sub_003E00(m, r)) < 0) return rc;
                            r->a[7] += 2u;          /* 0x008446 addq.l #$2, a7 */
                        }
                        push_word(m, r, (uint16_t)rd32(m, r->a[6] - 0x18u)); /* 0x008448..0x00844C */
                        push_long(m, r, 0x00008454u); /* 0x00844E jsr $3c72.l */
                        if ((rc = Pb_003C72(m, r)) < 0) return rc;
                        r->a[7] += 2u;              /* 0x008454 addq.l #$2, a7 */
                        r->d[3] = rd32(m, r->a[6] - 0x18u); /* 0x008456 */
                    }
                }
                push_long(m, r, rd32(m, r->a[6] - 0x18u)); /* 0x00845A */
                push_long(m, r, 0x00031891u);       /* 0x00845E */
                push_word(m, r, (uint16_t)r->d[7]); /* 0x008464 */
                push_long(m, r, r->a[2] + 0x40Eu);  /* 0x008466 */
                push_long(m, r, 0x0000846Cu);       /* 0x00846A jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x00846C lea.l $e(a7), a7 */

                r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 2u); /* 0x008470..0x008474 */
                push_long(m, r, r->d[0]);           /* 0x008476 */
                push_long(m, r, 0x000318A4u);       /* 0x008478 */
                push_word(m, r, 8u);                /* 0x00847E */
                push_long(m, r, r->a[2] + 0x40Au);  /* 0x008482 */
                push_long(m, r, 0x000085A8u);       /* 0x008486 bra.w $85a6 ; 0x0085A6 jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0085A8 lea.l $e(a7), a7 */
                break;

            case 1u:
                if (r->d[5] == r->d[4]) {           /* 0x00848A..0x00848C */
                    r->a[0] = r->d[6];              /* 0x00848E */
                    d1 = (uint32_t)rd8(m, r->a[0]); /* 0x008490..0x008492 */
                    d0 = d1 & 0x0010u;              /* 0x008494..0x008496 */
                    d1 &= 0x0080u;                  /* 0x00849A */
                    d0 |= d1;                       /* 0x00849E */
                    r->d[0] = d0;
                    r->d[1] = d1;
                    if (d0 != 0u) {                 /* 0x0084A0 beq.b $84b0 */
                        r->d[0] = r->d[3] + 1u;     /* 0x0084A2..0x0084A4 */
                        if (r->d[0] != 0u) {        /* 0x0084A6 beq.b $84ae */
                            push_word(m, r, (uint16_t)r->d[3]); /* 0x0084A8 */
                            push_long(m, r, 0x000084ACu); /* 0x0084AA jsr (a4) */
                            if ((rc = sub_003E00(m, r)) < 0) return rc;
                            r->a[7] += 2u;          /* 0x0084AC addq.l #$2, a7 */
                        }
                        r->d[3] = 0xFFFFFFFFu;      /* 0x0084AE moveq #$ff, d3 */
                    }
                }
                push_long(m, r, 0x000318A7u);       /* 0x0084B0 */
                push_word(m, r, (uint16_t)r->d[7]); /* 0x0084B6 */
                push_long(m, r, r->a[2] + 0x50Eu);  /* 0x0084B8 */
                push_long(m, r, 0x000084BEu);       /* 0x0084BC jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x0084BE lea.l $a(a7), a7 */

                r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 2u); /* 0x0084C2..0x0084C6 */
                push_long(m, r, r->d[0]);           /* 0x0084C8 */
                push_long(m, r, 0x000318A4u);       /* 0x0084CA */
                push_word(m, r, 8u);                /* 0x0084D0 */
                push_long(m, r, r->a[2] + 0x50Au);  /* 0x0084D4 */
                push_long(m, r, 0x000085A8u);       /* 0x0084D8 bra.w $85a6 ; 0x0085A6 jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0085A8 */
                break;

            case 2u:
                if (r->d[5] == r->d[4]) {           /* 0x0084DC..0x0084DE */
                    push_word(m, r, 1u);            /* 0x0084E0 */
                    push_word(m, r, 0x003Fu);       /* 0x0084E4 */
                    push_word(m, r, 0u);            /* 0x0084E8 */
                    push_word(m, r, (uint16_t)r->d[2]); /* 0x0084EA */
                    r->d[0] = (uint32_t)rd8(m, 0x00407954u); /* 0x0084EC..0x0084EE */
                    push_word(m, r, (uint16_t)r->d[0]); /* 0x0084F4 */
                    push_long(m, r, 0x000084FCu);   /* 0x0084F6 jsr $a154.l */
                    if ((rc = Pb_00A154(m, r)) < 0) return rc;
                    r->a[7] += 10u;                 /* 0x0084FC lea.l $a(a7), a7 */
                    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0]; /* 0x008500 ext.l d0 */
                    r->d[2] = r->d[0];              /* 0x008502 move.l d0, d2 */
                }
                if ((int32_t)r->d[2] < 0) {         /* 0x008504..0x008506 */
                    r->d[2] = 0u;                   /* 0x008508 moveq #$0, d2 */
                }
                if ((int32_t)r->d[2] > 0x3F) {      /* 0x00850A..0x00850E */
                    r->d[2] = 0x3Fu;                /* 0x008510 moveq #$3f, d2 */
                }
                push_long(m, r, 0x000318B2u);       /* 0x008512 */
                push_word(m, r, (uint16_t)r->d[7]); /* 0x008518 */
                push_long(m, r, r->a[2] + 0x60Eu);  /* 0x00851A */
                push_long(m, r, 0x00008520u);       /* 0x00851E jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;

                push_word(m, r, (uint16_t)r->d[7]); /* 0x008520 */
                push_long(m, r, 8u);                /* 0x008522 */
                push_long(m, r, r->d[2]);           /* 0x008526 */
                push_long(m, r, r->a[2] + 0x628u);  /* 0x008528 */
                push_long(m, r, 0x00008532u);       /* 0x00852C jsr $a1e0.l */
                if ((rc = Pb_00A1E0(m, r)) < 0) return rc;

                push_long(m, r, r->d[2]);           /* 0x008532 */
                push_long(m, r, 0x000318C0u);       /* 0x008534 */
                push_word(m, r, 8u);                /* 0x00853A */
                push_long(m, r, r->a[2] + 0x638u);  /* 0x00853E */
                push_long(m, r, 0x00008544u);       /* 0x008542 jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 0x26u;                   /* 0x008544 lea.l $26(a7), a7 */

                r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 2u); /* 0x008548..0x00854C */
                push_long(m, r, r->d[0]);           /* 0x00854E */
                push_long(m, r, 0x000318A4u);       /* 0x008550 */
                push_word(m, r, 8u);                /* 0x008556 */
                push_long(m, r, r->a[2] + 0x60Au);  /* 0x00855A */
                push_long(m, r, 0x000085A8u);       /* 0x00855E bra.b $85a6 ; 0x0085A6 jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0085A8 */
                break;

            case 3u:
                if (r->d[5] == r->d[4]) {           /* 0x008560..0x008562 */
                    r->a[0] = r->d[6];              /* 0x008564 */
                    d1 = (uint32_t)rd8(m, r->a[0]); /* 0x008566..0x008568 */
                    d0 = d1 & 0x0010u;              /* 0x00856A..0x00856C */
                    d1 &= 0x0080u;                  /* 0x008570 */
                    d0 |= d1;                       /* 0x008574 */
                    r->d[0] = d0;
                    r->d[1] = d1;
                    if (d0 != 0u) {                 /* 0x008576 beq.b $857e */
                        wr16(m, r->a[6] - 0x08u, 1u); /* 0x008578 move.w #$1, -$8(a6) */
                    }
                }
                push_long(m, r, 0x000318C8u);       /* 0x00857E */
                push_word(m, r, (uint16_t)r->d[7]); /* 0x008584 */
                push_long(m, r, r->a[2] + 0x78Eu);  /* 0x008586 */
                push_long(m, r, 0x0000858Cu);       /* 0x00858A jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 10u;                     /* 0x00858C lea.l $a(a7), a7 */

                r->d[0] = (uint32_t)(int32_t)(int8_t)rd8(m, r->a[6] - 2u); /* 0x008590..0x008594 */
                push_long(m, r, r->d[0]);           /* 0x008596 */
                push_long(m, r, 0x000318A4u);       /* 0x008598 */
                push_word(m, r, 8u);                /* 0x00859E */
                push_long(m, r, r->a[2] + 0x78Au);  /* 0x0085A2 */
                push_long(m, r, 0x000085A8u);       /* 0x0085A6 jsr (a3) */
                if ((rc = sub_00A124(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0085A8 lea.l $e(a7), a7 */
                break;
            }
        }
        r->d[5] += 1u;                              /* 0x0085AC..0x0085B2 */
    }

    if (r->d[2] != rd32(m, r->a[6] - 0x14u)) {      /* 0x0085B6..0x0085BA cmp.l -$14(a6), d2 ; beq */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0085BC */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0085BE */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0085C0 */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0085C2 */
        push_long(m, r, 0x000085CAu);               /* 0x0085C4 jsr $3faa.l */
        if ((rc = Pb_003FAA(m, r)) < 0) return rc;
        r->a[7] += 8u;                              /* 0x0085CA addq.l #$8, a7 */
        wr32(m, r->a[6] - 0x14u, r->d[2]);          /* 0x0085CC move.l d2, -$14(a6) */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x0085D0 moveq #$ff, d0 */
        wr32(m, r->a[6] - 0x10u, 0xFFFFFFFFu);      /* 0x0085D2 move.l d0, -$10(a6) */
    }

    if (rd16(m, r->a[6] - 0x08u) == 0u) {           /* 0x0085D6..0x0085DA tst.w -$8(a6) ; beq.w $8312 */
        r->sr = (r->sr & 0xFF00u) | 0x04u;
        return yield_10f2(m, r, 0x00008318u);       /* 0x008312 jsr $10f2.l */
    }

    r->d[0] = r->d[3] + 1u;                         /* 0x0085DE..0x0085E0 */
    if (r->d[0] != 0u) {                            /* 0x0085E2 beq.b $85ea */
        push_word(m, r, (uint16_t)r->d[3]);         /* 0x0085E4 */
        push_long(m, r, 0x000085E8u);               /* 0x0085E6 jsr (a4) */
        if ((rc = sub_003E00(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0085E8 addq.l #$2, a7 */
    }
    push_long(m, r, 0x000085F0u);                   /* 0x0085EA jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    r->sr = (r->sr & 0xFF00u) | 0x04u;
    return yield_10f2(m, r, 0x000085F6u);           /* 0x0085F0 jsr $10f2.l */

L_0085F6:
    push_word(m, r, 8u);                            /* 0x0085F6 move.w #$8, -(a7) */
    push_long(m, r, r->a[2] + 0x318u);              /* 0x0085FA pea.l $318(a2) */
    push_long(m, r, 0x000318CDu);                   /* 0x0085FE pea.l $318cd.l */
    push_long(m, r, 0x0000860Au);                   /* 0x008604 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    push_word(m, r, 5u);                            /* 0x00860A move.w #$5, -(a7) */
    push_long(m, r, r->a[2] + 0x19Eu);              /* 0x00860E pea.l $19e(a2) */
    push_long(m, r, 0x00031851u);                   /* 0x008612 pea.l $31851.l */
    push_long(m, r, 0x0000861Eu);                   /* 0x008618 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 20u;                                 /* 0x00861E lea.l $14(a7), a7 */
    push_long(m, r, 0x00008628u);                   /* 0x008622 jsr $a24c.l */
    return sub_00A24C_entry(m, r);

L_008628:
    if (r->d[0] == 0u) {                            /* 0x008628..0x00862A tst.l d0 ; bne */
        wr8(m, 0x004079F6u, (uint8_t)r->d[2]);      /* 0x00862C move.b d2, $4079f6.l */
        wr16(m, 0x00407B58u, 1u);                   /* 0x008632 move.w #$1, $407b58.l */
    }
    push_long(m, r, 0x00008640u);                   /* 0x00863A jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x008640 movem.l (a7)+, d2-d7/a2-a4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[4] = rd32(m, r->a[7] + 32u);
    r->a[7] = r->a[6];                              /* 0x008644 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = 0x00008646u;                            /* 0x008646 rts */
    return 0;
}
