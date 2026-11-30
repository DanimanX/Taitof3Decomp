/* ROM 0x0BD71C: walking enemy state handler (object A6, handler slot A4):
 * aim at the target player (0x0BD78E), take the walk speed (0x0BD762), move
 * by the plan +0x6D (0x0BD80A jump-capable walk, 0x0BD7DA wall bump,
 * 0x0BD812 walk), step (0x0BD770), maybe start a jump after 30 turns
 * (0x0BDA94) and then either freeze the jump height (0x0BDA2A next) or
 * start the pending fall (0x0BDA6C). */
#include "bb_auto.h"

static int call_obj(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *),
                    uint16_t w, uint32_t ret)
{
    r->a[7] -= 4u; wr32(m, r->a[7], r->a[6]);  /* pea (a6) */
    r->a[7] -= 2u; wr16(m, r->a[7], w);        /* move.w w,-(a7) */
    push_long(m, r, ret);
    if (fn(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* lea 6(a7),a7 */
    return 0;
}

/* 0x01C1A6 (no capture reaches it yet, not counted): launch the object SP+0xA (bit 5 of +1: rerun the physics)
 * with the vertical speed SP+4 (+0x40), script 2, the take-off height +0x48
 * and the drift SP+8 in +0x52/+0x53 (+0x56 path index 0). d0/a6 saved. */
static int h_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = rd32(m, sp + 0x0Au), sv0 = r->d[0], sv6 = r->a[6];
    uint16_t d0;

    wr32(m, sp - 8u, sv0); wr32(m, sp - 4u, sv6); /* 0x01C1A6 movem.l d0/a6,-(a7) */
    r->a[7] = sp - 8u;
    r->a[6] = a6;                              /* 0x01C1AA */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x20u)); /* 0x01C1AE */
    wr32(m, a6 + 0x40u, rd32(m, sp + 4u));     /* 0x01C1B4 */
    if (call_obj(m, r, Bb_01BE54, 2u, 0x0001C1C4u) < 0) /* 0x01C1BA-0x01C1C4 */
        return -1;
    wr16(m, a6 + 0x48u, rd16(m, a6 + 0x0Au));  /* 0x01C1C8 */
    d0 = rd16(m, sp + 8u);                     /* 0x01C1CE */
    wr8(m, a6 + 0x52u, (uint8_t)d0);           /* 0x01C1D2 */
    wr8(m, a6 + 0x53u, (uint8_t)d0);           /* 0x01C1D6 */
    wr16(m, a6 + 0x56u, 0u);                   /* 0x01C1DA */
    r->d[0] = sv0; r->a[6] = sv6;              /* 0x01C1E0 movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01C1E4 rts */
    return 0;
}

/* 0x01C132 / 0x01C16C (no capture reaches them yet, not counted): jump (speed table 0x01BD68) or hop (table
 * 0x01BDAC) of the object SP+6 with the drift SP+4, through 0x01C1A6, then
 * script 2. d0-d1/a6 saved. */
static int launch(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t base)
{
    uint32_t sp = r->a[7], a6 = rd32(m, sp + 6u);
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv6 = r->a[6], d1;
    uint16_t d0 = rd16(m, sp + 4u);

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sv1); wr32(m, sp - 4u, sv6); /* movem.l d0-d1/a6,-(a7) */
    r->a[7] = sp - 12u;
    r->a[6] = a6;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = rd32(m, tbl + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x4Cu) * 4u); /* move.w $4c(a6),d1 ; move.l tbl(d1.w*4),d1 */
    r->d[1] = d1;
    r->a[7] -= 4u; wr32(m, r->a[7], a6);       /* pea (a6) */
    r->a[7] -= 2u; wr16(m, r->a[7], d0);       /* move.w d0,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], d1);       /* move.l d1,-(a7) */
    push_long(m, r, base + 0x22u);             /* bsr.w 0x01C1A6 */
    if (h_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 0x0Au;
    if (call_obj(m, r, Bb_01BE54, 2u, base + 0x30u) < 0) /* pea (a6) ; move.w #2 ; jsr 0x01BE54 */
        return -1;
    r->d[0] = sv0; r->d[1] = sv1; r->a[6] = sv6; /* movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* rts */
    return 0;
}

/* ROM 0x0BDA6C: a pending fall (+0x6C) hops off the ledge in the facing
 * direction (0x01C16C) */
