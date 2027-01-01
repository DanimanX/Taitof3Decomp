/* ROM 0x08E344: title/attract screen controller task; clears layers, draws background/logo tilemaps, fades in and polls for exit, then stops music and yields via trap #$5. */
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

/* ROM 0x08A85A: draw (D3+1)x(D4+1) tile RLE blocks at A0 into tile RAM layer 0x613000 with strides D6 and palette D5. */
static int sub_08A85A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x08A85A move.w d1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A85C swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]); /* 0x08A85E move.w d3, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A860 swap d0 */

    for (;;) {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x08A862 move.w d0, d1 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A864 swap d0 */
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x08A866 move.w d0, d3 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x08A868 swap d0 */

        for (;;) {
            uint32_t save_sp = r->a[7] - 8u;
            uint16_t col, row;

            r->a[7] = save_sp;                      /* 0x08A86A movem.l d1-d2, -(a7) */
            wr32(m, save_sp + 0u, r->d[1]);
            wr32(m, save_sp + 4u, r->d[2]);

            push_word(m, r, 0u);                    /* 0x08A86E clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A870 clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A872 clr.w -(a7) */
            push_word(m, r, (uint16_t)r->d[5]);     /* 0x08A874 move.w d5, -(a7) */

            col = (uint16_t)((uint16_t)r->d[1] << 2); /* 0x08A876 asl.w #$2, d1 */
            row = (uint16_t)((uint16_t)r->d[2] << 7); /* 0x08A878 asl.w #$7, d2 */
            col = (uint16_t)(col + row);            /* 0x08A87A add.w d2, d1 */
            r->d[2] = set_word(r->d[2], row);
            r->d[1] = (uint32_t)(int32_t)(int16_t)col + 0x00613000u; /* 0x08A87C..0x08A87E ext.l d1 ; addi.l #$613000, d1 */

            push_long(m, r, r->d[1]);               /* 0x08A884 move.l d1, -(a7) */
            push_long(m, r, r->a[0]);               /* 0x08A886 move.l a0, -(a7) */
            push_long(m, r, 0x0008A88Eu);           /* 0x08A888 jsr $53a0.l */
            rc = Pb_0053A0(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 16u;                         /* 0x08A88E lea.l $10(a7), a7 */

            r->d[1] = rd32(m, save_sp + 0u);        /* 0x08A892 movem.l (a7)+, d1-d2 */
            r->d[2] = rd32(m, save_sp + 4u);
            r->a[7] += 8u;

            r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[6])); /* 0x08A896 add.w d6, d1 */
            if ((uint16_t)r->d[3] == 0u) {          /* 0x08A898 dbra d3, $8a86a */
                r->d[3] = set_word(r->d[3], 0xFFFFu);
                break;
            }
            r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));
        }

        r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16); /* 0x08A89C swap d6 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + r->d[6])); /* 0x08A89E add.w d6, d2 */
        r->d[6] = (r->d[6] << 16) | (r->d[6] >> 16); /* 0x08A8A0 swap d6 */
        if ((uint16_t)r->d[4] == 0u) {              /* 0x08A8A2 dbra d4, $8a862 */
            r->d[4] = set_word(r->d[4], 0xFFFFu);
            break;
        }
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));
    }

    r->a[7] += 4u;                                  /* 0x08A8A6 rts */
    return 0;
}

/* partial 0x08A73E: unpack RLE grid strides from (A0) into D6 and dispatch layer D0 (0..3) via 0x08A760. */
static int sub_08A73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6_frame = r->a[7] - 4u;               /* 0x08A73E link.w a6, #$fffe */
    uint32_t a0 = r->a[0];
    uint32_t d6 = 0u;
    uint32_t target;
    int rc;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = a6_frame - 2u;

    d6 = (uint16_t)(rd8(m, a0 + 1u) + 1u);         /* 0x08A742..0x08A748 */
    d6 <<= 16;                                      /* 0x08A74A swap d6 */
    d6 |= (uint16_t)(rd8(m, a0) + 1u);              /* 0x08A74C..0x08A74E */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x08A750 swap d6 */
    r->d[6] = d6;

    target = rd32(m, 0x0008A760u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x08A752 */
    push_long(m, r, 0x0008A758u);
    switch (target) {
    case 0x0008A770u: rc = Pb_08A770(m, r); break;
    case 0x0008A7BEu: rc = Pb_08A7BE(m, r); break;
    case 0x0008A85Au: rc = sub_08A85A(m, r); break;
    default: return -1;
    }
    if (rc < 0) return rc;

    r->a[7] = a6_frame;                             /* 0x08A75A unlk a6 */
    r->a[6] = rd32(m, a6_frame);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08A75C rts */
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

static int do_trap5(const f3mem_t *m, f3regs_t *r, uint32_t next_pc)
{
    uint32_t sp = r->a[7];
    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, next_pc);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

int Pb_08E344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x08E344u: return do_trap5(m, r, 0x0008E346u); /* 0x08E344 trap #$5 */
    case 0x08E346u: return do_trap5(m, r, 0x0008E348u); /* 0x08E346 trap #$5 */
    case 0x08E348u: goto L_08E348;
    case 0x08E350u: return do_trap5(m, r, 0x0008E352u); /* 0x08E350 trap #$5 */
    case 0x08E352u: goto L_08E352;
    case 0x08E360u: return do_trap5(m, r, 0x0008E362u); /* 0x08E360 trap #$5 */
    case 0x08E362u: goto L_08E362;
    case 0x08E37Eu: return do_trap5(m, r, 0x0008E380u); /* 0x08E37E trap #$5 */
    case 0x08E380u: goto L_08E380;
    case 0x08E3B0u: goto L_08E3B0;
    case 0x08E3BEu: goto L_08E3BE;
    case 0x08E3CEu: r->pc = 0x0008E3CEu; return 0;  /* 0x08E3CE rts */
    default: return -1;
    }

