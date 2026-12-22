/* ROM 0x020798: task body that spawns particles 0x20E and 0x20D from fighter A2 and updates/draws them across frames until despawn. */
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

int Kk_020798(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4;
    uint16_t d7w;
    int rc;

    switch (r->pc) {
    case 0x00020798u:
        goto L_020798;
    case 0x000207F4u:
        goto L_0207F4;
    case 0x00020814u:
        goto L_020814;
    default:
        return -1;
    }

L_020798:
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x020798 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[7] -= 0x4Eu;                                              /* 0x02079A lea.l -$4e(a7), a7 */
    r->a[3] = r->a[7];                                             /* 0x02079E movea.l a7, a3 */
    r->a[4] = r->a[3];                                             /* 0x0207A0 movea.l a3, a4 */
    wr16(m, r->a[4], 0x020Eu);                                     /* 0x0207A2 move.w #$20e, (a4) */
    push_long(m, r, 0x000207AAu);                                  /* 0x0207A6 jsr $2081c(pc) */
    rc = Kk_02081C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[4] += 0x1Au;                                              /* 0x0207AA lea.l $1a(a4), a4 */
    wr16(m, r->a[4], 0x020Du);                                     /* 0x0207AE move.w #$20d, (a4) */
    push_long(m, r, 0x000207B6u);                                  /* 0x0207B2 jsr $2081c(pc) */
    rc = Kk_02081C(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[7] = 0u;                                                  /* 0x0207B6 moveq #$0, d7 */
    goto L_0207B8;

L_0207B8:
    a4 = r->a[3];                                                  /* 0x0207B8 movea.l a3, a4 */
    r->a[4] = a4;
    d7w = (uint16_t)(r->d[7] & 0xFFFFu);
    if (d7w != 0u) {                                               /* 0x0207BA..0x0207BC tst.w d7 ; beq.b $207c8 */
        d7w = (uint16_t)(d7w + 1u);                                /* 0x0207BE addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0x0014u) {                                      /* 0x0207C0..0x0207C4 cmpi.w #$14, d7 ; beq.b $20818 */
            push_long(m, r, 0x0002081Cu);                          /* 0x020818 jsr $cfe.w */
            r->a[6] = rd32(m, 0x0040E162u);                        /* 0x000CFE movea.l $40e162.l, a6 */
            wr16(m, r->a[6] - 2u, 0u);                             /* 0x000D04 clr.w -$2(a6) */
            r->pc = 0x000A92u;                                     /* 0x000D08 bra.w $a92 */
            return 0;
        }
        goto L_0207E0;                                             /* 0x0207C6 bra.b $207e0 */
    } else if ((int32_t)rd32(m, a4 + 0x0Au) < 0) {                 /* 0x0207C8..0x0207CC tst.l $a(a4) ; bpl.b $207e0 */
        r->d[7] = 1u;                                              /* 0x0207CE moveq #$1, d7 */
        wr32(m, a4 + 0x0Eu, 0x00030000u);                          /* 0x0207D0 move.l #$30000, $e(a4) */
        wr32(m, a4 + 0x28u, 0x00038000u);                          /* 0x0207D8 move.l #$38000, $28(a4) */
    }

L_0207E0:
    push_long(m, r, 0x000207E4u);                                  /* 0x0207E0 jsr $2085e(pc) */
    rc = helper_02085E(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[4] += 0x1Au;                                              /* 0x0207E4 lea.l $1a(a4), a4 */
    push_long(m, r, 0x000207ECu);                                  /* 0x0207E8 jsr $2085e(pc) */
    rc = helper_02085E(m, r);
    if (rc < 0) {
        return rc;
    }
    push_word(m, r, 1u);                                           /* 0x0207EC move.w #$1, -(a7) */
    push_long(m, r, 0x000207F4u);                                  /* 0x0207F0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0207F4:
    r->a[7] += 2u;                                                 /* 0x0207F4 addq.l #$2, a7 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 1u) == 0u) {                  /* 0x0207F6..0x0207FC btst.b #$0, $13a9(a5) ; beq.b $207b8 */
        goto L_0207B8;
    }
    r->a[4] = r->a[3];                                             /* 0x0207FE movea.l a3, a4 */
    push_long(m, r, 0x00020804u);                                  /* 0x020800 jsr $20876(pc) */
    rc = helper_020876(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[4] += 0x1Au;                                              /* 0x020804 lea.l $1a(a4), a4 */
    push_long(m, r, 0x0002080Cu);                                  /* 0x020808 jsr $20876(pc) */
    rc = helper_020876(m, r);
    if (rc < 0) {
        return rc;
    }
    push_word(m, r, 1u);                                           /* 0x02080C move.w #$1, -(a7) */
    push_long(m, r, 0x00020814u);                                  /* 0x020810 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_020814:
    r->a[7] += 2u;                                                 /* 0x020814 addq.l #$2, a7 */
    goto L_0207B8;                                                 /* 0x020816 bra.b $207b8 */
}
