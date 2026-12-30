/* ROM 0x001B4C: format bus/address-error special status word D7 fields to text VRAM at 0x61C580/0x61C680 via Pb_005688. */
#include "pb_auto.h"

int Pb_001B4C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)r->d[7];
    uint16_t d1w = d7w;                             /* 0x001B4C move.w d7, d1 */
    uint32_t a0 = 0x00001DD1u;                      /* 0x001B4E movea.l #$1dd1, a0 */
    int rc;

    d1w &= 0xC000u;                                 /* 0x001B54 andi.w #$c000, d1 */
    if (d1w != 0u) {                                /* 0x001B58 beq.w $1b62 */
        a0 = 0x00001DE7u;                           /* 0x001B5C movea.l #$1de7, a0 */
    }
    push_word(m, r, 0x0005u);                       /* 0x001B62 move.w #$5, -(a7) */
    push_long(m, r, 0x0061C580u);                   /* 0x001B66 pea.l $61c580.l */
    push_long(m, r, a0);                            /* 0x001B6C move.l a0, -(a7) */
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x00001B74u);                   /* 0x001B6E jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x001B74 lea.l $a(a7), a7 */

    a0 = 0x00001DFDu;                               /* 0x001B78 movea.l #$1dfd, a0 */
    if ((r->d[7] & (1u << 8)) != 0u) {              /* 0x001B7E..0x001B82 btst #$8, d7 ; beq.w $1b8c */
        a0 = 0x00001E10u;                           /* 0x001B86 movea.l #$1e10, a0 */
    }
    push_word(m, r, 0x0005u);                       /* 0x001B8C move.w #$5, -(a7) */
    push_long(m, r, 0x0061C680u);                   /* 0x001B90 pea.l $61c680.l */
    push_long(m, r, a0);                            /* 0x001B96 move.l a0, -(a7) */
    r->a[0] = a0;
    push_long(m, r, 0x00001B9Eu);                   /* 0x001B98 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x001B9E lea.l $a(a7), a7 */

    a0 = 0x00001E2Du;                               /* 0x001BA2 movea.l #$1e2d, a0 */
    if ((r->d[7] & (1u << 6)) != 0u) {              /* 0x001BA8..0x001BAC btst #$6, d7 ; beq.w $1bb6 */
        a0 = 0x00001E23u;                           /* 0x001BB0 movea.l #$1e23, a0 */
    }
    push_word(m, r, 0x0008u);                       /* 0x001BB6 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x001BBA move.l d0, -(a7) */
    push_long(m, r, a0);                            /* 0x001BBC move.l a0, -(a7) */
    r->a[0] = a0;
    push_long(m, r, 0x00001BC4u);                   /* 0x001BBE jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x001BC4 lea.l $a(a7), a7 */

    d1w = (uint16_t)((d7w & 0x0030u) >> 4);         /* 0x001BC8..0x001BCE move.w d7,d1 ; andi.w #$30,d1 ; lsr.w #4,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    push_word(m, r, 0x0008u);                       /* 0x001BD0 move.w #$8, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x001BD4 move.l d0, -(a7) */
    push_long(m, r, rd32(m, 0x00001BEAu + (uint32_t)d1w * 4u)); /* 0x001BD6 move.l $1bea(pc, d1.w*4), -(a7) */
    push_long(m, r, 0x00001BE4u);                   /* 0x001BDE jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x001BE4 lea.l $a(a7), a7 */

    r->a[7] += 4u;                                  /* 0x001BE8 rts */
    return 0;
}
