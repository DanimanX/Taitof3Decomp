/* ROM 0x043434: task body that uploads the palettes of two fighters (D0, D1 = character/colour words), one frame after being started. */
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

int Kk_043434(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00040E54u:                                                   /* the frame of the wait for a DMA slot is over */
        r->a[7] += 2u;                                                  /* 0x040E54 addq.l #$2, a7 ; 0x040E56 bra.b $40e46 */
        if (queue_040E46(m, r) < 0) return -1;
        switch (r->pc) {
        case 0x00043464u:
        case 0x0004348Cu:
        case 0x000434B4u:
        case 0x000434E0u:
        case 0x0004350Au:
        case 0x00043534u:
            return Kk_043434(m, r);
        default:                                                        /* yielded, or $40e46 called from another place */
            return 0;
        }
    case 0x00043434u: goto L_043434;
    case 0x00043444u: goto L_043444;
    case 0x000434BEu: goto L_0434BE;
    case 0x00043464u: goto L_043464;
    case 0x0004348Cu: goto L_04348C;
    case 0x000434B4u: goto L_0434B4;
    case 0x000434E0u: goto L_0434E0;
    case 0x0004350Au: goto L_04350A;
    case 0x00043534u: goto L_043534;
    default: return -1;
    }

L_043434:
    push_long(m, r, r->d[3]); push_long(m, r, r->d[2]);                 /* 0x043434 movem.l d2/d3,-(a7) */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                     /* 0x043438 move.w d0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);                     /* 0x04343A move.w d1,d3 */
    push_word(m, r, 0x0001u);                                           /* 0x04343C move.w #$1,-(a7) */
    push_long(m, r, 0x00043444u); r->pc = 0x00000A86u; return 0;        /* 0x043440 jsr $a86.w */
L_043444:
    r->a[7] += 2u;                                                      /* 0x043444 addq.l #2,a7 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x043446 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x043448 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x04344A add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));    /* 0x04344C lsr.w #8,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04344E add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x043450 lsl.w #6,d0 */
    r->a[0] = 0x0003D66Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x043452 lea ($3d66c,d0.w),a0 */
    r->d[0] = 0x1100001Fu;                                              /* 0x043458 move.l #$1100001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x04345E move.l a0,-(a7) */
    push_long(m, r, 0x00043464u); if (queue_040E46(m, r) < 0) return -1; /* 0x043460 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_043464:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x043464 movea.l (a7)+,a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                     /* 0x043466 move.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                     /* 0x043468 move.w d2,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x04346A ext.w d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00043400u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x04346C move.w $43400(pc,d0.w*2),d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_0434B6;                  /* 0x043470 bmi $434b6 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x043472 add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));    /* 0x043474 lsr.w #8,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x043476 add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x043478 lsl.w #6,d0 */
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x04347A lea ($3dc6c,d0.w),a0 */
    r->d[0] = 0x1140001Fu;                                              /* 0x043480 move.l #$1140001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x043486 move.l a0,-(a7) */
    push_long(m, r, 0x0004348Cu); if (queue_040E46(m, r) < 0) return -1; /* 0x043488 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_04348C:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04348C movea.l (a7)+,a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                     /* 0x04348E move.w d2,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]);                     /* 0x043490 move.w d2,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x043492 ext.w d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0004341Au + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x043494 move.w $4341a(pc,d0.w*2),d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_0434B6;                  /* 0x043498 bmi $434b6 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x04349A add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));    /* 0x04349C lsr.w #8,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04349E add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x0434A0 lsl.w #6,d0 */
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x0434A2 lea ($3dc6c,d0.w),a0 */
    r->d[0] = 0x11C0001Fu;                                              /* 0x0434A8 move.l #$11c0001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x0434AE move.l a0,-(a7) */
    push_long(m, r, 0x000434B4u); if (queue_040E46(m, r) < 0) return -1; /* 0x0434B0 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0434B4:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x0434B4 movea.l (a7)+,a0 */
L_0434B6:
    push_word(m, r, 0x0001u);                                           /* 0x0434B6 move.w #$1,-(a7) */
    push_long(m, r, 0x000434BEu); r->pc = 0x00000A86u; return 0;        /* 0x0434BA jsr $a86.w */
L_0434BE:
    r->a[7] += 2u;                                                      /* 0x0434BE addq.l #2,a7 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x0434C0 move.w d3,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                     /* 0x0434C2 move.w d3,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]);    /* 0x0434C4 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0434C6 add.w d0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8));    /* 0x0434C8 lsr.w #8,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[1]); /* 0x0434CA add.b d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x0434CC lsl.w #6,d0 */
    r->a[0] = 0x0003D66Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x0434CE lea ($3d66c,d0.w),a0 */
    r->d[0] = 0x1120001Fu;                                              /* 0x0434D4 move.l #$1120001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x0434DA move.l a0,-(a7) */
    push_long(m, r, 0x000434E0u); if (queue_040E46(m, r) < 0) return -1; /* 0x0434DC jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_0434E0:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x0434E0 movea.l (a7)+,a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x0434E2 move.w d3,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                     /* 0x0434E4 move.w d3,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]);    /* 0x0434E6 ext.w d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x00043400u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u)); /* 0x0434E8 move.w ($43400,d1.w*2),d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_043536;                  /* 0x0434EE bmi $43536 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x0434F0 add.w d1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));    /* 0x0434F2 lsr.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x0434F4 add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x0434F6 lsl.w #6,d0 */
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x0434F8 lea ($3dc6c,d0.w),a0 */
    r->d[0] = 0x1160001Fu;                                              /* 0x0434FE move.l #$1160001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x043504 move.l a0,-(a7) */
    push_long(m, r, 0x0004350Au); if (queue_040E46(m, r) < 0) return -1; /* 0x043506 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_04350A:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x04350A movea.l (a7)+,a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);                     /* 0x04350C move.w d3,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);                     /* 0x04350E move.w d3,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]);    /* 0x043510 ext.w d1 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0004341Au + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u)); /* 0x043512 move.w ($4341a,d1.w*2),d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_043536;                  /* 0x043518 bmi $43536 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x04351A add.w d1,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8));    /* 0x04351C lsr.w #8,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x04351E add.w d1,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 6));    /* 0x043520 lsl.w #6,d0 */
    r->a[0] = 0x0003DC6Cu + (uint32_t)(int32_t)(int16_t)r->d[0];        /* 0x043522 lea ($3dc6c,d0.w),a0 */
    r->d[0] = 0x11E0001Fu;                                              /* 0x043528 move.l #$11e0001f,d0 */
    push_long(m, r, r->a[0]);                                           /* 0x04352E move.l a0,-(a7) */
    push_long(m, r, 0x00043534u); if (queue_040E46(m, r) < 0) return -1; /* 0x043530 jsr $40e46(pc) */
    if (r->pc == 0x000A86u) return 0;
L_043534:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x043534 movea.l (a7)+,a0 */
L_043536:
    r->d[2] = rd32(m, r->a[7]); r->d[3] = rd32(m, r->a[7] + 0x4u); r->a[7] += 8u; /* 0x043536 movem.l (a7)+,d2/d3 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;                                       /* 0x04353A rts */
}
