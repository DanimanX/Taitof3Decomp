/* ROM 0x1433A4: per-frame step of the object at A1 -- dispatch on the state word
 * at A1+8 through the 4-entry pointer table at 0x1433B4 (D1.w index, scale 4)
 * and run that state's handler; state 1 is a moving/falling platform that hands
 * over to state 2 when it reaches Y=0x3F0, and state 2 just counts its timer. */
#include "ea_auto.h"

/* ROM 0x143580: take the first free 0xA-byte slot of the 16 at A4+0x60 and
 * seed it (state 1, timer 4, x, y = word(A5+0x1C9E)-0x20, kind); D0 and A0 are
 * saved/restored around the scan. Called with the two words at SP+4/SP+6. */
static void ea_143580_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = a4 + 0x60u;
    uint16_t x = rd16(m, r->a[7] + 4u), kind = rd16(m, r->a[7] + 6u);
    int i;

    r->a[7] -= 4u;                             /* 0x143580 link.w a6,#0 */
    for (i = 0; i < 16; i++) {                 /* 0x14358C move.w #$f,d0 + dbra */
        if (rd16(m, a0) != 0) {                /* 0x143590 tst.w (a0) ; bne next */
            a0 += 0xAu;                        /* 0x1435BC lea $a(a0),a0 */
            continue;
        }
        wr16(m, a0 + 0u, 1u);                  /* 0x143596 */
        wr16(m, a0 + 2u, 4u);                  /* 0x14359A */
        wr16(m, a0 + 4u, x);                   /* 0x1435A0 move.w $8(a6),$4(a0) */
        wr16(m, a0 + 6u,                      /* 0x1435A6..0x1435AE */
             (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x20u));
        wr16(m, a0 + 8u, kind);                /* 0x1435B2 move.w $a(a6),$8(a0) */
        break;                                 /* 0x1435B8 bra */
    }
    r->a[7] += 4u;                             /* 0x1435C8 unlk a6 */
    r->a[7] += 4u;                             /* 0x1435CA rts pops the return address */
}

/* 0x1433C4 (state 0): while the word at (A0) is negative, arm the flag bit at
 * A4+0x23 and move to state 1. */
static void ea_1433C4_state0(const f3mem_t *m, f3regs_t *r, uint32_t a1, uint32_t a4)
{
    uint8_t v;

    if ((int16_t)rd16(m, r->a[0]) >= 0)        /* 0x1433C4 tst.w (a0) ; bpl rts */
        return;
    wr16(m, a1 + 0x8u, 1u);                    /* 0x1433CA move.w #1,$8(a1) */
    v = rd8(m, a4 + 0x23u);                    /* 0x1433D0 bset.b d0,$23(a4) */
    wr8(m, a4 + 0x23u, (uint8_t)(v | (uint8_t)(1u << (r->d[0] & 7u))));
}

/* 0x1433D6 (state 1): integrate the velocity pair at A1+0x16/+0x1A into the
 * position at A1+0xE/+0x12, accelerate A1+0x1A until Y reaches 0x3F0, then
 * clear the flag, re-latch state 2 and queue two slot entries at A4+0x60. */
