/* ROM 0x009F7C: service/test mode menu loop task; clears video via 0x00593C, reads EEPROM via Pb_000C88, yields via 0x0010F2, and draws/navigates 0x031B70 menu items. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all tilemaps and sprite/playfield state via Pb_00580C..Pb_0058DA. */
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

/* ROM 0x0010F2: save SR to A5-0x250C, build 68020 format-0 exception frame from return address, and yield to 0x001108. */
static int sub_0010F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t orig_sr = (uint16_t)r->sr;
    uint32_t ret = rd32(m, sp);

    wr16(m, a5 - 0x250Cu, orig_sr);                 /* 0x0010F2 move.w sr, -$250c(a5) */
    r->sr |= 0x0700u;                               /* 0x0010F6 ori.w #$700, sr */
    wr32(m, sp - 2u, ret);                          /* 0x0010FA move.l (a7), -$2(a7) */
    wr16(m, sp + 2u, 0u);                           /* 0x0010FE clr.w $2(a7) */
    sp -= 2u;                                       /* 0x001102 subq.l #$2, a7 */
    sp -= 2u;                                       /* 0x001104 move.w -$250c(a5), -(a7) */
    wr16(m, sp, orig_sr);
    r->a[7] = sp;
    r->pc = 0x00001108u;
    return 0;
}

int Pb_009F7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2, d3, d4, d5, d6, a0;

    switch (r->pc) {
    case 0x009F7Cu: goto L_009F7C;
    case 0x009FE2u: goto L_009FE2;
    default: return -1;
    }

L_009F7C:
    r->a[7] -= 32u;                                 /* 0x009F7C movem.l d2-d6/a2-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    wr32(m, r->a[7] + 24u, r->a[3]);
    wr32(m, r->a[7] + 28u, r->a[4]);

    r->a[2] = 0x00031388u;                          /* 0x009F80 movea.l #$31388, a2 */
    r->a[3] = 0x0061C000u;                          /* 0x009F86 movea.l #$61c000, a3 */
    r->a[4] = 0x00005688u;                          /* 0x009F8C movea.l #$5688, a4 */
    r->d[5] = 0x00407955u;                          /* 0x009F92 move.l #$407955, d5 */
    r->d[6] = 0x00031B70u;                          /* 0x009F98 move.l #$31b70, d6 */
    r->d[3] = 0u;                                   /* 0x009F9E moveq #$0, d3 */

    push_long(m, r, 0x00009FA6u);                   /* 0x009FA0 jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;

    push_long(m, r, 0x00009FACu);                   /* 0x009FA6 jsr $c88.l */
    if (Pb_000C88(m, r) < 0) return -1;

    wr16(m, 0x00407B58u, 0u);                       /* 0x009FAC clr.w $407b58.l */
    wr16(m, 0x00407B54u, rd16(m, 0x00032372u));     /* 0x009FB2 move.w $32372.l, $407b54.l */
    wr16(m, 0x00407B56u, 0x00BDu);                  /* 0x009FBC move.w #$bd, $407b56.l */

    d4 = 0u;                                        /* 0x009FC4 moveq #$0, d4 */
    r->d[2] = d4;                                   /* 0x009FC6 move.l d4, d2 */
    for (;;) {                                      /* 0x009FC8..0x009FDA */
        d0 = ((d4 << 3) + d4) << 2;                 /* 0x009FCC..0x009FD2 d0 = d4 * 36 */
        a0 = r->d[6];                               /* 0x009FD4 movea.l d6, a0 */
        if (rd32(m, a0 + d0) == 0u)                 /* 0x009FD6..0x009FDA tst.l (a0, d0.l) ; bne.b $9fca */
            break;
        d4 += 1u;                                   /* 0x009FCA addq.l #$1, d4 */
    }
    r->d[0] = d0;
    r->d[4] = d4;
    r->a[0] = a0;
    r->sr = (r->sr & ~0x001Fu) | 0x0004u;          /* 0x009FCA addq.l clears X; 0x009FD6 tst.l == 0 -> Z=1 */

