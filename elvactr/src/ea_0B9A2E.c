/* ROM 0x0B9A2E: per-frame walk of the A5-0x866 section table. Track the
 * current 0x10-byte section entry (0x0B9B4C), refresh the dwell timer
 * A5-0x868 every time it runs out, and when the section's "scroll" value at
 * A5-0x9E7A (A5-0x6104 x 8 + A5-0x85C) beats the threshold at A5-0x9F2A
 * (A5-0x60D6) ask 0x0B9C36 to spawn one background object near the camera. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* 0x0B9B4C: advance A0 by 0x10 while the entry is live ((A0) >= 0) and the
 * camera+0xA8 has not passed entry+4; every step marks A5-0x862 as -1. */
static void s_b9b4c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0;

    d0 = set_word(r->d[0], rd16(m, a5 + 0x1BC6u)); /* 0x0B9B4C move.w $1bc6(a5),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x00A8u)); /* 0x0B9B50 addi.w #$a8,d0 */
    for (;;) {
        if ((int16_t)rd16(m, a0) < 0)              /* 0x0B9B54 tst.w (a0) ; blt.b */
            break;
        if ((int16_t)(uint16_t)d0 >
            (int16_t)rd16(m, a0 + 4u))             /* 0x0B9B58 cmp.w $4(a0),d0 ; bgt.b */
            break;
        a0 += 0x10u;                               /* 0x0B9B5E lea.l $10(a0),a0 */
        wr16(m, a5 - 0x0862u, 0xFFFFu);            /* 0x0B9B62 move.w #$ffff,-$862(a5) */
    }
    r->a[0] = a0;
    r->d[0] = d0;
}

/* 0x0B9C36: step A0 from the tracked section entry by a random amount, then
 * spawn the section record's object through the A5-0x60C0 staging block and
 * 0x003E90 when it is on screen in front of the camera. */
static void s_b9c36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t s = r->a[7];
    uint32_t a0, a1;
    uint16_t d0, d1;
    int i, n;

    a0 = rd32(m, a5 - 0x0866u);                    /* 0x0B9C36 movea.l -$866(a5),a0 */
    r->a[0] = a0;
    push_long(m, r, 0x0B9C40u);                    /* 0x0B9C3A jsr $1338.l */
    (void)Ea_001338(m, r);
    d0 = (uint16_t)((uint16_t)r->d[0] & 0x0007u);  /* 0x0B9C40 andi.w #$7,d0 */
    d0 = (uint16_t)(d0 - 2u);                      /* 0x0B9C44 subq.w #$2,d0 */
    if ((int16_t)d0 < 0)                           /* 0x0B9C46 bge.b $b9c4a */
        d0 = (uint16_t)(d0 + 2u);                  /* 0x0B9C48 addq.w #$2,d0 */
    if (d0 == rd16(m, a5 - 0x0862u)) {             /* 0x0B9C4A cmp.w -$862(a5),d0 ; bne.b */
        d0 = (uint16_t)(d0 - 1u);                  /* 0x0B9C50 subq.w #$1,d0 */
        if ((int16_t)d0 < 0)                       /* 0x0B9C52 bge.b $b9c56 */
            d0 = (uint16_t)(d0 + 2u);              /* 0x0B9C54 addq.w #$2,d0 */
    }
    wr16(m, a5 - 0x0862u, d0);                     /* 0x0B9C56 move.w d0,-$862(a5) */

    n = (int16_t)d0;                               /* 0x0B9C5A bra.w $b9c6e ; dbra d0,$b9c5e */
    for (i = 0; i < n; ++i) {
        if ((int16_t)rd16(m, a0) < 0) {            /* 0x0B9C5E tst.w (a0) ; blt.b $b9c64 */
            a0 -= 0x10u;                           /* 0x0B9C64 lea.l -$10(a0),a0 */
            i = n;                                 /* 0x0B9C68 bra.b $b9c7a */
            break;
        }
        a0 += 0x10u;                               /* 0x0B9C6A lea.l $10(a0),a0 */
    }
    if ((int16_t)rd16(m, a0) < 0)                  /* 0x0B9C72 tst.w (a0) ; bge.b $b9c7a */
        a0 -= 0x10u;                               /* 0x0B9C76 lea.l -$10(a0),a0 */

    d0 = rd16(m, a0 + 0x000Eu);                    /* 0x0B9C7A moveq #$0,d0 ; move.w $e(a0),d0 */
    if ((rd8(m, a5 - 0x0A7Cu + ((uint32_t)(uint16_t)d0 >> 3)) & (0x80u >> ((uint16_t)d0 & 7u))) == 0u) /* {d0:1} 0x0B9C80 bftst -$a7c(a5){0:1} ; beq.b $b9cd8 */
        goto notick;
    d0 = (uint16_t)(rd16(m, a0 + 4u) -
                    rd16(m, a5 + 0x1BC6u));        /* 0x0B9C88/0x0B9C8C sub.w $1bc6(a5),d0 */
    if ((int16_t)d0 < 0)                           /* 0x0B9C90 blt.b $b9cd8 */
        goto notick;
    if ((int16_t)d0 > (int16_t)0x00F0)             /* 0x0B9C92 cmpi.w #$f0,d0 ; bgt.b */
        goto notick;

    push_long(m, r, 0x0B9C9Eu);                    /* 0x0B9C98 jsr $1338.l */
    (void)Ea_001338(m, r);
    d0 = (uint16_t)(((uint16_t)r->d[0] & 0x000Fu) >> 1); /* 0x0B9C9E andi.w #$f ; lsr.w #$1 */
    d1 = rd16(m, a0 + 0x000Cu);                    /* 0x0B9CA4 move.w $c(a0),d1 */
    r->d[1] = set_word(r->d[1], d1);
    a1 = rd32(m, 0x000B9CDEu + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0x0B9CA8 */
    r->a[1] = a1;
    d0 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x0B9CB0 move.w (a1,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x60C2u, d0);                     /* 0x0B9CB4 move.w d0,-$60c2(a5) */
    d0 = rd16(m, a0 + 2u);                         /* 0x0B9CB8 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x60C6u, d0);                     /* 0x0B9CBC move.w d0,-$60c6(a5) */
    d0 = rd16(m, a0 + 4u);                         /* 0x0B9CC0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x60C4u, d0);                     /* 0x0B9CC4 move.w d0,-$60c4(a5) */
    d0 = rd16(m, a0 + 0x000Au);                    /* 0x0B9CC8 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x60C0u, d0);                     /* 0x0B9CCC move.w d0,-$60c0(a5) */
    push_long(m, r, 0x0B9CD6u);                    /* 0x0B9CD0 jsr $3e90.l */
    if (Ea_003E90(m, r) != 0) ea_callee_bailed = 1;
    r->a[7] = s + 4u;                              /* 0x0B9CD6 rts */
    return;

notick:
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x0868u, 0u);                     /* 0x0B9CD8 clr.w -$868(a5) */
    r->a[7] = s + 4u;                              /* 0x0B9CDC rts */
}

