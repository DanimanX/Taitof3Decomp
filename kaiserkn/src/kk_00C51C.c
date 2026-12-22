/* ROM 0x00C51C: fighter input-poll task segment; clamps $58(a2) to 0 when outside 0x25..0x28, yields via 0x000A86, updates input history (0x00C7B0), and re-checks state. */
#include "kk_auto.h"

int Kk_00C51C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00C51Cu:
        goto L_00C51C;
    case 0x00C538u:
        goto L_00C538;
    case 0x00C53Cu:
        goto L_00C53C;
    default:
        return -1;
    }

L_00C51C:
    {
        int16_t s = (int16_t)rd16(m, a2 + 0x58u);
        if (s < 0x25 || s > 0x28) {                                /* 0x00C51C..0x00C52A */
            wr16(m, a2 + 0x58u, 0u);                               /* 0x00C52C clr.w $58(a2) */
        }
    }
    push_word(m, r, 1u);                                           /* 0x00C530 move.w #$1,-(a7) */
    push_long(m, r, 0x0000C538u);                                  /* 0x00C534 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00C538:
    r->a[7] += 2u;                                                 /* 0x00C538 addq.l #$2,a7 ; 0x00C53A bra.b $c506 */
    if ((rd8(m, a2 + 0u) & 0x80u) == 0u &&                         /* 0x00C506..0x00C50C btst.b #$7,$0(a2) ; bne.b $c4de */
        rd32(m, a2 + 0x08u) == 0u &&                               /* 0x00C50E..0x00C512 tst.l $8(a2) ; bne.b $c4de */
        (rd8(m, a2 + 3u) & 0x10u) == 0u) {                         /* 0x00C514..0x00C51A btst.b #$4,$3(a2) ; bne.b $c4de */
        /* 0x00C51C..0x00C534 (no capture reaches it yet, not counted) */
        goto L_00C51C;
    }
    push_word(m, r, 1u);                                           /* 0x00C4DE move.w #$1,-(a7) */
    push_long(m, r, 0x0000C4E6u);                                  /* 0x00C4E2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00C53C:                                                          /* ground / air attack from a new punch press */
    r->d[0] = rd8(m, a2 + 0x67u);                                  /* 0x00C53C..0x00C53E */
    if (r->d[0] == 0u)                                             /* 0x00C542 */
        goto L_00C4DE;
    if (rd8(m, a2 + 3u) & 0x10u)                                   /* 0x00C544..0x00C54A */
        goto L_00C4DE;
    if (rd8(m, a2 + 1u) & 0x20u)                                   /* 0x00C54C..0x00C552 */
        goto L_00C4DE;
    if (rd8(m, r->a[5] + 0x3161u) & 0x20u) {                       /* 0x00C554..0x00C55A */
        if (!(rd8(m, a2 + 0x69u) & 1u))                            /* 0x00C55C..0x00C562 */
            goto L_00C778;
        if (!(rd8(m, a2 + 0x67u) & 0x10u))                         /* 0x00C566..0x00C56C */
            goto L_00C778;
    }
    r->d[1] = ((uint32_t)(uint8_t)~rd8(m, a2 + 0x66u) >> 4) & 7u;  /* 0x00C570, 0x00C574, 0x00C57C, 0x00C580, 0x00C584 */
    r->d[0] = ((uint32_t)(uint8_t)~rd8(m, a2 + 0x67u) >> 4) & 7u;  /* 0x00C572, 0x00C578, 0x00C57E, 0x00C582, 0x00C588 */
    r->d[1] ^= r->d[0];                                            /* 0x00C58C */
    if (r->d[1] == 0u)                                             /* 0x00C58E */
        goto L_00C5E6;
    r->d[0] &= r->d[1];                                            /* 0x00C590 */
    if (r->d[0] == 0u)                                             /* 0x00C592 */
        goto L_00C5E6;
    if (rd8(m, a2) & 0x80u)                                        /* 0x00C594..0x00C59A */
        r->d[0] += 0x0Eu;                                          /* 0x00C59C..0x00C5A0 */
    else if (!(rd8(m, a2 + 0x67u) & 2u))                           /* 0x00C5A2..0x00C5A8 */
        r->d[0] += 7u;                                             /* 0x00C5AA */
    r->d[0] -= 1u;                                                 /* 0x00C5AC */
    wr16(m, a2 + 0x58u, rd16(m, 0x00C5BCu + r->d[0] * 2u));        /* 0x00C5AE..0x00C5B8; DATA 0x00C5BC-0x00C5E5: 21 action words, punches 1..7 standing / down / airborne */
L_00C4DE:
    r->pc = 0x00C4DEu;
    return 0;
L_00C778:
    r->pc = 0x00C778u;
    return Kk_00C76E(m, r);
L_00C5E6:                                                          /* no new punch: look at the kicks */
    r->d[1] = 0u;                                                  /* 0x00C5E6 */
    r->pc = 0x00C5E8u;
    if (Kk_00C5E8(m, r) < 0)
        return -1;
    goto L_00C4DE;
}
