/* ROM 0x030FC4: integrate beam Z velocity/position, push trail ring entry, and run 0x031006 */
#include "gl_auto.h"

static uint32_t divs16(uint32_t dividend, uint16_t divisor)
{
    int16_t sdiv = (int16_t)divisor;
    int32_t num = (int32_t)dividend;
    int32_t q;
    int32_t rem;

    if (sdiv == 0) {
        return dividend;
    }
    q = num / (int32_t)sdiv;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)sdiv;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

/* 0x031006 */
static int sGl_031006(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint16_t d2w = (uint16_t)r->d[2];
    uint32_t d0;
    uint16_t d0w;
    uint16_t d1w;
    uint16_t d6w;
    uint32_t a0;
    uint32_t a1;

    /* 0x031006..031020 clamp d2w to [1, 0x1EBF] */
    if (d2w == 0u || (int16_t)d2w < 0) {               /* 0x031006 beq.b $3101e ; 0x03100E blt.b $3101e */
        r->d[2] = 1u;                                   /* 0x03101E moveq #1,d2 */
        d2w = 1u;
        wr32(m, a4 + 0x10u, 0xFFFF0100u);               /* 0x031020 move.l #$ffff0100,$10(a4) */
    } else if (d2w >= 0x1EC0u) {                        /* 0x031008 cmpi.w #$1ec0,d2 ; bcs.b $31028 */
        d2w = 0x1EBFu;                                  /* 0x031010 move.w #$1ebf,d2 */
        r->d[2] = set_word(r->d[2], d2w);
        wr32(m, a4 + 0x10u, 0x001DBF00u);               /* 0x031014 move.l #$1dbf00,$10(a4) */
    }

    wr16(m, a3 + 4u, d2w);                              /* 0x031028 move.w d2,$4(a3) */
    d0 = divs16(rd32(m, a4 + 0x0Cu), d2w);              /* 0x03102C..031030 move.l $c(a4),d0 ; divs.w d2,d0 */
    wr16(m, a3 + 6u, (uint16_t)d0);                     /* 0x031032 move.w d0,$6(a3) */

    if ((int16_t)d2w >= 0x0900) {                       /* 0x031036 cmpi.w #$900,d2 ; blt.b $31042 */
        d0 = set_word(d0, 0x00D0u);                     /* 0x03103C move.w #$d0,d0 */
    } else {
        int16_t t;
        d0 = rd8(m, (uint32_t)(0x0002EE74 + (int32_t)(int16_t)d2w)); /* 0x031042..031044 */
        t = (int16_t)((int16_t)d0 - 0x14);              /* 0x03104A subi.w #$14,d0 */
        if (t < 0) {                                    /* 0x03104E bpl.b $31052 */
            d0 = 0u;                                    /* 0x031050 moveq #0,d0 */
        } else {
            d0 = (uint16_t)t & 0x00F0u;                 /* 0x031052 andi.w #$f0,d0 */
        }
    }

    d0w = (uint16_t)d0;
    d1w = d0w;                                          /* 0x031056 move.w d0,d1 */
    d0w = (uint16_t)(d0w + 1u);                         /* 0x031058 addq.w #1,d0 */
    wr8(m, a3 + 0x0Au, (uint8_t)d0w);                   /* 0x03105A move.b d0,$a(a3) */
    wr8(m, a3 + 0x0Bu, (uint8_t)d0w);                   /* 0x03105E move.b d0,$b(a3) */
    d1w >>= 4;                                          /* 0x031062 lsr.w #4,d1 */
    wr16(m, a3 + 8u, d1w);                              /* 0x031064 move.w d1,$8(a3) */
    wr16(m, a4 + 0x18u, (uint16_t)(rd16(m, a4 + 0x18u) + 1u)); /* 0x031068 addq.w #1,$18(a4) */

    a0 = rd32(m, a4 + 0x14u);                           /* 0x03106C movea.l $14(a4),a0 */
    d6w = rd16(m, a0 + 4u);                             /* 0x031070 move.w $4(a0),d6 */
    a0 += 0x0Cu;                                        /* 0x031074 lea $c(a0),a0 */
    a1 = a4 + 0x01A8u;                                  /* 0x031078 lea $1a8(a4),a1 */
    if (a0 >= a1) {                                     /* 0x03107C cmpa.l a1,a0 ; bcs.b $31084 */
        a0 = a4 + 0x0118u;                              /* 0x031080 lea $118(a4),a0 */
    }
    d0w = rd16(m, a0 + 4u);                             /* 0x031084 move.w $4(a0),d0 */
    if ((int16_t)d0w > (int16_t)d6w) {                  /* 0x031088 cmp.w d6,d0 ; ble.b $3108e */
        d0w = d6w;                                      /* 0x03108C move.w d6,d0 */
    }

    if (rd8(m, a4 + 0x4Au) == 0u) {                     /* 0x03108E tst.b $4a(a4) ; bne.b $310ac */
        d1w = (uint16_t)(d0w - 0x0100u - rd16(m, a4 + 0x45u)); /* 0x031094..03109A */
        if (d1w <= 0x0070u) {                           /* 0x03109E cmpi.w #$70,d1 ; bhi.b $310ac */
            d0w = (uint16_t)(rd16(m, a4 + 0x45u) + 0x00FFu); /* 0x0310A4..0310A8 */
        }
    }

    r->d[0] = set_word(d0, d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = a0;
    r->a[1] = a1;

    if ((rd8(m, a4 + 0x19u) & 1u) != 0u) {              /* 0x0310AC btst.b #0,$19(a4) ; beq.b $310d6 */
        uint16_t d7w = d0w;                             /* 0x0310B4 move.w d0,d7 */
        uint32_t d2 = (uint32_t)((int32_t)(int16_t)(d0w - 0x0100u) << 8); /* 0x0310B6..0310BE */
        r->d[7] = set_word(r->d[7], d7w);
        r->d[2] = d2;
        push_long(m, r, 0x000310C6u);                   /* 0x0310C0 jsr $28c36.l */
        if (Gl_028C36(m, r) < 0) {
            return -1;
        }
        wr8(m, a4 + 0x50u, (uint8_t)r->d[3]);           /* 0x0310C6 move.b d3,$50(a4) */
        if ((int16_t)rd16(m, a4 + 0x1Au) >= 0) {        /* 0x0310CA tst.w $1a(a4) ; bmi.b $310d4 */
            wr8(m, a4 + 0x51u, (uint8_t)r->d[3]);       /* 0x0310D0 move.b d3,$51(a4) */
        }
        r->d[0] = set_word(r->d[0], d7w);               /* 0x0310D4 move.w d7,d0 */
    }

    r->a[0] = 0x0003116Au;                              /* 0x0310D6 lea $3116a(pc),a0 */
    push_long(m, r, 0x000310E0u);                       /* 0x0310DA jsr $2941e.l */
    if (Gl_02941E(m, r) < 0) {
        return -1;
    }

    if (rd8(m, a4 + 0x4Au) == 0u &&                     /* 0x0310E0 tst.b $4a(a4) */
        (int16_t)rd16(m, a4 + 0x1Au) < 0 &&             /* 0x0310E6 tst.w $1a(a4) ; bpl.b $310fc */
        rd8(m, a4 + 0x5Cu) == 0u &&                     /* 0x0310EC tst.b $5c(a4) */
        (int8_t)rd8(m, a4 + 0x22u) >= 0) {              /* 0x0310F2 tst.b $22(a4) ; bmi.b $310fc */
        return -1;                                      /* 0x0310F8 -> 0x0316C0 (no capture reaches it yet, not counted) */
    }

    d0 = rd32(m, a4 + 0x60u);                           /* 0x0310FC move.l $60(a4),d0 */
    r->d[0] = d0;
    if ((int32_t)d0 >= 0) {                             /* 0x031100 bmi.b $31140 */
        uint32_t p = d0;                                /* 0x031102 movea.l d0,a0 */
        uint8_t d5b = rd8(m, p++);                      /* 0x031104..031106 moveq #0,d5 ; move.b (a0)+,d5 */
        r->a[0] = p;
        r->d[5] = d5b;
        if ((int8_t)d5b < 0) {                          /* 0x031108 bpl.b $31114 */
            wr32(m, a4 + 0x60u, 0xFFFFFFFFu);           /* 0x03110A move.l #$ffffffff,$60(a4) */
        } else {
            uint16_t d5w = d5b;
            wr32(m, a4 + 0x60u, p);                     /* 0x031114 move.l a0,$60(a4) */
            if (rd32(m, a4 + 0x54u) != 0x00404B14u) {   /* 0x031118 cmpi.l #$404b14,$54(a4) ; beq.b $31124 */
                d5w = (uint16_t)(d5w + 6u);             /* 0x031122 addq.w #6,d5 */
            }
            r->d[5] = d5w;
            r->a[0] = 0x000C00AAu;                      /* 0x031124 lea $c00aa.l,a0 */
            r->d[0] = rd32(m, a4 + 0x64u);              /* 0x03112A move.l $64(a4),d0 */
            r->d[1] = rd32(m, a4 + 0x68u);              /* 0x03112E move.l $68(a4),d1 */
            r->d[2] = 0xFFFF8000u;                      /* 0x031132 move.l #$ffff8000,d2 */
            r->d[3] = 0x10u;                            /* 0x031138 moveq #$10,d3 */
            push_long(m, r, 0x00031140u);               /* 0x03113A jsr $295a8.l */
            if (Gl_0295A8(m, r) < 0) {
                return -1;
            }
        }
    }

    r->a[7] += 4u;                                      /* 0x031140 rts */
    return 0;
}

int Gl_030FC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0 = (int32_t)r->d[0] >> 1;                 /* 0x030FC4 asr.l #1,d0 */
    int32_t d1 = d0 >> 1;                               /* 0x030FC6..030FC8 move.l d0,d1 ; asr.l #1,d1 */
    uint32_t sh = r->d[6] & 63u;
    uint32_t a2;
    uint32_t a3;
    uint16_t d2w;

    d0 += d1;                                           /* 0x030FCA add.l d1,d0 */
    d0 = (int32_t)(int16_t)r->d[2] * (int32_t)(int16_t)d0; /* 0x030FCC muls.w d2,d0 */
    d0 >>= 8;                                           /* 0x030FCE asr.l #8,d0 */
    d1 = (int32_t)rd32(m, a4 + 0x28u);                  /* 0x030FD0 move.l $28(a4),d1 */
    d0 -= d1;                                           /* 0x030FD4 sub.l d1,d0 */
    if (sh >= 32u) {                                    /* 0x030FD6 asr.l d6,d0 */
        d0 = (d0 < 0) ? -1 : 0;
    } else {
        d0 >>= sh;
    }
    d1 += d0;                                           /* 0x030FD8 add.l d0,d1 */
    wr32(m, a4 + 0x28u, (uint32_t)d1);                  /* 0x030FDA move.l d1,$28(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)d1); /* 0x030FDE add.l d1,$c(a4) */

    a3 = rd32(m, a4 + 0x14u) + 0x0Cu;                   /* 0x030FE2..030FEA movea.l $14(a4),a3 ; lea $c(a3),a3 */
    a2 = a4 + 0x01A8u;                                  /* 0x030FE6 lea $1a8(a4),a2 */
    if (a3 >= a2) {                                     /* 0x030FEE..030FF0 cmpa.l a2,a3 ; bcs.b $30ff6 */
        a3 = a4 + 0x0118u;                              /* 0x030FF2 lea $118(a4),a3 */
    }
    wr32(m, a4 + 0x14u, a3);                            /* 0x030FF6 move.l a3,$14(a4) */
    wr32(m, a3, rd32(m, a4 + 8u));                      /* 0x030FFA move.l $8(a4),(a3) */

    d2w = (uint16_t)(rd16(m, a4 + 0x11u) + 0x0100u);    /* 0x030FFE..031002 move.w $11(a4),d2 ; addi.w #$100,d2 */
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[2] = a2;
    r->a[3] = a3;
    return sGl_031006(m, r);                            /* falls into 0x031006 */
}
