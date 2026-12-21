/* ROM 0x034EF8: AI reaction to a projectile: if Kk_034ED2 says it is close go to 0x034CF0; else wait (0x034BEA) until its 4-frame projection is within the threshold, then start the move of table 0x034634 through Kk_034FB6. Every captured path ends at the frame yield 0x000A86. */
#include "kk_auto.h"

/* 0x02A8A2: yield one frame (jsr $a86.w). */
static int s_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* 0x02ADD8: threshold from the first active projectile A3+0x2C / A3+0x30. */
static void s_02ADD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    r->a[0] = rd32(m, r->a[3] + 0x2Cu);                            /* 0x02ADD8 movea.l $2c(a3),a0 */
    if (rd8(m, r->a[0] + 1u) == 0u) {                              /* 0x02ADDC tst.b $1(a0) ; bne.b $2adf2 */
        r->a[0] = rd32(m, r->a[3] + 0x30u);                        /* 0x02ADE2 movea.l $30(a3),a0 */
        if (rd8(m, r->a[0] + 1u) == 0u) {                          /* 0x02ADE6 tst.b $1(a0) ; bne.b $2adf2 */
            r->d[0] = set_word(r->d[0], 0x7FFFu);                  /* 0x02ADEC move.w #$7fff,d0 */
            r->a[7] += 4u;                                         /* 0x02ADF0 rts */
            return;
        }
    }
    d0 = rd32(m, r->a[0] + 0x34u);                                 /* 0x02ADF2 move.l $34(a0),d0 */
    if (d0 & 0x80000000u) {                                        /* 0x02ADF6 bpl.b $2adfa */
        d0 = 0u - d0;                                              /* 0x02ADF8 neg.l d0 */
    }
    d0 <<= 4;                                                      /* 0x02ADFA lsl.l #$4,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02ADFC swap d0 */
    r->d[0] = set_word(d0, (uint16_t)(d0 + 0x10u));                /* 0x02ADFE addi.w #$10,d0 */
    r->a[7] += 4u;                                                 /* 0x02AE02 rts */
}

/* 0x034BEA with its two waits (Kk_034BEA stops at them): 1 = returned to the
 * caller with D0.w = 0 / -1, 0 = yielded at 0x000A86, -1 = undecompiled. */
static int s_034BEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x132u, 0x0060u);                                 /* 0x034BEA move.w #$60,$132(a2) */
    push_long(m, r, 0x00034BF6u);                                  /* 0x034BF0 jsr $347fc.l */
    if (Kk_0347FC(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0x8000u) == 0u) {                               /* 0x034BF6 bmi.w $34c10 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x034BFA clr.w $58(a2) */
        wr16(m, a2 + 0x132u, 0x005Fu);                             /* 0x034BFE subq.w #$1,$132(a2) ; 0x034C02 bmi.w $34c4a: not on the first pass */
        push_long(m, r, 0x00034C0Cu);                              /* 0x034C06 jsr $2a8a2.l */
        return s_yield(m, r);
    }

    push_long(m, r, 0x00034C16u);                                  /* 0x034C10 jsr $2add8.l */
    s_02ADD8(m, r);
    wr16(m, a2 + 0x132u, (uint16_t)r->d[0]);                       /* 0x034C16 move.w d0,$132(a2) */
    push_long(m, r, 0x00034C20u);                                  /* 0x034C1A jsr $347fc.l */
    if (Kk_0347FC(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x034C20 beq.w $34c4a */
        r->d[0] = set_word(r->d[0], 0u);                           /* 0x034C4A move.w #$0,d0 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                             /* 0x034C4E rts */
        return 1;
    }
    r->d[0] = set_word(r->d[0], 4u);                               /* 0x034C24 move.w #$4,d0 */
    push_long(m, r, 0x00034C2Eu);                                  /* 0x034C28 jsr $2ac72.l */
    if (Kk_02AC72(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a2 + 0x132u)) { /* 0x034C2E cmp.w $132(a2),d0 ; 0x034C32 ble.w $34c44 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x034C36 clr.w $58(a2) */
        push_long(m, r, 0x00034C40u);                              /* 0x034C3A jsr $2a8a2.l */
        return s_yield(m, r);
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);                          /* 0x034C44 move.w #$ffff,d0 */
    r->a[7] += 4u;                                                 /* 0x034C48 rts */
    return 1;
}

int Kk_034EF8(const f3mem_t *m, f3regs_t *r)
{
    int st;

    push_long(m, r, 0x00034EFEu);                                  /* 0x034EF8 jsr $34ed2.l */
    if (Kk_034ED2(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x034EFE beq.w $34cf0 */
        r->pc = 0x034CF0u;
        return Kk_034CF0(m, r);
    }

    push_long(m, r, 0x00034F08u);                                  /* 0x034F02 jsr $34bea.l */
    st = s_034BEA(m, r);
    if (st <= 0) {
        return st;                                                 /* yielded inside 0x034BEA */
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x034F08 beq.w $337c8 */
        r->pc = 0x0337C8u;                                         /* (no capture reaches it yet, not counted) */
        return Kk_0337C8(m, r);
    }

    r->d[0] = set_word(r->d[0], 4u);                               /* 0x034F0C bra.w $34f1a ; 0x034F1A move.w #$4,d0 */
    r->a[0] = 0x00034634u;                                         /* 0x034F1E lea.l $34634.l,a0 */
    push_long(m, r, 0x00034F2Au);                                  /* 0x034F24 jsr $34fb6.l */
    return Kk_034FB6(m, r);                                        /* yields at 0x000A86 inside 0x02AA50 */
    /* 0x034F2A..0x034F48 runs after the yield (no capture reaches it yet, not counted) */
}
