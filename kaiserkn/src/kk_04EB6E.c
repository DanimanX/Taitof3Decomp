/* ROM 0x04EB6E: tick stage walker object (A2); decrement timer, toggle walk direction, advance X and animation phase, and draw sprite via Kk_003E3C. */
#include "kk_auto.h"

/* 0x04EC00 (called from 0x04EB6E) */
static int helper_04EC00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;

    if (rd16(m, rd32(m, a2 - 8u) + 4u) == 0x0DC4u) {              /* 0x04EC00..0x04EC0A cmpi.w #$dc4,([$fff8,a2],$4) ; beq */
        d0 = 0x0000D000u;                                          /* 0x04EC14 move.l #$d000,d0 */
    } else {
        d0 = 0x00009000u;                                          /* 0x04EC0C move.l #$9000,d0 */
    }
    if (rd8(m, a2 + 0x0Au) != 0u) {                                /* 0x04EC1A..0x04EC1E tst.b $a(a2) ; beq */
        d0 = (uint32_t)(-(int32_t)d0);                             /* 0x04EC20 neg.l d0 */
    }
    r->d[0] = d0;
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d0);                       /* 0x04EC22 add.l d0,$4(a2) */
    r->a[7] += 4u;                                                 /* 0x04EC26 rts */
    return 0;
}

/* ROM 0x04EC28: advance target-X table pointer at A2+0x0C (wrapping 0x04EA4E -> 0x04EA3E) and store A2+0x10. */
static int helper_04EC28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = rd32(m, a2 + 0x0Cu);                             /* 0x04EC28 movea.l $c(a2),a0 */
    uint16_t w = rd16(m, a0);                                      /* 0x04EC2C move.w (a0)+,d0 */

    a0 += 2u;
    if (a0 >= 0x0004EA4Eu) {                                       /* 0x04EC2E..0x04EC34 cmpa.l #$4ea4e,a0 ; bcs */
        a0 = 0x0004EA3Eu;                                          /* 0x04EC36 lea.l $4ea3e(pc),a0 */
    }
    r->a[0] = a0;
    wr32(m, a2 + 0x0Cu, a0);                                       /* 0x04EC3A move.l a0,$c(a2) */
    if (rd16(m, rd32(m, a2 - 8u) + 4u) == 0x0DC4u) {              /* 0x04EC3E..0x04EC48 cmpi.w #$dc4,([$fff8,a2],$4) ; bne */
        w = (uint16_t)(-(int16_t)w);                               /* 0x04EC4A neg.w d0 */
    }
    w = (uint16_t)(w + 0x0370u);                                   /* 0x04EC4C addi.w #$370,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a2 + 0x10u, w);                                        /* 0x04EC50 move.w d0,$10(a2) */
    r->a[7] += 4u;                                                 /* 0x04EC54 rts */
    return 0;
}

/* ROM 0x04EC56: update sprite draw coordinates for walker A2 and tail-call Kk_003E3C. */
static int helper_04EC56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d2w, d0w, d3w, d5w;
    static const uint16_t frame_tbl[4] = { 0x0001u, 0x0000u, 0x0001u, 0x0002u }; /* 0x04EA36 */

    if (rd8(m, a2 + 0x0Bu) == 0u && rd8(m, a5 + 0x5EA2u) != 0u) {  /* 0x04EC56..0x04EC60 */
        wr8(m, a2 + 0x0Bu, 0xFFu);                                 /* 0x04EC62 st.b $b(a2) */
    }
    a3 = rd32(m, a2 - 8u);                                         /* 0x04EC66 movea.l -$8(a2),a3 */
    r->a[3] = a3;
    d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u));    /* 0x04EC6A..0x04EC6E move.w $4(a2),d2 ; sub.w -$7ec4(a5),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    d0w = (uint16_t)(d2w + 0x0030u);                               /* 0x04EC72..0x04EC74 move.w d2,d0 ; addi.w #$30,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w > 0x01A0u) {                                           /* 0x04EC78..0x04EC7C cmpi.w #$1a0,d0 ; bhi.b $4ecb4 */
        r->a[7] += 4u;                                             /* 0x04ECB4 rts */
        return 0;
    }

    d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));    /* 0x04EC7E..0x04EC82 move.w $8(a2),d3 ; sub.w -$7ecc(a5),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    r->d[4] = (uint32_t)rd16(m, a3 + 6u);                          /* 0x04EC86..0x04EC88 moveq #0,d4 ; move.w $6(a3),d4 */
    d5w = rd16(m, a3 + 8u);                                        /* 0x04EC8C move.w $8(a3),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
    if (rd8(m, a2 + 0x0Au) != 0u) {                                /* 0x04EC90..0x04EC94 tst.b $a(a2) ; beq */
        r->d[5] ^= 0x0100u;                                        /* 0x04EC96 bchg.b #$8,d5 */
    }
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);                /* 0x04EC9A..0x04ECA0 */
    d0w = (uint16_t)(frame_tbl[d0w] + rd16(m, a3 + 4u));           /* 0x04ECA4..0x04ECAA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    return Kk_003E3C(m, r);                                        /* 0x04ECAE jmp $3e3c.l */
}

