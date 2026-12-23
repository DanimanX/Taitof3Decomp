/* ROM 0x04353C: task helper that uploads the palettes of two fighters (D0, D1 = colour/character words) to both
 * palette halves, yielding one frame between uploads; returns to its caller by the last rts. */
#include "kk_auto.h"

/* ROM 0x040E46: queue a palette upload (0x0027FA). While all 16 DMA slots are used the task waits one frame and tries again: it
 * leaves with r->pc = 0x000A86 and goes on at 0x040E54. Otherwise r->pc = the return address. */
static int queue_040E46(const f3mem_t *m, f3regs_t *r)
{
    int free_slot = 0;
    for (uint32_t i = 0; i < 16u; i++)
        free_slot |= rd32(m, r->a[5] - 0x028Cu + i * 0x12u) == 0u;
    push_long(m, r, 0x00040E4Au);                                       /* 0x040E46 jsr $27fa.w */
    if (Kk_0027FA(m, r) < 0) return -1;
    if (!free_slot) {                                                   /* 0x040E4A beq.b $40e58 */
        push_word(m, r, 1u);                                            /* 0x040E4C move.w #$1, -(a7) */
        push_long(m, r, 0x00040E54u);                                   /* 0x040E50 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                                           /* 0x040E58 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_04353C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00040E54u:                                                   /* the frame of the wait for a DMA slot is over */
        r->a[7] += 2u;                                                  /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) return -1;
        switch (r->pc) {
        case 0x0004356Cu:
        case 0x00043578u:
        case 0x000435AAu:
        case 0x000435B6u:
        case 0x000435E8u:
        case 0x000435F4u:
        case 0x0004361Eu:
        case 0x0004362Au:
        case 0x0004365Cu:
        case 0x00043668u:
        case 0x0004369Au:
        case 0x000436A6u:
            return Kk_04353C(m, r);
        default:                                                        /* yielded, or $40e46 called from another place */
            return 0;
        }
    case 0x0004353Cu: goto L_04353C;
    case 0x0004354Cu: goto L_04354C;
    case 0x00043580u: goto L_043580;
    case 0x000435BEu: goto L_0435BE;
    case 0x000435FCu: goto L_0435FC;
    case 0x00043632u: goto L_043632;
    case 0x00043670u: goto L_043670;
    case 0x000436AEu: goto L_0436AE;
    case 0x0004356Cu: goto L_04356C;
    case 0x00043578u: goto L_043578;
    case 0x000435AAu: goto L_0435AA;
    case 0x000435B6u: goto L_0435B6;
    case 0x000435E8u: goto L_0435E8;
    case 0x000435F4u: goto L_0435F4;
    case 0x0004361Eu: goto L_04361E;
    case 0x0004362Au: goto L_04362A;
    case 0x0004365Cu: goto L_04365C;
    case 0x00043668u: goto L_043668;
    case 0x0004369Au: goto L_04369A;
    case 0x000436A6u: goto L_0436A6;
    default: return -1;
    }

L_04353C:
    push_long(m, r, r->d[3]); push_long(m, r, r->d[2]);                 /* 0x04353C movem.l d2/d3,-(a7) */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                     /* 0x043540 move.w d0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                     /* 0x043542 move.w d1,d3 */
    push_word(m, r, 0x0001u);                                           /* 0x043544 move.w #$1,-(a7) */
    push_long(m, r, 0x0004354Cu); r->pc = 0x00000A86u; return 0;        /* 0x043548 jsr $a86.w */
