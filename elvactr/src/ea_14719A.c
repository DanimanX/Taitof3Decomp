/* ROM 0x14719A: poke the two sprite-row colour words for the player's "energy"
 * bar. Depending on the flip byte at A5-0x7EC2 it takes the reach as
 * (A4+0xC + 0x10 - A4+4) or (A4+4 + 0x147 - A4+0xC), scales it by the signed
 * word A4+0x18, shifts and offsets it by 0x20, folds the low 6 bits with 0x3F
 * when it is >= 0x3F, and stores two copies at 0x62A630/0x62A430 (or
 * 0x62A7D0/0x62A5D0 downwards when the flip byte is set). */
#include "ea_auto.h"

int Ea_14719A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2 = r->d[2];

    if (rd16(m, a5 - 0x7EC2u) != 0u)                     /* 0x14719A bne */
        goto L_14722A;

    /* 0x1471A2..0x1471C4 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x000Cu));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0010u)); /* 0x1471A6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x0004u))); /* 0x1471AA */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x0018u));       /* 0x1471AE */
    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0
                    * (int32_t)(int16_t)(uint16_t)d1);   /* 0x1471B2 muls.w d1,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 2);                   /* 0x1471B4 asr.l #$2 */
    d0 += 0x20u;                                         /* 0x1471B6 addi.l #$20 */
    if ((uint16_t)d0 >= 0x003Fu)                         /* 0x1471BC bcs */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 ^ 0x003Fu)); /* 0x1471C4 eori.w */

    if (rd16(m, a5 - 0x7EC2u) != 0u)                     /* 0x1471C8 bne */
        goto L_1471E6;

    r->a[0] = 0x0062A630u;                               /* 0x1471D0 lea.l */
    d2 = set_word(r->d[2], (uint16_t)d0);                /* 0x1471DA move.w d0,d2 */
    d1 = set_word(r->d[1], 0u);                          /* 0x1471D6 move.w #$0,d1 */
    for (;;) {                                           /* 0x1471DC move.w d2,(a0)+ */
        wr16(m, r->a[0], (uint16_t)d2);
        r->a[0] += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu) break;              /* 0x1471DE dbra d1 */
    }
    goto L_1471F8;

L_1471E6:
    r->a[0] = 0x0062A7D0u;                               /* 0x1471E6 lea.l */
    d2 = set_word(r->d[2], (uint16_t)d0);                /* 0x1471F0 */
    d1 = set_word(r->d[1], 0u);                          /* 0x1471EC */
    for (;;) {                                           /* 0x1471F2 move.w d2,-(a0) */
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)d2);
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu) break;              /* 0x1471F4 dbra d1 */
    }

L_1471F8:
    if (rd16(m, a5 - 0x7EC2u) != 0u)                     /* 0x1471F8 bne */
        goto L_147216;

    r->a[0] = 0x0062A430u;                               /* 0x147200 lea.l */
    d2 = set_word(d2, (uint16_t)d0);                     /* 0x14720A move.w d0,d2 */
    d1 = set_word(d1, 0u);                               /* 0x147206 */
    for (;;) {                                           /* 0x14720C move.w d2,(a0)+ */
        wr16(m, r->a[0], (uint16_t)d2);
        r->a[0] += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu) break;              /* 0x14720E dbra d1 */
    }
    goto done;

L_147216:
    r->a[0] = 0x0062A5D0u;                               /* 0x147216 lea.l */
    d2 = set_word(d2, (uint16_t)d0);                     /* 0x147220 */
    d1 = set_word(d1, 0u);                               /* 0x14721C */
    for (;;) {                                           /* 0x147222 move.w d2,-(a0) */
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)d2);
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu) break;              /* 0x147224 dbra d1 */
    }
    goto done;

L_14722A:
    /* 0x14722A..0x14724C: mirrored reach */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0004u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0147u)); /* 0x14722E */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x000Cu))); /* 0x147232 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x0018u));       /* 0x147236 */
    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0
                    * (int32_t)(int16_t)(uint16_t)d1);   /* 0x14723A */
    d0 = (uint32_t)((int32_t)d0 >> 2);                   /* 0x14723C */
    d0 += 0x20u;                                         /* 0x14723E */
    if ((uint16_t)d0 >= 0x003Fu)                         /* 0x147244 bcs */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 ^ 0x003Fu)); /* 0x14724C */

    if (rd16(m, a5 - 0x7EC2u) != 0u)                     /* 0x147250 bne */
        goto L_14726E;

    r->a[0] = 0x0062A630u;                               /* 0x147258 */
    d2 = set_word(r->d[2], (uint16_t)d0);                /* 0x147262 */
    d1 = set_word(r->d[1], 0u);                          /* 0x14725E */
    for (;;) {                                           /* 0x147264 */
        wr16(m, r->a[0], (uint16_t)d2);
        r->a[0] += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu) break;
    }
    goto L_147280;

L_14726E:
    r->a[0] = 0x0062A7D0u;                               /* 0x14726E */
    d2 = set_word(r->d[2], (uint16_t)d0);                /* 0x147278 */
    d1 = set_word(r->d[1], 0u);                          /* 0x147274 */
    for (;;) {                                           /* 0x14727A */
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)d2);
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu) break;
    }

L_147280:
    if (rd16(m, a5 - 0x7EC2u) != 0u)                     /* 0x147280 bne */
        goto L_14729E;

    r->a[0] = 0x0062A430u;                               /* 0x147288 */
    d2 = set_word(d2, (uint16_t)d0);                     /* 0x147292 */
    d1 = set_word(d1, 0u);                               /* 0x14728E */
    for (;;) {                                           /* 0x147294 */
        wr16(m, r->a[0], (uint16_t)d2);
        r->a[0] += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu) break;
    }
    goto done;

L_14729E:
    r->a[0] = 0x0062A5D0u;                               /* 0x14729E */
    d2 = set_word(d2, (uint16_t)d0);                     /* 0x1472A8 */
    d1 = set_word(d1, 0u);                               /* 0x1472A4 */
    for (;;) {                                           /* 0x1472AA */
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)d2);
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu) break;
    }

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] = sp + 4u;                                   /* rts */
    return 0;
}
