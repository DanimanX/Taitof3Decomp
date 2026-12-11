/* ROM 0x01A3B6: per-frame scroll/step update: advances the A5-0x2950 speed
 * accumulator by 2 (capped at 0x200), subtracts it from D6 (distance left),
 * decays the A5-0x2954 counter by 6 (floor 0xE0), clears A5-0x2964 and calls
 * 0x28C7C, 0x132B6, 0x28D14, 0x1320E with D6/D7 saved. */
#include "gl_auto.h"

/* ROM 0x01310A: scroll-layer stream trigger: D0.w = layer scroll delta
 * ($18-$1A of A4); when it reaches 0x40 fall into 0x01311A. */
static int sGl_01310A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x18u) - rd16(m, a4 + 0x1Au));

    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;   /* 0x01310A move.w $18(a4),d0 ; sub.w $1a(a4),d0 */
    if ((int16_t)w >= 0x40)                  /* 0x013112 cmpi.w #$40,d0 ; bge.b $1311a */
        return Gl_01311A(m, r);              /* 0x01311A (rts pops the 0x19E00 return) */
    r->a[7] += 4u;                           /* 0x013118 rts */
    return 0;
}

/* ROM 0x019E0C: layer state handler (slow scroll follow), tail-jumps to the
 * shared body at 0x019DB8: subtract the A5-0x2950 step from A4+0x10, clamp at
 * -0xE000, resync A4+0x44/A4+0x38 with (A5-0x2954 >> 16) / 0x1C0 and step the
 * tilemap stream (0x01310A). */
static int sGl_019E0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int32_t v = (int32_t)rd32(m, a4 + 0x10u) - (int32_t)rd32(m, a5 - 0x2950u);
    int32_t q;
    uint32_t d1;
    uint16_t w;

    wr32(m, a4 + 0x10u, (uint32_t)v);        /* 0x019E10 sub.l d0,$10(a4) */
    if (v <= (int32_t)0xFFFF2000) {          /* 0x019E14 cmpi.l #$ffff2000,$10(a4) ; bgt */
        v = (int32_t)0xFFFF2000;
        wr32(m, a4 + 0x10u, (uint32_t)v);    /* 0x019E1E move.l #$ffff2000,$10(a4) */
    }
    /* 0x019E26 bra.w $19db8 */
    push_long(m, r, rd32(m, a5 - 0x2954u));  /* 0x019DB8 move.l -$2954(a5),-(a7) */
    wr32(m, a5 - 0x2954u, 0u);               /* 0x019DBC clr.l -$2954(a5) */
    push_long(m, r, 0x019DC6u);              /* 0x019DC0 jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    wr32(m, a5 - 0x2954u, rd32(m, r->a[7])); /* 0x019DC6 move.l (a7)+,-$2954(a5) */
    r->a[7] += 4u;

    r->d[0] = rd32(m, a5 - 0x2954u);         /* 0x019DCA move.l -$2954(a5),d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16); /* 0x019DCE swap d0 */
    r->d[0] &= 0xFFFF0000u;                  /* 0x019DD0 clr.w d0 */
    q = (int32_t)r->d[0] / 0x1C0;            /* 0x019DD2 divs.l #$1c0,d0 (32/32) */
    r->d[0] = (uint32_t)q;

    d1 = rd32(m, a4 + 0x44u) + (uint32_t)q;  /* 0x019DDA move.l $44(a4),d1 ; add.l d0,d1 */
    r->d[1] = d1;
    wr32(m, a4 + 0x44u, d1);                 /* 0x019DE0 move.l d1,$44(a4) */
    wr32(m, a4 + 0x38u, rd32(m, a4 + 0x38u) + d1); /* 0x019DE4 add.l d1,$38(a4) */
    w = rd16(m, a4 + 0x38u);                 /* 0x019DE8 move.w $38(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a4 + 0x34u, w);                  /* 0x019DEC move.w d0,$34(a4) */
    wr16(m, a4 + 0x18u, w);                  /* 0x019DF0 move.w d0,$18(a4) */
    wr16(m, a5 - 0x7F48u, (uint16_t)(rd16(m, a5 - 0x7F48u) + 8u)); /* 0x019DF4 addi.w #8,-$7f48(a5) */
    push_long(m, r, 0x019E00u);              /* 0x019DFA jsr $1310a.l */
    if (sGl_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                           /* 0x019E00 rts */
    return 0;
}

