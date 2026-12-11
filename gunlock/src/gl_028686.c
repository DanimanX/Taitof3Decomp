/* ROM 0x028686: initialise hovering boss/enemy part and fall into 0x028758 tick */
#include "gl_auto.h"

int Gl_028686(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d4w = 0x4000u;                        /* 0x028686 move.w #$4000,d4 */
    uint16_t d5w = 0x4000u;                        /* 0x02868A move.w #$4000,d5 */
    uint16_t d6w = 3u;                             /* 0x0286A6 moveq #$3,d6 */
    uint32_t d7 = rd32(m, a5 - 0x7F0Au);           /* 0x0286A8 move.l -$7f0a(a5),d7 */
    uint16_t d0w, d1w, d2w;
    uint32_t d2, a0;

    if ((rd8(m, a5 - 0x34EEu) & 0x01u) != 0u) {    /* 0x02868E btst #0,-$34ee(a5) */
        d4w = rd16(m, a5 - 0x34C8u);               /* 0x028696 move.w -$34c8(a5),d4 */
    }
    if ((rd8(m, a5 - 0x34EEu) & 0x02u) != 0u) {    /* 0x02869A btst #1,-$34ee(a5) */
        d5w = rd16(m, a5 - 0x33C8u);               /* 0x0286A2 move.w -$33c8(a5),d5 */
    }
    r->d[4] = set_word(r->d[4], d4w);
    r->d[5] = set_word(r->d[5], d5w);

    for (;;) {
        d2w = (uint16_t)((d7 & 0x007Fu) - 0x0040u); /* 0x0286AC..0x0286B2 */
        d0w = (uint16_t)(d2w - d4w + 0x0028u);     /* 0x0286B6..0x0286BA */
        if (d0w > 0x0050u) {                       /* 0x0286BE cmpi.w #$50,d0 ; bls $286d2 */
            d0w = (uint16_t)(d2w - d5w + 0x0028u); /* 0x0286C4..0x0286C8 */
            if (d0w > 0x0050u) {                   /* 0x0286CC cmpi.w #$50,d0 ; bhi $286d8 */
                break;
            }
        }
        d7 = (d7 << 8) | (d7 >> 24);               /* 0x0286D2 rol.l #8,d7 */
        d6w = (uint16_t)(d6w - 1u);                /* 0x0286D4 dbra d6,$286ac */
        if (d6w == 0xFFFFu) {
            break;
        }
    }
    r->d[6] = d6w;
    r->d[7] = d7;

    d2 = (uint32_t)((int32_t)(int16_t)d2w << 8);   /* 0x0286D8..0x0286DA ext.l d2 ; asl.l #8,d2 */
    d2 += rd32(m, a5 - 0x2968u);                   /* 0x0286DC add.l -$2968(a5),d2 */
    r->d[2] = d2;

    wr32(m, a4 + 0x0008u, d2);                     /* 0x0286E0 move.l d2,$8(a4) */
    wr32(m, a4 + 0x000Cu, 0x00011000u);            /* 0x0286E4 move.l #$11000,$c(a4) */
    wr32(m, a4 + 0x0010u, 0u);                     /* 0x0286EC clr.l $10(a4) */
    wr32(m, a4 + 0x0028u, 0x00001300u);            /* 0x0286F0 move.l #$1300,$28(a4) */
    wr32(m, a4 + 0x002Cu, 0x00000A00u);            /* 0x0286F8 move.l #$a00,$2c(a4) */
    wr16(m, a4 + 0x0036u, 0x002Fu);                /* 0x028700 move.w #$2f,$36(a4) */
    wr16(m, a4 + 0x003Au, 0xFFFFu);                /* 0x028706 move.w #$ffff,$3a(a4) */
    wr16(m, a4 + 0x0060u, 0u);                     /* 0x02870C clr.w $60(a4) */
    wr32(m, a4 + 0x0064u, 0u);                     /* 0x028710 clr.l $64(a4) */

    d0w = rd8(m, a4 + 0x0040u);                    /* 0x028714..0x028716 */
    d1w = d0w;                                     /* 0x02871A move.w d0,d1 */
    d0w = (uint16_t)(d0w * 3u);                    /* 0x02871C..0x02871E */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = 0x00028656u + (uint32_t)(int16_t)d0w * 4u; /* 0x028720 lea $ff34(pc,d0.w*4),a0 */
    wr32(m, a4 + 0x006Cu, rd32(m, a0));            /* 0x028726 move.l (a0)+,$6c(a4) */
    a0 += 4u;
    wr32(m, a4 + 0x0068u, rd32(m, a0));            /* 0x02872A move.l (a0)+,$68(a4) */
    a0 += 4u;
    r->d[0] = rd32(m, a0);                         /* 0x02872E move.l (a0)+,d0 */
    a0 += 4u;
    r->a[0] = a0;
    wr16(m, a4 + 0x0062u, (uint16_t)r->d[0]);      /* 0x028730 move.w d0,$62(a4) */

    wr32(m, a4 + 0x0018u, 0u);                     /* 0x028734 clr.l $18(a4) */
    wr32(m, a4 + 0x001Cu, 0xFFFFF820u);            /* 0x028738 move.l #$fffff820,$1c(a4) */
    wr32(m, a4 + 0x0020u, 0u);                     /* 0x028740 clr.l $20(a4) */
    wr32(m, a4 + 0x0070u, rd32(m, a4 + 0x0008u));  /* 0x028744 move.l $8(a4),$70(a4) */
    wr8(m, a4 + 0x0074u, rd8(m, a5 - 0x7F07u));    /* 0x02874A move.b -$7f07(a5),$74(a4) */
    wr32(m, a4 + 0x0004u, 0x00028758u);            /* 0x028750 move.l #$28758,$4(a4) */

    return Gl_028758(m, r);
}
