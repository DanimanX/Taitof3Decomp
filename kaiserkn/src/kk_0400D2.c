/* ROM 0x0400D2: mid-loop entry of palette fade task at 0x0400B0..0x04012A (checks D7 > 7 for R/B-only step via 0x04012E with G=0xF or full nibble step via Kk_040152, then continues the D7/D6 loops until yielding via 0x000A86). */
#include "kk_auto.h"

/* ROM 0x04012E: step R and B nibbles of D1.w via Kk_040194, forcing green nibble to 0xF. */
static int sKk_04012E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w, d2w = 0x00F0u;

    r->d[2] = set_word(r->d[2], d2w);                              /* 0x04012E move.w #$f0, d2 */

    d0w = (uint16_t)(d1w & 0x0F00u);                               /* 0x040132..0x040138 move.w d1,d0 ; andi.w #$f00,d0 ; ror.w #$8,d0 */
    d0w = (uint16_t)((d0w >> 8) | (d0w << 8));
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0004013Eu);                                  /* 0x04013A jsr $40194(pc) */
    if (Kk_040194(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)r->d[0];                                       /* 0x04013E rol.w #$8, d0 */
    d0w = (uint16_t)((d0w << 8) | (d0w >> 8));
    r->d[0] = set_word(r->d[0], d0w);
    d2w |= d0w;                                                    /* 0x040140 or.w d0, d2 */
    r->d[2] = set_word(r->d[2], d2w);

    d0w = (uint16_t)(d1w & 0x000Fu);                               /* 0x040142..0x040144 move.w d1,d0 ; andi.w #$f,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0004014Cu);                                  /* 0x040148 jsr $40194(pc) */
    if (Kk_040194(m, r) < 0) {
        return -1;
    }
    d2w |= (uint16_t)r->d[0];                                      /* 0x04014C or.w d0, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[1] = set_word(r->d[1], d2w);                              /* 0x04014E move.w d2, d1 */
    r->a[7] += 4u;                                                 /* 0x040150 rts */
    return 0;
}

int Kk_0400D2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w, d6w, d7w;

    if (r->pc == 0x00040118u) {                                    /* the yield returns here */
        r->a[7] += 2u;                                             /* 0x040118 addq.l #$2, a7 */
        if ((uint16_t)r->d[4] != 0u) {                             /* 0x04011A tst.w d4 ; 0x04011C beq.b $40122 */
            r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] + 1u)); /* 0x04011E addq.w #$1, d3 */
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u)); /* 0x040120 subq.w #$1, d4 */
        }
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));     /* 0x040122 dbra d5, $400b0 */
        if ((uint16_t)r->d[5] != 0xFFFFu) {
            r->a[0] = 0x00626200u;                                 /* 0x0400B0 lea.l $626200.l, a0 */
            return Kk_0400B6(m, r);
        }
        wr8(m, r->a[5] + 0x45B7u, 0u);                             /* 0x040126 sf.b $45b7(a5) */
        r->pc = 0x0003FA00u;                                       /* 0x04012A bra.w $3fa00 */
        return 0;
    }

    d1w = (uint16_t)r->d[1];
    goto L_0400D2;

L_0400BC:
    r->d[7] = 0x0Fu;                                               /* 0x0400BC moveq #$f, d7 */

L_0400BE:
    if ((int16_t)r->d[7] > (int16_t)r->d[3]) {                     /* 0x0400BE..0x0400C0 cmp.w d3, d7 ; bgt.w $400ec */
        goto L_0400EC;
    }
    d1w = rd16(m, r->a[0]);                                        /* 0x0400C4 move.w (a0), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w == 0xFFFFu) {                                          /* 0x0400C6..0x0400CA cmpi.w #$ffff, d1 ; beq.b $400ec */
        goto L_0400EC;
    }
    if ((uint16_t)r->d[6] != 6u) {                                 /* 0x0400CC..0x0400D0 cmpi.w #$6, d6 ; bne.b $400e6 */
        goto L_0400E6;
    }

L_0400D2:
    if ((int16_t)r->d[7] <= 7) {                                   /* 0x0400D2..0x0400D6 cmpi.w #$7, d7 ; ble.b $400e6 */
        goto L_0400E6;
    }
    if (d1w == 0x0FFFu) {                                          /* 0x0400D8..0x0400DC cmpi.w #$fff, d1 ; beq.b $400ec */
        goto L_0400EC;
    }
    push_long(m, r, 0x000400E2u);                                  /* 0x0400DE jsr $4012e(pc) */
    if (sKk_04012E(m, r) < 0) {
        return -1;
    }
    wr16(m, r->a[0], (uint16_t)r->d[1]);                           /* 0x0400E2 move.w d1, (a0) */
    goto L_0400EC;                                                 /* 0x0400E4 bra.b $400ec */

L_0400E6:
    push_long(m, r, 0x000400EAu);                                  /* 0x0400E6 jsr $40152(pc) */
    if (Kk_040152(m, r) < 0) {
        return -1;
    }
    wr16(m, r->a[0], (uint16_t)r->d[1]);                           /* 0x0400EA move.w d1, (a0) */

L_0400EC:
    r->a[0] += 2u;                                                 /* 0x0400EC addq.w #$2, a0 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                      /* 0x0400EE dbra d7, $400be */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_0400BE;
    }

    r->d[7] = 0x0Fu;                                               /* 0x0400F2 moveq #$f, d7 */
    for (;;) {
        if ((int16_t)r->d[7] >= (int16_t)r->d[4]) {                /* 0x0400F4..0x0400F6 cmp.w d4, d7 ; blt.b $40106 */
            d1w = rd16(m, r->a[0]);                                /* 0x0400F8 move.w (a0), d1 */
            r->d[1] = set_word(r->d[1], d1w);
            if (d1w != 0xFFFFu) {                                  /* 0x0400FA..0x0400FE cmpi.w #$ffff, d1 ; beq.b $40106 */
                push_long(m, r, 0x00040104u);                      /* 0x040100 jsr $40152(pc) */
                if (Kk_040152(m, r) < 0) {
                    return -1;
                }
                wr16(m, r->a[0], (uint16_t)r->d[1]);               /* 0x040104 move.w d1, (a0) */
            }
        }
        r->a[0] += 2u;                                             /* 0x040106 addq.w #$2, a0 */
        d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                  /* 0x040108 dbra d7, $400f4 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    d6w = (uint16_t)((uint16_t)r->d[6] - 1u);                      /* 0x04010C dbra d6, $400bc */
    r->d[6] = set_word(r->d[6], d6w);
    if (d6w != 0xFFFFu) {
        goto L_0400BC;
    }

    push_word(m, r, 0x0001u);                                      /* 0x040110 move.w #$1, -(a7) */
    push_long(m, r, 0x00040118u);                                  /* 0x040114 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
