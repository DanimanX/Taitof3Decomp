/* ROM 0x15F76C: init routine of an A4 object (never dispatched in gameplay):
 * clears +0x5E/+0x64/+0x68/+0x52/+0xD4, sets +0x4E = 2, +0x54 = 3, +0x90 =
 * 0x5C00 and the sprite base +0x96 (0x2E, or 0x76/0x68 for stage words 2/3 at
 * A5-0x6104), copies +0x54 into +0xD4, re-seats the collision box through
 * 0x14F550, points the state at 0x15F922, releases the old sprite link through
 * 0x0A6954 and enters the 0x3A4A pose helper.
 *
 *   15F76C..15F7A4  field init
 *   15F7AA  word A5-0x6104 == 2 -> +0x96 = 0x76
 *   15F7BA  word A5-0x6104 == 3 -> +0x96 = 0x68
 *   15F7CA  +0xD4 = word +0x54 ; 15F7D0/4 push +0x4A/+0x46 ; 15F7D8 0x14F550
 *   15F7E0  +0x1C = 0x15F922 ; 15F7E8 A0 = A4+0x34 ; +0x20 = A0
 *   15F7F0  +0x44 = 0 ; 15F7F4 0x0A6954 ; 15F7FA +0x04 = 0
 *   15F802  jmp 0x3A4A (re-arms the pose vectors, then rts)
 *
 * No register is saved: the exit values are the callees' (D0 = +0x04, A0/A1
 * from 0x0A6954, A6 = 0x3A7A from 0x3A4A). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* ROM 0x0BD516: solid-bit probe of the map cell at (D0, D1); 0xFFFF through D0
 * with A0 = the cell when the bit is set, 0 otherwise. */
static uint32_t sub_0BD516(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0;

    /* 0x0BD516 sub.w 0x998(a5),d0 ; 0x0BD51A asr.w #2,d0 */
    d0 = (d0 & 0xFFFF0000u)
         | (uint16_t)((int16_t)(uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x998u)) >> 2);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x99Cu))       /* 0x0BD51C..0x0BD520 bcc */
        goto lBD542;
    /* 0x0BD522 sub.w 0x99A(a5),d1 ; 0x0BD526 asr.w #1,d1 */
    d1 = (d1 & 0xFFFF0000u)
         | (uint16_t)((int16_t)(uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x99Au)) >> 1);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x99Eu))       /* 0x0BD528..0x0BD52C bcc */
        goto lBD542;
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;  /* 0x0BD52E ext.l d0 */
    /* 0x0BD530 movea.l 0x994(a5),a0 ; 0x0BD534 adda.w (a0,d1.w*2),a0 */
    a0 = rd32(m, a5 + 0x994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2));
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    d0 = (d0 & 0xFFFF0000u)
         | (uint16_t)((EA_MAP_BIT(m, a0, d0)) != 0u ? 0x00FFu : 0x0000u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(uint8_t)d0;
    *a0_out = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    return d0;

lBD542:
    /* 0x0BD542 moveq #0,d0 ; 0x0BD544 rts */
    r->d[0] = 0u;
    r->d[1] = d1;
    *a0_out = r->a[0];
    return 0u;
}

/* cmp2.w (ea),Dn: true when v lies outside the signed bounds {lo,hi} at ea;
 * the 0xBD546/0xBD9F2 chain reads the C flag (bcs/bcc), so both bounds matter. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD546: 0 when the cell is free, 0xFFFF when solid, else 1/2 for the
 * first collision rectangle (0x41B81C list) that spans (D0, D1). Returns 1
 * when the flags it leaves are N=0,Z=0 (a moveq #1/#2 hit) and 0 otherwise:
 * 0x14F584 does `ble` on the CONDITION CODES, not on the restored D0, and the
 * solid-probe path leaves N=1 from 0xBD53E's `ext.w d0` of 0xFFFF. */
