/* ROM 0x008248: initialize service-mode Sound Test screen, clear sound channels, yield, draw UI, and enter Pb_008312 loop. */
#include "pb_auto.h"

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
    r->pc = 0x00001108u;                            /* 0x001108 trap #5 handler */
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
    r->sr = (r->sr & 0xFFE0u) | ((d1w == 0u) ? 0x04u : 0u) | ((d1w & 0x8000u) ? 0x08u : 0u);

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

int Pb_008248(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    int rc;

    switch (r->pc) {
    case 0x00008248u: goto L_008248;
    case 0x0000829Au: goto L_00829A;
    default: return -1;
    }

L_008248:
    push_long(m, r, r->a[6]);                       /* 0x008248 link.w a6, #$ffe4 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = a6 - 0x1Cu;

    r->a[7] -= 36u;                                 /* 0x00824C movem.l d2-d7/a2-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);
    wr32(m, r->a[7] + 32u, r->a[4]);

    r->a[2] = 0x0061C000u;                          /* 0x008250 movea.l #$61c000, a2 */
    r->a[3] = 0x0000A124u;                          /* 0x008256 movea.l #$a124, a3 */
    r->a[4] = 0x00003E00u;                          /* 0x00825C movea.l #$3e00, a4 */
    r->d[6] = 0x00407955u;                          /* 0x008262 move.l #$407955, d6 */
    r->d[0] = 4u;                                   /* 0x008268 moveq #$4, d0 */
    wr32(m, a6 - 0x1Cu, 4u);                        /* 0x00826A move.l d0, -$1c(a6) */
    r->d[4] = 0u;                                   /* 0x00826E moveq #$0, d4 */
    wr32(m, a6 - 0x18u, 0u);                        /* 0x008270 clr.l -$18(a6) */
    r->d[3] = 0xFFFFFFFFu;                          /* 0x008274 moveq #$ff, d3 */
    wr32(m, a6 - 0x10u, 0u);                        /* 0x008276 clr.l -$10(a6) */
    r->d[0] = 0xFFFFFFFFu;                          /* 0x00827A moveq #$ff, d0 */
    wr32(m, a6 - 0x0Cu, 0xFFFFFFFFu);               /* 0x00827C move.l d0, -$c(a6) */
    wr16(m, a6 - 0x08u, 0u);                        /* 0x008280 clr.w -$8(a6) */

    push_long(m, r, 0x0000828Au);                   /* 0x008284 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    push_long(m, r, 0x00008290u);                   /* 0x00828A jsr $a1c6.l */
    if ((rc = Pb_00A1C6(m, r)) < 0) return rc;

    push_word(m, r, 0u);                            /* 0x008290 clr.w -(a7) */
    push_long(m, r, 0x00008294u);                   /* 0x008292 jsr (a4) */
    if ((rc = sub_003E00(m, r)) < 0) return rc;

    return yield_10f2(m, r, 0x0000829Au);           /* 0x008294 jsr $10f2.l */

L_00829A:
    push_word(m, r, 0u);                            /* 0x00829A clr.w -(a7) */
    push_long(m, r, 0x000082A2u);                   /* 0x00829C jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;

    r->d[2] = (uint32_t)rd8(m, 0x004079F6u);        /* 0x0082A2..0x0082A4 moveq #$0, d2 ; move.b $4079f6.l, d2 */
    r->d[0] = 1u;                                   /* 0x0082AA moveq #$1, d0 */
    wr32(m, r->a[6] - 0x18u, 1u);                   /* 0x0082AC move.l d0, -$18(a6) */
    wr32(m, r->a[6] - 0x14u, r->d[2]);              /* 0x0082B0 move.l d2, -$14(a6) */

    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0082B4 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0082B6 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0082B8 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0082BA move.w d2, -(a7) */
    push_long(m, r, 0x000082C2u);                   /* 0x0082BC jsr $3faa.l */
    if ((rc = Pb_003FAA(m, r)) < 0) return rc;

    if (r->a[3] != 0x0000A124u) {
        return -1;
    }
    push_long(m, r, 0x00031851u);                   /* 0x0082C2 pea.l $31851.l */
    push_word(m, r, 5u);                            /* 0x0082C8 move.w #$5, -(a7) */
    push_long(m, r, r->a[2] + 0x19Eu);              /* 0x0082CC pea.l $19e(a2) */
    push_long(m, r, 0x000082D2u);                   /* 0x0082D0 jsr (a3) */
    if ((rc = Pb_00A124(m, r)) < 0) return rc;

    push_long(m, r, 0x0003185Cu);                   /* 0x0082D2 pea.l $3185c.l */
    push_word(m, r, 8u);                            /* 0x0082D8 move.w #$8, -(a7) */
    push_long(m, r, r->a[2] + 0x6A8u);              /* 0x0082DC pea.l $6a8(a2) */
    push_long(m, r, 0x000082E2u);                   /* 0x0082E0 jsr (a3) */
    if ((rc = Pb_00A124(m, r)) < 0) return rc;

    push_word(m, r, 8u);                            /* 0x0082E2 move.w #$8, -(a7) */
    push_long(m, r, r->a[2] + 0xC94u);              /* 0x0082E6 pea.l $c94(a2) */
    push_long(m, r, 0x00031865u);                   /* 0x0082EA pea.l $31865.l */
    push_long(m, r, 0x000082F6u);                   /* 0x0082F0 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 8u);                            /* 0x0082F6 move.w #$8, -(a7) */
    push_long(m, r, r->a[2] + 0xD94u);              /* 0x0082FA pea.l $d94(a2) */
    push_long(m, r, 0x0003187Bu);                   /* 0x0082FE pea.l $3187b.l */
    push_long(m, r, 0x0000830Au);                   /* 0x008304 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    r->a[7] += 0x34u;                               /* 0x00830A lea.l $34(a7), a7 */

    if (rd16(m, r->a[6] - 0x08u) == 0u) {           /* 0x00830E..0x0085DA bra.w $85d6 ; tst.w -$8(a6) ; beq.w $8312 */
        r->sr = (r->sr & 0xFF00u) | 0x04u;
        r->pc = 0x00008312u;
        return Pb_008312(m, r);
    }

    /* 0x0085DE.. (no capture reaches it yet, not counted) */
    return -1;
}
