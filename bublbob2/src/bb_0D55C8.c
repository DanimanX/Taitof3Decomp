/* ROM 0x0D55C8: initialize the enemy's palette, mode, direction and speed.
 * Fix: 0x01BC70's movem.l d0-d2/a0 frame (with its slot-allocation path and Line-A frame) and 0x0C95AA's movem.l d0-d2 frame.
 * Fixed (stack compare): 0x01BC70 movem.l d0-d2/a0 frame (with allocation path) + 0x0C95AA movem.l d0-d2 frame were missing
 */
#include "bb_auto.h"

/* ROM 0x0EA2BC Line-A 0xA01F dispatcher helper: queue one block copy. The 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already on
 * the stack; the handler returns its result in the dispatcher's D0 slot. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);            /* Line-A frame SR: supervisor, IPL 7 */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* andi.w #$7f,d0 ($a01f) */
    push_long(m, r, 0x000EA2DAu);              /* jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);             /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x01BC70: return the cached palette, or allocate the next slot. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a0;
    uint16_t d1, d2, d0w;

    push_movem(m, r, 0x0107u);                 /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    d1 = rd16(m, r->a[7] + 0x14u);             /* 0x01BC74 move.w $14(a7),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = rd8(m, a5 + 0x32Bu + (uint32_t)d1);   /* 0x01BC78 move.b $32b(a5,d1.w),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    if (d2 != 0u) {                            /* 0x01BC7E, 0x01BCCA-0x01BCCE */
        wr16(m, r->a[7] + 0x14u, d2);
    } else {
        r->d[0] = 0u;                          /* 0x01BC80 moveq #$0,d0 */
        d0w = rd8(m, a5 + 0x32Au);             /* 0x01BC82 move.b $32a(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0w;
        if (d0w < 8u) {                        /* 0x01BC86 cmpi.b #$8 ; bpl */
            d0w = (uint16_t)((uint16_t)(d0w + d0w) + 0x50u); /* 0x01BC8C-0x01BC90 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr16(m, r->a[7] + 0x14u, d0w);     /* 0x01BC92 */
            wr8(m, a5 + 0x32Bu + (uint32_t)d1, (uint8_t)d0w); /* 0x01BC96 */
            wr8(m, a5 + 0x32Au, (uint8_t)(rd8(m, a5 + 0x32Au) + 1u)); /* 0x01BC9C */
            a0 = rd32(m, r->a[7] + 0x16u);     /* 0x01BCA0 movea.l $16(a7),a0 */
            r->a[0] = a0;                      /* the Line-A frame saves this A0 */
            d0w = (uint16_t)(d0w << 6);        /* 0x01BCA4 lsl.w #$6,d0 */
            push_long(m, r, a0);               /* 0x01BCA6 pea.l (a0) */
            push_long(m, r, 0x00444000u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x01BCA8 */
            push_word(m, r, 0x0020u);          /* 0x01BCB0 */
            push_word(m, r, 4u);               /* 0x01BCB4 */
            push_word(m, r, 4u);               /* 0x01BCB8 */
            push_word(m, r, 4u);               /* 0x01BCBC */
            /* 0x01BCC0 dc.w $a01f ; 0x01BCC2 nop: 0x0EA2BC reads the opcode at the saved PC
             * and advances it 4 bytes past the nop. */
            queue_copy(m, r, 0x0001BCC4u);
            r->a[7] += 16u;                    /* 0x01BCC4 adda.w #$10,a7 */
        } else {
            wr16(m, r->a[7] + 0x14u, 0u);      /* 0x01BCD0 */
        }
    }
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                        /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: select the enemy's timing and speed from cyclic ROM tables. */
static void load_parameters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t counters = r->a[5] + 0x6EC8u;
    push_movem(m, r, 0x0007u);                /* 0x0C95AA movem.l d0-d2,-(a7) */
    uint8_t timing = rd8(m, counters);
    uint8_t speed = rd8(m, counters + 1u);
    uint16_t value, speed_index;

    if ((int8_t)timing > 0x14) timing = 0u;   /* 0x0C95AA-0x0C95BA */
    if ((int8_t)speed > 0x14) speed = 0u;     /* 0x0C95BE-0x0C95C6 */
    value = rd16(m, 0x0C94F4u + timing * 2u); /* 0x0C95CA-0x0C95CE */
    if (value & 0x80u) {                      /* 0x0C95D4-0x0C95DC */
        timing = 0u;
        value = rd16(m, 0x0C94F4u);
    }
    wr16(m, r->a[6] + 0x7Au, value);          /* 0x0C95E0 */
    speed_index = (uint16_t)((value & 0xFF00u) | speed); /* 0x0C95E4 */
    value = rd16(m, 0x0C951Eu + (uint32_t)((int16_t)speed_index * 2)); /* 0x0C95E8 */
    if (value & 0x80u) {                      /* 0x0C95EE-0x0C95F6 */
        speed = 0u;
        value = rd16(m, 0x0C951Eu);
    }
    wr16(m, r->a[6] + 0x78u, value);          /* 0x0C95FA */
    wr8(m, counters, (uint8_t)(timing + 1u)); /* 0x0C95FE */
    wr8(m, counters + 1u, (uint8_t)(speed + 1u)); /* 0x0C9602 */
    r->d[0] = rd32(m, r->a[7] + 0u);          /* 0x0C9606 movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                            /* 0x0C9606-0x0C960A rts */
}

