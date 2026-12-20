/* ROM 0x06EF68: draw a 4-character name entry string with cursor blink handling */
#include "kk_auto.h"

int Kk_06EF68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7];
    uint32_t a0, a1 = r->a[1], a2 = r->a[2], a3;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint16_t ch, w;
    int i;

    r->a[7] = save_sp - 52u;                            /* 0x06EF68 movem.l d0-d7/a0-a4,-(a7) */
    for (i = 0; i < 8; i++)
        wr32(m, r->a[7] + (uint32_t)(i * 4), r->d[i]);
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + 32u + (uint32_t)(i * 4), r->a[i]);

    a0 = 0x06EED6u;                                     /* 0x06EF6C lea $6eed6(pc),a0 */
    if ((d0 & 0xFFu) != 0u) {                           /* 0x06EF70 cmpi.b #0,d0; beq.b 0x6ef78 */
        a0 += 4u;                                       /* 0x06EF76 addq.w #4,a0 */
    }
    a3 = a1;                                            /* 0x06EF78 movea.l a1,a3 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);              /* 0x06EF7A move.w (a0),d2 */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a0 + 2u);         /* 0x06EF7C move.w 2(a0),d3 */
    d1 = (d1 & 0xFFFF0000u) | 3u;                       /* 0x06EF80 move.w #3,d1 */

    for (;;) {
        uint8_t b = rd8(m, a3);                         /* 0x06EF84 move.b (a3),d0 */
        uint8_t d1b = (uint8_t)(d1 & 0xFFu);
        ch = (uint16_t)b;                               /* 0x06EF86 andi.w #$ff,d0 */
        d0 = (d0 & 0xFFFF0000u) | ch;

        if (d1b != rd8(m, a2 + 2u)) {                   /* 0x06EF8A cmp.b 2(a2),d1; beq.b 0x6ef9c */
            if (b == 0x2Fu || b == 0x23u) {             /* 0x06EF90..0x06EF9A skip '/' or '#' */
                goto next_char;
            }
        }
        if (d1b == rd8(m, a2 + 2u) && rd8(m, a2 + 1u) != 0u) { /* 0x06EF9C..0x06EFA6 */
            goto next_char;
        }
        if (b == 0x20u) {                               /* 0x06EFA8 cmpi.b #$20,(a3); beq */
            goto next_char;
        }
        if (b == 0x2Eu) {                               /* 0x06EFAE cmpi.b #$2e,(a3); bne */
            w = 0x142Bu;                                /* 0x06EFB4 move.w #$142b,d0 */
        } else {
            w = ch;
            if (b == 0x23u) {                           /* 0x06EFC6 cmpi.b #$23,(a3); bne */
                w = 0x005Cu;                            /* 0x06EFCC move.w #$5c,d0 */
            } else if (b == 0x2Fu) {                    /* 0x06EFD2 cmpi.b #$2f,(a3); bne */
                w = 0x005Du;                            /* 0x06EFD8 move.w #$5d,d0 */
            }
            w = (uint16_t)(w + 0x1345u - 0x0041u);      /* 0x06EFDC..0x06EFE0 */
        }
        d0 = (d0 & 0xFFFF0000u) | w;

        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
        r->d[4] = 0x000000FFu;                          /* 0x06EFE4 move.l #$ff,d4 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x035Au;    /* 0x06EFEA move.w #$35a,d5 */
        r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;

        r->a[7] -= 28u;                                 /* 0x06EFEE movem.l d1-d3/a0-a3,-(a7) */
        wr32(m, r->a[7] + 0u, d1);
        wr32(m, r->a[7] + 4u, d2);
        wr32(m, r->a[7] + 8u, d3);
        wr32(m, r->a[7] + 12u, a0);
        wr32(m, r->a[7] + 16u, a1);
        wr32(m, r->a[7] + 20u, a2);
        wr32(m, r->a[7] + 24u, a3);

        push_long(m, r, 0x06EFF8u);                     /* 0x06EFF2 jsr $3e3c.l */
        if (Kk_003E3C(m, r) != 0) return -1;

        d1 = rd32(m, r->a[7] + 0u);                     /* 0x06EFF8 movem.l (a7)+,d1-d3/a0-a3 */
        d2 = rd32(m, r->a[7] + 4u);
        d3 = rd32(m, r->a[7] + 8u);
        a0 = rd32(m, r->a[7] + 12u);
        a1 = rd32(m, r->a[7] + 16u);
        a2 = rd32(m, r->a[7] + 20u);
        a3 = rd32(m, r->a[7] + 24u);
        r->a[7] += 28u;

next_char:
        a3 += 1u;                                       /* 0x06EFFC addq.w #1,a3 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) - 0x0010u); /* 0x06EFFE subi.w #$10,d2 */
        w = (uint16_t)(d1 & 0xFFFFu);
        if (w == 0u) {                                  /* 0x06F002 dbra d1,0x6ef84 */
            d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;
            break;
        }
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(w - 1u);
    }

    r->a[7] = save_sp - 52u;                            /* 0x06F006 movem.l (a7)+,d0-d7/a0-a4 */
    for (i = 0; i < 8; i++)
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    for (i = 0; i < 5; i++)
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
    r->a[7] = save_sp + 4u;                             /* 0x06F00A rts */
    return 0;
}
