/* ROM 0x0B5698: queue a 0x0381/0x0486 command packet into the A5+0x7122 FIFO and flush it to the (A1,D1) ring via 0x0B55EA. */
#include "gl_auto.h"

/* 0x0B55EA: copy one length-prefixed packet from the A5+0x7122 FIFO into (A1,D1)&0x3FF. */
static void sub_B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t d0, d1;

    /* 0B55EA lea.l $7122(a5),a2 ; 0B55EE moveq #0,d0 ; 0B55F0 move.b (a2)+,d0 */
    d0 = rd8(m, a2);
    a2 += 1u;

    /* 0B55F2 move.b d0,(a1,d1.w) */
    d1 = r->d[1];
    wr8(m, r->a[1] + (uint32_t)(int16_t)(d1 & 0xFFFFu), (uint8_t)d0);

    /* 0B55F6 subq.w #1,d0 ; 0B55F8 bra.b $b55fe (enter the addq/dbra tail) */
    d0 = (d0 & 0xFFFF0000u) | ((d0 - 1u) & 0xFFFFu);

    for (;;) {
        /* 0B55FE addq.w #1,d1 ; 0B5600 andi.w #$3ff,d1 */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + 1u) & 0xFFFFu);
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x03FFu);

        /* 0B5604 dbra d0,$b55fa: word decrement, branch while low word != -1 */
        d0 = (d0 & 0xFFFF0000u) | ((d0 - 1u) & 0xFFFFu);
        if ((d0 & 0xFFFFu) == 0xFFFFu) break;

        /* 0B55FA move.b (a2)+,(a1,d1.w) */
        wr8(m, r->a[1] + (uint32_t)(int16_t)(d1 & 0xFFFFu), rd8(m, a2));
        a2 += 1u;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;

    /* 0B5608 rts: pop the return address pushed by the caller's bsr. */
    r->a[7] += 4u;
}

int Gl_0B5698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t d0, a2;

    /* 0B5698 moveq #0,d0 ; 0B569A move.b (a0),d0 */
    d0 = rd8(m, a0);

    if ((d0 & 0x80u) == 0u) {
        /* 0B569E lea.l $70a2(a5),a2 ; 0B56A2 move.b (a0),(a2,d0.w) */
        a2 = a5 + 0x70A2u;
        wr8(m, a2 + (uint32_t)(int16_t)(d0 & 0xFFFFu), (uint8_t)d0);
        r->a[2] = a2;

        /* 0B56A6 lea.l $7122(a5),a2 ; 0B56AA move.w #$381,(a2)+ */
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x0381u);
        a2 += 2u;
        r->a[2] = a2;

        /* 0B56AE move.b (a0),(a2)+ */
        wr8(m, a2, rd8(m, a0));
        a2 += 1u;
        r->a[2] = a2;

        /* 0B56B0 bsr.w $b55ea */
        push_long(m, r, 0x000B56B4u);
        sub_B55EA(m, r);

        /* 0B56B4 lea.l $7122(a5),a2 ; 0B56B8 move.w #$486,(a2)+ */
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x0486u);
        a2 += 2u;
        r->a[2] = a2;

        /* 0B56BC move.b (a0),(a2)+ ; 0B56BE move.b $1(a0),(a2)+ */
        wr8(m, a2, rd8(m, a0));
        a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 1u));
        a2 += 1u;
        r->a[2] = a2;

        /* 0B56C2 bsr.w $b55ea */
        push_long(m, r, 0x000B56C6u);
        sub_B55EA(m, r);
    } else {
        uint32_t d2;

        /* 0B56C8 andi.b #$7f,d0 ; 0B56CC lea.l $70a2(a5),a2 ; 0B56D0 move.b (a0),(a2,d0.w) */
        d0 &= 0x7Fu;
        a2 = a5 + 0x70A2u;
        wr8(m, a2 + (uint32_t)(int16_t)(d0 & 0xFFFFu), (uint8_t)d0);
        r->a[2] = a2;

        /* 0B56D4 move.b d0,d2 */
        d2 = (r->d[2] & 0xFFFFFF00u) | (d0 & 0xFFu);
        r->d[2] = d2;

        /* 0B56D6 lea.l $7122(a5),a2 ; 0B56DA move.w #$381,(a2)+ */
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x0381u);
        a2 += 2u;
        r->a[2] = a2;

        /* 0B56DE move.b (a0),(a2)+ */
        wr8(m, a2, rd8(m, a0));
        a2 += 1u;
        r->a[2] = a2;

        /* 0B56E0 bsr.w $b55ea */
        push_long(m, r, 0x000B56E4u);
        sub_B55EA(m, r);

        /* 0B56E4 lea.l $7122(a5),a2 ; 0B56E8 move.w #$486,(a2)+ */
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x0486u);
        a2 += 2u;
        r->a[2] = a2;

        /* 0B56EC move.b (a0),(a2)+ ; 0B56EE move.b $1(a0),(a2)+ */
        wr8(m, a2, rd8(m, a0));
        a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 1u));
        a2 += 1u;
        r->a[2] = a2;

        /* 0B56F2 bsr.w $b55ea */
        push_long(m, r, 0x000B56F6u);
        sub_B55EA(m, r);

        /* 0B56F6 lea.l $7122(a5),a2 ; 0B56FA move.w #$486,(a2)+ */
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x0486u);
        a2 += 2u;
        r->a[2] = a2;

        /* 0B56FE move.b d2,(a2)+ ; 0B5700 move.b $1(a0),(a2)+ */
        wr8(m, a2, (uint8_t)d2);
        a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 1u));
        a2 += 1u;
        r->a[2] = a2;

        /* 0B5704 bsr.w $b55ea */
        push_long(m, r, 0x000B5708u);
        sub_B55EA(m, r);
    }

    /* 0B56C6 / 0B5708 rts */
    r->a[7] = sp + 4u;
    return 0;
}
