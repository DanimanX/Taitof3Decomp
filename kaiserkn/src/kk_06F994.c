/* ROM 0x06F994: loop yielding 5 frames at 0x000A86 then queuing a palette rotation (0x443204, count 0x0D) via 0x002D2C. */
#include "kk_auto.h"

/* ROM 0x002D2C: register a 0x002DF6 command entry in the 16-slot table at A5-0x28C. */
static int sKk_002D2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_a0 = r->a[0];
    uint32_t saved_a1 = r->a[1];
    uint32_t a0;
    uint32_t d1;
    int i;

    /* 0x002D2C jsr $2c92(pc): save A0/A1, push return PC 0x002D30, scan slots */
    r->d[1] = 0x00002D30u;                                          /* 0x002C92 move.l (a7)+, d1 */
    push_long(m, r, saved_a1);                                      /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, saved_a0);
    push_long(m, r, r->d[1]);                                       /* 0x002C98 move.l d1, -(a7) */

    a0 = a5 - 0x028Cu;                                              /* 0x002C9A lea.l -$28c(a5), a0 */
    d1 = 0x0000000Fu;                                               /* 0x002C9E moveq #$f, d1 */
    for (i = 0; i < 16; i++) {
        if (rd32(m, a0) == 0u) {                                    /* 0x002CA0 tst.l (a0); 0x002CA2 beq.b $2cac */
            break;
        }
        a0 += 0x12u;                                                /* 0x002CA4 lea.l $12(a0), a0 */
        d1 = set_word(d1, (uint16_t)(d1 - 1u));                     /* 0x002CA8 dbra d1, $2ca0 */
    }
    r->a[0] = a0;
    r->d[1] = d1;
    r->a[7] += 4u;                                                  /* 0x002CAC rts */

    if (i == 16) {                                                  /* 0x002D30 bne.w $2c8c */
        r->a[0] = rd32(m, r->a[7]);                                 /* 0x002C8C movem.l (a7)+, a0-a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 12u;                                             /* 0x002C90 rts: all 16 slots busy, this step is lost */
        return 0;
    }

    r->a[1] = 0x00002DF6u;                                          /* 0x002D34 lea.l $2df6(pc), a1 */
    wr32(m, a0 + 0x06u, r->d[0]);                                   /* 0x002D38 move.l d0, $6(a0) */
    wr32(m, a0 + 0x0Eu, rd32(m, r->a[7] + 4u));                     /* 0x002D3C move.l $4(a7), $e(a0) */

    /* 0x002D42 jsr $2cae(pc): advance A0 by 4 and assign next non-zero ID from A5-0x16C */
    push_long(m, r, 0x00002D46u);
    a0 += 4u;                                                       /* 0x002CAE addq.l #$4, a0 */
    r->a[0] = a0;
    d1 = set_word(d1, rd16(m, a5 - 0x016Cu));                       /* 0x002CB0 move.w -$16c(a5), d1 */
    d1 = set_word(d1, (uint16_t)(d1 + 1u));                         /* 0x002CB4 addq.w #$1, d1 */
    if ((uint16_t)d1 == 0u) {                                       /* 0x002CB6 bne.b $2cba */
        d1 = 1u;                                                    /* 0x002CB8 moveq #$1, d1 */
    }
    wr16(m, a5 - 0x016Cu, (uint16_t)d1);                            /* 0x002CBA move.w d1, -$16c(a5) */
    wr16(m, a0, (uint16_t)d1);                                      /* 0x002CBE move.w d1, (a0) */
    r->a[7] += 4u;                                                  /* 0x002CC0 rts */

    wr32(m, a0 - 4u, r->a[1]);                                      /* 0x002D46 move.l a1, -$4(a0) */
    r->d[1] = 0x00000000u;                                          /* 0x002D4A moveq #$0, d1 */
    r->a[7] += 4u;                                                  /* 0x002C86 addq.w #$4, a7 (skip saved A0) */
    r->a[1] = rd32(m, r->a[7]);                                     /* 0x002C88 movea.l (a7)+, a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                  /* 0x002C8A rts */
    return 0;
}

int Kk_06F994(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0006F994u:
        goto L_06F994;
    case 0x0006F99Cu:
        goto L_06F99C;
    default:
        return -1;
    }

L_06F99C:
    r->a[7] += 2u;                                                  /* 0x06F99C addq.l #$2, a7 */
    r->a[1] = 0x00443204u;                                          /* 0x06F99E lea.l $443204.l, a1 */
    r->d[0] = 0x0000000Du;                                          /* 0x06F9A4 moveq #$d, d0 */
    push_long(m, r, 0x0006F9AAu);                                   /* 0x06F9A6 jsr $2d2c.w */
    if (sKk_002D2C(m, r) < 0) {
        return -1;
    }
    /* 0x06F9AA bra.b $6f994 */

L_06F994:
    push_word(m, r, 0x0005u);                                       /* 0x06F994 move.w #$5, -(a7) */
    push_long(m, r, 0x0006F99Cu);                                   /* 0x06F998 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