static int h_0BDA6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) != 0u) {            /* 0x0BDA6C */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);   /* 0x0BDA72 pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], rd8(m, a6 + 0x66u) != 0u ? 0xFFFFu : 1u); /* 0x0BDA74-0x0BDA80 */
        push_long(m, r, 0x000BDA8Au);          /* 0x0BDA84 jsr 0x01C16C */
        if (launch(m, r, 0x0001BDACu, 0x0001C16Cu) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0BDA8A */
        wr8(m, a6 + 0x6Cu, 0u);                /* 0x0BDA8E */
    }
    r->a[7] += 4u;                             /* 0x0BDA92 rts */
    return 0;
}

/* 0x0BD9E8 (inside 0x0BD9D8): jump (0x01C132) straight up, or towards
 * the facing side when the ledge state +0x64 is 2; a ledge state of 2 or
 * more stays, otherwise it is cleared; then 0x0BDA6C. */
int Bb_0BD9E8_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = 0u;                          /* 0x0BD9E8 */

    if (rd8(m, a6 + 0x64u) == 2u)              /* 0x0BD9EC */
        d0 = rd8(m, a6 + 0x66u) != 0u ? 0xFFFFu : 1u; /* 0x0BD9F4-0x0BDA00 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] -= 4u; wr32(m, r->a[7], a6);       /* 0x0BDA04 pea (a6) */
    r->a[7] -= 2u; wr16(m, r->a[7], d0);       /* 0x0BDA06 */
    push_long(m, r, 0x000BDA0Eu);              /* 0x0BDA08 jsr 0x01C132 */
    if (launch(m, r, 0x0001BD68u, 0x0001C132u) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0BDA0E */
    if ((int8_t)rd8(m, a6 + 0x64u) < 2)        /* 0x0BDA12 cmpi.b #2 ; blt */
        ;
    else
        wr8(m, a6 + 0x64u, 0u);                /* 0x0BDA1A */
    push_long(m, r, 0x000BD754u);              /* 0x0BDA1E bra 0x0BD750: bsr.w 0x0BDA6C */
    if (h_0BDA6C(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0BD754 rts */
    return 0;
}

int Bb_0BD71C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], t;
    int rc;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x18u)); /* 0x0BD71C / 0x0BD722 bclr #4 ; bclr #3 */
    push_long(m, r, 0x000BD72Cu);              /* 0x0BD728 bsr.w 0x0BD78E */
    Bb_0BD78E(m, r);
    /* ROM 0x0BD762: walk speed D5 = *(0x01BCE0 + 4*speed +0x4C) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x4Cu);
    r->d[5] = rd32(m, 0x0001BCE0u + (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x4Cu) * 4u);
    r->d[0] = rd8(m, a6 + 0x6Du);              /* 0x0BD730 moveq #0 ; move.b $6d(a6),d0 */
    t = rd32(m, 0x000BD756u + r->d[0] * 4u);   /* 0x0BD736 jsr ([$bd756,pc,d0.w*4]) */
    push_long(m, r, 0x000BD73Cu);
    if (t == 0x000BD80Au || t == 0x000BD812u)
        rc = Bb_0BD80A_at(m, r, t);
    else if (t == 0x000BD7DAu)
        rc = Bb_0BD7DA(m, r);
    else
        rc = -1;
    if (rc < 0)
        return -1;
    push_long(m, r, 0x000BD742u);              /* 0x0BD73E bsr.w 0x0BD770 */
    Bb_0BD770(m, r);
    wr32(m, r->a[4], 0x000BD71Cu);             /* 0x0BD742 */
    /* ROM 0x0BDA94: after 30 turns (+0x6A) on the ground, the ledge state
     * +0x64 becomes 3 (jump) */
    if (rd8(m, a6 + 0x64u) == 0u && rd8(m, a6 + 0x6Au) == 0x1Eu) {
        wr8(m, a6 + 0x6Au, 0u);
        wr8(m, a6 + 0x64u, 3u);
    }
    /* ROM 0x0BD9D8: with a ledge state, note the height and freeze for the
     * jump (0x0BDA2A next) */
    if (rd8(m, a6 + 0x64u) != 0u) {
        wr16(m, a6 + 0x62u, rd16(m, a6 + 0x0Au)); /* 0x0BD9DE */
        wr32(m, r->a[4], 0x000BDA2Au);         /* 0x0BDA22 */
        r->a[7] += 4u;                         /* 0x0BDA28 rts */
        return 0;
    }
    push_long(m, r, 0x000BD754u);              /* 0x0BDA1E bra 0x0BD750: bsr.w 0x0BDA6C */
    if (h_0BDA6C(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0BD754 rts */
    return 0;
}