L_009FDC:
    push_long(m, r, 0x00009FE2u);                   /* 0x009FDC jsr $10f2.l */
    return sub_0010F2(m, r);

L_009FE2:
    d3 = r->d[3];
    d4 = r->d[4];
    d5 = r->d[5];
    d6 = r->d[6];

    a0 = d5;                                        /* 0x009FE2 movea.l d5, a0 */
    if ((rd8(m, a0) & 0x02u) != 0u) {               /* 0x009FE4..0x009FEA */
        d3 += 1u;                                   /* 0x009FEC addq.l #$1, d3 */
        if ((int32_t)d3 >= (int32_t)d4)             /* 0x009FEE..0x009FF0 cmp.l d4, d3 ; blt.b $9ff4 */
            d3 = 0u;                                /* 0x009FF2 moveq #$0, d3 */
    }

    a0 = d5;                                        /* 0x009FF4 movea.l d5, a0 */
    if ((rd8(m, a0) & 0x01u) != 0u) {               /* 0x009FF6..0x009FFC */
        d3 -= 1u;                                   /* 0x009FFE subq.l #$1, d3 */
        if ((int32_t)d3 < 0)                        /* 0x00A000 bpl.b $a006 */
            d3 = 0xFFFFFFFFu + d4;                  /* 0x00A002..0x00A004 moveq #$ff, d3 ; add.l d4, d3 */
    }
    r->d[3] = d3;

    push_word(m, r, 5u);                            /* 0x00A006 move.w #$5, -(a7) */
    push_long(m, r, r->a[3] + 0x0196u);             /* 0x00A00A pea.l $196(a3) */
    push_long(m, r, 0x00031C6Cu);                   /* 0x00A00E pea.l $31c6c.l */
    push_long(m, r, 0x0000A016u);                   /* 0x00A014 jsr (a4) */
    if (r->a[4] == 0x00005688u) {
        if (Pb_005688(m, r) < 0) return -1;
    } else {
        return -1;
    }

    {
        uint16_t rev = rd16(m, 0x001FFFFEu);        /* 0x00A016 move.w $1ffffe.l, d0 */
        push_long(m, r, 0x00031414u + (uint32_t)((int32_t)(int16_t)rev * 8)); /* 0x00A01C pea.l $31414(d0.w * 8) */
    }
    push_long(m, r, (uint32_t)rd16(m, r->a[2] + 0x0Cu)); /* 0x00A024..0x00A02A */
    push_long(m, r, (uint32_t)rd16(m, r->a[2] + 0x0Au)); /* 0x00A02C..0x00A032 */
    push_long(m, r, 0x00031398u);                   /* 0x00A034 pea.l $31398.l */
    push_long(m, r, 0x00031C7Fu);                   /* 0x00A03A pea.l $31c7f.l */
    push_word(m, r, 8u);                            /* 0x00A040 move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x0D10u);             /* 0x00A044 pea.l $d10(a3) */
    push_long(m, r, 0x0000A04Eu);                   /* 0x00A048 jsr $a124.l */
    if (Pb_00A124(m, r) < 0) return -1;

    push_long(m, r, (uint32_t)rd16(m, r->a[2] + 8u)); /* 0x00A04E..0x00A054 */
    push_long(m, r, (uint32_t)rd16(m, r->a[2] + 6u)); /* 0x00A056..0x00A05C */
    push_long(m, r, (uint32_t)rd16(m, r->a[2] + 4u)); /* 0x00A05E..0x00A064 */
    push_long(m, r, (uint32_t)rd16(m, r->a[2] + 2u)); /* 0x00A066..0x00A06C */
    push_long(m, r, (uint32_t)rd16(m, r->a[2] + 0u)); /* 0x00A06E..0x00A072 */
    push_long(m, r, 0x00031C90u);                   /* 0x00A074 pea.l $31c90.l */
    push_word(m, r, 8u);                            /* 0x00A07A move.w #$8, -(a7) */
    push_long(m, r, r->a[3] + 0x0E1Au);             /* 0x00A07E pea.l $e1a(a3) */
    push_long(m, r, 0x0000A088u);                   /* 0x00A082 jsr $a124.l */
    if (Pb_00A124(m, r) < 0) return -1;
    r->a[7] += 0x42u;                               /* 0x00A088 lea.l $42(a7), a7 */

    d2 = 0u;                                        /* 0x00A08C moveq #$0, d2 */
    while ((int32_t)d2 < (int32_t)d4) {             /* 0x00A08E..0x00A0F8 */
        uint32_t voff = d2 << 8;                    /* d2 * 256 */
        uint32_t eoff = ((d2 << 3) + d2) << 2;      /* d2 * 36 */

        if (d2 == d3) {                             /* 0x00A090..0x00A092 */
            push_word(m, r, 2u);                    /* 0x00A094 move.w #$2, -(a7) */
            push_long(m, r, r->a[3] + 0x0316u + voff); /* 0x00A098..0x00A09E */
            r->a[0] = d6;                           /* 0x00A0AC movea.l d6, a0 */
            push_long(m, r, d6 + eoff + 4u);        /* 0x00A0A4..0x00A0AE */
            push_long(m, r, 0x0000A0B4u);           /* 0x00A0B2 jsr (a4) */
            if (r->a[4] == 0x00005688u) {
                if (Pb_005688(m, r) < 0) return -1;
            } else {
                return -1;
            }
            r->a[7] += 0x0Au;                       /* 0x00A0B4 lea.l $a(a7), a7 */

            push_word(m, r, 8u);                    /* 0x00A0B8 move.w #$8, -(a7) */
            push_long(m, r, r->a[3] + 0x0316u + voff); /* 0x00A0BC..0x00A0C2 */
            push_long(m, r, 0x00031CAEu);           /* 0x00A0C8 pea.l $31cae.l */
            push_long(m, r, 0x0000A0F0u);           /* 0x00A0CE..0x00A0EE */
            if (r->a[4] == 0x00005688u) {
                if (Pb_005688(m, r) < 0) return -1;
            } else {
                return -1;
            }
            r->a[7] += 0x0Au;                       /* 0x00A0F0 lea.l $a(a7), a7 */
        } else {
            push_word(m, r, 8u);                    /* 0x00A0D0 move.w #$8, -(a7) */
            push_long(m, r, r->a[3] + 0x0316u + voff); /* 0x00A0D4..0x00A0DA */
            r->a[0] = d6;                           /* 0x00A0E8 movea.l d6, a0 */
            push_long(m, r, d6 + eoff + 4u);        /* 0x00A0E0..0x00A0EA */
            push_long(m, r, 0x0000A0F0u);           /* 0x00A0EE jsr (a4) */
            if (r->a[4] == 0x00005688u) {
                if (Pb_005688(m, r) < 0) return -1;
            } else {
                return -1;
            }
            r->a[7] += 0x0Au;                       /* 0x00A0F0 lea.l $a(a7), a7 */
        }
        d2 += 1u;                                   /* 0x00A0F4 addq.l #$1, d2 */
    }
    r->d[2] = d2;

    a0 = d5;                                        /* 0x00A0FA movea.l d5, a0 */
    d1 = (uint32_t)rd8(m, a0);                      /* 0x00A0FC..0x00A0FE moveq #$0, d1 ; move.b (a0), d1 */
    d0 = d1 & 0x10u;                                /* 0x00A100..0x00A102 */
    d1 &= 0x80u;                                    /* 0x00A106 */
    d0 |= d1;                                       /* 0x00A10A or.l d1, d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    if (d0 == 0u) {                                 /* 0x00A10C beq.w $9fdc */
        r->sr = (r->sr & ~0x001Fu) | 0x0004u;       /* 0x00A0F4 addq.l clears X; 0x00A10A or.l == 0 -> Z=1 */
        goto L_009FDC;
    }

    /* 0x00A110..0x00A11E (no capture reaches it yet, not counted) */
    d0 = d6 + (((d3 << 3) + d3) << 2);
    r->d[0] = d0;
    push_long(m, r, 0x0000A11Eu);                   /* 0x00A11A jsr ([, d0.l]) */
    return -1;
}
