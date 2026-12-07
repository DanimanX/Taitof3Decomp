/* ROM 0x0273BC: allocate an entry in -0x32D8(A5) or -0x31C8(A5) and initialize sprite/trail params */
#include "gl_auto.h"

/* ROM 0x0B562A: sound trigger gate (returns early if sound disabled/gated) */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0) {        /* 0x0B562A..0x0B562E (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }
    if (rd8(m, a5 - 0x5D50u) != 0u &&              /* 0x0B5630..0x0B5634 */
        rd8(m, a5 - 0x5CF7u) != 0u) {              /* 0x0B5636..0x0B563A (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }
    r->a[7] += 4u;                                 /* 0x0B563C rts */
    return 0;
}

int Gl_0273BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w, d3w, d6w, d7w;
    int32_t off_y;

    r->a[7] -= 28u;                                /* 0x0273BC movem.l d0-d3/d6-d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d6);
    wr32(m, r->a[7] + 20u, d7);
    wr32(m, r->a[7] + 24u, a0);

    if ((uint16_t)d3 == 0u) {                      /* 0x0273C0..0x0273C2 (no capture reaches it yet, not counted) */
        d3w = 0x4000u;                             /* 0x0273C4 */
        d6w = (uint16_t)(rd16(m, a5 - 0x30C8u) + 1u);
        wr16(m, a5 - 0x30C8u, d6w);
        a1 = a5 - 0x32D8u;
    } else {
        d3w = 0x8000u;                             /* 0x0273D6 move.w #$8000,d3 */
        d6w = (uint16_t)(rd16(m, a5 - 0x30C6u) + 1u); /* 0x0273DA addq.w #$1,-$30c6(a5) */
        wr16(m, a5 - 0x30C6u, d6w);                /* 0x0273DE move.w -$30c6(a5),d6 */
        a1 = a5 - 0x31C8u;                         /* 0x0273E2 lea.l -$31c8(a5),a1 */
    }
    r->d[3] = set_word(r->d[3], d3w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[1] = a1;

    d7w = 7u;                                      /* 0x0273E6 move.w #$7,d7 */
    for (;;) {
        if ((int16_t)rd16(m, a1) < 0) {            /* 0x0273EA..0x0273EC tst.w (a1) ; bmi.b $27400 */
            break;
        }
        a1 += 0x20u;                               /* 0x0273EE lea.l $20(a1),a1 */
        d7w--;                                     /* 0x0273F2 dbra d7,$273ea */
        if (d7w == 0xFFFFu) {                      /* 0x0273F6 (no capture reaches it yet, not counted) */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->d[6] = rd32(m, r->a[7] + 16u);
            r->d[7] = rd32(m, r->a[7] + 20u);
            r->a[0] = rd32(m, r->a[7] + 24u);
            r->a[7] += 28u;
            r->a[1] = 0u;                          /* 0x0273FA suba.l a1,a1 */
            r->a[7] += 4u;                         /* 0x0273FE rts */
            return 0;
        }
    }

    r->a[1] = a1;
    r->d[7] = set_word(r->d[7], d7w);

    d6w = (uint16_t)((d6w + d6w) & 0x000Fu);       /* 0x027400..0x027402 */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a1, d6w);                              /* 0x027406 move.w d6,(a1) */
    wr8(m, a1 + 2u, 3u);                           /* 0x027408 move.b #$3,$2(a1) */
    wr8(m, a1 + 3u, 0u);                           /* 0x02740E sf.b $3(a1) */

    d2w = (uint16_t)d2;
    if (d2w > 5u) {                                /* 0x027412..0x027416 cmpi.w #$5,d2 ; bls.b $2741a */
        d2 = 5u;                                   /* 0x027418 moveq #$5,d2 */
        d2w = 5u;
        r->d[2] = d2;
    }
    wr16(m, a1 + 4u, d2w);                         /* 0x02741A move.w d2,$4(a1) */

    if ((int16_t)d3w >= 0) {                       /* 0x02741E..0x027420 (no capture reaches it yet, not counted) */
        wr8(m, a5 - 0x30C4u, (uint8_t)d2w);
        push_word(m, r, rd16(m, 0x00027530u + (uint32_t)(int16_t)d2w * 2u));
        push_long(m, r, 0x00027432u);
        if (sub_0B562A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;
    } else if ((uint8_t)d2w != rd8(m, a5 - 0x30C4u)) { /* 0x027436..0x02743A cmp.b -$30c4(a5),d2 ; beq.b $27460 */
        uint32_t tbl = ((int8_t)rd8(m, a5 - 0x30C4u) < 0) ? 0x00027530u : 0x0002753Cu;
        uint32_t ret = ((int8_t)rd8(m, a5 - 0x30C4u) < 0) ? 0x0002744Eu : 0x0002745Eu;
        push_word(m, r, rd16(m, tbl + (uint32_t)(int16_t)d2w * 2u)); /* 0x027442 / 0x027452 */
        push_long(m, r, ret);                      /* 0x027448 / 0x027458 jsr $b562a.l */
        if (sub_0B562A(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                             /* 0x02744E / 0x02745E addq.l #$2,a7 */
    }

    d6w = (uint16_t)(d2w << 3);                    /* 0x027460..0x027462 move.w d2,d6 ; lsl.w #$3,d6 */
    a0 = 0x000274C4u + (uint32_t)(int32_t)(int16_t)d6w * 2u; /* 0x027464 lea.l $274c4(pc,d6.w*2),a0 */
    if (rd8(m, a5 - 0x5D1Au) != 0u && rd8(m, a5 - 0x5D18u) != 0u) { /* 0x02746A..0x027474 */
        a0 += 2u;                                  /* 0x027476 (no capture reaches it yet, not counted) */
        d3w = (uint16_t)(d3w + rd16(m, 0x00027524u + (uint32_t)(int16_t)d2w * 2u));
    } else {
        d3w = (uint16_t)(d3w + rd16(m, a0));       /* 0x027480 add.w (a0)+,d3 */
        a0 += 2u;
    }
    wr16(m, a1 + 6u, d3w);                         /* 0x027482 move.w d3,$6(a1) */
    wr32(m, a1 + 8u, d0);                          /* 0x027486 move.l d0,$8(a1) */

    off_y = (int32_t)(int16_t)rd16(m, a0);         /* 0x02748A..0x027490 */
    a0 += 2u;
    wr32(m, a1 + 0x0Cu, d1 + (uint32_t)(off_y << 8)); /* 0x027492 move.l d1,$c(a1) */

    wr32(m, a1 + 0x10u, (uint32_t)rd16(m, a0) << 8); /* 0x027496..0x02749C */
    a0 += 2u;
    wr32(m, a1 + 0x14u, (uint32_t)rd16(m, a0) << 8); /* 0x0274A0..0x0274A6 */
    a0 += 2u;
    wr32(m, a1 + 0x18u, (uint32_t)rd16(m, a0) << 8); /* 0x0274AA..0x0274B0 */
    a0 += 2u;
    wr16(m, a1 + 0x1Cu, rd16(m, a0));              /* 0x0274B4 move.w (a0)+,$1c(a1) */
    a0 += 2u;
    wr16(m, a1 + 0x1Eu, rd16(m, a0));              /* 0x0274B8 move.w (a0)+,$1e(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x0274BC movem.l (a7)+,d0-d3/d6-d7/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] += 4u;                                 /* 0x0274C2 rts */
    return 0;
}
