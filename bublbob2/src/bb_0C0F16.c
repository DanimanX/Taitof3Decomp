/* ROM 0x0C0F16: initialize bonus item A6 before swinging down (handler 0x0C101A):
 * set hit box 5, speed +0x62/+0x64 from 0x0C0FE0[A5+0x6E80], angle +0x60 and
 * direction +0x61 from 0x0C1002[A5+0x6E82] / 0x0C1016, and animation 6. */
#include "bb_auto.h"

int Bb_0C0F16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sva0 = r->a[0], sva1 = r->a[1];
    uint16_t d0w;

    r->a[7] = sp - 20u;                            /* 0x0C0F16 movem.l d0-d1/a0-a1/a6,-(a7) */
    wr32(m, r->a[7] + 0u, sv0);
    wr32(m, r->a[7] + 4u, sv1);
    wr32(m, r->a[7] + 8u, sva0);
    wr32(m, r->a[7] + 12u, sva1);
    wr32(m, r->a[7] + 16u, a6);

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x08u)); /* 0x0C0F1A */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x10u)); /* 0x0C0F20 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u));  /* 0x0C0F26 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x0C0F2C */
    wr16(m, a6 + 0x16u, 5u);                       /* 0x0C0F32 */
    wr16(m, a6 + 0x18u, 0x1919u);                  /* 0x0C0F38 */

    push_long(m, r, a6);                           /* 0x0C0F3E pea (a6) */
    push_word(m, r, 0u);                           /* 0x0C0F40 move.w #0,-(a7) */
    push_long(m, r, 0x000C0F4Au);                  /* 0x0C0F44 jsr $1b308.l */
    if (Bb_01B308(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                 /* 0x0C0F4A adda.w #6,a7 */

    r->d[0] = rd8(m, a6 + 0x51u);                  /* 0x0C0F4E-0x0C0F50 */
    r->a[0] = rd32(m, 0x000C0FD0u + r->d[0] * 4u); /* 0x0C0F54 */

    d0w = rd16(m, a5 + 0x6E80u);                   /* 0x0C0F5C-0x0C0F5E */
    r->d[0] = d0w;
    if (d0w >= 0x10u) {                            /* 0x0C0F62 cmpi.w #$10,d0 ; bcs */
        wr16(m, a5 + 0x6E80u, 0u);                 /* 0x0C0F68 */
        d0w = 0u;                                  /* 0x0C0F6C */
    }
    d0w = rd16(m, 0x000C0FE0u + (uint32_t)d0w * 2u); /* 0x0C0F6E */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a6 + 0x62u, d0w);                      /* 0x0C0F76 */
    r->d[0] <<= 11;                                /* 0x0C0F7A-0x0C0F7C lsl.l #8 ; lsl.l #3 */
    wr32(m, a6 + 0x64u, r->d[0]);                  /* 0x0C0F7E */
    wr16(m, a5 + 0x6E80u, (uint16_t)(rd16(m, a5 + 0x6E80u) + 1u)); /* 0x0C0F82 */

    d0w = rd16(m, a5 + 0x6E82u);                   /* 0x0C0F86 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w >= 0x12u) {                            /* 0x0C0F8A cmpi.w #$12,d0 ; bcs */
        wr16(m, a5 + 0x6E82u, 0u);                 /* 0x0C0F90 */
        r->d[0] = 0u;                              /* 0x0C0F94 */
        d0w = 0u;
    }
    wr8(m, a6 + 0x60u, rd8(m, 0x000C1002u + (uint32_t)d0w)); /* 0x0C0F96 */
    wr16(m, a5 + 0x6E82u, (uint16_t)(rd16(m, a5 + 0x6E82u) + 1u)); /* 0x0C0F9C */

    d0w = (uint16_t)(rd8(m, a6 + 0x60u) >> 6);     /* 0x0C0FA0-0x0C0FA6 */
    r->d[0] = d0w;
    wr8(m, a6 + 0x61u, rd8(m, 0x000C1016u + (uint32_t)d0w)); /* 0x0C0FA8 */

    push_long(m, r, a6);                           /* 0x0C0FAE pea (a6) */
    push_word(m, r, 6u);                           /* 0x0C0FB0 move.w #6,-(a7) */
    push_long(m, r, 0x000C0FBAu);                  /* 0x0C0FB4 jsr $1b308.l */
    if (Bb_01B308(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                 /* 0x0C0FBA adda.w #6,a7 */

    wr8(m, a6 + 0x0Eu, 0x66u);                     /* 0x0C0FBE */
    wr32(m, r->a[4], 0x000C101Au);                 /* 0x0C0FC4 */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x0C0FCA movem.l (a7)+,d0-d1/a0-a1/a6 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[6] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x0C0FCE rts */
    return 0;
}
