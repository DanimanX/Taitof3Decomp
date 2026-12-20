/* ROM 0x020724: task body that spawns particle 0x20E from fighter A2 and updates/draws it across frames until despawn. */
#include "kk_auto.h"

/* ROM 0x02085E: integrate particle position/velocity at A4, then draw on even D7 via 0x020876. */
static int helper_02085E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    d0 = rd32(m, a4 + 6u);                                         /* 0x02085E move.l $6(a4), d0 */
    wr32(m, a4 + 2u, rd32(m, a4 + 2u) + d0);                       /* 0x020862 add.l d0, $2(a4) */
    d0 = rd32(m, a4 + 0x0Eu);                                      /* 0x020866 move.l $e(a4), d0 */
    wr32(m, a4 + 0x0Au, rd32(m, a4 + 0x0Au) + d0);                 /* 0x02086A add.l d0, $a(a4) */
    d0 = rd32(m, a4 + 0x12u);                                      /* 0x02086E move.l $12(a4), d0 */
    wr32(m, a4 + 0x0Eu, rd32(m, a4 + 0x0Eu) + d0);                 /* 0x020872 add.l d0, $e(a4) */
    r->d[0] = d0;

    if ((r->d[7] & 1u) != 0u) {                                    /* 0x020876..0x02087A btst.b #$0, d7 ; bne.b $20894 */
        r->a[7] += 4u;                                             /* 0x020894 rts */
        return 0;
    }
    return Kk_02087C(m, r);                                        /* 0x02087C fallthrough */
}

/* ROM 0x020876: draw particle at A4 on even D7 via Kk_02087C. */
static int helper_020876(const f3mem_t *m, f3regs_t *r)
{
    if ((r->d[7] & 1u) != 0u) {                                    /* 0x020876..0x02087A btst.b #$0, d7 ; bne.b $20894 */
        r->a[7] += 4u;                                             /* 0x020894 rts */
        return 0;
    }
    return Kk_02087C(m, r);                                        /* 0x02087C fallthrough */
}

int Kk_020724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4;
    uint16_t d7w;
    int rc;

    switch (r->pc) {
    case 0x00020724u:
        goto L_020724;
    case 0x0002077Au:
        goto L_02077A;
    case 0x00020790u:
        goto L_020790;
    default:
        return -1;
    }

L_020724:
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x020724 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[7] -= 0x4Eu;                                              /* 0x020726 lea.l -$4e(a7), a7 */
    r->a[3] = r->a[7];                                             /* 0x02072A movea.l a7, a3 */
    r->a[4] = r->a[3];                                             /* 0x02072C movea.l a3, a4 */
    wr16(m, r->a[4], 0x020Eu);                                     /* 0x02072E move.w #$20e, (a4) */
    push_long(m, r, 0x00020736u);                                  /* 0x020732 jsr $2081c(pc) */
    rc = Kk_02081C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[7] = 0u;                                                  /* 0x020736 moveq #$0, d7 */
    goto L_02074E;                                                 /* 0x020738 bra.b $2074e */

L_02074E:
    a4 = r->a[3];                                                  /* 0x02074E movea.l a3, a4 */
    r->a[4] = a4;
    d7w = (uint16_t)(r->d[7] & 0xFFFFu);
    if (d7w != 0u) {                                               /* 0x020750..0x020752 tst.w d7 ; beq.b $2075e */
        d7w = (uint16_t)(d7w + 1u);                                /* 0x020754 addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0x0014u) {                                      /* 0x020756..0x02075A cmpi.w #$14, d7 ; beq.b $20794 */
            push_long(m, r, 0x00020798u);                          /* 0x020794 jsr $cfe.w */
            r->a[6] = rd32(m, 0x0040E162u);                        /* 0x000CFE movea.l $40e162.l, a6 */
            wr16(m, r->a[6] - 2u, 0u);                             /* 0x000D04 clr.w -$2(a6) */
            r->pc = 0x000A92u;                                     /* 0x000D08 bra.w $a92 */
            return 0;
        }
    } else if ((int32_t)rd32(m, a4 + 0x0Au) < 0) {                 /* 0x02075E..0x020762 tst.l $a(a4) ; bpl.b $2076e */
        r->d[7] = 1u;                                              /* 0x020764 moveq #$1, d7 */
        wr32(m, a4 + 0x0Eu, 0x00030000u);                          /* 0x020766 move.l #$30000, $e(a4) */
    }

    push_long(m, r, 0x00020772u);                                  /* 0x02076E jsr $2085e(pc) */
    rc = helper_02085E(m, r);
    if (rc < 0) {
        return rc;
    }
    push_word(m, r, 1u);                                           /* 0x020772 move.w #$1, -(a7) */
    push_long(m, r, 0x0002077Au);                                  /* 0x020776 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02077A:
    r->a[7] += 2u;                                                 /* 0x02077A addq.l #$2, a7 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 1u) == 0u) {                  /* 0x02077C..0x020782 btst.b #$0, $13a9(a5) ; beq.b $2074e */
        goto L_02074E;
    }
    push_long(m, r, 0x00020788u);                                  /* 0x020784 jsr $20876(pc) */
    rc = helper_020876(m, r);
    if (rc < 0) {
        return rc;
    }
    push_word(m, r, 1u);                                           /* 0x020788 move.w #$1, -(a7) */
    push_long(m, r, 0x00020790u);                                  /* 0x02078C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_020790:
    r->a[7] += 2u;                                                 /* 0x020790 addq.l #$2, a7 */
    goto L_02074E;                                                 /* 0x020792 bra.b $2074e */
}
