/* ROM 0x0D4F38: initialize the enemy after acquiring its graphics slot.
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

/* ROM 0x01BC70: return the cached graphics slot, or allocate the next one. */
static int acquire_graphics(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a0;
    uint16_t d1, d2, d0w;

    push_movem(m, r, 0x0107u);                           /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    d1 = rd16(m, r->a[7] + 0x14u);                       /* 0x01BC74 move.w $14(a7),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d2 = rd8(m, a5 + 0x32Bu + (uint32_t)d1);             /* 0x01BC78 move.b $32b(a5,d1.w),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    if (d2 != 0u) {                                      /* 0x01BC7E / 0x01BCCA */
        wr16(m, r->a[7] + 0x14u, d2);
    } else {
        r->d[0] = 0u;                                    /* 0x01BC80 moveq #$0,d0 */
        d0w = rd8(m, a5 + 0x32Au);                       /* 0x01BC82 move.b $32a(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0w;
        if (d0w < 8u) {                                  /* 0x01BC86 cmpi.b #$8 ; bpl */
            d0w = (uint16_t)((uint16_t)(d0w + d0w) + 0x50u); /* 0x01BC8C-0x01BC90 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr16(m, r->a[7] + 0x14u, d0w);               /* 0x01BC92 */
            wr8(m, a5 + 0x32Bu + (uint32_t)d1, (uint8_t)d0w); /* 0x01BC96 */
            wr8(m, a5 + 0x32Au, (uint8_t)(rd8(m, a5 + 0x32Au) + 1u)); /* 0x01BC9C */
            a0 = rd32(m, r->a[7] + 0x16u);               /* 0x01BCA0 movea.l $16(a7),a0 */
            r->a[0] = a0;                                /* the Line-A frame saves this A0 */
            d0w = (uint16_t)(d0w << 6);                  /* 0x01BCA4 lsl.w #$6,d0 */
            push_long(m, r, a0);                         /* 0x01BCA6 pea.l (a0) */
            push_long(m, r, 0x00444000u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x01BCA8 */
            push_word(m, r, 0x0020u);                    /* 0x01BCB0 */
            push_word(m, r, 4u);                         /* 0x01BCB4 */
            push_word(m, r, 4u);                         /* 0x01BCB8 */
            push_word(m, r, 4u);                         /* 0x01BCBC */
            /* 0x01BCC0 dc.w $a01f ; 0x01BCC2 nop: 0x0EA2BC reads the opcode at the saved PC
             * and advances it 4 bytes past the nop. */
            queue_copy(m, r, 0x0001BCC4u);
            r->a[7] += 16u;                              /* 0x01BCC4 adda.w #$10,a7 */
        } else {
            wr16(m, r->a[7] + 0x14u, 0u);                /* 0x01BCD0 */
        }
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                     /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                   /* rts */
    return 0;
}

