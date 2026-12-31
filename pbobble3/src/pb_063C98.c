/* partial 0x063C98: bytecode script dispatcher for object A4 using script cursor A3. */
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
    uint16_t op = rd16(m, a3);                      /* 0x063C98 move.w (a3)+, d0 */
    uint16_t idx;
    uint16_t tbl_off;

    a3 += 2u;
    r->a[3] = a3;
    idx = (uint16_t)(op + op);                      /* 0x063C9A add.w d0, d0 */
    tbl_off = rd16(m, 0x00063CA4u + (uint32_t)(int32_t)(int16_t)idx); /* 0x063C9C move.w $63ca4(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], tbl_off);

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
    case 0x0011u:
        return -1;                                  /* 0x063D8A..0x063DD8 calls data addresses 0x151634, 0x0BE0B0 (no capture reaches it yet, not counted) */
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
    case 0x0016u:
        return -1;                                  /* 0x063E12..0x063E62 calls data addresses 0x0BE0B0, 0x003388 (no capture reaches it yet, not counted) */
    case 0x0017u:
        return -1;                                  /* 0x063E66..0x063EB6 calls data addresses 0x0BE0B0, 0x003388 (no capture reaches it yet, not counted) */
    default:
        return -1;
    }

    wr32(m, a4 + 0x1Cu, a3);                        /* 0x063EBC move.l a3, $1c(a4) */
    r->a[7] += 4u;                                  /* 0x063EC0 rts */
    return 0;
}
