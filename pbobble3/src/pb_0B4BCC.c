/* ROM 0x0B4BCC: unreachable dead duplicate after 0x0B4BCA rts with unbalanced stack push at 0x0B4C10, while 0x0B4C52..0x0B4C59 is already handled by 0x0B49D8: probe neighbor bubble colors via 0x0B1494 and queue sprite via Pb_002A70. */
#include "pb_auto.h"

/* helper 0x0B4CBE: compute board cell pointer A1 = A4 + (D2.w * width + D1.w) * 16. */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_d5 = r->d[5];
    int16_t d1w = (int16_t)(int8_t)(r->d[1] & 0xFFu); /* 0x0B4CC2 ext.w d1 */
    int16_t d2w = (int16_t)(int8_t)(r->d[2] & 0xFFu); /* 0x0B4CC4 ext.w d2 */
    uint16_t d5w = (uint16_t)rd8(m, 0x0041F828u);   /* 0x0B4CC6..0x0B4CC8 */

    push_long(m, r, save_d5);                       /* 0x0B4CBE movem.l d5, -(a7) */
    d2w = (int16_t)((uint16_t)d2w * d5w);           /* 0x0B4CCE mulu.w d5, d2 */
    d2w = (int16_t)(d2w + d1w);                     /* 0x0B4CD0 add.w d1, d2 */
    d2w = (int16_t)((uint16_t)d2w << 4);            /* 0x0B4CD2 lsl.w #$4, d2 */
    r->a[1] = r->a[4] + (uint32_t)(int32_t)d2w;     /* 0x0B4CD4..0x0B4CD6 movea.l a4, a1 ; adda.w d2, a1 */
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = set_word(r->d[2], (uint16_t)d2w);
    r->d[5] = rd32(m, r->a[7]);                     /* 0x0B4CD8 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B4CDC rts */
    return 0;
}

/* helper 0x0B1494: read bubble type at neighbor dir D0.b of cell A1 into D1.b (0xFF if out of bounds). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t save_sp = r->a[7] - 12u;
    uint32_t a2;
    int16_t d0w;
    uint8_t d1b, d2b;

    r->a[7] = save_sp;                              /* 0x0B1494 movem.l d0/d2/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, a1);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B1498..0x0B14AA */
        a2 = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {                                        /* 0x0B14AC..0x0B14B2 */
        a2 = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }

    d0w = (int16_t)(int8_t)(r->d[0] & 0xFFu);       /* 0x0B14C2 ext.w d0 */
    d1b = rd8(m, a2 + (uint32_t)((int32_t)d0w * 2)); /* 0x0B14C4 move.b (a2, d0.w*2), d1 */
    d2b = rd8(m, a2 + 1u + (uint32_t)((int32_t)d0w * 2)); /* 0x0B14C8 move.b $1(a2, d0.w*2), d2 */
    d1b = (uint8_t)(d1b + rd8(m, a1 + 4u));         /* 0x0B14CC add.b $4(a1), d1 */
    d2b = (uint8_t)(d2b + rd8(m, a1 + 5u));         /* 0x0B14D0 add.b $5(a1), d2 */

    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    r->a[2] = a2;

    if (d2b >= 0x0Fu || (int8_t)d2b < 0 ||          /* 0x0B14D4..0x0B14E8 */
        (int8_t)d1b < 0 || d1b >= rd8(m, 0x0041F828u)) {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;  /* 0x0B14F6 move.b #$ff, d1 */
    } else {
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];                          /* 0x0B14EE movea.l a1, a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u); /* 0x0B14F0 move.b $2(a2), d1 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B14FA movem.l (a7)+, d0/d2/a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u;
    r->a[7] += 4u;                                  /* 0x0B14FE rts */
    return 0;
}

