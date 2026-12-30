/* ROM 0x067008: initialize tilemap/line RAM at 0x624000..0x62BFFF and 0x620000..0x620FFF from table 0x0670A4 and set 0x626000/0x6261FE. */
#include "pb_auto.h"

/* ROM 0x067094: fill 232 words at A1 with D0.w and advance A1 by 0x30 bytes. */
static int sub_067094(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = 0x00E7u;                         /* 0x067094 move.w #$e7, d1 */

    do {                                            /* 0x067098..0x06709A */
        wr16(m, a1, d0w);                           /* 0x067098 move.w d0, (a1)+ */
        a1 += 2u;
    } while (d1w-- != 0u);                          /* 0x06709A dbra d1, $67098 */

    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[1] = a1 + 0x30u;                           /* 0x06709E lea.l $30(a1), a1 */
    r->a[7] += 4u;                                  /* 0x0670A2 rts */
    return 0;
}

int Pb_067008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a0, a1;
    uint32_t d0;
    uint16_t d3w;

    r->a[7] = save_sp;                              /* 0x067008 movem.l d0-d3/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);
    wr32(m, save_sp + 24u, r->a[2]);
    wr32(m, save_sp + 28u, r->a[3]);

    a0 = 0x000670A4u;                               /* 0x06700C lea.l $670a4(pc), a0 */
    a1 = 0x00624000u;                               /* 0x067010 lea.l $624000.l, a1 */
    d3w = 7u;                                       /* 0x067016 moveq #$7, d3 */
    d0 = 0u;                                        /* 0x067018 moveq #$0, d0 */
    if (rd8(m, a5 - 0x7EC2u) == 0u) {               /* 0x06701A..0x06701E tst.b -$7ec2(a5) ; bne.b $67022 */
        d0 = 0x30u;                                 /* 0x067020 moveq #$30, d0 */
    }
    a1 += d0;                                       /* 0x067022 adda.l d0, a1 */
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);            /* 0x067024 move.w d0, -$7ec0(a5) */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[3] = (uint32_t)d3w;

    do {                                            /* 0x067028..0x06703C */
        static const uint32_t rets[4] = { 0x0006702Cu, 0x00067030u, 0x00067034u, 0x00067038u };
        uint32_t i;
        for (i = 0u; i < 4u; i++) {
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0])); /* move.w (a0)+, d0 */
            r->a[0] += 2u;
            push_long(m, r, rets[i]);               /* bsr.b $67094 */
            sub_067094(m, r);
        }
        r->a[1] += 0x0800u;                         /* 0x067038 lea.l $800(a1), a1 */
    } while (d3w-- != 0u);                          /* 0x06703C dbra d3, $67028 */

    a1 = 0x00620000u;                               /* 0x067040 lea.l $620000.l, a1 */
    d3w = 7u;                                       /* 0x067046 moveq #$7, d3 */
    d0 = 0x00624000u;                               /* 0x067048 move.l #$624000, d0 */
    d0 >>= 8;                                       /* 0x06704E lsr.l #$8, d0 */
    d0 >>= 4;                                       /* 0x067050 lsr.l #$4, d0 */
    d0 <<= 8;                                       /* 0x067052 lsl.l #$8, d0 */
    d0 <<= 2;                                       /* 0x067054 lsl.l #$2, d0 */
    d0 = set_word(d0, (uint16_t)(d0 + 0x000Fu));    /* 0x067056 addi.w #$f, d0 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x7FFFu));    /* 0x06705A andi.w #$7fff, d0 */

    do {                                            /* 0x06705E..0x06706E */
        uint16_t d1w = 0x00FFu;                     /* 0x06705E move.w #$ff, d1 */
        do {
            wr16(m, a1, (uint16_t)d0);              /* 0x067062 move.w d0, (a1)+ */
            a1 += 2u;
        } while (d1w-- != 0u);                      /* 0x067064 dbra d1, $67062 */
        r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28); /* 0x067068 ror.l #$4, d2 */
        d0 = set_word(d0, (uint16_t)(d0 + 0x0400u)); /* 0x06706A addi.w #$400, d0 */
    } while (d3w-- != 0u);                          /* 0x06706E dbra d3, $6705e */

    if (rd16(m, a5 - 0x7EC2u) == 0u) {              /* 0x067072..0x067076 tst.w -$7ec2(a5) ; bne.w $67086 */
        wr16(m, 0x00626000u, 0x0800u);              /* 0x06707A move.w #$800, $626000.l */
    } else {
        wr16(m, 0x006261FEu, 0x0800u);              /* 0x067086 move.w #$800, $6261fe.l */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x06708E movem.l (a7)+, d0-d3/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[2] = rd32(m, save_sp + 24u);
    r->a[3] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x067092 rts */
    return 0;
}
