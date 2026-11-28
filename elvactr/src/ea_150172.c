/* ROM 0x150172: bounding-box overlap test. 0x150266 publishes the A4 object's
 * world box into A5+0x3776..0x377C, then the two 8-word boxes at A0+0x816 and
 * A0+0x81E are tested against it; D0 |= 1 when either overlaps.
 *
 *   150172  bsr.w $150266 ; d0 kept (the callee only writes d1/d2)
 *   150176  box1 spans x = +0x816..+0x818, y = +0x81A..+0x81C: the span
 *           overlaps when either endpoint falls inside the window (bcc on the
 *           first, bcs on the second) -> 0x1501A6 ori.w #1,d0
 *   1501AC  same test for box2 x = +0x81E..+0x820, y = +0x822..+0x824
 *   1501E2  rts
 */
#include "ea_auto.h"

/* cmp2.w <pair at addr>,Dn style test: v is inside the signed range [lo,hi]. */
static int inside(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    int16_t x = (int16_t)v;

    return x >= lo && x <= hi;
}

/* ROM 0x150266: publish the A4 object's box into A5+0x3776..0x377C. */
static int s_150266(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d2;

    /* 0x150266 tst.w $ac(a4) ; 0x15026A bne.b ; pick w[$70] or w[$72] */
    if (rd16(m, a4 + 0xACu) == 0u)
        d2 = (uint32_t)rd16(m, a4 + 0x70u);          /* 0x15026C */
    else
        d2 = (uint32_t)rd16(m, a4 + 0x72u);          /* 0x150272 */
    /* 0x150276 move.w d2,$3776(a5) ; 0x15027A add.w $76(a4),d2 ;
     * 0x15027E move.w d2,$3778(a5) */
    wr16(m, a5 + 0x3776u, (uint16_t)d2);
    d2 = (d2 + rd16(m, a4 + 0x76u)) & 0xFFFFu;
    wr16(m, a5 + 0x3778u, (uint16_t)d2);

    /* 0x150282 move.w $74(a4),d2 ; 0x150286 move.w d2,$377a(a5) ;
     * 0x15028A add.w $78(a4),d2 ; 0x15028E move.w d2,$377c(a5) */
    d2 = (uint32_t)rd16(m, a4 + 0x74u);
    wr16(m, a5 + 0x377Au, (uint16_t)d2);
    d2 = (d2 + rd16(m, a4 + 0x78u)) & 0xFFFFu;
    wr16(m, a5 + 0x377Cu, (uint16_t)d2);

    /* 0x150292 d2 = w[$46] ; 0x150296 d1 = w[$4a] ;
     * 0x15029A add.w $52(a4),d2 ; 0x15029E add.w $54(a4),d1 */
    d2 = (uint32_t)rd16(m, a4 + 0x46u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x4Au);
    d2 = (d2 + rd16(m, a4 + 0x52u)) & 0xFFFFu;
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (((r->d[1] & 0xFFFFu) + rd16(m, a4 + 0x54u)) & 0xFFFFu);

    /* 0x1502A2..0x1502AE shift the box by the object position */
    wr16(m, a5 + 0x3776u, (uint16_t)(rd16(m, a5 + 0x3776u) + d2));
    wr16(m, a5 + 0x3778u, (uint16_t)(rd16(m, a5 + 0x3778u) + d2));
    wr16(m, a5 + 0x377Au,
         (uint16_t)(rd16(m, a5 + 0x377Au) + (r->d[1] & 0xFFFFu)));
    wr16(m, a5 + 0x377Cu,
         (uint16_t)(rd16(m, a5 + 0x377Cu) + (r->d[1] & 0xFFFFu)));

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[7] += 4u;
    return 0;
}

int Ea_150172(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d1;

    push_long(m, r, 0x150176u);                /* 0x150172 bsr.w $150266 */
    s_150266(m, r);

    /* 0x150176 move.w $816(a0),d1 ; 0x15017A cmp2.w $3776(a5),d1 ;
     * 0x150180 bcc.b $15018e */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x816u);
    r->d[1] = d1;
    if (!inside(m, a5 + 0x3776u, (uint16_t)d1)) {
        /* 0x150182 move.w $818(a0),d1 ; 0x150186 cmp2.w $3776(a5),d1 ;
         * 0x15018C bcs.b $1501ac */
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x818u);
        r->d[1] = d1;
        if (!inside(m, a5 + 0x3776u, (uint16_t)d1))
            goto L_1501AC;
    }

    /* 0x15018E move.w $81A(a0),d1 ; 0x150192 cmp2.w $377a(a5),d1 ;
     * 0x150198 bcc.b $1501a6 */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x81Au);
    r->d[1] = d1;
    if (!inside(m, a5 + 0x377Au, (uint16_t)d1)) {
        /* 0x15019A move.w $81C(a0),d1 ; 0x15019E cmp2.w $377a(a5),d1 ;
         * 0x1501A4 bcs.b $1501ac */
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x81Cu);
        r->d[1] = d1;
        if (!inside(m, a5 + 0x377Au, (uint16_t)d1))
            goto L_1501AC;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] | 1u) & 0xFFFFu); /* 0x1501A6 */
    r->a[7] += 4u;                                                 /* 0x1501AA rts */
    return 0;

L_1501AC:
    /* 0x1501AC move.w $81E(a0),d1 ; 0x1501B0 cmp2.w $3776(a5),d1 ;
     * 0x1501B6 bcc.b $1501c4 */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x81Eu);
    r->d[1] = d1;
    if (!inside(m, a5 + 0x3776u, (uint16_t)d1)) {
        /* 0x1501B8 move.w $820(a0),d1 ; 0x1501BC cmp2.w $3776(a5),d1 ;
         * 0x1501C2 bcs.b $1501e2 */
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x820u);
        r->d[1] = d1;
        if (!inside(m, a5 + 0x3776u, (uint16_t)d1))
            goto L_1501E2;
    }
    /* 0x1501C4 move.w $822(a0),d1 ; 0x1501C8 cmp2.w $377a(a5),d1 ;
     * 0x1501CE bcc.b $1501dc */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x822u);
    r->d[1] = d1;
    if (!inside(m, a5 + 0x377Au, (uint16_t)d1)) {
        /* 0x1501D0 move.w $824(a0),d1 ; 0x1501D4 cmp2.w $377a(a5),d1 ;
         * 0x1501DA bcs.b $1501e2 */
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)rd16(m, a0 + 0x824u);
        r->d[1] = d1;
        if (!inside(m, a5 + 0x377Au, (uint16_t)d1))
            goto L_1501E2;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] | 1u) & 0xFFFFu); /* 0x1501DC */

L_1501E2:
    r->a[7] += 4u;                             /* 0x1501E0 / 0x1501E2 rts */
    return 0;
}
