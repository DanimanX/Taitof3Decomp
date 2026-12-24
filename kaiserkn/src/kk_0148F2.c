/* ROM 0x0148F2: finish throw launch on A2/A3, respawn opponent task via 0x000C34, update facing width, step animation via Kk_0066DE, and exit via jmp ($78(A2)). */
#include "kk_auto.h"

/* ROM 0x007C68: add D0.w to A3+0xEA. */
static void sKk_007C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;
    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0])); /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                 /* 0x007C6C rts */
}

/* ROM 0x000C34: remove task by ID via Kk_000B56 and allocate replacement via Kk_000C3E. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                        /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);                                        /* 0x000C3E fall through */
}

int Kk_0148F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    if (r->pc == 0x014976u) goto L_014976;
    if (r->pc == 0x01491Eu) goto L_01491E;
    if (r->pc == 0x01497Eu) goto L_01497E;                           /* back from the call, which yielded */
    wr16(m, a3 + 8u, (uint16_t)r->d[0]);                           /* 0x0148F2 move.w d0, $8(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                          /* 0x0148F6 move.w #$32, d0 */
    push_long(m, r, 0x000148FEu);                                  /* 0x0148FA jsr $7c68.w */
    sKk_007C68(m, r);

    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x0148FE move.w #$3c, d0 */
    push_long(m, r, 0x00014906u);                                  /* 0x014902 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) {
        return -1;
    }

    push_long(m, r, a3);                                           /* 0x014906 move.l a3, -(a7) */
    push_word(m, r, rd16(m, a3 + 0x14u));                          /* 0x014908 move.w $14(a3), -(a7) */
    push_long(m, r, 0x00014910u);                                  /* 0x01490C jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x014910 addq.l #$6, a7 */

    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x014912 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                         /* 0x014918 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                              /* 0x01491A st.b $3c25(a5) */

L_01491E:
    d0w = rd16(m, r->a[4]);                                        /* 0x01491E move.w $0(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == rd16(m, a2 + 0x62u)) {                              /* 0x014922..0x014926 */
        r->a[1] += 0x0Cu;                                          /* 0x014928 lea.l $c(a1), a1 */
    }

    r->a[0] = rd32(m, a2 + 0xAAu);                                 /* 0x01492C movea.l $aa(a2), a0 */
    d0w = (uint16_t)(rd16(m, r->a[5] + 0x615Eu) + 0x00A0u);        /* 0x014930..0x014934 */
    d0w = (uint16_t)(d0w - rd16(m, a2 + 4u));                      /* 0x014938 sub.w $4(a2), d0 */
    r->d[0] = set_word(r->d[0], d0w);

    if ((int16_t)d0w > 0x0040) {                                   /* 0x01493C..0x014940 cmpi.w #$40, d0 ; bgt.b $14952 */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x014952..0x014958 */
            wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));         /* 0x014962 move.w $a(a1), $1c(a2) */
        } else {
            wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 8u));            /* 0x01495A move.w $8(a1), $1c(a2) */
        }
    } else if ((int16_t)d0w < -0x0040) {                           /* 0x014942..0x014946 cmpi.w #$ffc0, d0 ; bge.b $14968 */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x014948..0x01494E */
            wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 8u));            /* 0x01495A..0x014960 move.w $8(a1), $1c(a2) ; bra.b $14968 */
        } else {
            wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));         /* 0x014950 bra.b $14962 ; 0x014962 move.w $a(a1), $1c(a2) */
        }
    }

    push_long(m, r, 0x0001496Cu);                                  /* 0x014968 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[7] != 0u) {                                 /* 0x01496C..0x01496E tst.w d7 ; beq.b $14976 */
        wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                  /* 0x014970 move.w $bc(a2), $1c(a2) */
    }

L_014976:
    push_long(m, r, r->a[3]);                                      /* 0x014976 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0001497Eu);                                  /* 0x01497A jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x01497E */
L_01497E:
    r->d[6] = rd32(m, r->a[7]);                                    /* 0x01497E movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    if ((uint16_t)r->d[7] == 0xFFFFu) {                            /* 0x014982..0x014986 cmpi.w #$ffff, d7 ; bne.w $14836 */
        r->d[7] = 0xFFFFFFFEu;                                     /* 0x01498A moveq #$fe, d7 */
        wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x04u));      /* 0x01498C..0x014992 bclr.b #$2, $2(a2) ; bra.w $14836 */
    }

    /* 0x014836: loop exit check */
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x014836..0x01483A tst.w $5e(a2) ; beq.b $14850 */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));      /* 0x01483C bclr.b #$0, $3(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x014842 clr.w $5e(a2) */
        push_long(m, r, 0x0001484Au);                              /* 0x014846 jsr $76f6.w */
        if (Kk_0076F6(m, r) < 0) {
            return -1;
        }
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x01484A movea.l $78(a2), a0 */
        { r->pc = r->a[0]; return 0; }                                                  /* 0x01484E jmp (a0) (stack untouched) */
    }

    r->pc = 0x014850u;                                             /* the rest of the loop is in Kk_0147B8 */
    return Kk_0147B8(m, r);
}
