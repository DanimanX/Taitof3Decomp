/* ROM 0x06FBA8: clamp D2.l to 99999999 and emit 8 ASCII/blank tile longs descending from A0 via Kk_04811C. */
#include "kk_auto.h"

int Kk_06FBA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint32_t d2 = r->d[2];
    uint32_t d4 = 0x00989680u;                                     /* 0x06FBBA move.l #$989680, d4 */
    uint32_t d5 = 0x0000000Au;                                     /* 0x06FBC0 moveq #$a, d5 */
    uint16_t d6w = 0x0006u;                                        /* 0x06FBC2 moveq #$6, d6 */
    uint16_t d7w = 0x0020u;                                        /* 0x06FBC4 move.w #$20, d7 */
    uint32_t d3 = r->d[3];
    int i;

    r->a[7] -= 24u;                                                /* 0x06FBA8 movem.l d2-d7, -(a7) */
    sp = r->a[7];
    for (i = 0; i < 6; i++) {
        wr32(m, sp + (uint32_t)(i * 4), r->d[2 + i]);
    }

    if (d2 > 0x05F5E0FFu) {                                        /* 0x06FBAC..0x06FBB2 cmpi.l #$5f5e0ff, d2 ; bls.b $6fbba */
        d2 = 0x05F5E0FFu;                                          /* 0x06FBB4 move.l #$5f5e0ff, d2 */
    }

    do {
        uint16_t d0w = d7w;                                        /* 0x06FBC8 move.w d7, d0 */
        if (d2 >= d4) {                                            /* 0x06FBCA..0x06FBCC cmp.l d4, d2 ; bcs.b $6fbde */
            uint32_t q = d2 / d4;                                  /* 0x06FBCE divu.l d4, d2 (q->d2, rem->d3) */
            d3 = d2 % d4;
            d2 = q;
            if (q != 0u) {                                         /* 0x06FBD2 beq.b $6fbde */
                d7w = 0x0030u;                                     /* 0x06FBD4 move.w #$30, d7 */
                d0w = (uint16_t)(d7w + (uint16_t)d2);              /* 0x06FBD8..0x06FBDA move.w d7, d0 ; add.w d2, d0 */
                d2 = d3;                                           /* 0x06FBDC move.l d3, d2 */
            }
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = d5;
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = set_word(r->d[7], d7w);
        push_long(m, r, 0x0006FBE4u);                              /* 0x06FBDE jsr $4811c.l */
        if (Kk_04811C(m, r) < 0) {
            return -1;
        }
        d4 /= d5;                                                  /* 0x06FBE4 divu.l d5, d4 */
        d6w = (uint16_t)(d6w - 1u);                                /* 0x06FBE8 dbra d6, $6fbc8 */
    } while (d6w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], (uint16_t)(0x0030u + (uint16_t)d2)); /* 0x06FBEC..0x06FBF0 move.w #$30, d0 ; add.w d2, d0 */
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = 0x0000FFFFu;
    r->d[7] = set_word(r->d[7], d7w);
    push_long(m, r, 0x0006FBF8u);                                  /* 0x06FBF2 jsr $4811c.l */
    if (Kk_04811C(m, r) < 0) {
        return -1;
    }

    for (i = 0; i < 6; i++) {                                      /* 0x06FBF8 movem.l (a7)+, d2-d7 */
        r->d[2 + i] = rd32(m, sp + (uint32_t)(i * 4));
    }
    r->a[7] = sp + 24u + 4u;                                       /* 0x06FBFC rts */
    return 0;
}