/* ROM 0x0C95AA: load two timers from cycling tables. */
static void load_timers(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t table[] = {0x0C94F4u, 0x0C951Eu};
    uint32_t a5 = r->a[5], enemy = r->a[6];

    push_movem(m, r, 0x0007u);                           /* 0x0C95AA movem.l d0-d2,-(a7) */
    for (unsigned i = 0; i < 2u; ++i) {
        uint32_t counter = a5 + 0x6EC8u + i;
        uint8_t index = rd8(m, counter);
        if ((int8_t)index > 0x14)                        /* 0x0C95B2–0x0C95C6 */
            index = 0;
        uint16_t timer = rd16(m, table[i] + 2u * index); /* 0x0C95CA–0x0C95D6 / 0x0C95E4–0x0C95F0 */
        if (timer & 0x0080u) {                           /* 0x0C95D8–0x0C95DC / 0x0C95F2–0x0C95F6 */
            index = 0;
            timer = rd16(m, table[i]);
        }
        wr16(m, enemy + 0x7Au - 2u * i, timer);          /* 0x0C95E0 / 0x0C95FA */
        wr8(m, counter, (uint8_t)(index + 1u));           /* 0x0C95FE–0x0C9602 */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                     /* 0x0C9606 movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                       /* 0x0C9606–0x0C960A rts */
}

int Bb_0D4F38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];

    r->a[7] -= 8u;                                       /* 0x0D4F38 */
    wr32(m, sp - 8u, saved_d0);
    wr32(m, sp - 4u, saved_d1);
    r->a[7] -= 6u;                                       /* 0x0D4F3C–0x0D4F40 */
    wr32(m, r->a[7] + 2u, 0x0D5036u);
    wr16(m, r->a[7], 0x0Bu);
    push_long(m, r, 0x0D4F4Au);                         /* 0x0D4F44 */
    if (acquire_graphics(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]);                    /* 0x0D4F4A */
    r->a[7] += 6u;                                       /* 0x0D4F4C */
    if (slot == 0u) {                                    /* 0x0D4F50–0x0D4F58 */
        wr32(m, enemy, 0u);
    } else {
        wr8(m, enemy + 0x0Eu, (uint8_t)slot);            /* 0x0D4F5C */
        wr8(m, enemy + 0x5Eu, (uint8_t)slot);            /* 0x0D4F60 */
        wr16(m, enemy + 4u, 0x14u);                      /* 0x0D4F64 */
        wr16(m, enemy + 0x10u, 0u);                      /* 0x0D4F6A */
        uint16_t sequence = rd16(m, a5 + 0x6E7Au);      /* 0x0D4F7C–0x0D4F80 */
        wr16(m, enemy + 0x12u, 0x100u + (sequence & 0x3Fu)); /* 0x0D4F70 / 0x0D4F84 */
        wr16(m, enemy + 0x18u, 0x8081u);                 /* 0x0D4F76 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(sequence + 2u)); /* 0x0D4F88 */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (sequence & 0x3Fu);
        push_long(m, r, 0x0D4F92u);                     /* 0x0D4F8C */
        load_timers(m, r);

        wr16(m, enemy + 0x76u, 0u);                      /* 0x0D4F92 */
        wr16(m, enemy + 0x62u, 0u);                      /* 0x0D4F9A / 0x0D4FD6 */
        wr8(m, enemy + 0x64u, 0u);                       /* 0x0D4F9E / 0x0D4FDA */
        wr8(m, enemy + 0x65u, 0x40u);                    /* 0x0D4FA2 / 0x0D4FDE */
        wr8(m, enemy + 0x67u, 0u);                       /* 0x0D4FAA / 0x0D4FD0 */
        wr8(m, enemy + 0x68u, 0x10u);                    /* 0x0D4FAE / 0x0D4FE4 */
        wr16(m, enemy + 0x69u, 0u);                      /* 0x0D4FB2 / 0x0D4FB6 / 0x0D4FEA / 0x0D4FEE */
        wr8(m, enemy + 0x6Bu, 0u);                       /* 0x0D4FBA */
        wr8(m, enemy + 0x6Cu, 0u);                       /* 0x0D4FBE / 0x0D4FF2 */
        wr8(m, enemy + 0x6Du, 0u);                       /* 0x0D4FC2 */
        wr8(m, enemy + 0x6Fu, 0u);                       /* 0x0D4FC6 */
        wr16(m, enemy + 0x70u, 0x1Eu);                   /* 0x0D4FCA */
        uint16_t timer = rd16(m, enemy + 0x7Au);         /* 0x0D4FF6 / 0x0D5000 */
        wr16(m, enemy + 0x60u, (uint16_t)(timer << 2));  /* 0x0D4F96 / 0x0D4FFA–0x0D4FFC */
        wr16(m, enemy + 0x72u, timer >> 1);               /* 0x0D5004–0x0D5006 */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (timer >> 1);
        uint8_t direction = (rd8(m, enemy) >> 1) & 1u;    /* 0x0D4FA6 / 0x0D500A–0x0D5014 */
        wr8(m, enemy + 0x66u, direction);
        wr8(m, enemy + 0x6Eu, direction);                 /* 0x0D501A */
        r->a[7] -= 6u;                                   /* 0x0D5020–0x0D5022 */
        wr32(m, r->a[7] + 2u, enemy);
        wr16(m, r->a[7], 1u);
        push_long(m, r, 0x0D502Cu);                      /* 0x0D5026 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x0D502C */
    }
    r->d[0] = saved_d0;                                  /* 0x0D5030 */
    r->d[1] = saved_d1;
    r->a[7] = sp + 4u;                                   /* 0x0D5034 */
    return 0;
}
