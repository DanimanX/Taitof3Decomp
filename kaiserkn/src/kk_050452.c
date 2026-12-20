/* ROM 0x050452: particle task: clear the 20 ten-byte particle slots at A5+0x5FCE, then once per frame step each
 * live particle (lifetime, animation, gravity) and queue the on-screen ones through 0x003E3C. */
#include "kk_auto.h"

#define SETW(reg, v) ((reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v))
#define SETB(reg, v) ((reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v))

static uint32_t tab_050452(int16_t idx)
{
    return 0x0004FD06u + (uint32_t)(int32_t)idx;                     /* PC-indexed table base */
}

int Kk_050452(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4;

    switch (r->pc) {
    case 0x050452u: break;
    case 0x050474u: goto L_050474;
    default: return -1;
    }

    r->a[6] = a5 + 0x5FCEu;                                          /* 0x050452 */
    SETW(r->d[0], 0x0063u);                                          /* 0x050456 */
    do {
        wr16(m, r->a[6], 0u); r->a[6] += 2u;                         /* 0x05045A clr.w (a6)+ */
        SETW(r->d[0], r->d[0] - 1u);                                 /* 0x05045C dbra */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->a[6] = a5 + 0x5FCEu;                                          /* 0x050460 */
    r->d[4] = 0x000000FFu;                                           /* 0x050464 moveq #0 ; 0x050466 not.b */
    SETW(r->d[5], 0x0300u);                                          /* 0x050468 */

L_05046C:
    push_word(m, r, 0x0001u);                                        /* 0x05046C */
    push_long(m, r, 0x00050474u);                                    /* 0x050470 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_050474:
    r->a[7] += 2u;                                                   /* 0x050474 */
    SETW(r->d[7], 0x0013u);                                          /* 0x050476 */
    r->a[4] = r->a[6];                                               /* 0x05047A */
    for (;;) {
        uint16_t d0, d1, d2, d3;

        a4 = r->a[4];
        SETB(r->d[6], rd8(m, a4));                                   /* 0x05047C */
        if ((uint8_t)r->d[6] == 0u) goto next;                       /* 0x05047E */
        wr8(m, a4, (uint8_t)(rd8(m, a4) - 1u));                      /* 0x050480 */
        if (rd8(m, a4) == 0u) goto next;                             /* 0x050482 */

        wr8(m, a4 + 1u, (uint8_t)(rd8(m, a4 + 1u) - 1u));            /* 0x05048E */
        if (rd8(m, a4 + 1u) == 0u) {                                 /* 0x050492 */
            d0 = (uint16_t)(rd16(m, a4 + 2u) + 4u);                  /* 0x050494, 0x050498 */
            d1 = rd16(m, tab_050452((int16_t)d0));                   /* 0x05049A */
            if (d1 & 0x8000u) {                                      /* 0x0504A0 bpl */
                d0 = (uint16_t)(d0 + d1);                            /* 0x0504A2 */
                d1 = rd16(m, tab_050452((int16_t)d0));               /* 0x0504A4 */
            }
            d1 >>= 8;                                                /* 0x0504AA */
            SETW(r->d[1], d1);
            SETW(r->d[0], d0);
            wr8(m, a4 + 1u, (uint8_t)d1);                            /* 0x0504AC */
            wr16(m, a4 + 2u, d0);                                    /* 0x0504B0 */
        }

        d2 = rd16(m, a4 + 6u);                                       /* 0x0504B4 */
        d3 = (uint16_t)(rd16(m, a4 + 8u) + rd16(m, a4 + 4u));        /* 0x0504B8, 0x0504BC */
        wr16(m, a4 + 8u, d3);                                        /* 0x0504C0 */
        wr16(m, a4 + 4u, (uint16_t)(rd16(m, a4 + 4u) - 2u));         /* 0x0504C4 */
        d3 = (uint16_t)((int16_t)d3 >> 4);                           /* 0x0504C8 */
        SETW(r->d[2], d2);
        SETW(r->d[3], d3);
        if ((uint8_t)r->d[6] < 0x14u && !(r->d[6] & 1u)) goto next;  /* 0x0504CA..0x0504D6 */

        d2 = (uint16_t)(d2 - rd16(m, a5 + 0x6172u));                 /* 0x0504D8 */
        d3 = (uint16_t)(d3 - rd16(m, a5 + 0x6162u));                 /* 0x0504DC */
        SETW(r->d[2], d2);
        SETW(r->d[3], d3);
        d1 = (uint16_t)(d2 + 0x000Fu);                               /* 0x0504E0, 0x0504E2 */
        SETW(r->d[1], d1 - 0x015Fu);                                 /* 0x0504E6 */
        if (d1 >= 0x015Fu) goto next;                                /* 0x0504EA bcc */
        d1 = (uint16_t)(d3 + 0xFFFFu);                               /* 0x0504EC, 0x0504EE */
        SETW(r->d[1], d1 - 0x00FFu);                                 /* 0x0504F2 */
        if (d1 >= 0x00FFu) goto next;                                /* 0x0504F6 bcc */
        SETW(r->d[0], rd16(m, a4 + 2u));                             /* 0x0504F8 */
        r->d[0] = rd32(m, tab_050452((int16_t)r->d[0]));             /* 0x0504FC */
        SETB(r->d[5], r->d[0] >> 16);                                /* 0x050502..0x050506 swap / move.b / swap */
        push_long(m, r, 0x0005050Cu);                                /* 0x050508 jsr $3e3c.w */
        if (Kk_003E3C(m, r) < 0) return -1;
next:
        r->a[4] += 0x0Au;                                            /* 0x050484 */
        SETW(r->d[7], r->d[7] - 1u);                                 /* 0x050488 dbra */
        if ((uint16_t)r->d[7] == 0xFFFFu) goto L_05046C;             /* 0x05048C */
    }
}
