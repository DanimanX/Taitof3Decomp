/* ROM 0x010204: throw 0x0101EE, script event 1: hit effect, damage 0x28, stun 0x3C, victim task restarted, spark at the front foot */
#include "kk_auto.h"

/* 0x007C68: add D0.w to the opponent's damage counter at A3+0xEA */
static int add_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;

    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]));      /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                     /* 0x007C6C rts */
    return 0;
}

/* 0x000C34: replace a task: remove those with the ID at 4(SP), then start it again (falls into 0x000C3E) */
static int restart_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                            /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x000C3Cu);                                        /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);
}

/* 0x04D7D6: spark effect of kind D0 at x = D1: sound 0x1ED (0x096D0A plays it only when 0x1398 or
 * 0x3156 of A5 allow it), then falls into 0x04D7E2 */
static int spark(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x01EDu);                                          /* 0x04D7D6 move.w #$1ed, -(a7) */
    push_long(m, r, 0x04D7E0u);                                        /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) != 0u || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) {
        if (Kk_096D1A(m, r) < 0) return -1;
    } else {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
    }
    r->a[7] += 2u;                                                     /* 0x04D7E0 addq.l #$2, a7 */
    return Kk_04D7E2(m, r);
}

int Kk_010204(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4];                                                 /* 0x010204 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x010206 movem.l a1, -(a7) */
    r->a[1] = rd32(m, r->a[2] + 0x6Cu);                                     /* 0x01020A movea.l $6c(a2), a1 */
    push_long(m, r, 0x010214u);                                        /* 0x01020E jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x010214 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], 0x0028u);                              /* 0x010218 move.w #$28, d0 */
    push_long(m, r, 0x010220u);                                        /* 0x01021C jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x010220 move.w #$3c, d0 */
    push_long(m, r, 0x010228u);                                        /* 0x010224 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x010228 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01022A move.w $14(a3), -(a7) */
    push_long(m, r, 0x010232u);                                        /* 0x01022E jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x010232 addq.l #$6, a7 */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));                          /* 0x010234 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01023A moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01023C st.b $3c25(a5) */
    r->d[0] = 0x0u;                                                    /* 0x010240 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], 0x0010u);                              /* 0x010242 move.w #$10, d1 */
    if ((rd8(m, r->a[2] + 0x0Cu) & 0x01u) == 0u) goto L_010250;             /* 0x010246..0x01024C btst.b #$0, $c(a2) ; beq.b $10250 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));   /* 0x01024E neg.w d1 */
L_010250:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[2] + 0x04u))); /* 0x010250 add.w $4(a2), d1 */
    push_long(m, r, r->a[1]);                                          /* 0x010254 movem.l a1, -(a7) */
    push_long(m, r, 0x01025Eu);                                        /* 0x010258 jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01025E movem.l (a7)+, a1 */
    r->a[7] += 4u;
    r->pc = 0x010262u; return 0;
}
