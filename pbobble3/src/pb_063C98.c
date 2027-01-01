/* ROM 0x063C98: bytecode script dispatcher for object A4 using script cursor A3. */
#include "pb_auto.h"

static void sub_063EC2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_long(m, r, ret_pc);                        /* bsr.w $63ec2 */
    if (r->d[0] == 0x00003C94u) {                   /* 0x063EC2..0x063EC8 cmpi.l #$3c94, d0 ; bne.b $63ed0 */
        wr16(m, r->a[4] + 0x44u, 1u);               /* 0x063ECA move.w #$1, $44(a4) */
    }
    r->a[7] += 4u;                                  /* 0x063ED0 rts */
}

int Pb_063C98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint16_t op;
    uint16_t idx;
    uint16_t tbl_off;

    /* Mid-routine entries for dead opcodes 0x11/0x16/0x17 and 0x063EBA nop (the game never reaches these paths). */
    switch (r->pc) {
    case 0x00063D8Au: goto L_063D8A;
    case 0x00063D94u: goto L_063D94;
    case 0x00063DA6u: goto L_063DA6;
    case 0x00063E12u: goto L_063E12;
    case 0x00063E24u: goto L_063E24;
    case 0x00063E46u: goto L_063E46;
    case 0x00063E66u: goto L_063E66;
    case 0x00063E78u: goto L_063E78;
    case 0x00063E9Au: goto L_063E9A;
    case 0x00063EBAu: goto L_063EBA;
    default: break;
    }

    op = rd16(m, a3);                               /* 0x063C98 move.w (a3)+, d0 */
    a3 += 2u;
    r->a[3] = a3;
    idx = (uint16_t)(op + op);                      /* 0x063C9A add.w d0, d0 */
    tbl_off = rd16(m, 0x00063CA4u + (uint32_t)(int32_t)(int16_t)idx); /* 0x063C9C move.w $63ca4(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], tbl_off);

    /* DATA 0x063CA4-0x063CD3: 24-word PC-relative jump table read by 0x063C9C and jumped via 0x063CA0 */
    switch (op) {                                   /* 0x063CA0 jmp $63ca4(pc, d0.w) */
    case 0x0000u: {
        uint32_t fn = rd32(m, a3);                  /* 0x063CD4 movea.l (a3)+, a0 */
        int rc;

        a3 += 4u;
        r->a[3] = a3;
        r->a[0] = fn;
        wr32(m, a4 + 0x1Cu, a3);                    /* 0x063CD6 move.l a3, $1c(a4) */
        push_long(m, r, 0x00063CDCu);               /* 0x063CDA jsr (a0) */
        if (fn == 0x00063F3Cu) {
            rc = Pb_063F3C(m, r);
        } else {
            return -1;
        }
        if (rc < 0) {
            return rc;
        }
        a3 = rd32(m, a4 + 0x1Cu);                   /* 0x063CDC movea.l $1c(a4), a3 */
        r->a[3] = a3;
        break;                                      /* 0x063CE0 bra.w $63ebc */
    }
    case 0x0001u:
        r->d[0] = rd32(m, a3); a3 += 4u; r->a[3] = a3; /* 0x063CE4 move.l (a3)+, d0 */
        sub_063EC2(m, r, 0x00063CEAu);              /* 0x063CE6 bsr.w $63ec2 */
        wr32(m, a4 + 0x0Cu, r->d[0]);               /* 0x063CEA move.l d0, $c(a4) */
        break;                                      /* 0x063CEE bra.w $63ebc */
    case 0x0002u:
        r->d[0] = rd32(m, a3); a3 += 4u; r->a[3] = a3; /* 0x063CF2 move.l (a3)+, d0 */
        sub_063EC2(m, r, 0x00063CF8u);              /* 0x063CF4 bsr.w $63ec2 */
        wr32(m, a4 + 0x10u, r->d[0]);               /* 0x063CF8 move.l d0, $10(a4) */
        break;                                      /* 0x063CFC bra.w $63ebc */
    case 0x0003u:
        r->d[0] = rd32(m, a3); a3 += 4u; r->a[3] = a3; /* 0x063D00 move.l (a3)+, d0 */
        sub_063EC2(m, r, 0x00063D06u);              /* 0x063D02 bsr.w $63ec2 */
        wr32(m, a4 + 0x14u, r->d[0]);               /* 0x063D06 move.l d0, $14(a4) */
        break;                                      /* 0x063D0A bra.w $63ebc */
    case 0x0004u:
        r->d[0] = rd32(m, a3); a3 += 4u; r->a[3] = a3; /* 0x063D0E move.l (a3)+, d0 */
        sub_063EC2(m, r, 0x00063D14u);              /* 0x063D10 bsr.w $63ec2 */
        wr32(m, a4 + 0x18u, r->d[0]);               /* 0x063D14 move.l d0, $18(a4) */
        break;                                      /* 0x063D18 bra.w $63ebc */
    case 0x0005u:
        a3 = rd32(m, a3);                           /* 0x063D1C movea.l (a3), a3 */
        r->a[3] = a3;
        break;                                      /* 0x063D1E bra.w $63ebc */
    case 0x0006u:
        wr16(m, a4 + 0x70u, rd16(m, a3)); a3 += 2u; /* 0x063D22 move.w (a3)+, $70(a4) */
        wr16(m, a4 + 0x72u, rd16(m, a3)); a3 += 2u; /* 0x063D26 move.w (a3)+, $72(a4) */
        wr16(m, a4 + 0x74u, rd16(m, a3)); a3 += 2u; /* 0x063D2A move.w (a3)+, $74(a4) */
        r->a[3] = a3;
        break;                                      /* 0x063D2E bra.w $63ebc */
    case 0x0007u:
        wr16(m, a4 + 0x96u, rd16(m, a3)); a3 += 2u; /* 0x063D32 move.w (a3)+, $96(a4) */
        a3 += 2u;                                   /* 0x063D36 tst.w (a3)+ */
        r->a[3] = a3;
        break;                                      /* 0x063D38 bra.w $63ebc */
    case 0x0008u:
        wr16(m, a4 + 0x76u, rd16(m, a3)); a3 += 2u; /* 0x063D3C move.w (a3)+, $76(a4) */
        wr16(m, a4 + 0x78u, rd16(m, a3)); a3 += 2u; /* 0x063D40 move.w (a3)+, $78(a4) */
        r->a[3] = a3;
        break;                                      /* 0x063D44 bra.w $63ebc */
    case 0x0009u: {
        uint32_t target = rd32(m, a3);              /* 0x063D48 move.l (a3)+, d0 */
        uint32_t a0;

        a3 += 4u;
        r->d[0] = target;
        a0 = rd32(m, a4 + 0x20u) - 4u;              /* 0x063D4A..0x063D4E movea.l $20(a4), a0 ; move.l a3, -(a0) */
        wr32(m, a0, a3);
        wr32(m, a4 + 0x20u, a0);                    /* 0x063D50 move.l a0, $20(a4) */
        r->a[0] = a0;
        a3 = target;                                /* 0x063D54 movea.l d0, a3 */
        r->a[3] = a3;
        break;                                      /* 0x063D56 bra.w $63ebc */
    }
    case 0x000Au: {
        uint32_t a0 = rd32(m, a4 + 0x20u);          /* 0x063D5A movea.l $20(a4), a0 */

        a3 = rd32(m, a0);                           /* 0x063D5E movea.l (a0)+, a3 */
        a0 += 4u;
        wr32(m, a0 - 4u, 0u);                       /* 0x063D60 clr.l -$4(a0) */
        wr32(m, a4 + 0x20u, a0);                    /* 0x063D64 move.l a0, $20(a4) */
        r->a[0] = a0;
        r->a[3] = a3;
        break;                                      /* 0x063D68 bra.w $63ebc */
    }
    case 0x000Bu:
        wr16(m, a4 + 0x44u, rd16(m, a3)); a3 += 2u; /* 0x063D6C move.w (a3)+, $44(a4) */
        a3 += 2u;                                   /* 0x063D70 addq.w #$2, a3 */
        wr32(m, a4 + 0x08u, rd32(m, a3)); a3 += 4u; /* 0x063D72 move.l (a3)+, $8(a4) */
        r->a[3] = a3;
        break;                                      /* 0x063D76 bra.w $63ebc */
    case 0x000Fu:
        wr16(m, a4 + 0x86u, rd16(m, a3)); a3 += 2u; /* 0x063D7A move.w (a3)+, $86(a4) */
        wr16(m, a4 + 0x88u, rd16(m, a3)); a3 += 2u; /* 0x063D7E move.w (a3)+, $88(a4) */
        wr16(m, a4 + 0x8Au, rd16(m, a3)); a3 += 2u; /* 0x063D82 move.w (a3)+, $8a(a4) */
        r->a[3] = a3;
        break;                                      /* 0x063D86 bra.w $63ebc */
    case 0x0011u: {
    L_063D8A:
        {
            uint32_t save_sp = r->a[7] - 12u;       /* 0x063D8A movem.l d0-d1/a0, -(a7) */
            r->a[7] = save_sp;
            wr32(m, save_sp + 0u, r->d[0]);
            wr32(m, save_sp + 4u, r->d[1]);
            wr32(m, save_sp + 8u, r->a[0]);
            push_long(m, r, 0x00063D94u);           /* 0x063D8E jsr $151634.l (target is ROM data) */
            r->pc = 0x00151634u;
            return 0;
        }
    L_063D94:
        if ((r->sr & 0x0004u) != 0u) {              /* 0x063D94 bne.w $63dd2 */
            uint16_t d1w = rd16(m, a4 + 0x4Au);     /* 0x063D98 move.w $4a(a4), d1 */
            uint16_t d0w = rd16(m, a4 + 0x46u);     /* 0x063D9C move.w $46(a4), d0 */
            r->d[1] = set_word(r->d[1], d1w);
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, 0x00063DA6u);           /* 0x063DA0 jsr $be0b0.l (target is ROM data) */
            r->pc = 0x000BE0B0u;
            return 0;
        } else {
            goto L_063DD2;
        }
    L_063DA6:
        {
            uint16_t d1w = rd16(m, a3); a3 += 2u;   /* 0x063DA6 move.w (a3)+, d1 */
            uint16_t d0w;
            r->a[3] = a3;
            r->a[0] = 0x00063DC2u;                  /* 0x063DA8 lea.l $63dc2(pc), a0 */
            /* 0x063DAC nop */
            /* DATA 0x063DC2-0x063DD1: 8-word offset table read by 0x063DAE via 0x063DA8 lea.l $63dc2(pc), a0 */
            d0w = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)((uint16_t)r->d[0] * 2u)); /* 0x063DAE move.w (a0, d0.w * 2), d0 */
            d1w = (uint16_t)(d1w + d0w);            /* 0x063DB2 add.w d0, d1 */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            push_word(m, r, d1w);                   /* 0x063DB4 move.w d1, -(a7) */
            push_long(m, r, 0x00063DBCu);           /* 0x063DB6 jsr $2ff8.l */
            if (Pb_002FF8(m, r) < 0) {
                return -1;
            }
            r->a[7] += 2u;                          /* 0x063DBC lea.l $2(a7), a7 */
            goto L_063DD4;                          /* 0x063DC0 bra.b $63dd4 */
        }
    L_063DD2:
        a3 += 2u;                                   /* 0x063DD2 tst.w (a3)+ */
    L_063DD4:
        {
            uint32_t sp = r->a[7];                  /* 0x063DD4 movem.l (a7)+, d0-d1/a0 */
            r->d[0] = rd32(m, sp + 0u);
            r->d[1] = rd32(m, sp + 4u);
            r->a[0] = rd32(m, sp + 8u);
            r->a[7] = sp + 12u;
        }
        r->a[3] = a3;
        break;                                      /* 0x063DD8 bra.w $63ebc */
    }
    case 0x0013u: {
        uint16_t dx0 = rd16(m, a3);                 /* 0x063DDC move.w (a3)+, d0 */
        uint16_t dx1;

        a3 += 2u;
        dx1 = rd16(m, a3);                          /* 0x063DDE move.w (a3)+, d1 */
        a3 += 2u;
        r->d[1] = set_word(r->d[1], dx1);
        if (rd16(m, a4 + 0xACu) != 0u) {           /* 0x063DE0..0x063DE4 tst.w $ac(a4) ; beq.b $63de8 */
            dx0 = dx1;                              /* 0x063DE6 move.w d1, d0 */
        }
        wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) + dx0)); /* 0x063DE8 add.w d0, $46(a4) */
        dx0 = rd16(m, a3);                          /* 0x063DEC move.w (a3)+, d0 */
        a3 += 2u;
        r->d[0] = set_word(r->d[0], dx0);
        wr16(m, a4 + 0x4Au, (uint16_t)(rd16(m, a4 + 0x4Au) + dx0)); /* 0x063DEE add.w d0, $4a(a4) */
        r->a[3] = a3;
        break;                                      /* 0x063DF2 bra.w $63ebc */
    }
    case 0x0014u:
        wr16(m, a4 + 0x7Au, rd16(m, a3)); a3 += 2u; /* 0x063DF6 move.w (a3)+, $7a(a4) */
        wr16(m, a4 + 0x7Cu, rd16(m, a3)); a3 += 2u; /* 0x063DFA move.w (a3)+, $7c(a4) */
        wr16(m, a4 + 0x7Eu, rd16(m, a3)); a3 += 2u; /* 0x063DFE move.w (a3)+, $7e(a4) */
        r->a[3] = a3;
        break;                                      /* 0x063E02 bra.w $63ebc */
    case 0x0015u:
        wr16(m, a4 + 0x80u, rd16(m, a3)); a3 += 2u; /* 0x063E06 move.w (a3)+, $80(a4) */
        wr16(m, a4 + 0x82u, rd16(m, a3)); a3 += 2u; /* 0x063E0A move.w (a3)+, $82(a4) */
        r->a[3] = a3;
        break;                                      /* 0x063E0E bra.w $63ebc */
    case 0x0016u: {
    L_063E12:
        {
            uint32_t save_sp = r->a[7] - 12u;       /* 0x063E12 movem.l d0-d1/a0, -(a7) */
            uint16_t d1w = rd16(m, a4 + 0x4Au);     /* 0x063E16 move.w $4a(a4), d1 */
            uint16_t d0w = rd16(m, a4 + 0x46u);     /* 0x063E1A move.w $46(a4), d0 */

            r->a[7] = save_sp;
            wr32(m, save_sp + 0u, r->d[0]);
            wr32(m, save_sp + 4u, r->d[1]);
            wr32(m, save_sp + 8u, r->a[0]);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, 0x00063E24u);           /* 0x063E1E jsr $be0b0.l (target is ROM data) */
            r->pc = 0x000BE0B0u;
            return 0;
        }
    L_063E24:
        {
            uint16_t d1w = rd16(m, a3);             /* 0x063E24 move.w (a3), d1 */
            uint16_t d0w;
            r->a[0] = 0x00063E4Cu;                  /* 0x063E26 lea.l $63e4c(pc), a0 */
            /* 0x063E2A nop */
            /* DATA 0x063E4C-0x063E5B: 8-word offset table read by 0x063E2C via 0x063E26 lea.l $63e4c(pc), a0 */
            d0w = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)((uint16_t)r->d[0] * 2u)); /* 0x063E2C move.w (a0, d0.w * 2), d0 */
            d1w = (uint16_t)(d1w + d0w);            /* 0x063E30 add.w d0, d1 */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            push_word(m, r, 0x007Fu);               /* 0x063E32 move.w #$7f, -(a7) */
            push_word(m, r, 0x0000u);               /* 0x063E36 move.w #$0, -(a7) */
            push_word(m, r, rd16(m, a3 + 2u));      /* 0x063E3A move.w $2(a3), -(a7) */
            push_word(m, r, d1w);                   /* 0x063E3E move.w d1, -(a7) */
            push_long(m, r, 0x00063E46u);           /* 0x063E40 jsr $3388.l (target is ROM data) */
            r->pc = 0x00003388u;
            return 0;
        }
    L_063E46:
        r->a[7] += 8u;                              /* 0x063E46 lea.l $8(a7), a7 */
        goto L_063E5C;                              /* 0x063E4A bra.b $63e5c */
    L_063E5C:
        {
            uint32_t sp = r->a[7];                  /* 0x063E5C movem.l (a7)+, d0-d1/a0 */
            r->d[0] = rd32(m, sp + 0u);
            r->d[1] = rd32(m, sp + 4u);
            r->a[0] = rd32(m, sp + 8u);
            r->a[7] = sp + 12u;
        }
        a3 += 4u;                                   /* 0x063E60 addq.w #$4, a3 */
        r->a[3] = a3;
        break;                                      /* 0x063E62 bra.w $63ebc */
    }
    case 0x0017u: {
    L_063E66:
        {
            uint32_t save_sp = r->a[7] - 12u;       /* 0x063E66 movem.l d0-d1/a0, -(a7) */
            uint16_t d1w = rd16(m, a4 + 0x4Au);     /* 0x063E6A move.w $4a(a4), d1 */
            uint16_t d0w = rd16(m, a4 + 0x46u);     /* 0x063E6E move.w $46(a4), d0 */

            r->a[7] = save_sp;
            wr32(m, save_sp + 0u, r->d[0]);
            wr32(m, save_sp + 4u, r->d[1]);
            wr32(m, save_sp + 8u, r->a[0]);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, 0x00063E78u);           /* 0x063E72 jsr $be0b0.l (target is ROM data) */
            r->pc = 0x000BE0B0u;
            return 0;
        }
    L_063E78:
        {
            uint16_t d1w = rd16(m, a3);             /* 0x063E78 move.w (a3), d1 */
            uint16_t d0w;
            r->a[0] = 0x00063EA0u;                  /* 0x063E7A lea.l $63ea0(pc), a0 */
            /* 0x063E7E nop */
            /* DATA 0x063EA0-0x063EAF: 8-word offset table read by 0x063E80 via 0x063E7A lea.l $63ea0(pc), a0 */
            d0w = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)((uint16_t)r->d[0] * 2u)); /* 0x063E80 move.w (a0, d0.w * 2), d0 */
            d1w = (uint16_t)(d1w + d0w);            /* 0x063E84 add.w d0, d1 */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            push_word(m, r, 0x0000u);               /* 0x063E86 move.w #$0, -(a7) */
            push_word(m, r, 0x007Fu);               /* 0x063E8A move.w #$7f, -(a7) */
            push_word(m, r, rd16(m, a3 + 2u));      /* 0x063E8E move.w $2(a3), -(a7) */
            push_word(m, r, d1w);                   /* 0x063E92 move.w d1, -(a7) */
            push_long(m, r, 0x00063E9Au);           /* 0x063E94 jsr $3388.l (target is ROM data) */
            r->pc = 0x00003388u;
            return 0;
        }
    L_063E9A:
        r->a[7] += 8u;                              /* 0x063E9A lea.l $8(a7), a7 */
        goto L_063EB0;                              /* 0x063E9E bra.b $63eb0 */
    L_063EB0:
        {
            uint32_t sp = r->a[7];                  /* 0x063EB0 movem.l (a7)+, d0-d1/a0 */
            r->d[0] = rd32(m, sp + 0u);
            r->d[1] = rd32(m, sp + 4u);
            r->a[0] = rd32(m, sp + 8u);
            r->a[7] = sp + 12u;
        }
        a3 += 4u;                                   /* 0x063EB4 addq.w #$4, a3 */
        r->a[3] = a3;
        break;                                      /* 0x063EB6 bra.w $63ebc */
    }
    default:
        return -1;
    }

    goto L_063EBC;
L_063EBA:
    (void)0;                                        /* 0x063EBA nop */
L_063EBC:
    wr32(m, a4 + 0x1Cu, a3);                        /* 0x063EBC move.l a3, $1c(a4) */
    r->pc = rd32(m, r->a[7]);                       /* 0x063EC0 rts */
    r->a[7] += 4u;
    return 0;
}
