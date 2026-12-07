/* ROM 0x0B9C36: pick a sprite id from the 16 pose tables at 0x0B9CDE.
 * Walks the 0x10-byte record list hung off A5-0x866 with a random step,
 * backs up onto the previous record when its word0 is negative, then checks
 * the record's bitmap bit (A5+0xE field indexes the bitmap at A5-0xA7C) and
 * that its Y (word at +4) lies within 0..0xF0 of the camera at A5+0x1BC6.
 * On success it publishes the id and the record's +2/+4/+A fields through
 * A5-0x60C2..-0x60C0 and calls 0x003E90; otherwise it clears A5-0x868. */
#include "ea_auto.h"

int Ea_0B9C36(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, d1;
    uint32_t idx;

    a0 = rd32(m, a5 - 0x866u);                          /* 0x0B9C36 movea.l */
    push_long(m, r, 0x000B9C40u);                       /* 0x0B9C3A jsr */
    Ea_001338(m, r);
    d0 = (uint16_t)((uint16_t)r->d[0] & 7u);            /* 0x0B9C40 andi.w */
    d0 = (uint16_t)(d0 - 2u);                           /* 0x0B9C44 subq.w */
    if ((int16_t)d0 < 0)                                /* 0x0B9C46 bge */
        d0 = (uint16_t)(d0 + 2u);                       /* 0x0B9C48 */
    if (d0 == rd16(m, a5 - 0x862u)) {                   /* 0x0B9C4A bne */
        d0 = (uint16_t)(d0 - 1u);                       /* 0x0B9C50 */
        if ((int16_t)d0 < 0)                            /* 0x0B9C52 bge */
            d0 = (uint16_t)(d0 + 2u);                   /* 0x0B9C54 */
    }
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x862u, d0);                           /* 0x0B9C56 */

    for (;;) {                                          /* 0x0B9C5A bra ; dbra */
        d0 = (uint16_t)(d0 - 1u);                        /* 0x0B9C6E dbra d0 */
        if (d0 == 0xFFFFu)
            break;
        if ((int16_t)rd16(m, a0) < 0) {                  /* 0x0B9C60 blt */
            a0 -= 0x10u;
            r->a[0] = a0;
            goto L_7A;
        }
        a0 += 0x10u;                                     /* 0x0B9C6A */
    }
    r->a[0] = a0;
    if ((int16_t)rd16(m, a0) < 0)                        /* 0x0B9C72 tst.w */
        a0 -= 0x10u;                                     /* 0x0B9C76 */
    r->a[0] = a0;

L_7A:
    d0 = 0u;                                             /* 0x0B9C7A moveq #0 */
    d0 = rd16(m, a0 + 0x0Eu);                            /* 0x0B9C7C */
    r->d[0] = d0;                                        /* moveq cleared it */
    r->d[0] = set_word(r->d[0], d0);
    /* 0x0B9C80 bftst -$a7c(a5){D0:1}: bit D0&0x1F of the bitmap, MSB first. */
    idx = (uint32_t)(uint16_t)d0;                         /* the whole D0 is the bit offset */
    if ((rd8(m, (a5 - 0xA7Cu) + (idx >> 3)) &
         (uint8_t)(0x80u >> (idx & 7u))) == 0u)
        goto L_FAIL;                                     /* 0x0B9C86 beq */
    d0 = rd16(m, a0 + 0x04u);                            /* 0x0B9C88 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC6u));         /* 0x0B9C8C */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 < 0)                                 /* 0x0B9C90 blt */
        goto L_FAIL;
    if ((int16_t)d0 > 0xF0)                              /* 0x0B9C96 bgt */
        goto L_FAIL;

    push_long(m, r, 0x000B9C9Eu);                        /* 0x0B9C98 jsr */
    Ea_001338(m, r);
    d0 = (uint16_t)((uint16_t)r->d[0] & 0xFu);           /* 0x0B9C9E */
    d0 = (uint16_t)(d0 >> 1);                            /* 0x0B9CA2 lsr.w #1 */
    d1 = rd16(m, a0 + 0x0Cu);                            /* 0x0B9CA4 */
    r->d[1] = set_word(r->d[1], d1);
    r->a[1] = rd32(m, 0x000B9CDEu +
                   (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0x0B9CA8 */
    d0 = rd16(m, r->a[1] + (uint32_t)d0 * 2u);           /* 0x0B9CB0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x60C2u, d0);                           /* 0x0B9CB4 */
    d0 = rd16(m, a0 + 0x02u);                            /* 0x0B9CB8 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x60C6u, d0);                           /* 0x0B9CBC */
    d0 = rd16(m, a0 + 0x04u);                            /* 0x0B9CC0 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x60C4u, d0);                           /* 0x0B9CC4 */
    d0 = rd16(m, a0 + 0x0Au);                            /* 0x0B9CC8 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 - 0x60C0u, d0);                           /* 0x0B9CCC */
    push_long(m, r, 0x000B9CD6u);                        /* 0x0B9CD0 jsr */
    if (Ea_003E90(m, r) != 0) return -1;
    r->a[7] = sp0 + 4u;                                  /* 0x0B9CD6 rts */
    return 0;

L_FAIL:                                                  /* 0x0B9CD8 */
    wr16(m, a5 - 0x868u, 0u);
    r->a[7] = sp0 + 4u;                                  /* 0x0B9CDC rts */
    return 0;
}
