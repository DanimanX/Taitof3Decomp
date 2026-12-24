/* ROM 0x0296C2: write region-dependent TAITO copyright and ALL RIGHTS RESERVED strings to tilemap RAM (0x61Cxxx) via 0x0022B2. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated string at (SP) backward into -(A0) with high byte D6[15:8], then advance return PC. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7),a1 */
    uint32_t a0 = r->a[0];
    uint32_t d6 = r->d[6];
    uint32_t next_pc;

    for (;;) {
        uint8_t ch = rd8(m, a1);                                   /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                            /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    next_pc = (a1 + 1u) & ~1u;                                     /* 0x0022BC..0x0022C2 exg d6,a1 ; addq.l #1,d6 ; bclr #0,d6 */
    wr32(m, r->a[7], next_pc);                                     /* 0x0022C4 move.l d6,(a7) */
    r->a[0] = a0;
    r->a[1] = next_pc;                                             /* 0x0022C6 exg d6,a1 */
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
}

int Kk_0296C2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint16_t disp;

    if (r->pc == 0x000296E8u) goto L_0296E8;                       /* other regions: entered here by the captures */
    if (r->pc == 0x00029714u) goto L_029714;

    r->d[6] = set_word(r->d[6], 0xA300u);                          /* 0x0296C2 move.w #$a300,d6 */
    d0w = rd16(m, 0x001FFFFEu);                                    /* 0x0296C6 move.w $1ffffe.l,d0 */
    if (d0w == 0u) {                                               /* 0x0296CC beq.b $296e8 */
        /* not counted: impossible, 0x1FFFFE is the region word of this ROM and holds 3 */
        { r->d[0] = set_word(r->d[0], d0w); goto L_0296E8; }
    }

    d0w = (uint16_t)(d0w - 1u) & 3u;                               /* 0x0296CE..0x0296D0 subq.w #1,d0 ; andi.w #3,d0 */
    disp = rd16(m, 0x000296E0u + (uint32_t)d0w * 2u);              /* 0x0296D4..0x0296DA move.w $296e0(pc,d0.w*2),d0 ; nop ; nop */
    r->d[0] = set_word(r->d[0], disp);
    /* DATA 0x0296E0-0x0296E7: four offsets 8, 0x34, 0x68, 0x68 read at 0x0296D4 (targets 0x0296E8, 0x029714, 0x029748, 0x029748) */
    switch (0x000296E0u + (uint32_t)(int32_t)(int16_t)disp) {      /* 0x0296DC jmp $296e0(pc,d0.w) */
    case 0x000296E8u:
L_0296E8:                                                          /* region word 0 or 1 (World, Japan) */
        r->a[0] = 0x0061C340u;                                     /* 0x0296E8 lea.l $61c340.l,a0 */
        push_long(m, r, 0x000296F2u);                              /* 0x0296EE jsr $22b2.w */
        sKk_0022B2(m, r);
        r->a[0] = 0x0061C23Cu;                                     /* 0x02970C lea.l $61c23c.l,a0 */
        goto L_029778;                                             /* 0x029712 bra.b $29778 */
    case 0x00029714u:
L_029714:                                                          /* region word 2 (USA) */
        r->a[0] = 0x0061C348u;                                     /* 0x029714 lea.l $61c348.l,a0 */
        push_long(m, r, 0x0002971Eu);                              /* 0x02971A jsr $22b2.w */
        sKk_0022B2(m, r);
        r->a[0] = 0x0061C23Au;                                     /* 0x029740 lea.l $61c23a.l,a0 */
        goto L_029778;                                             /* 0x029746 bra.b $29778 */
    case 0x00029748u:
    default:
        r->a[0] = 0x0061C346u;                                     /* 0x029748 lea.l $61c346.l,a0 */
        push_long(m, r, 0x00029752u);                              /* 0x02974E jsr $22b2.w */
        sKk_0022B2(m, r);
        r->a[0] = 0x0061C238u;                                     /* 0x029772 lea.l $61c238.l,a0 */
        break;
    }

L_029778:
    push_long(m, r, 0x0002977Cu);                                  /* 0x029778 jsr $22b2.w */
    sKk_0022B2(m, r);
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x029790 rts */
    return 0;
}