static int sub_0BD546(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], a0, probe;
    uint16_t d2w;

    /* 0x0BD546 movem.w d0-d1,-(a7): D1 goes in first, so D0 ends up on top */
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x000BD54Cu);               /* 0x0BD54A bsr 0xBD516 */
    probe = sub_0BD516(m, r, &a0);
    d0 = probe;                                 /* the callee's result */
    r->a[7] += 4u;                              /* the callee's rts */
    /* 0x0BD54C movem.w (a7)+,d0-d1: both low words come back sign-extended */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    r->d[0] = d0;
    r->d[1] = d1;
    *a0_out = a0;
    /* 0x0BD550 bne 0x0BD59C tests the probe's flags (the movem above does not
     * touch them), so the branch follows the probe result, not the restored D0.
     * 0x0BD59C is a bare rts: the solid cell leaves D0/D1 restored and A0 = cell. */
    if (probe != 0u)
        return 0;                       /* ext.w 0xFFFF: N=1, Z=0 -> not ble */
    /* 0x0BD552 tst.w 0x41B818 ; 0x0BD558 bmi 0x0BD59A */
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {
        r->d[0] = 0u;                           /* 0x0BD59A moveq #0,d0 */
        return 0;
    }
    push_long(m, r, r->a[1]);                   /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    d2w = rd16(m, 0x0041B818u);                 /* 0x0BD55E move.w 0x41B818,d2 */
    {
        uint32_t a1 = 0x0041B81Cu;              /* 0x0BD564 lea 0x41B81C,a1 */
        for (;;) {
            a0 = rd32(m, a1);                   /* 0x0BD56A movea.l (a1)+,a0 */
            a1 += 4u;
            /* 0x0BD56C cmp2.w 0x34(a0),d0 ; 0x0BD572 bcs 0x0BD57C */
            if (!outside(m, a0 + 0x34u, (uint16_t)d0)) {
                /* 0x0BD574 cmp2.w 0x3C(a0),d1 ; 0x0BD57A bcc 0x0BD5A6 */
                if (!outside(m, a0 + 0x3Cu, (uint16_t)d1)) {
                    r->d[2] = rd32(m, r->a[7]);
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = (d0 & 0xFFFF0000u) | 1u;  /* 0x0BD5A6 moveq #1,d0 */
                    *a0_out = a0;
                    return 1;
                }
            }
            /* 0x0BD57C tst.l 0x24(a0) ; 0x0BD580 beq 0x0BD592 */
            if (rd32(m, a0 + 0x24u) != 0u) {
                /* 0x0BD582 cmp2.w 0x24(a0),d0 ; 0x0BD588 bcs 0x0BD592 */
                if (!outside(m, a0 + 0x24u, (uint16_t)d0)) {
                    /* 0x0BD58A cmp2.w 0x2C(a0),d1 ; 0x0BD590 bcc 0x0BD59E */
                    if (!outside(m, a0 + 0x2Cu, (uint16_t)d1)) {
                        r->d[2] = rd32(m, r->a[7]);
                        r->a[1] = rd32(m, r->a[7] + 4u);
                        r->a[7] += 8u;
                        r->d[0] = (d0 & 0xFFFF0000u) | 2u;  /* 0x0BD59E moveq #2,d0 */
                        *a0_out = a0;
                        return 1;
                    }
                }
            }
            d2w = (uint16_t)(d2w - 1u);          /* 0x0BD592 dbra d2 */
            if (d2w == 0xFFFFu)
                break;
        }
    }
    r->d[2] = rd32(m, r->a[7]);                 /* 0x0BD596 movem.l (a7)+ */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;                               /* 0x0BD59A moveq #0,d0 */
    *a0_out = a0;
    return 0;
}

/* ROM 0x0BD9F2: walk the 0x988 column map for (D0, D1) and then the 0x41B81C
 * rectangle list, returning through D0/A0 the first rectangle that contains the
 * point; 0x7FFF with A0 = 0x0BD5AE when the coordinate is off the map. */
