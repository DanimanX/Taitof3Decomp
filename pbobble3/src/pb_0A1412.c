/* ROM 0x0A1412: tick round-clear/intermission timer 0x41F7DA, transition to state 0x20 or 0x22 at >= 0x190, and tail-jump to Pb_0A1362. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance 32-bit LCG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped value in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;              /* 0x000F1E move.l -$250a(a5), d0 */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */

    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x003EAC: stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;                                   /* 0x003EB0 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x003EBC moveq #$0, d3 */
    r->d[0] = 0u;                                   /* 0x003EBE moveq #$0, d0 */
    d2w = 0x007Fu;                                  /* 0x003EC0 moveq #$7f, d2 */
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003EC2 lea.l -$1b54(a5), a2 */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);             /* 0x003EC6 move.b (a2, d3.w), d4 */

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {                            /* 0x003ECA beq.b $3ef0 */
            wr8(m, a2 + idx, 0u);                   /* 0x003ECC clr.b (a2, d3.w) */

            a2 = a5 - 0x1AD4u;                      /* 0x003ED0 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003ED4 move.w #$486, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003ED8 move.b d4, (a2)+ */
            a2 += 1u;
            wr8(m, a2, 0u);                         /* 0x003EDA move.b #$0, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 move.w #$382, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003EEA move.b d4, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 addq.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) {                          /* 0x003EF2 dbra d2, $3ec2 */
            break;
        }
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003EF8 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003F00 rts */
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 movea.l (a0, d0.w * 4), a0 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 move.w $3e38(pc, d0.w*2), d0 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        /* 0x003E42 (no capture reaches it yet, not counted) */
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
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }
        }
        r->a[7] += 4u;
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) {
            return rc;
        }
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;                              /* 0x003EAA (no capture reaches it yet, not counted) rts */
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

/* ROM 0x0A3122: stop sound RAM_41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);    /* 0x0A3122 tst.w $41f7f2.l */
    int rc;

    if (snd <= 0) {                                 /* 0x0A3128..0x0A312A bmi/beq $a311a */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A jsr $3eac.l */
        if ((rc = sub_003EAC(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x0A3120 rts */
        return 0;
    }

    push_word(m, r, (uint16_t)snd);                 /* 0x0A312C move.w $41f7f2.l, -(a7) */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x0A3138 lea.l $2(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0A3120 rts */
    return 0;
}

int Pb_0A1412(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u); /* 0x0A1412 addi.w #$1, $41f7da.l */
    int rc;

    wr16(m, 0x0041F7DAu, cnt);
    if (cnt >= 0x0064u && cnt >= 0x0190u) {         /* 0x0A141A..0x0A142E */
        push_long(m, r, 0x000A1436u);               /* 0x0A1432 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) {
            return rc;
        }
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A1436 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A143C clr.w $41f774.l */

        if (rd16(m, 0x0040B05Cu) == 0u) {           /* 0x0A1442..0x0A1448 tst.w $40b05c.l ; bne.b $a1454 */
            wr16(m, 0x0041F772u, 0x0020u);          /* 0x0A144A move.w #$20, $41f772.l */
        } else {
            uint16_t d0w = rd16(m, 0x0041F77Eu);    /* 0x0A1454 move.w $41f77e.l, d0 */
            uint32_t a0;

            r->d[0] = set_word(r->d[0], d0w);
            if (d0w < 0x0014u) {                    /* 0x0A145A..0x0A145E cmpi.w #$14, d0 ; bcc.b $a1470 */
                push_long(m, r, 0x000A1466u);       /* 0x0A1460 jsr $f1e.l */
                sub_000F1E(m, r);
                d0w = 7u;                           /* 0x0A1466..0x0A146A andi.w #$7, d0 ; move.w #$7, d0 */
            } else {
                d0w = (uint16_t)(d0w - 0x0014u + 1u); /* 0x0A1470..0x0A1474 subi.w #$14, d0 ; addi.w #$1, d0 */
            }
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, 0x0041F80Cu, d0w);              /* 0x0A1478 move.w d0, $41f80c.l */

            a0 = (rd8(m, 0x0041F85Eu) == 1u) ? 0x00413410u : 0x00413510u; /* 0x0A147E..0x0A148E */
            r->a[0] = a0;
            d0w = rd8(m, a0 + 0x3Fu);               /* 0x0A1494..0x0A1496 moveq #$0, d0 ; move.b $3f(a0), d0 */
            r->d[0] = (uint32_t)d0w;
            wr16(m, 0x0041F80Eu, d0w);              /* 0x0A149A move.w d0, $41f80e.l */
            wr16(m, 0x0041F774u, 0u);               /* 0x0A14A0 clr.w $41f774.l */
            wr16(m, 0x0041F7DAu, 0u);               /* 0x0A14A6 clr.w $41f7da.l */
            wr16(m, 0x0041F772u, 0x0022u);          /* 0x0A14AC move.w #$22, $41f772.l */
        }
    }

    return Pb_0A1362(m, r);                         /* 0x0A14B4 bra.w $a1362 */
}
