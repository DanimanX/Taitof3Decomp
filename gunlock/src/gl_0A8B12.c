/* ROM 0x0A8B12: place the two scanline/particle descriptor blocks of the
 * current object: add the object's world offset (-$2968/-$2964/-$2960(a5)) to
 * (D0,D1,D2), project+queue block 0xC64DA with size 0x120, remember the
 * projected position in $40F06A/$40F06C/$40F06E/$40F070, then - when the
 * projected depth D3 is positive - queue the second block 0xC64E0 with the
 * $40F04D bit0 flag in D5.  Finally scroll -$2960(a5) by +-4 depending on the
 * sign of $40F05A and call the 0x2E3AC flusher.
 *
 *   0a8b12  movem.l d0-d3,-(a7)
 *   0a8b16  d0 += -$2968(a5) ; d1 += -$2964(a5) ; d2 += -$2960(a5)  (word adds)
 *   0a8b22  a0 = 0xC64DA ; d3 = 0x120 ; jsr 0x2E59C
 *   0a8b32  pokes $40F06A/$40F06C/$40F070/$40F06E
 *   0a8b4a  if d3 >= 0: a0 = 0xC64E0, d1 = d2, d2 = d3+1, d3 = 0x120,
 *           d5 = $40F04D & 1 ; jsr 0x2EDCC
 *   0a8b7a  if $40F05A < 0 then -$2960(a5) -= 4 else += 4 ; jsr 0x2E3AC
 *   0a8b96  movem.l (a7)+,d0-d3 ; rts
 *
 * 0x02E59C is not in gl_auto.h, so it and its camera helper 0x02E458 are
 * reproduced below as static helpers (both verified bit-exact against their own
 * captures; the only change from a standalone draft is the sE458 name, which
 * gl_auto.h already exports as Gl_02E458). */
#include "gl_auto.h"

/* 0x02E458 projects (D0,D1,D2) through the camera matrix at A5-0x291C.. into
 * screen (D0,D2) and depth D3. */
static uint32_t sDivsW(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

static int sE458(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t d0, d2, d3, d6, d7;

    d0w = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 - 0x2968u)); /* 0x02E458 sub.w -$2968(a5), d0 */
    d1w = (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 - 0x2964u)); /* 0x02E45C */
    d2w = (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 - 0x2960u)); /* 0x02E460 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    d7 = (uint32_t)((int32_t)(int16_t)d0w * (int32_t)(int16_t)rd16(m, a5 - 0x291Eu)); /* 0x02E464 */
    d6 = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)rd16(m, a5 - 0x291Cu)); /* 0x02E46A */
    d7 = (d7 - d6) << 1;                                /* 0x02E470..0x02E472 */
    d7 = (d7 >> 16) | (d7 << 16);                       /* 0x02E474 swap d7 */

    d3 = (uint32_t)((int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 - 0x2920u)); /* 0x02E476 */
    d6 = (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * (int32_t)(int16_t)rd16(m, a5 - 0x2922u)); /* 0x02E47C */
    d3 = (d3 + d6) << 1;                                /* 0x02E482..0x02E484 */
    d3 = (d3 >> 16) | (d3 << 16);                       /* 0x02E486 swap d3 */

    d3w = (uint16_t)d3;
    if (d3w >= 0x7100u) {                               /* 0x02E488..0x02E4C0 (no capture reaches it yet, not counted) */
        r->d[3] = 0xFFFFFFFFu;
        r->d[6] = d6;
        r->d[7] = d7;
        r->a[7] += 4u;
        return 0;
    }

    d3w = (uint16_t)(d3w + 0x0100u);                    /* 0x02E48E addi.w #$100, d3 */
    d3 = set_word(d3, d3w);

    d0 = (uint32_t)((int32_t)(int16_t)d0w * (int32_t)(int16_t)rd16(m, a5 - 0x291Cu)); /* 0x02E492 */
    d6 = (uint32_t)((int32_t)(int16_t)d1w * (int32_t)(int16_t)rd16(m, a5 - 0x291Eu)); /* 0x02E496 */
    d0 = (uint32_t)(-(int32_t)((d0 + d6) << 1));        /* 0x02E49C..0x02E4A0 */
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x02E4A2 swap d0 */

    d2 = (uint32_t)((int32_t)(int16_t)d2w * (int32_t)(int16_t)rd16(m, a5 - 0x2922u)); /* 0x02E4A4 */
    d7 = (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * (int32_t)(int16_t)rd16(m, a5 - 0x2920u)); /* 0x02E4A8 */
    d2 = (d2 - d7) << 1;                                /* 0x02E4AC..0x02E4AE */
    d2 = (d2 >> 16) | (d2 << 16);                       /* 0x02E4B0 swap d2 */

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0 << 8; /* 0x02E4B2..0x02E4B4 */
    d0 = sDivsW(d0, (int16_t)d3w);                      /* 0x02E4B6 divs.w d3, d0 */
    d2 = (uint32_t)(int32_t)(int16_t)(uint16_t)d2 << 8; /* 0x02E4B8..0x02E4BA */
    d2 = sDivsW(d2, (int16_t)d3w);                      /* 0x02E4BC divs.w d3, d2 */

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[7] += 4u;                                      /* 0x02E4BE rts */
    return 0;
}

/* 0x02E59C queues the projected entry (sprite block in A0, size in D3, depth
 * test) into the list at A5-0x2918, using the sorted depth list at A5-0x2914. */