static void sub_0BD9F2(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out,
                       uint32_t *d0_out)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3, d4, a0, a2;
    uint16_t count;

    /* 0x0BD9F2 movem.l d2-d4/a1-a2,-(a7) stores the highest register first */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);

    d3 = 0xFFFFFFFFu;                           /* 0x0BD9F6 moveq #-1,d3 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;     /* 0x0BD9F8 move.w d0,d2 */
    /* 0x0BD9FA move.w d1,d4 ; 0x0BD9FC sub.w 0x99A(a5),d4 */
    d4 = (d1 & 0xFFFF0000u)
         | (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x99Au));
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d4 >> 1);  /* asr.w #1 */
    if ((uint16_t)d4 >= rd16(m, a5 + 0x99Eu))   /* 0x0BDA02..0x0BDA06 bcc 0x0BD9BC */
        goto lBD9BC;
    d4 = (d0 & 0xFFFF0000u)
         | (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x998u));
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((int16_t)(uint16_t)d4 >> 2);  /* asr.w #2 */
    if ((uint16_t)d4 >= rd16(m, a5 + 0x99Cu))   /* 0x0BDA10..0x0BDA14 bcc */
        goto lBD9BC;
    /* 0x0BDA16 movea.l 0x988(a5),a0 ; 0x0BDA1A move.w (a0,d4.w*2),d4 */
    a0 = rd32(m, a5 + 0x988u);
    d4 = (d4 & 0xFFFF0000u)
         | rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2));
    /* 0x0BDA1E neg.w d4 ; 0x0BDA20 adda.w -2(a0,d4.w*2),a0 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d4);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u
            + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2));
    a0 -= 4u;                                   /* 0x0BDA24 subq.w #4,a0 */
    a0 += 4u;                                   /* 0x0BDA26 addq.w #4,a0 */
    /* 0x0BDA28 cmp.w (a0),d1 ; 0x0BDA2A bgt 0x0BDA26 */
    while ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0))
        a0 += 4u;
    /* 0x0BDA2C move.w (a0)+,d0 ; 0x0BDA2E adda.w (a0),a0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);

lBDA30:                                         /* 0x0BDA30 */
    a2 = 0x0041B81Cu;
    /* 0x0BDA36 tst.w d3 ; 0x0BDA38 bne 0x0BDA8E */
    if ((uint16_t)d3 != 0u)
        goto lBDA8E;

    /* 0x0BDA3A movem.l (0x41B818),d3 ; 0x0BDA40 bmi 0x0BDADA */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0041B818u);
    if ((int16_t)d3 < 0)
        goto lBDADA;
    count = (uint16_t)d3;
    for (;;) {                                  /* 0x0BDA44 */
        uint32_t a1 = rd32(m, a2);              /* 0x0BDA44 movea.l (a2)+,a1 */
        a2 += 4u;
        if (rd32(m, a1 + 0x24u) != 0u) {        /* 0x0BDA46 tst.l 0x24(a1) */
            /* 0x0BDA4C cmp2.w 0x2C(a1),d2 ; 0x0BDA52 bcs 0x0BDA68 */
            if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x2Cu)) {
                /* 0x0BDA54 cmp.w 0x24(a1),d0 ; 0x0BDA58 ble 0x0BDA68 */
                if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x24u)) {
                    /* 0x0BDA5A cmp.w 0x24(a1),d1 ; 0x0BDA5E bgt 0x0BDA68 */
                    if ((int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x24u)) {
                        d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x24u);
                        a0 = a1 + 0x24u;
                    }
                }
            }
        }
        /* 0x0BDA68 cmp2.w 0x3C(a1),d2 ; 0x0BDA6E bcs 0x0BDA84 */
        if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x3Cu)) {
            /* 0x0BDA70 cmp.w 0x34(a1),d0 ; 0x0BDA74 ble 0x0BDA84 */
            if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x34u)) {
                /* 0x0BDA76 cmp.w 0x34(a1),d1 ; 0x0BDA7A bgt 0x0BDA84 */
                if ((int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x34u)) {
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x34u);
                    a0 = a1 + 0x3Cu;
                }
            }
        }
        count = (uint16_t)(count - 1u);         /* 0x0BDA84 dbra d3 */
        if (count == 0xFFFFu)
            break;
    }
    goto lBDADA;