L_04354C:
    r->a[7] += 2u;                                                      /* 0x04354C addq.l #2,a7 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x04354E move.w d0,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x043550 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x043552 add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));    /* 0x043554 lsr.w #8,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x043556 add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x043558 lsl.w #6,d0 */
    r->a[0] = 0x0003D66Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x04355A lea ($3d66c,d0.w),a0 */
    r->d[0] = 0x1100001Fu;                                              /* 0x043560 move.l #$1100001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x043566 move.l a0,-(a7) */
    push_long(m, r, 0x0004356Cu); if (queue_040E46(m, r) < 0) return -1; /* 0x043568 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_04356C:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04356C movea.l (a7)+,a0 */
    r->d[0] = 0x17C0001Fu;                                              /* 0x04356E move.l #$17c0001f,d0 */
    push_long(m, r, 0x00043578u); if (queue_040E46(m, r) < 0) return -1; /* 0x043574 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_043578:
    push_word(m, r, 0x0001u);                                           /* 0x043578 move.w #$1,-(a7) */
    push_long(m, r, 0x00043580u); r->pc = 0x00000A86u; return 0;        /* 0x04357C jsr $a86.w */
L_043580:
    r->a[7] += 2u;                                                      /* 0x043580 addq.l #2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                     /* 0x043582 move.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                     /* 0x043584 move.w d2,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x043586 ext.w d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00043400u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x043588 move.w ($43400,d0.w*2),d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_0435FE;                  /* 0x04358E bmi $435fe */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x043590 add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));    /* 0x043592 lsr.w #8,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x043594 add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x043596 lsl.w #6,d0 */
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x043598 lea ($3dc6c,d0.w),a0 */
    r->d[0] = 0x1140001Fu;                                              /* 0x04359E move.l #$1140001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x0435A4 move.l a0,-(a7) */
    push_long(m, r, 0x000435AAu); if (queue_040E46(m, r) < 0) return -1; /* 0x0435A6 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0435AA:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x0435AA movea.l (a7)+,a0 */
    r->d[0] = 0x1740001Fu;                                              /* 0x0435AC move.l #$1740001f,d0 */
    push_long(m, r, 0x000435B6u); if (queue_040E46(m, r) < 0) return -1; /* 0x0435B2 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0435B6:
    push_word(m, r, 0x0001u);                                           /* 0x0435B6 move.w #$1,-(a7) */
    push_long(m, r, 0x000435BEu); r->pc = 0x00000A86u; return 0;        /* 0x0435BA jsr $a86.w */
L_0435BE:
    r->a[7] += 2u;                                                      /* 0x0435BE addq.l #2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                     /* 0x0435C0 move.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                     /* 0x0435C2 move.w d2,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x0435C4 ext.w d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0004341Au + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x0435C6 move.w ($4341a,d0.w*2),d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_0435FE;                  /* 0x0435CC bmi $435fe */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0435CE add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));    /* 0x0435D0 lsr.w #8,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x0435D2 add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x0435D4 lsl.w #6,d0 */
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x0435D6 lea ($3dc6c,d0.w),a0 */
    r->d[0] = 0x11C0001Fu;                                              /* 0x0435DC move.l #$11c0001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x0435E2 move.l a0,-(a7) */
    push_long(m, r, 0x000435E8u); if (queue_040E46(m, r) < 0) return -1; /* 0x0435E4 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0435E8:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x0435E8 movea.l (a7)+,a0 */
    r->d[0] = 0x1780001Fu;                                              /* 0x0435EA move.l #$1780001f,d0 */
    push_long(m, r, 0x000435F4u); if (queue_040E46(m, r) < 0) return -1; /* 0x0435F0 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0435F4:
    push_word(m, r, 0x0001u);                                           /* 0x0435F4 move.w #$1,-(a7) */
    push_long(m, r, 0x000435FCu); r->pc = 0x00000A86u; return 0;        /* 0x0435F8 jsr $a86.w */
L_0435FC:
    r->a[7] += 2u;                                                      /* 0x0435FC addq.l #2,a7 */
