/* ROM 0x08C7C8: mark dirty bit 6 at A5+0x2EDC, configure clip window (0..0xE7, 0xA0..0x13F) on layer 0 via 0x08C4B8, and set line/clip RAM attributes for layers 0 and 1 via Pb_08C540. */
#include "pb_auto.h"

/* ROM 0x08C4B8: configure clip window entries [arg1..arg2] = (arg3..arg4) for layer arg0 via Pb_08BB92. */
static int sub_08C4B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 36u;
    uint16_t d0w, d1w, d2w, d3w, d4w, d5w, d6w;
    uint32_t a0, a1;
    uint32_t shift, mask;
    int rc;

    wr32(m, a6_frame, r->a[6]);                       /* 0x08C4B8 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                                /* 0x08C4BC movem.l d0-d6/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->a[0]);
    wr32(m, save_sp + 32u, r->a[1]);

    d0w = rd16(m, a6_frame + 8u);                     /* 0x08C4C0 move.w $8(a6), d0 */
    d1w = rd16(m, a6_frame + 0xAu);                   /* 0x08C4C4 move.w $a(a6), d1 */
    d2w = rd16(m, a6_frame + 0xCu);                   /* 0x08C4C8 move.w $c(a6), d2 */
    d3w = rd16(m, a6_frame + 0xEu);                   /* 0x08C4CC move.w $e(a6), d3 */
    d4w = rd16(m, a6_frame + 0x10u);                  /* 0x08C4D0 move.w $10(a6), d4 */

    if (rd16(m, a5 - 0x0628u) == 0u) {                /* 0x08C4D4..0x08C4D8 tst.w -$628(a5) ; bne.b $8c4e4 */
        d3w = (uint16_t)(d3w + 0x002Fu);              /* 0x08C4DA addi.w #$2f, d3 */
        d4w = (uint16_t)(d4w + 0x0030u);              /* 0x08C4DE addi.w #$30, d4 */
    } else {
        uint16_t tmp;
        d1w = (uint16_t)(0x00E7u - d1w);              /* 0x08C4E4..0x08C4E8 neg.w d1 ; addi.w #$e7, d1 */
        d2w = (uint16_t)(0x00E7u - d2w);              /* 0x08C4E6..0x08C4EC neg.w d2 ; addi.w #$e7, d2 */
        tmp = d1w; d1w = d2w; d2w = tmp;              /* 0x08C4F0 exg.l d1, d2 (note high word stays from entry, swapped below via d1/d2) */
        tmp = d3w; d3w = d4w; d4w = tmp;              /* 0x08C4F2 exg.l d3, d4 */
        d3w = (uint16_t)(0x016Fu - d3w);              /* 0x08C4F4..0x08C4F8 neg.w d3 ; addi.w #$16f, d3 */
        d4w = (uint16_t)(0x0170u - d4w);              /* 0x08C4F6..0x08C4FC neg.w d4 ; addi.w #$170, d4 */
    }

    d2w = (uint16_t)(d2w - d1w);                      /* 0x08C500 sub.w d1, d2 */
    d5w = (uint16_t)(d3w & 0x0100u);                  /* 0x08C502..0x08C506 move.w d3, d5 ; andi.w #$100, d5 */
    d6w = (uint16_t)(d4w & 0x0100u);                  /* 0x08C504..0x08C50A move.w d4, d6 ; andi.w #$100, d6 */
    d6w = (uint16_t)(d6w + d6w);                      /* 0x08C50E add.w d6, d6 */
    d5w |= d6w;                                       /* 0x08C510 or.w d6, d5 */
    d5w >>= 8;                                        /* 0x08C512 lsr.w #$8, d5 */
    d4w = (uint16_t)((d4w << 8) | (d3w & 0x00FFu));   /* 0x08C514..0x08C516 lsl.w #$8, d4 ; move.b d3, d4 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0008C51Cu);                     /* 0x08C518 bsr.w $8bb92 */
    if ((rc = Pb_08BB92(m, r)) < 0) return rc;

    a0 = r->a[0];
    a1 = r->a[1];
    d0w = (uint16_t)((((uint16_t)r->d[0] & 1u) ^ 1u) << 1) + 0x0010u; /* 0x08C51C..0x08C526 */
    shift = 30u - (uint32_t)d0w;
    mask = 3u << shift;

    for (;;) {                                        /* 0x08C52A..0x08C534 */
        uint16_t w;
        wr16(m, a0, d4w);                             /* 0x08C52A move.w d4, (a0)+ */
        a0 += 2u;
        w = rd16(m, a1);                              /* 0x08C52C move.w (a1), d1 */
        w = (uint16_t)((w & ~mask) | (((uint32_t)d5w & 3u) << shift)); /* 0x08C52E bfins d5, d1{d0:2} */
        wr16(m, a1, w);                               /* 0x08C532 move.w d1, (a1)+ */
        a1 += 2u;
        if (d2w-- == 0u) break;                       /* 0x08C534 dbra d2, $8c52a */
    }

    r->d[0] = rd32(m, save_sp + 0u);                  /* 0x08C538 movem.l (a7)+, d0-d6/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[1] = rd32(m, save_sp + 32u);
    r->a[6] = rd32(m, a6_frame);                      /* 0x08C53C unlk a6 */
    r->a[7] = sp + 4u;                                /* 0x08C53E rts */
    return 0;
}

