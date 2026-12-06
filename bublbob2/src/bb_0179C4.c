/* ROM 0x0179C4: enemy animation/action set-up for the object passed at SP+4:
 * D2 = word(+0x6E) + word(+0x66) indexes the 8-byte record table 0x01773C
 * (long -> A4, long -> +0x22), +0x0E = low byte of word(+0x7A), +0x32 = A4+4,
 * then mode 1 through 0x01BE54 and mode 0 through 0x01B308 and finally the
 * 0x20-unit palette copy of 0x019852. D0/D2/A4/A6 are saved and restored, so
 * only D4 (the entry `negx.w d4`) and Work RAM change.
 * Round 2: entry movem.l d0/d2/a4/a6 frame written; the 0xA01F frame stores
 * SR 0x2700 and the advanced PC (opcode+4). */
#include "bb_auto.h"

/* ROM 0x0EA2BC Line-A 0xA01F dispatcher helper: queue one block copy. The 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already on
 * the stack; the handler returns through the trap frame. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    /* the trap stores the supervisor SR with the mask 7 the ROM runs under and
     * the CCR left by the `move.w #$4,-(a7)` before it (N=Z=0), so $2700. */
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    wr32(m, r->a[7] + 2u, ret_pc + 2u);        /* 0x0EA2C4-0x0EA2CC: a0 = $6(a6) ; addq.l #2,a0 ; move.l a0,$6(a6) */
    push_long(m, r, r->a[6]);                  /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* andi.w #$7f,d0 ($a01f) */
    push_long(m, r, 0x0000EA2DAu);             /* jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);             /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x019852: queue a palette copy: src = 0x01988C + (word SP+4 << 7),
 * dst = 0x00445000 + (word SP+6 << 8), 0x20 units, steps 4/4/4, through
 * Line-A 0xA01F. D0/D1 are saved and restored. */
static int s_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], d0, d1;

    wr32(m, sp - 8u, r->d[0]);                 /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, r->d[1]);
    r->a[7] = sp - 8u;
    d0 = (uint32_t)((rd16(m, sp + 6u) << 8) & 0xFFFFu); /* 0x019856 move.w $e(a7),d0 ; lsl.w #$8 */
    d1 = (uint32_t)((rd16(m, sp + 4u) << 7) & 0xFFFFu); /* 0x01985C move.w $c(a7),d1 ; lsl.w #$7 */
    push_long(m, r, 0x0001988Cu + (uint32_t)(int32_t)(int16_t)d1); /* 0x019862 pea.l $1988c(pc,d1.w) */
    push_long(m, r, 0x00445000u + (uint32_t)(int32_t)(int16_t)d0); /* 0x019866 pea.l $445000(d0.w) */
    push_word(m, r, 0x0020u);                  /* 0x01986E */
    push_word(m, r, 4u);                       /* 0x019872 */
    push_word(m, r, 4u);                       /* 0x019876 */
    push_word(m, r, 4u);                       /* 0x01987A */
    queue_copy(m, r, 0x00019880u);             /* 0x01987E dc.w $a01f ; 0x019880 nop */
    r->a[7] += 0x10u;                          /* 0x019882 adda.w #$10,a7 */
    r->d[0] = rd32(m, sp - 8u);                /* 0x019886 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                         /* 0x01988A rts */
    return 0;
}

int Bb_0179C4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    uint32_t a6, a4, svd0 = r->d[0], svd2 = r->d[2], sva4 = r->a[4], sva6 = r->a[6];
    int32_t idx;

    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)(0u - (r->d[4] & 0xFFFFu)); /* 0x0179C4 negx.w d4 */
    r->a[7] = sp0 - 16u;                       /* 0x0179C6 movem.l d0/d2/a4/a6,-(a7) */
    wr32(m, r->a[7] + 0u, svd0);
    wr32(m, r->a[7] + 4u, svd2);
    wr32(m, r->a[7] + 8u, sva4);
    wr32(m, r->a[7] + 12u, sva6);
    a6 = rd32(m, sp0 + 4u);                    /* 0x0179CA movea.l $14(a7),a6 */
    r->a[6] = a6;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a6 + 0x6Eu); /* 0x0179CE move.w $6e(a6),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) |
              (uint16_t)((r->d[2] & 0xFFFFu) + rd16(m, a6 + 0x66u)); /* 0x0179D2 add.w $66(a6),d2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x7Au);    /* 0x0179D6 move.w $7a(a6),d0 */
    wr8(m, a6 + 0x0Eu, (uint8_t)(r->d[0] & 0xFFu));             /* 0x0179DA move.b d0,$e(a6) */
    idx = (int32_t)(int16_t)(r->d[2] & 0xFFFFu);
    a4 = rd32(m, 0x0001773Cu + (uint32_t)idx * 8u);             /* 0x0179DE movea.l $fd5c(pc,d2.w*8),a4 */
    wr32(m, a6 + 0x22u, rd32(m, 0x00017740u + (uint32_t)idx * 8u)); /* 0x0179E4 */
    a4 += 4u;                                  /* 0x0179EC adda.w #$4,a4 */
    r->a[4] = a4;
    wr32(m, a6 + 0x32u, a4);                   /* 0x0179F0 move.l a4,$32(a6) */
    push_long(m, r, a6);                       /* 0x0179F4 pea.l (a6) */
    push_word(m, r, 1u);                       /* 0x0179F6 move.w #$1,-(a7) */
    push_long(m, r, 0x00017A00u);              /* 0x0179FA jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x017A00 adda.w #$6,a7 */
    push_long(m, r, a6);                       /* 0x017A04 pea.l (a6) */
    push_word(m, r, 0u);                       /* 0x017A06 move.w #$0,-(a7) */
    push_long(m, r, 0x00017A10u);              /* 0x017A0A jsr 0x01B308 */
    if (Bb_01B308(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x017A10 adda.w #$6,a7 */
    push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x017A14 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x017A16 move.w d2,-(a7) */
    push_long(m, r, 0x00017A1Cu);              /* 0x017A18 bsr.w 0x019852 */
    if (s_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x017A1C adda.w #$4,a7 */
    r->d[0] = svd0; r->d[2] = svd2;            /* 0x017A20 movem.l (a7)+,d0/d2/a4/a6 */
    r->a[4] = sva4; r->a[6] = sva6;
    r->a[7] = sp0 + 4u;                        /* 0x017A24 rts */
    return 0;
}