lBDA8E:                                         /* 0x0BDA8E */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0041B818u);
    if ((int16_t)d3 < 0)                        /* 0x0BDA94 bmi 0x0BDADA */
        goto lBDADA;
    count = (uint16_t)d3;
    for (;;) {                                  /* 0x0BDA96 */
        uint32_t a1 = rd32(m, a2);              /* 0x0BDA96 movea.l (a2)+,a1 */
        a2 += 4u;
        if (rd32(m, a1 + 0x24u) != 0u) {        /* 0x0BDA98 tst.l 0x24(a1) */
            /* 0x0BDA9E cmp2.w 0x24(a1),d2 ; 0x0BDAA4 bcs 0x0BDABA */
            if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x24u)) {
                /* 0x0BDAA6 cmp.w 0x2C(a1),d0 ; 0x0BDAAA ble 0x0BDABA */
                if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x2Cu)) {
                    /* 0x0BDAAC cmp.w 0x2C(a1),d1 ; 0x0BDAB0 bgt 0x0BDABA */
                    if ((int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x2Cu)) {
                        d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x2Cu);
                        a0 = a1 + 0x24u;
                    }
                }
            }
        }
        /* 0x0BDABA cmp2.w 0x34(a1),d2 ; 0x0BDAC0 bcs 0x0BDAD6 */
        if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x34u)) {
            /* 0x0BDAC2 cmp.w 0x3C(a1),d0 ; 0x0BDAC6 ble 0x0BDAD6 */
            if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x3Cu)) {
                /* 0x0BDAC8 cmp.w 0x3C(a1),d1 ; 0x0BDACC bgt 0x0BDAD6 */
                if ((int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x3Cu)) {
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x3Cu);
                    a0 = a1 + 0x34u;
                }
            }
        }
        count = (uint16_t)(count - 1u);         /* 0x0BDAD6 dbra d3 */
        if (count == 0xFFFFu)
            break;
    }
    goto lBDADA;

lBD9BC:                                         /* 0x0BD9BC */
    d0 = (d0 & 0xFFFF0000u) | 0x7FFFu;
    a0 = 0x000BD5AEu;
    goto lBDA30;

lBDADA:                                         /* 0x0BDADA movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7]);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->d[0] = d0;
    *a0_out = a0;
    *d0_out = d0;
}

/* ROM 0x14F550: copy the collision rectangle found at (A4+0x46, A4+0x4A) into
 * A4+0xBC..0xC4 and keep its pointer at A4+0xC6 only when 0xBD546 reports it. */
static void sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;
    uint32_t dummy;
    int pos;

    /* 0x14F550 move.w 0x4A(a4),d1 ; 0x14F554 move.w 0x46(a4),d0 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0014F55Eu);               /* 0x14F558 jsr 0xBD9F2 */
    sub_0BD9F2(m, r, &a0, &dummy);
    d0 = r->d[0];
    wr16(m, a4 + 0xBCu, (uint16_t)d0);          /* 0x14F55E */
    wr16(m, a4 + 0xBEu, rd16(m, a0));           /* 0x14F562 */
    wr16(m, a4 + 0xC0u, rd16(m, a0 + 2u));      /* 0x14F566 */
    wr16(m, a4 + 0xC2u, rd16(m, a0 + 4u));      /* 0x14F56C */
    wr16(m, a4 + 0xC4u, rd16(m, a0 + 6u));      /* 0x14F572 */
    /* 0x14F578 move.w d0,d1 ; 0x14F57A move.w 0x46(a4),d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)d0;
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0014F584u);               /* 0x14F57E jsr 0xBD546 */
    pos = sub_0BD546(m, r, &a0);
    d0 = r->d[0];                               /* the movem.w restore's D0 */
    if (pos) {                                  /* 0x14F584 ble 0x14F58E */
        wr32(m, a4 + 0xC6u, a0);                /* 0x14F588 move.l a0,0xC6(a4) */
    } else {
        wr32(m, a4 + 0xC6u, 0u);                /* 0x14F58E move.l #0,0xC6(a4) */
    }
    /* D0/D1 stay as 0xBD546's movem.w restore left them: nothing reloads them. */
    r->a[0] = a0;
    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x14F596 rts */
}