/* ROM 0x01320E: run the five layer-state slots. The accepted Gl_01320E only
 * dispatches its four captured handlers; this capture's third slot
 * (A5-0x4324 = 0x403CDC) holds 0x019E0C, so dispatch it here. */
static int sGl_01320E(const f3mem_t *m, f3regs_t *r)
{
    static const int32_t slot_offs[5] = { -0x4724, -0x4524, -0x4324, -0x4124, -0x3F24 };
    static const uint32_t ret_pcs[5] = { 0x01321Cu, 0x013228u, 0x013234u, 0x013240u, 0x01324Cu };
    uint32_t a5 = r->a[5], sp = r->a[7];
    int i;

    push_long(m, r, r->a[6]);                /* 0x01320E move.l a6,-(a7) */
    for (i = 0; i < 5; i++) {                /* 0x013210..0x013248 */
        uint32_t slot = (uint32_t)((int32_t)a5 + slot_offs[i]);
        uint32_t fn;

        r->a[4] = slot;                      /* lea -$x(a5),a4 ; tst.l (a4) */
        fn = rd32(m, slot);
        if (fn == 0u)
            continue;
        push_long(m, r, ret_pcs[i]);         /* 0x013218 jsr ([a4]) */
        if (fn != 0x019E0Cu)
            return -1;                       /* other layer handlers not translated */
        if (sGl_019E0C(m, r) < 0)
            return -1;
    }
    r->a[6] = rd32(m, r->a[7]);              /* 0x01324C movea.l (a7)+,a6 */
    r->a[7] = sp + 4u;                       /* 0x01324E rts */
    return 0;
}

int Gl_01A3B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    /* 0x01A3B6 move.l -$2950(a5),d0 ; addq.l #2,d0 ; cmpi.l #$200,d0 ; ble */
    d0 = rd32(m, a5 - 0x2950u) + 2u;
    if ((int32_t)d0 > 0x200)                 /* 0x01A3C2 ble.b $1a3ca */
        d0 = 0x200u;                         /* 0x01A3C4 move.l #$200,d0 */
    wr32(m, a5 - 0x2950u, d0);               /* 0x01A3CA move.l d0,-$2950(a5) */
    r->d[6] -= d0;                           /* 0x01A3CE sub.l d0,d6 */

    r->d[1] = 0xE0u;                         /* 0x01A3D0 move.l #$e0,d1 */
    d0 = rd32(m, a5 - 0x2954u) - 6u;         /* 0x01A3D6 subq.l #6,d0 */
    if ((int32_t)d0 < (int32_t)r->d[1])      /* 0x01A3DC cmp.l d1,d0 ; bge */
        d0 = r->d[1];                        /* 0x01A3E0 move.l d1,d0 */
    wr32(m, a5 - 0x2954u, d0);               /* 0x01A3E2 move.l d0,-$2954(a5) */

    push_long(m, r, r->d[7]);                /* 0x01A3E6 movem.l d6-d7,-(a7) */
    push_long(m, r, r->d[6]);

    push_long(m, r, 0x01A3F0u);              /* 0x01A3EA jsr $28c7c.l */
    if (Gl_028C7C(m, r) < 0)
        return -1;

    wr32(m, a5 - 0x2964u, 0u);               /* 0x01A3F0 clr.l -$2964(a5) */

    push_long(m, r, 0x01A3F8u);              /* 0x01A3F4 jsr $132b6(pc) */
    if (Gl_0132B6(m, r) < 0)
        return -1;

    push_long(m, r, 0x01A3FEu);              /* 0x01A3F8 jsr $28d14.l */
    if (Gl_028D14(m, r) < 0)
        return -1;

    push_long(m, r, 0x01A404u);              /* 0x01A3FE jsr $1320e.l */
    if (sGl_01320E(m, r) < 0)
        return -1;

    r->d[6] = rd32(m, r->a[7]);              /* 0x01A404 movem.l (a7)+,d6-d7 */
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                           /* 0x01A408 rts */
    return 0;
}
