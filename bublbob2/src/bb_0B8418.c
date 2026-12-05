/* ROM 0x0B8418: per-frame handler of the "sparkle/star" object (Ghidra lists
 * the entry 0x40 bytes early, on the data table at 0x0B83D8 that precedes this
 * code). Three entry states: 0x0B8418 arms the +0x2C countdown from a nibble of
 * +0x26 and re-arms the object to 0x0B8492; 0x0B8492 decrements that countdown
 * and, when it expires, draws through 0x0BDC16/0x0BDD3E, stores the returned
 * velocity in +0x2C/+0x28 and resets the animation; 0x0B843A ticks +0x27, adds
 * the velocity to +6/+A and drops the object when it leaves the playfield. */
#include "bb_auto.h"

static int apply_velocity(const f3mem_t *m, f3regs_t *r);

/* 0x0B852C: 32 weights (all 0x0080), indexed by the 5 low bits of A5+0x6D3C. */
static uint16_t weight(const f3mem_t *m, uint16_t idx)
{
    return rd16(m, 0x0B852Cu + 2u * (uint32_t)(idx & 0x1Fu));
}

/* 0x0B847C: hand the object to the sprite builder and return. */
static int draw(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, r->a[6]);                             /* 0x0B847C pea.l (a6) */
    push_long(m, r, 0x000B8484u);                         /* 0x0B847E jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                        /* 0x0B8484 lea 4(a7),a7 */
    r->a[7] = sp + 4u;                                    /* 0x0B8488 rts */
    return 0;
}

/* 0x0B848A: drop the object out of the playfield. */
static int kill(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7];

    wr8(m, a6 + 0x22u, 0u);                               /* 0x0B848A clr.b $22(a6) */
    wr32(m, a6, 0u);                                      /* 0x0B848E clr.l (a6) */
    r->a[7] = sp + 4u;                                    /* 0x0B8490 rts */
    return 0;
}

/* 0x0B8454: add the velocity to the position, drop the object if it left the
 * playfield, else draw it. Also the direct target of 0x0B841C. */
static int apply_velocity(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t d0;

    d0 = rd32(m, a6 + 0x2Cu);                             /* 0x0B8454 */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);              /* 0x0B8458 add.l d0,$6(a6) */
    d0 = rd32(m, a6 + 0x28u);                             /* 0x0B845C */
    r->d[0] = d0;                                         /* 0x0B845C move.l leaves D0 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0);        /* 0x0B8460 add.l d0,$a(a6) */
    if ((int16_t)rd16(m, a6 + 6u) < (int16_t)0xFFF0)      /* 0x0B8464 blt.b $b848a */
        return kill(m, r);
    if ((int16_t)rd16(m, a6 + 6u) > 0x150)                /* 0x0B846C bgt.b $b848a */
        return kill(m, r);
    if ((rd8(m, a6 + 3u) & 0x20u) != 0u)                  /* 0x0B8474 bne.b $b848a */
        return kill(m, r);
    return draw(m, r);                                    /* 0x0B847C */
}

/* 0x0B843A: entered through the object's function pointer, not from 0x0B8418. */
static int state_tick(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if ((int8_t)rd8(m, a6 + 0x27u) >= 0) {                /* 0x0B843A tst.b ; bmi.b $b8446 */
        if ((uint8_t)rd8(m, a6 + 0x27u) != 0u) {          /* 0x0B8440 subq.b ; 0x0B8444 bcc.b */
            wr8(m, a6 + 0x27u, (uint8_t)(rd8(m, a6 + 0x27u) - 1u));
            return draw(m, r);                            /* 0x0B8444 bcc.b $b847c */
        }
        wr8(m, a6 + 0x27u, 0xFFu);
    }
    if ((rd8(m, a6 + 3u) & 0x08u) != 0u)                  /* 0x0B8446 btst.b #3 ; beq.b */
        wr8(m, a6 + 0x27u, 5u);                           /* 0x0B844E */
    return apply_velocity(m, r);                          /* 0x0B8454 */
}