int Pb_0B4BCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];
    uint32_t a1, a2;
    uint8_t dir = 0u;
    uint16_t d3w, sx, sy;
    uint32_t save_sp;
    int matched = 0;
    int rc;

    if (entry_pc == 0x000B4C52u) {
        goto L_0B4C52;
    }

    r->a[7] -= 8u;                                  /* 0x0B4BCC movem.l d1/a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[2]);

    a1 = rd32(m, 0x0041F694u);                      /* 0x0B4BD0 movea.l $41f694.l, a1 */
    r->a[1] = a1;
    r->d[0] &= 0xFFFFFF00u;                         /* 0x0B4BD6 clr.b d0 */

    for (;;) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | dir;
        push_long(m, r, 0x000B4BDEu);               /* 0x0B4BD8 jsr $b1494.l */
        sub_0B1494(m, r);
        if ((uint8_t)r->d[1] == rd8(m, a0 + 2u)) {  /* 0x0B4BDE..0x0B4BE2 cmp.b $2(a0), d1 ; beq.w $b4c02 */
            matched = 1;
            break;
        }
        dir = (uint8_t)(dir + 1u);                  /* 0x0B4BE6 addi.b #$1, d0 */
        if (dir >= 6u) {                            /* 0x0B4BEA..0x0B4BEE cmpi.b #$6, d0 ; bcs.b $b4bd8 */
            break;
        }
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | dir;

    if (matched) {
        d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u); /* 0x0B4C02..0x0B4C0C */
    } else {
        uint8_t d1b = (uint8_t)(rd8(m, a0 + 2u) - 1u); /* 0x0B4BF0..0x0B4BF4 move.b $2(a0), d1 ; subi.b #1, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        d3w = (uint16_t)((int16_t)(int8_t)d1b + 0x0108); /* 0x0B4BF8..0x0B4C00 move.b d1, d3 ; ext.w d3 ; addi.w #$108, d3 ; bra.b $b4c10 */
    }
    r->d[3] = set_word(r->d[3], d3w);

    r->a[7] -= 8u;                                  /* 0x0B4C10 movem.l d1/a2, -(a7) (dead-code stack bug: pushes instead of popping) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[2]);

    a2 = rd32(m, a0 + 0xBCu);                       /* 0x0B4C14 movea.l $bc(a0), a2 */
    r->a[2] = a2;
    sx = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u); /* 0x0B4C18..0x0B4C22 */
    sy = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u); /* 0x0B4C26..0x0B4C30 */
    r->d[1] = set_word(r->d[1], sx);
    r->d[2] = set_word(r->d[2], sy);

    push_word(m, r, 0x0000u);                       /* 0x0B4C34 move.w #$0, -(a7) */
    push_word(m, r, d3w);                           /* 0x0B4C38 move.w d3, -(a7) */
    push_word(m, r, sy);                            /* 0x0B4C3A move.w d2, -(a7) */
    push_word(m, r, sx);                            /* 0x0B4C3C move.w d1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0B4C3E move.w #$0, -(a7) */
    push_long(m, r, 0x0001C93Eu);                   /* 0x0B4C42 move.l #$1c93e, -(a7) */
    push_long(m, r, 0x000B4C4Eu);                   /* 0x0B4C48 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x0B4C4E lea.l $e(a7), a7 */
    if (entry_pc == 0x000B4BCCu) {
        r->pc = 0x000B4C52u;
        return 0;
    }

L_0B4C52:
    r->d[1] = rd32(m, r->a[7]);                     /* 0x0B4C52 movem.l (a7)+, d1 */
    r->a[7] += 4u;

    /* 0x0B4C56 bra.w $b4bc6 -> 0x0B4BC6 movem.l (a7)+, d0-d4/a0-a4 ; 0x0B4BCA rts */
    save_sp = r->a[7];
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[3] = rd32(m, save_sp + 32u);
    r->a[4] = rd32(m, save_sp + 36u);
    r->a[7] = save_sp + 40u + 4u;
    return 0;
}