static void ea_1433D6_state1(const f3mem_t *m, f3regs_t *r, uint32_t a1, uint32_t a4)
{
    uint32_t d1, d2, d0;
    uint8_t v;

    d1 = rd32(m, a1 + 0x16u);                  /* 0x1433D6 move.l $16(a1),d1 */
    d2 = rd32(m, a1 + 0x1Au);                  /* 0x1433DA move.l $1a(a1),d2 */
    r->d[1] = d1;
    r->d[2] = d2;
    wr32(m, a1 + 0x0Eu, rd32(m, a1 + 0x0Eu) + d1);   /* 0x1433DE add.l d1,$e(a1) */
    wr32(m, a1 + 0x12u, rd32(m, a1 + 0x12u) + d2);   /* 0x1433E2 add.l d2,$12(a1) */
    wr32(m, a1 + 0x1Au, rd32(m, a1 + 0x1Au) + 0x2000u);  /* 0x1433E6 */
    if ((int32_t)rd32(m, a1 + 0x1Au) > 0x60000)          /* 0x1433EE cmpi.l ; ble */
        wr32(m, a1 + 0x1Au, 0x60000u);                   /* 0x1433FA clamp */
    if ((int16_t)rd16(m, a1 + 0x12u) < 0x3F0)            /* 0x143402 cmpi.w ; blt rts */
        return;

    v = rd8(m, a4 + 0x23u);                    /* 0x14340C bclr.b d0,$23(a4) */
    wr8(m, a4 + 0x23u, (uint8_t)(v & ~(uint8_t)(1u << (r->d[0] & 7u))));
    wr16(m, a1 + 0x8u, 2u);                    /* 0x143410 move.w #2,$8(a1) */
    wr16(m, a1 + 0x0Au, 1u);                   /* 0x143416 move.w #1,$a(a1) */
    wr16(m, a1 + 0x0Cu, 4u);                   /* 0x14341C move.w #4,$c(a1) */
    wr16(m, a1 + 0x12u, 0x3F0u);               /* 0x143422 move.w #$3f0,$12(a1) */
    wr32(m, a4 + 0x1Eu, rd32(m, a4 + 0x1Eu) + 0x8000u);  /* 0x143428 */

    d0 = (uint16_t)(rd16(m, a4 + 0x0Au) + 0xFFE8u);      /* 0x143430..0x143434 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    push_word(m, r, 1u);                       /* 0x143438 move.w #1,-(a7) */
    push_word(m, r, (uint16_t)d0);             /* 0x14343C move.w d0,-(a7) */
    push_long(m, r, 0x143442u);                /* 0x14343E bsr 0x143580 */
    ea_143580_slot(m, r);
    r->a[7] += 4u;                             /* 0x143442 addq.w #4,a7 */

    d0 = (uint16_t)(rd16(m, a4 + 0x0Au) + 0x40u);        /* 0x143444..0x143448 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    push_word(m, r, 0u);                       /* 0x14344C move.w #0,-(a7) */
    push_word(m, r, (uint16_t)d0);             /* 0x143450 move.w d0,-(a7) */
    push_long(m, r, 0x143456u);                /* 0x143452 bsr 0x143580 */
    ea_143580_slot(m, r);
    r->a[7] += 4u;                             /* 0x143456 addq.w #4,a7 */
}

/* 0x14345A (state 2): count A1+0xC down; at zero latch state 3 / sub-state 2. */
static void ea_14345A_state2(const f3mem_t *m, uint32_t a1)
{
    uint16_t v = (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u);   /* 0x14345A subq.w #1,$c(a1) */

    wr16(m, a1 + 0x0Cu, v);
    if ((int16_t)v > 0)                        /* 0x14345E bgt rts */
        return;
    wr16(m, a1 + 0x8u, 3u);                    /* 0x143462 move.w #3,$8(a1) */
    wr16(m, a1 + 0x0Au, 2u);                   /* 0x143468 move.w #2,$a(a1) */
}

int Ea_1433A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a4 = r->a[4], sp = r->a[7];
    uint32_t target;
    int32_t idx;

    /* 0x1433A4: D1 = state word (low word only) */
    r->d[1] = set_word(r->d[1], rd16(m, a1 + 0x8u));

    /* 0x1433A8 movea.l $1433b4(pc,d1.w),a2 -- brief ext word 0x140A (D1, .w
     * index, scale 4): base = 0x1433AA + 10 = 0x1433B4, then + (int16)D1.w*4 */
    idx = (int16_t)(uint16_t)r->d[1];
    target = rd32(m, (uint32_t)(0x1433B4 + idx * 4));
    r->a[2] = target;

    push_long(m, r, 0x1433B2u);                /* 0x1433B0 jsr (a2) return address */
    switch (target) {
    case 0x1433C4u:                            /* table entry 0 */
        ea_1433C4_state0(m, r, a1, a4);
        break;
    case 0x1433D6u:                            /* table entry 1 */
        ea_1433D6_state1(m, r, a1, a4);
        break;
    case 0x14345Au:                            /* table entry 2 */
        ea_14345A_state2(m, a1);
        break;
    case 0x1433B2u:                            /* table entry 3: a bare rts */
        break;
    default:
        r->a[7] = sp + 4u;
        return -1;                             /* target outside the listing */
    }

    r->a[7] = sp + 4u;                         /* 0x1433B2 rts pops the caller's PC */
    return 0;
}
