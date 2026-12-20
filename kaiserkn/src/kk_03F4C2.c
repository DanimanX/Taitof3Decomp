/* ROM 0x03F4C2: task that copies three 0x70-long streams from 0x41A004/0x41A1C8/0x41A38C to 0x624400/0x628400/0x62A400 (+-$7EF8(A5)) forward or backward until $4562(A5) >= 3, yielding at 0x000A86 each frame. */
#include "kk_auto.h"

int Kk_03F4C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint32_t d1;

    switch (r->pc) {
    case 0x0003F4C2u:
        goto L_03F4C2;
    case 0x0003F4D6u:
        goto L_03F4D6;
    case 0x0003F51Cu:
        goto L_03F51C;
    default:
        return -1;
    }

L_03F4C2:
    r->d[2] = 0x01FF01FFu;                                         /* 0x03F4C2 move.l #$1ff01ff, d2 */
    if (rd8(m, a5 - 0x7EFAu) != 0u) {                              /* 0x03F4C8..0x03F4CC tst.b -$7efa(a5) ; bne.b $3f514 */
        goto L_03F514;
    }
    /* 0x03F4CE (no capture reaches it yet, not counted) */
L_03F4CE:
    push_word(m, r, 0x0001u);                                      /* 0x03F4CE move.w #$1, -(a7) */
    push_long(m, r, 0x0003F4D6u);                                  /* 0x03F4D2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_03F4D6:
    /* 0x03F4D6 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x03F4D6 addq.l #$2, a7 */
    if (rd8(m, a5 + 0x4562u) >= 3u) {                              /* 0x03F4D8..0x03F4DE cmpi.b #$3, $4562(a5) ; bcc.b $3f4ac */
        r->pc = 0x0003F4ACu;
        return -1;
    }
    r->a[0] = 0x00624400u;                                         /* 0x03F4E0 lea.l $624400.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);  /* 0x03F4E6 adda.w -$7ef8(a5), a0 */
    r->a[1] = r->a[0] + 0x4000u;                                   /* 0x03F4EA lea.l $4000(a0), a1 */
    r->a[2] = r->a[0] + 0x6000u;                                   /* 0x03F4EE lea.l $6000(a0), a2 */
    r->a[3] = 0x0041A004u;                                         /* 0x03F4F2 lea.l $41a004.l, a3 */
    r->a[4] = r->a[3] + 0x388u;                                    /* 0x03F4F8 lea.l $388(a3), a4 */
    r->a[6] = r->a[3] + 0x1C4u;                                    /* 0x03F4FC lea.l $1c4(a3), a6 */
    d0w = 0x006Fu;                                                 /* 0x03F500 move.w #$6f, d0 */
    for (;;) {
        d1 = rd32(m, r->a[3]);                                     /* 0x03F504 move.l (a3)+, d1 */
        r->a[3] += 4u;
        wr32(m, r->a[1], rd32(m, r->a[4]));                        /* 0x03F506 move.l (a4)+, (a1)+ */
        r->a[4] += 4u;
        r->a[1] += 4u;
        d1 &= r->d[2];                                             /* 0x03F508 and.l d2, d1 */
        wr32(m, r->a[0], d1);                                      /* 0x03F50A move.l d1, (a0)+ */
        r->a[0] += 4u;
        wr32(m, r->a[2], rd32(m, r->a[6]));                        /* 0x03F50C move.l (a6)+, (a2)+ */
        r->a[6] += 4u;
        r->a[2] += 4u;
        if (d0w == 0u) {                                           /* 0x03F50E dbra d0, $3f504 */
            d0w = 0xFFFFu;
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1;
    goto L_03F4CE;                                                 /* 0x03F512 bra.b $3f4ce */

L_03F514:
    push_word(m, r, 0x0001u);                                      /* 0x03F514 move.w #$1, -(a7) */
    push_long(m, r, 0x0003F51Cu);                                  /* 0x03F518 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_03F51C:
    r->a[7] += 2u;                                                 /* 0x03F51C addq.l #$2, a7 */
    if (rd8(m, a5 + 0x4562u) >= 3u) {                              /* 0x03F51E..0x03F524 cmpi.b #$3, $4562(a5) ; bcc.b $3f4ac */
        /* 0x03F4AC (no capture reaches it yet, not counted) */
        r->pc = 0x0003F4ACu;
        return -1;
    }
    r->a[0] = 0x00624400u;                                         /* 0x03F526 lea.l $624400.l, a0 */
    d0w = (uint16_t)(rd16(m, a5 - 0x7EF8u) + 0x01C0u);             /* 0x03F52C..0x03F530 move.w -$7ef8(a5), d0 ; addi.w #$1c0, d0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)d0w;                    /* 0x03F534 adda.w d0, a0 */
    r->a[1] = r->a[0] + 0x4000u;                                   /* 0x03F536 lea.l $4000(a0), a1 */
    r->a[2] = r->a[0] + 0x6000u;                                   /* 0x03F53A lea.l $6000(a0), a2 */
    r->a[3] = 0x0041A1C4u;                                         /* 0x03F53E lea.l $41a1c4.l, a3 */
    r->a[4] = r->a[3] + 0x388u;                                    /* 0x03F544 lea.l $388(a3), a4 */
    r->a[6] = r->a[3] + 0x1C4u;                                    /* 0x03F548 lea.l $1c4(a3), a6 */
    d0w = 0x006Fu;                                                 /* 0x03F54C move.w #$6f, d0 */
    for (;;) {
        r->a[3] -= 4u;                                             /* 0x03F550 move.l -(a3), d1 */
        d1 = rd32(m, r->a[3]);
        r->a[4] -= 4u;                                             /* 0x03F552 move.l -(a4), -(a1) */
        r->a[1] -= 4u;
        wr32(m, r->a[1], rd32(m, r->a[4]));
        d1 &= r->d[2];                                             /* 0x03F554 and.l d2, d1 */
        r->a[0] -= 4u;                                             /* 0x03F556 move.l d1, -(a0) */
        wr32(m, r->a[0], d1);
        r->a[6] -= 4u;                                             /* 0x03F558 move.l -(a6), -(a2) */
        r->a[2] -= 4u;
        wr32(m, r->a[2], rd32(m, r->a[6]));
        if (d0w == 0u) {                                           /* 0x03F55A dbra d0, $3f550 */
            d0w = 0xFFFFu;
            break;
        }
        d0w = (uint16_t)(d0w - 1u);
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1;
    goto L_03F514;                                                 /* 0x03F55E bra.b $3f514 */
}