static int sE59C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w, d4w, d6w;
    uint32_t d4, a1;

    if ((int16_t)rd16(m, a5 - 0x291Au) >= 0x7F) {       /* 0x02E59C..0x02E5A2, 0x02E606 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0x07FFu);
        r->d[3] = set_word(r->d[3], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, (uint16_t)r->d[3]);                 /* 0x02E5A6 move.w d3, -(a7) */
    push_long(m, r, 0x0002E5ACu);                       /* 0x02E5A8 jsr $2e458(pc) */
    sE458(m, r);

    d3w = (uint16_t)r->d[3];
    if ((int16_t)d3w < 0) {                             /* 0x02E5AC..0x02E5B2 (no capture reaches it yet, not counted) */
        r->a[7] += 2u;
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0x07FFu);
        r->d[3] = set_word(r->d[3], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d6w = (uint16_t)(rd16(m, a5 - 0x291Au) + 1u);       /* 0x02E5B6..0x02E5BA */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);                         /* 0x02E5BC move.w d6, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                         /* 0x02E5C0 movea.l -$2918(a5), a1 */
    wr16(m, a1, d6w);                                   /* 0x02E5C4 move.w d6, (a1)+ */
    a1 += 2u;
    wr16(m, a1, d3w);                                   /* 0x02E5C6 move.w d3, (a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                          /* 0x02E5C8 move.l a1, -$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x02E5CC movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u);                                    /* 0x02E5D0 clr.w (a1)+ */
    a1 += 2u;

    if (d3w >= 0x0800u) {                               /* 0x02E5D8..0x02E5E2 (no capture reaches it yet, not counted) */
        d4 = sDivsW(0x00010000u, (int16_t)d3w);
        d4w = (uint16_t)(-(int16_t)(uint16_t)d4 + 0x0100);
        d4 = set_word(d4, d4w);
    } else {
        uint8_t b = rd8(m, 0x0002EE74u + (uint32_t)d3w); /* 0x02E5E8 move.b $88a(pc,d3.w), d4 */
        d4 = (r->d[4] & 0xFFFFFF00u) | b;
    }
    r->d[4] = d4;

    wr16(m, a1, (uint16_t)d4);                          /* 0x02E5EE move.w d4, (a1)+ */
    a1 += 2u;
    wr16(m, a1, rd16(m, r->a[7]));                      /* 0x02E5F0 move.w (a7)+, (a1)+ */
    r->a[7] += 2u;
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02E5F2 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);                     /* 0x02E5F4 move.w d2, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02E5F6 move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02E5F8 move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032686u);                           /* 0x02E5FA move.l #$32686, (a1)+ */
    a1 += 4u;

    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                          /* 0x02E600 move.l a1, -$2914(a5) */
    r->a[7] += 4u;                                      /* 0x02E604 rts */
    return 0;
}

int Gl_0A8B12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];

    /* 0x0A8B12 movem.l d0-d3,-(a7) */
    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 - 0x2968u))); /* 0x0A8B16 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a5 - 0x2964u))); /* 0x0A8B1A */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 - 0x2960u))); /* 0x0A8B1E */
    r->a[0] = 0x000C64DAu;                              /* 0x0A8B22 lea.l $c64da.l,a0 */
    r->d[3] = set_word(r->d[3], 0x0120u);               /* 0x0A8B28 move.w #$120,d3 */

    push_long(m, r, 0x000A8B32u);                       /* 0x0A8B2C jsr $2e59c.l */
    sE59C(m, r);

    wr16(m, 0x0040F06Au, (uint16_t)r->d[0]);            /* 0x0A8B32 move.w d0,$40f06a */
    wr16(m, 0x0040F06Cu, (uint16_t)r->d[2]);            /* 0x0A8B38 move.w d2,$40f06c */
    wr16(m, 0x0040F070u, (uint16_t)r->d[3]);            /* 0x0A8B3E move.w d3,$40f070 */
    wr16(m, 0x0040F06Eu, (uint16_t)r->d[4]);            /* 0x0A8B44 move.w d4,$40f06e */

    /* 0x0A8B4A move.w d3,d7 ; bmi.w $a8b7a */
    if (((uint16_t)r->d[3] & 0x8000u) == 0u) {
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]); /* 0x0A8B50 move.w d2,d1 */
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[3]); /* 0x0A8B52 move.w d3,d2 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u)); /* 0x0A8B54 addq.w #$1,d2 */
        r->d[3] = set_word(r->d[3], 0x0120u);           /* 0x0A8B56 move.w #$120,d3 */
        r->a[0] = 0x000C64E0u;                          /* 0x0A8B5A lea.l $c64e0.l,a0 */
        if ((rd8(m, 0x0040F04Du) & 0x01u) != 0u) {      /* 0x0A8B60 btst.b #$0,$40f04d */
            r->d[5] = 1u;                               /* 0x0A8B6C moveq #$1,d5 */
        } else {
            r->d[5] = 0u;                               /* 0x0A8B72 moveq #$0,d5 */
        }
        push_long(m, r, 0x000A8B7Au);                   /* 0x0A8B74 jsr $2edcc.l */
        Gl_02EDCC(m, r);
    }

    /* 0x0A8B7A move.l $40f05a.l,d0 ; bmi.w $a8b8c */
    if ((rd32(m, 0x0040F05Au) & 0x80000000u) != 0u) {
        wr16(m, a5 - 0x2960u,
             (uint16_t)(rd16(m, a5 - 0x2960u) - 4u));   /* 0x0A8B8C subq.w #$4,-$2960(a5) */
    } else {
        wr16(m, a5 - 0x2960u,
             (uint16_t)(rd16(m, a5 - 0x2960u) + 4u));   /* 0x0A8B84 addq.w #$4,-$2960(a5) */
    }
    push_long(m, r, 0x000A8B96u);                       /* 0x0A8B90 jsr $2e3ac.l */
    Gl_02E3AC(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0A8B96 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                      /* 0x0A8B9A rts */
    return 0;
}
