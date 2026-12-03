/* ROM 0x0C1EB2: look up horizontal direction (+0x60) and vertical jump velocity (+0x63, scaled by +0x4C/+0x0E) and start vertical motion via 0x01C1A6. */
#include "bb_auto.h"

/* ROM 0x01C1A6: initialize vertical movement state (velocity SP+4, direction SP+8, object SP+10). */
static int h_01C1A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], saved_a6 = r->a[6];
    uint32_t enemy = rd32(m, sp + 10u);
    uint16_t dir = rd16(m, sp + 8u);

    push_movem(m, r, 0x4001u);                 /* 0x01C1A6 movem.l d0/a6,-(a7) */
    r->a[6] = enemy;                           /* 0x01C1AA */
    wr8(m, enemy + 1u, (uint8_t)(rd8(m, enemy + 1u) | 0x20u)); /* 0x01C1AE */
    wr32(m, enemy + 0x40u, rd32(m, sp + 4u));  /* 0x01C1B4 */
    push_long(m, r, enemy);                    /* 0x01C1BA */
    push_word(m, r, 2u);                       /* 0x01C1BC */
    push_long(m, r, 0x0001C1C4u);              /* 0x01C1C0 jsr $1be54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x01C1C4 */
    wr16(m, enemy + 0x48u, rd16(m, enemy + 0x0Au)); /* 0x01C1C8 */
    wr8(m, enemy + 0x52u, (uint8_t)dir);       /* 0x01C1CE-0x01C1D2 */
    wr8(m, enemy + 0x53u, (uint8_t)dir);       /* 0x01C1D6 */
    wr16(m, enemy + 0x56u, 0u);                /* 0x01C1DA */
    r->d[0] = saved_d0;                        /* 0x01C1E0 */
    r->a[6] = saved_a6;
    r->a[7] = sp + 4u;                         /* 0x01C1E4 rts */
    return 0;
}

int Bb_0C1EB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = rd16(m, 0x000C1F06u + (uint32_t)rd8(m, a6 + 0x60u) * 2u); /* 0x0C1EB2-0x0C1EB8 */
    int32_t d1 = (int32_t)rd32(m, 0x000C1EF2u + (uint32_t)rd8(m, a6 + 0x63u) * 4u); /* 0x0C1EC0-0x0C1EC6 */

    if ((int16_t)rd16(m, a6 + 0x4Cu) < 0)      /* 0x0C1ECE-0x0C1ED2 tst.w $4c(a6) ; bpl */
        d1 >>= 1;                              /* 0x0C1ED4 asr.l #1,d1 */
    if (rd8(m, a6 + 0x0Eu) == 0x98u)           /* 0x0C1ED6-0x0C1EDC cmpi.b #$98,$e(a6) ; bne */
        d1 <<= 1;                              /* 0x0C1EDE asl.l #1,d1 */
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    push_long(m, r, a6);                       /* 0x0C1EE0 pea (a6) */
    push_word(m, r, d0);                       /* 0x0C1EE2 move.w d0,-(a7) */
    push_long(m, r, (uint32_t)d1);             /* 0x0C1EE4 move.l d1,-(a7) */
    push_long(m, r, 0x000C1EECu);              /* 0x0C1EE6 jsr $1c1a6 */
    if (h_01C1A6(m, r) < 0)
        return -1;
    r->a[7] += 10u;                            /* 0x0C1EEC lea $a(a7),a7 */
    r->a[7] += 4u;                             /* 0x0C1EF0 rts */
    return 0;
}
