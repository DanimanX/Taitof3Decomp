/* ROM 0x0EEC44: flush pending sprite/tile entries (up to 8 slots at
 * A5-0x789C, 0x10 apart) via 0x0EEF92 and render batched draws via 0x0EECCC. */
#include "bb_auto.h"

int Bb_0EEC44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x000EEC48u);                  /* 0x0EEC44 bsr.w 0x0EF10A */
    if (Bb_0EF10A(m, r) < 0)
        return -1;
    if (rd32(m, 0x00000320u) != 0u) {              /* 0x0EEC48 tst.l $320.w ; beq */
        push_long(m, r, 0x000EEC52u);              /* 0x0EEC4E bsr.w 0x0EF318 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[1] = a5 - 0x78ACu;                        /* 0x0EEC52 lea -$78ac(a5),a1 */
    r->d[0] = 8u;                                  /* 0x0EEC56 moveq #8,d0 */

L_0EEC58:
    r->a[0] = a5 - 0x7814u;                        /* 0x0EEC58 lea -$7814(a5),a0 */
    wr16(m, a5 - 0x73A4u, 0u);                     /* 0x0EEC5C clr.w -$73a4(a5) */

L_0EEC60:
    r->a[1] += 0x10u;                              /* 0x0EEC60 adda.w #$10,a1 */
    {
        uint16_t d0w = (uint16_t)((uint16_t)r->d[0] - 1u); /* 0x0EEC64 subq.w #1,d0 */

        r->d[0] = set_word(r->d[0], d0w);
        if (d0w & 0x8000u)                         /* 0x0EEC66 bmi 0x0EECB6 */
            goto L_0EECB6;
    }
    if ((rd8(m, r->a[1]) & 0x80u) == 0u)           /* 0x0EEC68 btst #7,(a1) ; beq 0x0EEC58 */
        goto L_0EEC58;

    r->a[7] -= 8u;                                 /* 0x0EEC6E movem.l d0/a1,-(a7) */
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, a5 - 0x73A0u, rd32(m, r->a[1] + 8u));  /* 0x0EEC72 */
    wr16(m, a5 - 0x739Cu, rd16(m, r->a[1] + 2u));  /* 0x0EEC78 */
    wr16(m, a5 - 0x739Au, rd16(m, r->a[1] + 4u));  /* 0x0EEC7E */
    wr8(m, a5 - 0x7398u, rd8(m, r->a[1] + 1u));    /* 0x0EEC84 */
    push_long(m, r, 0x000EEC8Eu);                  /* 0x0EEC8A bsr.w 0x0EEF92 */
    if (Bb_0EEF92(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x0EEC8E movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    if ((uint16_t)r->d[0] != 0u &&                 /* 0x0EEC92 tst.w d0 ; beq 0x0EECA8 */
        (rd8(m, r->a[1] + 0x10u) & 0x80u) != 0u) { /* 0x0EEC96 btst #7,$10(a1) ; beq */
        uint16_t d1w = rd16(m, r->a[1] + 6u);      /* 0x0EEC9E move.w $6(a1),d1 */

        r->d[1] = set_word(r->d[1], d1w);
        if (d1w == rd16(m, r->a[1] + 0x16u))       /* 0x0EECA2 cmp.w $16(a1),d1 ; beq */
            goto L_0EEC60;
    }

    r->a[7] -= 8u;                                 /* 0x0EECA8 movem.l d0/a1,-(a7) */
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    push_long(m, r, 0x000EECB0u);                  /* 0x0EECAC bsr.w 0x0EECCC */
    if (Bb_0EECCC(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                    /* 0x0EECB0 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto L_0EEC58;                                 /* 0x0EECB4 bra 0x0EEC58 */

L_0EECB6:
    push_long(m, r, 0x000EECBAu);                  /* 0x0EECB6 bsr.w 0x0EF12A */
    if (Bb_0EF12A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x0EECBA rts */
    return 0;
}