int Bb_0D55C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], enemy = r->a[6];
    uint32_t counter = r->a[5] + 0x6E7Au;
    uint16_t palette, sequence;

    push_long(m, r, saved_d0);                /* 0x0D55C8 */
    push_long(m, r, 0x000D5660u);             /* 0x0D55CC */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0xAu);                   /* 0x0D55D0 */
    push_long(m, r, 0x000D55DAu);             /* 0x0D55D4 */
    if (cached_palette(m, r) < 0)
        return -1;
    palette = rd16(m, r->a[7]);               /* 0x0D55DA */
    r->a[7] += 6u;                            /* 0x0D55DC */
    if (palette == 0u) {                      /* 0x0D55E0-0x0D55E2 */
        wr32(m, enemy, 0u);                   /* 0x0D55E6-0x0D55E8 */
    } else {
        wr8(m, enemy + 0x0Eu, (uint8_t)palette); /* 0x0D55EA */
        wr8(m, enemy + 0x5Eu, (uint8_t)palette); /* 0x0D55EE */
        wr16(m, enemy + 4u, 0x14u);          /* 0x0D55F2 */
        wr16(m, enemy + 0x10u, 0u);           /* 0x0D55F8 */
        wr16(m, enemy + 0x12u, 0x100u);       /* 0x0D55FE */
        wr16(m, enemy + 0x18u, 0x8388u);      /* 0x0D5604 */
        sequence = rd16(m, counter);         /* 0x0D560A */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (sequence & 0x3Fu); /* 0x0D560E */
        wr16(m, enemy + 0x12u, (uint16_t)(0x100u + (sequence & 0x3Fu))); /* 0x0D5612 */
        wr16(m, counter, (uint16_t)(sequence + 2u)); /* 0x0D5616 */
        push_long(m, r, enemy);               /* 0x0D561A */
        r->a[7] -= 2u;
        wr16(m, r->a[7], 4u);                /* 0x0D561C */
        push_long(m, r, 0x000D5626u);         /* 0x0D5620 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                        /* 0x0D5626 */
        push_long(m, r, 0x000D5630u);         /* 0x0D562A */
        load_parameters(m, r);
        wr8(m, enemy + 2u, (uint8_t)(rd8(m, enemy + 2u) | 4u)); /* 0x0D5630 */
        wr16(m, enemy + 0x76u, 0u);           /* 0x0D5636 */
        wr8(m, enemy + 0x60u, (rd8(m, enemy) & 2u) ? 1u : 2u); /* 0x0D563A-0x0D5646 */
        wr16(m, enemy + 0x64u, 0u);           /* 0x0D564C */
        wr8(m, enemy + 0x61u, 0u);            /* 0x0D5650 */
        wr16(m, enemy + 0x62u, rd16(m, enemy + 0x78u)); /* 0x0D5654 */
    }
    r->d[0] = saved_d0;                       /* 0x0D565A */
    r->a[7] = sp + 4u;                        /* 0x0D565E */
    return 0;
}