static int step_04EB6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t w, d0w;
    int rc;

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EB6E..0x04EB74 btst.b #0,$13a9(a5) ; bne $4ec56 */
        return helper_04EC56(m, r);
    }
    w = (uint16_t)(rd16(m, a2) - 1u);                              /* 0x04EB78 subq.w #$1,(a2) */
    wr16(m, a2, w);
    if ((w & 0x8000u) == 0u) {                                     /* 0x04EB7A bpl.w $4ec56 */
        return helper_04EC56(m, r);
    }

    if (rd8(m, a2 + 0x0Au) == 0u) {                                /* 0x04EB7E..0x04EB82 tst.b $a(a2) ; beq.w $4ead6 */
        wr8(m, a2 + 0x0Au, 0u);                                    /* 0x04EAD6 sf.b $a(a2) */
        push_long(m, r, 0x0004EAE6u - 8u);                         /* 0x04EADA jsr $4ec28(pc) */
        rc = helper_04EC28(m, r);
        if (rc < 0) {
            return rc;
        }
        wr32(m, a2 - 0x0Cu, 0x0004EAE6u);                          /* 0x04EADE move.l #$4eae6,-$c(a2) */
        if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                   /* 0x04EAE6..0x04EAEC */
            return helper_04EC56(m, r);
        }
        d0w = rd16(m, a2 + 2u) & 0x01E0u;                          /* 0x04EAF0..0x04EAF4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w == 0u) {                                           /* 0x04EAF8 bne.b $4eb0c */
            if (rd8(m, a2 + 0x0Bu) != 0u) {                        /* 0x04EAFA..0x04EAFE */
                r->pc = 0x04EB8Au;
                return Kk_04EB8A(m, r);
            }
            d0w = rd16(m, a2 + 4u);                                /* 0x04EB02 move.w $4(a2),d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            if ((int16_t)d0w >= (int16_t)rd16(m, a2 + 0x10u)) {    /* 0x04EB06..0x04EB0A cmp.w $10(a2),d0 ; bge.b $4eb1a */
                wr16(m, a2, 0x0013u);                                  /* 0x04EB1A move.w #$13, (a2) */
                wr32(m, a2 - 0x0Cu, 0x0004EB26u);                      /* 0x04EB1E move.l #$4eb26, -$c(a2) */
                r->pc = 0x04EB26u;
                return Kk_04EB26(m, r);
            }
        }
        push_long(m, r, 0x0004EB10u);                              /* 0x04EB0C jsr $4ec00(pc) */
        rc = helper_04EC00(m, r);
        if (rc < 0) {
            return rc;
        }
        wr16(m, a2 + 2u, (uint16_t)(rd16(m, a2 + 2u) + 0x0020u));  /* 0x04EB10 addi.w #$20,$2(a2) */
        return helper_04EC56(m, r);                                /* 0x04EB16 bra.w $4ec56 */
    }

    wr8(m, a2 + 0x0Au, 0xFFu);                                     /* 0x04EA92 st.b $a(a2) */
    push_long(m, r, 0x0004EA9Au);                                  /* 0x04EA96 jsr $4ec28(pc) */
    rc = helper_04EC28(m, r);
    if (rc < 0) {
        return rc;
    }
    wr32(m, a2 - 0x0Cu, 0x0004EAA2u);                              /* 0x04EA9A move.l #$4eaa2,-$c(a2) */
    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EAA2..0x04EAA8 */
        return helper_04EC56(m, r);
    }
    d0w = rd16(m, a2 + 2u) & 0x01E0u;                              /* 0x04EAAC..0x04EAB0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w == 0u) {                                               /* 0x04EAB4 bne.b $4eac8 */
        if (rd8(m, a2 + 0x0Bu) != 0u) {                            /* 0x04EAB6..0x04EABA */
            r->pc = 0x04EB8Au;
            return Kk_04EB8A(m, r);
        }
        d0w = rd16(m, a2 + 4u);                                    /* 0x04EABE move.w $4(a2),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if ((int16_t)d0w <= (int16_t)rd16(m, a2 + 0x10u)) {        /* 0x04EAC2..0x04EAC6 cmp.w $10(a2),d0 ; ble.b $4eb1a */
            wr16(m, a2, 0x0013u);                                  /* 0x04EB1A move.w #$13, (a2) */
            wr32(m, a2 - 0x0Cu, 0x0004EB26u);                      /* 0x04EB1E move.l #$4eb26, -$c(a2) */
            r->pc = 0x04EB26u;
            return Kk_04EB26(m, r);
        }
    }
    push_long(m, r, 0x0004EACCu);                                  /* 0x04EAC8 jsr $4ec00(pc) */
    rc = helper_04EC00(m, r);
    if (rc < 0) {
        return rc;
    }
    wr16(m, a2 + 2u, (uint16_t)(rd16(m, a2 + 2u) + 0x0020u));      /* 0x04EACC addi.w #$20,$2(a2) */
    return helper_04EC56(m, r);                                    /* 0x04EAD2 bra.w $4ec56 */
}

/* an object handler: every way out ends with the rts at 0x04EC56 */
int Kk_04EB6E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t ret = rd32(m, r->a[7]);
    int rc = step_04EB6E(m, r);

    if (rc >= 0) r->pc = ret;
    return rc;
}