/* 0x0B8492: entered through the object's function pointer. */
static int countdown(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t d0;

    if ((uint16_t)rd16(m, a6 + 0x2Cu) != 0u) {            /* 0x0B8492 subq.w ; 0x0B8496 bcc.w */
        wr16(m, a6 + 0x2Cu, (uint16_t)(rd16(m, a6 + 0x2Cu) - 1u));
        r->a[7] = sp + 4u;                                /* 0x0B852A rts */
        return 0;
    }
    wr16(m, a6 + 0x2Cu, 0xFFFFu);

    wr32(m, a4, 0x000B843Au);                             /* 0x0B849A move.l #$b843a,(a4) */
    wr8(m, a6 + 0x27u, 0xFFu);                            /* 0x0B84A0 move.b #$ff,$27(a6) */
    d0 = (uint32_t)rd16(m, a5 + 0x6D3Cu) & 0x1Fu;         /* 0x0B84A6-0x0B84AA */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[7] = set_word(r->d[7], weight(m, (uint16_t)d0)); /* 0x0B84AE move.w $b852c(pc,d0.w),d7 */

    r->a[0] = rd32(m, a6 + 0x30u);                        /* 0x0B84B4 movea.l $30(a6),a0 */
    push_long(m, r, rd32(m, r->a[0] + 6u));               /* 0x0B84B8 move.l $6(a0),-(a7) */
    push_long(m, r, rd32(m, r->a[0] + 0x0Au));            /* 0x0B84BC move.l $a(a0),-(a7) */
    push_long(m, r, rd32(m, a6 + 6u));                    /* 0x0B84C0 move.l $6(a6),-(a7) */
    push_long(m, r, rd32(m, a6 + 0x0Au));                 /* 0x0B84C4 move.l $a(a6),-(a7) */
    push_word(m, r, 0u);                                  /* 0x0B84C8 move.w #$0,-(a7) */
    push_long(m, r, 0u);                                  /* 0x0B84CC move.l #$0,-(a7) */
    push_long(m, r, 0x000B84D8u);                         /* 0x0B84D2 jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;

    d0 = (uint32_t)rd16(m, r->a[7] + 4u);                 /* 0x0B84D8 move.w $4(a7),d0 */
    r->a[7] += 0x16u;                                     /* 0x0B84DC adda.w #$16,a7 */
    r->d[0] = (d0 >> 8) & 0xFFu;                          /* 0x0B84E0-0x0B84E2 */
    push_word(m, r, (uint16_t)r->d[0]);                   /* 0x0B84E6 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[7]);                   /* 0x0B84E8 move.w d7,-(a7) */
    push_long(m, r, 0u);                                  /* 0x0B84EA move.l #$0,-(a7) */
    push_long(m, r, 0u);                                  /* 0x0B84F0 move.l #$0,-(a7) */
    push_long(m, r, 0x000B84FCu);                         /* 0x0B84F6 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a6 + 0x2Cu, rd32(m, r->a[7] + 4u));           /* 0x0B84FC move.l $4(a7),$2c(a6) */
    wr32(m, a6 + 0x28u, rd32(m, r->a[7]));                /* 0x0B8502 move.l (a7),$28(a6) */
    r->a[7] += 0x0Cu;                                     /* 0x0B8506 adda.w #$c,a7 */
    wr32(m, a6 + 0x38u, 0x000B6B64u);                     /* 0x0B850A */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);                         /* 0x0B8512 */
    wr16(m, a6 + 0x3Cu, 0u);                              /* 0x0B8518 clr.w $3c(a6) */
    return draw(m, r);                                    /* 0x0B851C-0x0B852A */
}

int Bb_0B8418(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a6 = r->a[6];
    uint32_t d0;

    /* 0x0B8418: subq.b #1,$27(a6) ; bcc.b $b8454 */
    if ((uint8_t)rd8(m, a6 + 0x27u) != 0u) {
        wr8(m, a6 + 0x27u, (uint8_t)(rd8(m, a6 + 0x27u) - 1u));
        return apply_velocity(m, r);                      /* 0x0B841C bcc.b $b8454 */
    }
    wr8(m, a6 + 0x27u, 0xFFu);

    /* 0x0B841E-0x0B8432: arm +0x2C = 0x3C + ((0x0F & +0x26) << 4) */
    d0 = ((uint32_t)rd8(m, a6 + 0x26u) & 0x0Fu) << 4;     /* 0x0B841E-0x0B8428 */
    r->d[0] = set_word(d0, (uint16_t)(d0 + 0x3Cu));       /* 0x0B842A addi.w #$3c,d0 */
    wr16(m, a6 + 0x2Cu, (uint16_t)r->d[0]);               /* 0x0B842E move.w d0,$2c(a6) */
    wr32(m, a4, 0x000B8492u);                             /* 0x0B8432 move.l #$b8492,(a4) */
    return countdown(m, r);                               /* 0x0B8438 bra.b $b8492 */
}