int Pb_08C7C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] -= 12u;                                   /* 0x08C7C8 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = a5 + 0x2EDCu;                                /* 0x08C7CC lea.l $2edc(a5), a0 */
    push_word(m, r, 0x0006u);                         /* 0x08C7D0 move.w #$6, -(a7) */
    d0w = rd16(m, r->a[7]);                           /* 0x08C7D4 move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1w = (uint16_t)(d0w >> 3);                       /* 0x08C7D6..0x08C7D8 move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;            /* 0x08C7DA adda.w d1, a0 */
    d0w &= 7u;                                        /* 0x08C7DC andi.w #$7, d0 */
    wr8(m, a0, (uint8_t)(rd8(m, a0) | (1u << d0w)));  /* 0x08C7E0 bset.b d0, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                  /* 0x08C7E2 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    push_word(m, r, 0x013Fu);                         /* 0x08C7E6 move.w #$13f, -(a7) */
    push_word(m, r, 0x00A0u);                         /* 0x08C7EA move.w #$a0, -(a7) */
    push_word(m, r, 0x00E7u);                         /* 0x08C7EE move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                         /* 0x08C7F2 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                         /* 0x08C7F6 move.w #$0, -(a7) */
    push_long(m, r, 0x0008C800u);                     /* 0x08C7FA jsr $8c4b8.l */
    if ((rc = sub_08C4B8(m, r)) < 0) return rc;
    r->a[7] += 10u;                                   /* 0x08C800 lea.l $a(a7), a7 */

    push_word(m, r, 0x0000u);                         /* 0x08C804 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                         /* 0x08C808 move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                         /* 0x08C80C move.w #$1, -(a7) */
    push_word(m, r, 0x00E7u);                         /* 0x08C810 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                         /* 0x08C814 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                         /* 0x08C818 move.w #$0, -(a7) */
    push_long(m, r, 0x0008C822u);                     /* 0x08C81C jsr $8c540.l */
    if ((rc = Pb_08C540(m, r)) < 0) return rc;
    r->a[7] += 12u;                                   /* 0x08C822 lea.l $c(a7), a7 */

    push_word(m, r, 0x0000u);                         /* 0x08C826 move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                         /* 0x08C82A move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);                         /* 0x08C82E move.w #$1, -(a7) */
    push_word(m, r, 0x00E7u);                         /* 0x08C832 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                         /* 0x08C836 move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                         /* 0x08C83A move.w #$1, -(a7) */
    push_long(m, r, 0x0008C844u);                     /* 0x08C83E jsr $8c540.l */
    if ((rc = Pb_08C540(m, r)) < 0) return rc;
    r->a[7] += 12u;                                   /* 0x08C844 lea.l $c(a7), a7 */

    r->a[7] += 4u;                                    /* 0x08C848 rts */
    return 0;
}