/* ROM 0x0A6954: unlink the old sprite record at A4+0x04 (push it on the
 * A5-0xAE8 free list, clear its +0x13 byte) and clear A4+0x04. */
static void sub_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x04u);             /* 0x0A6954 */

    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x0A6958 beq */
        uint32_t a1 = d0, a0 = rd32(m, r->a[5] - 0x0AE8u);
        a0 -= 4u;                                  /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a0, a1);
        wr32(m, r->a[5] - 0x0AE8u, a0);            /* 0x0A6962 */
        wr8(m, a1 + 0x13u, 0u);                    /* 0x0A6966 */
        wr32(m, a4 + 0x04u, 0u);                   /* 0x0A696C */
        r->a[1] = a1;
        r->a[0] = a0;
    }
}

/* ROM 0x003A4A: install the four pose vectors at A4+0x0C..0x18, A4+0x20 =
 * A4+0x34 and the state word A4+0x00 = 0x3A7A (A6 too), then rts. */
static void sub_003A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);              /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);              /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);              /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);              /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                          /* 0x003A6A lea 0x34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea 0x3a7a(pc),a6 */
    wr32(m, a4 + 0x00u, r->a[6]);                  /* 0x003A76 move.l a6,(a4) */
}

static int ea_15f76c_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t stage;

    wr16(m, a4 + 0x5Eu, 0u);                       /* 0x15F76C */
    wr16(m, a4 + 0x4Eu, 2u);                       /* 0x15F772 */
    wr32(m, a4 + 0x64u, 0u);                       /* 0x15F778 */
    wr32(m, a4 + 0x68u, 0u);                       /* 0x15F780 */
    wr32(m, a4 + 0x90u, 0x00005C00u);              /* 0x15F788 */
    wr16(m, a4 + 0x52u, 0u);                       /* 0x15F790 */
    wr16(m, a4 + 0x54u, 3u);                       /* 0x15F796 */
    wr32(m, a4 + 0xD4u, 0u);                       /* 0x15F79C */
    wr16(m, a4 + 0x96u, 0x002Eu);                  /* 0x15F7A4 */
    stage = rd16(m, a5 - 0x6104u);
    if (stage == 2u)                               /* 0x15F7AA */
        wr16(m, a4 + 0x96u, 0x0076u);
    if (stage == 3u)                               /* 0x15F7BA */
        wr16(m, a4 + 0x96u, 0x0068u);
    wr16(m, a4 + 0xD4u, rd16(m, a4 + 0x54u));      /* 0x15F7CA */

    push_word(m, r, rd16(m, a4 + 0x4Au));          /* 0x15F7D0 */
    push_word(m, r, rd16(m, a4 + 0x46u));          /* 0x15F7D4 */
    push_long(m, r, 0x0015F7DEu);                  /* 0x15F7D8 jsr $14f550.l */
    sub_14F550(m, r);
    r->a[7] += 4u;                                 /* 0x15F7DE addq.w #4,a7 */

    wr32(m, a4 + 0x1Cu, 0x0015F922u);              /* 0x15F7E0 */
    r->a[0] = a4 + 0x34u;                          /* 0x15F7E8 lea 0x34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x15F7EC */
    wr16(m, a4 + 0x44u, 0u);                       /* 0x15F7F0 */
    push_long(m, r, 0x0015F7FAu);                  /* 0x15F7F4 jsr $a6954.l */
    sub_0A6954(m, r);
    wr32(m, a4 + 0x04u, 0u);                       /* 0x15F7FA */

    sub_003A4A(m, r);                              /* 0x15F802 jmp $3a4a.l */

    r->a[7] += 4u;                                 /* rts of 0x3A4A's frame */
    return 0;
}

/* 0x15F76C leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15F76C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15f76c_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