L_08E348:
    push_long(m, r, 0x0008E34Eu);                   /* 0x08E348 jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    r->pc = 0x0008E34Eu;                            /* 0x08E34E trap #$5 */
    return 0;

L_08E352:
    r->a[0] = 0x0008F4D8u;                          /* 0x08E352 lea.l $8f4d8.l, a0 */
    push_long(m, r, 0x0008E35Eu);                   /* 0x08E358 jsr $8ab8c.l */
    if ((rc = Pb_08AB8C(m, r)) < 0) return rc;
    r->pc = 0x0008E35Eu;                            /* 0x08E35E trap #$5 */
    return 0;

L_08E362:
    r->d[0] = 3u;                                   /* 0x08E362 moveq #$3, d0 */
    r->d[1] = 0u;                                   /* 0x08E364 moveq #$0, d1 */
    r->d[2] = 0u;                                   /* 0x08E366 moveq #$0, d2 */
    r->d[3] = 3u;                                   /* 0x08E368 moveq #$3, d3 */
    r->d[4] = 4u;                                   /* 0x08E36A moveq #$4, d4 */
    r->d[5] = set_word(r->d[5], 0x0020u);           /* 0x08E36C move.w #$20, d5 */
    r->a[0] = 0x000281B2u;                          /* 0x08E370 lea.l $281b2.l, a0 */
    push_long(m, r, 0x0008E37Cu);                   /* 0x08E376 jsr $8a73e.l */
    if ((rc = sub_08A73E(m, r)) < 0) return rc;
    r->pc = 0x0008E37Cu;                            /* 0x08E37C trap #$5 */
    return 0;

L_08E380:
    push_long(m, r, 0x0008E384u);                   /* 0x08E380 bsr.w $8e3d0 */
    if ((rc = Pb_08E3D0(m, r)) < 0) return rc;
    r->d[0] = 0u;                                   /* 0x08E384 moveq #$0, d0 */
    r->a[0] = 0x0008E3F2u;                          /* 0x08E386 lea.l $8e3f2.l, a0 */
    push_long(m, r, 0x0008E392u);                   /* 0x08E38C jsr $8a648.l */
    if ((rc = Pb_08A648(m, r)) < 0) return rc;
    r->d[0] = 1u;                                   /* 0x08E392 moveq #$1, d0 */
    r->a[0] = 0x0008E662u;                          /* 0x08E394 lea.l $8e662.l, a0 */
    push_long(m, r, 0x0008E3A0u);                   /* 0x08E39A jsr $8a648.l */
    if ((rc = Pb_08A648(m, r)) < 0) return rc;
    push_word(m, r, 0x00B2u);                       /* 0x08E3A0 move.w #$b2, -(a7) */
    push_long(m, r, 0x0008E3AAu);                   /* 0x08E3A4 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08E3AA lea.l $2(a7), a7 */
    r->pc = 0x0008E3AEu;                            /* 0x08E3AE trap #$5 */
    return 0;

L_08E3B0:
    push_long(m, r, 0x0008E3B6u);                   /* 0x08E3B0 jsr $8a6c0.l */
    if ((rc = Pb_08A6C0(m, r)) < 0) return rc;
    if (rd8(m, a5 - 0x03F0u) == 0u) {               /* 0x08E3B6..0x08E3BA tst.b -$3f0(a5) ; beq.b $8e3ae */
        r->pc = 0x0008E3AEu;                        /* 0x08E3AE trap #$5 */
        return 0;
    }
    r->pc = 0x0008E3BCu;                            /* 0x08E3BC trap #$5 */
    return 0;

L_08E3BE:
    push_word(m, r, 0x00B2u);                       /* 0x08E3BE move.w #$b2, -(a7) */
    push_long(m, r, 0x0008E3C8u);                   /* 0x08E3C2 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08E3C8 lea.l $2(a7), a7 */
    r->pc = 0x0008E3CCu;                            /* 0x08E3CC trap #$5 */
    return 0;
}