int Ea_0B9A2E(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    push_long(m, r, 0x0B9A32u);                    /* 0x0B9A2E bsr.w $b9b4c */
    s_b9b4c(m, r);
    wr32(m, a5 - 0x0866u, r->a[0]);                /* 0x0B9A32 move.l a0,-$866(a5) */
    wr16(m, a5 - 0x0868u, (uint16_t)(rd16(m, a5 - 0x0868u) - 1u)); /* 0x0B9A36 */
    if ((int16_t)rd16(m, a5 - 0x0868u) >= 0)       /* 0x0B9A3A bge.b $b9a7e */
        goto tail;

    push_long(m, r, 0x0B9A42u);                    /* 0x0B9A3C jsr $1338.l */
    (void)Ea_001338(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x0B9A42 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));      /* 0x0B9A46 neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x0B9A48 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x086Au)); /* 0x0B9A4C */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8)); /* 0x0B9A50 lsr.w #$8,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 3)); /* 0x0B9A52 lsr.w #$3,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] +
               rd16(m, 0x000B9AFCu +
                    (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 2u))); /* 0x0B9A54 */
    wr16(m, a5 - 0x0868u, (uint16_t)r->d[0]);      /* 0x0B9A5C move.w d0,-$868(a5) */

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x6104u)); /* 0x0B9A60 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3)); /* 0x0B9A64 lsl.w #$3,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x085Cu)); /* 0x0B9A66 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] +
                                           (uint16_t)r->d[1])); /* 0x0B9A6A add.w d1,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x000B9A9Cu +
               (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u)); /* 0x0B9A6C */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a5 - 0x60D6u)) { /* 0x0B9A74 ; ble.b */
        push_long(m, r, 0x0B9A7Eu);                /* 0x0B9A7A bsr.w $b9c36 */
        s_b9c36(m, r);
    }

tail:
    if ((int16_t)rd16(m, a5 - 0x085Cu) < (int16_t)0x0006) { /* 0x0B9A7E cmpi.w #$6 ; bge.b */
        wr16(m, a5 - 0x086Au, (uint16_t)(rd16(m, a5 - 0x086Au) + 1u)); /* 0x0B9A86 */
        if ((int16_t)rd16(m, a5 - 0x086Au) >= (int16_t)0x0708) { /* 0x0B9A8A ; blt.b */
            wr16(m, a5 - 0x086Au, 0u);             /* 0x0B9A92 clr.w -$86a(a5) */
            wr16(m, a5 - 0x085Cu,
                 (uint16_t)(rd16(m, a5 - 0x085Cu) + 1u)); /* 0x0B9A96 */
        }
    }
    r->a[7] = sp + 4u;                             /* 0x0B9A9A rts */
    return ea_callee_bailed ? -1 : 0;
}