L_0435FE:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x0435FE move.w d3,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                     /* 0x043600 move.w d3,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x043602 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x043604 add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));    /* 0x043606 lsr.w #8,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[1]); /* 0x043608 add.b d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x04360A lsl.w #6,d0 */
    r->a[0] = 0x0003D66Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x04360C lea ($3d66c,d0.w),a0 */
    r->d[0] = 0x1120001Fu;                                              /* 0x043612 move.l #$1120001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x043618 move.l a0,-(a7) */
    push_long(m, r, 0x0004361Eu); if (queue_040E46(m, r) < 0) return -1; /* 0x04361A jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_04361E:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04361E movea.l (a7)+,a0 */
    r->d[0] = 0x17E0001Fu;                                              /* 0x043620 move.l #$17e0001f,d0 */
    push_long(m, r, 0x0004362Au); if (queue_040E46(m, r) < 0) return -1; /* 0x043626 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_04362A:
    push_word(m, r, 0x0001u);                                           /* 0x04362A move.w #$1,-(a7) */
    push_long(m, r, 0x00043632u); r->pc = 0x00000A86u; return 0;        /* 0x04362E jsr $a86.w */
L_043632:
    r->a[7] += 2u;                                                      /* 0x043632 addq.l #2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x043634 move.w d3,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                     /* 0x043636 move.w d3,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]);    /* 0x043638 ext.w d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x00043400u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u)); /* 0x04363A move.w ($43400,d1.w*2),d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_0436B0;                  /* 0x043640 bmi $436b0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x043642 add.w d1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));    /* 0x043644 lsr.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x043646 add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x043648 lsl.w #6,d0 */
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x04364A lea ($3dc6c,d0.w),a0 */
    r->d[0] = 0x1160001Fu;                                              /* 0x043650 move.l #$1160001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x043656 move.l a0,-(a7) */
    push_long(m, r, 0x0004365Cu); if (queue_040E46(m, r) < 0) return -1; /* 0x043658 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_04365C:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04365C movea.l (a7)+,a0 */
    r->d[0] = 0x1760001Fu;                                              /* 0x04365E move.l #$1760001f,d0 */
    push_long(m, r, 0x00043668u); if (queue_040E46(m, r) < 0) return -1; /* 0x043664 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_043668:
    push_word(m, r, 0x0001u);                                           /* 0x043668 move.w #$1,-(a7) */
    push_long(m, r, 0x00043670u); r->pc = 0x00000A86u; return 0;        /* 0x04366C jsr $a86.w */
L_043670:
    r->a[7] += 2u;                                                      /* 0x043670 addq.l #2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x043672 move.w d3,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                     /* 0x043674 move.w d3,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]);    /* 0x043676 ext.w d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0004341Au + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u)); /* 0x043678 move.w ($4341a,d1.w*2),d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_0436B0;                  /* 0x04367E bmi $436b0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x043680 add.w d1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));    /* 0x043682 lsr.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x043684 add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x043686 lsl.w #6,d0 */
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x043688 lea ($3dc6c,d0.w),a0 */
    r->d[0] = 0x11E0001Fu;                                              /* 0x04368E move.l #$11e0001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x043694 move.l a0,-(a7) */
    push_long(m, r, 0x0004369Au); if (queue_040E46(m, r) < 0) return -1; /* 0x043696 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_04369A:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04369A movea.l (a7)+,a0 */
    r->d[0] = 0x17A0001Fu;                                              /* 0x04369C move.l #$17a0001f,d0 */
    push_long(m, r, 0x000436A6u); if (queue_040E46(m, r) < 0) return -1; /* 0x0436A2 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0436A6:
    push_word(m, r, 0x0001u);                                           /* 0x0436A6 move.w #$1,-(a7) */
    push_long(m, r, 0x000436AEu); r->pc = 0x00000A86u; return 0;        /* 0x0436AA jsr $a86.w */
L_0436AE:
    r->a[7] += 2u;                                                      /* 0x0436AE addq.l #2,a7 */
L_0436B0:
    r->d[2] = rd32(m, r->a[7]); r->d[3] = rd32(m, r->a[7] + 0x4u); r->a[7] += 8u; /* 0x0436B0 movem.l (a7)+,d2/d3 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;                                       /* 0x0436B4 rts */
}
