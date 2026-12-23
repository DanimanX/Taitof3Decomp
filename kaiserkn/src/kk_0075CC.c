/* ROM 0x0075CC: queue sprite element via 0x003E34 with tile code 0x12AE + table[d0.w]. */
#include "kk_auto.h"

/* ROM 0x003E34: insert sprite entry into priority-sorted linked list at a5-0x168 using pool a5-0x164. */
static int sub_003E34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = (uint16_t)r->d[0];
    uint16_t d2_w = (uint16_t)(r->d[2] - rd16(m, a5 + 0x616Au));
    uint16_t d3_w = (uint16_t)(r->d[3] - rd16(m, a5 + 0x616Eu));
    uint32_t d4 = r->d[4];
    uint16_t d5_w = (uint16_t)r->d[5];
    uint32_t a0;
    uint32_t a1;
    uint32_t d1;

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2_w;                      /* 0x003E34 sub.w $616a(a5),d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3_w;                      /* 0x003E38 sub.w $616e(a5),d3 */

    if (d0_w >= 0x1527u)                                           /* 0x003E1E */
        return -1; /* not counted: too many sprites, an endless loop of the game */
    if (rd8(m, a5 - 0x1E92u) != 0u) {                              /* 0x003E32 */
        r->a[7] += 4u;
        return 0;
    }

    a1 = a5 - 0x0168u;                                             /* 0x003E48 lea.l -$168(a5),a1 */
    if (a1 >= 0x00410C9Cu)                                         /* 0x003E28 */
        return -1; /* not counted: too many sprites, an endless loop of the game */

    push_long(m, r, 0x00003F5Au);                                  /* 0x003E54 pea.l $3f5a(pc) */

    for (;;) {
        a0 = a1;                                                   /* 0x003E58 movea.l a1,a0 */
        d1 = rd32(m, a0);                                          /* 0x003E5A move.l (a0),d1 */
        if (d1 == 0u)                                              /* 0x003E5C beq.b $3e66 */
            break;
        a1 = d1;                                                   /* 0x003E5E movea.l d1,a1 */
        if ((int16_t)(uint16_t)d4 > (int16_t)rd16(m, a1 + 0x0Eu))  /* 0x003E60 cmp.w $e(a1),d4 ; 0x003E64 ble.b $3e58 */
            break;
    }

    a1 = rd32(m, a5 - 0x0164u);                                    /* 0x003E66 movea.l -$164(a5),a1 */
    wr32(m, a0, a1);                                               /* 0x003E6A move.l a1,(a0) */
    wr32(m, a1, d1);                                               /* 0x003E6C move.l d1,(a1)+ */
    a1 += 4u;
    wr16(m, a1, d2_w);                                             /* 0x003E6E move.w d2,(a1)+ */
    a1 += 2u;
    wr16(m, a1, d3_w);                                             /* 0x003E70 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, d5_w);                                             /* 0x003E72 move.w d5,(a1)+ */
    a1 += 2u;
    wr16(m, a1, d0_w);                                             /* 0x003E74 move.w d0,(a1)+ */
    a1 += 2u;
    wr32(m, a1, d4);                                               /* 0x003E76 move.l d4,(a1)+ */
    a1 += 4u;
    wr32(m, a1, rd32(m, r->a[7]));                                 /* 0x003E78 move.l (a7)+,(a1)+ */
    r->a[7] += 4u;
    a1 += 4u;
    wr32(m, a5 - 0x0164u, a1);                                     /* 0x003E7A move.l a1,-$164(a5) */

    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x003E7E rts */
    return 0;
}

int Kk_0075CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w;
    uint16_t d5_w;

    if ((rd8(m, a5 + 0x45B4u) & 0x80u) != 0u) {                    /* 0x0075CC tst.b $45b4(a5) ; 0x0075D0 bmi.b $75ea ; 0x0075EA rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }

    d0_w = (uint16_t)(int16_t)(int8_t)rd8(
        m, (uint32_t)(0x000075EC + (int32_t)(int16_t)r->d[0]));    /* 0x0075D2 move.b $75ec(pc,d0.w),d0 */
    d0_w &= 0x00FFu;                                               /* 0x0075D6 andi.w #$ff,d0 */
    d0_w = (uint16_t)(d0_w + 0x12AEu);                             /* 0x0075DA addi.w #$12ae,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;

    r->d[3] = 0u;                                                  /* 0x0075DE moveq #$0,d3 */
    r->d[4] = 7u;                                                  /* 0x0075E0 moveq #$7,d4 */
    d5_w = (uint16_t)(0x000Au | (uint16_t)r->d[1]);                /* 0x0075E2..0x0075E4 moveq #$a,d5 ; or.w d1,d5 */
    r->d[5] = d5_w;

    push_long(m, r, 0x000075EAu);                                  /* 0x0075E6 jsr $3e34.w */
    if (sub_003E34(m, r) < 0)
        return -1;

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x0075EA rts */
    return 0;
}
