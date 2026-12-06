/* ROM 0x00C6D6: (round-start task body prefix) for the four player slots in
 * A5-0x3280: a slot in state 1 or 2 is forced to state 2, its caption word
 * (A5+0x190+2*slot) is copied into the per-slot table A5+0xC9B6+0x80*slot
 * (the d16 is signed: 0x4049B6+0x80*slot) and added the A5+0xC9AE bias there, the score/bonus fields A5+0x230+4*slot
 * (long) and A5+0x242+2*slot (word) are cleared, bit `slot` of A5+0x2A2 is
 * set, the byte 0x408272+slot gets (bits 12-13 of the long at 0x4001B4)+1,
 * then the palette row is queued through 0x019852 and the console line
 * through 0x0F4C50 (after saving every register). Afterwards the message
 * block A5-0x6BB8 (0x20 rows x 0x23 bytes) is cleared (0x01754C), graphics
 * 0x63xxxx is zeroed (0x01C78C then 0x00385A) and the task yields at the
 * Fixed round 2: the 0x00C73C movem.l d0-d7/a0-a6 (15 longs at SP-0x3C) was
 * saved in C only, so its frame and the pop were missing (every later frame
 * sat 0x3C too high).
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * $A010 at 0x00C794 (the capture's post state is taken there). */
#include "bb_auto.h"

/* Queue one copy job through Line-A 0xA01F (0x0EA2BC -> 0x0ED85C); the 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already
 * pushed. 0x0ED85C stores its result at A6-8, which is exactly the handler's
 * own D0 save slot, so the restored D0 is that result. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;                             /* 0x0EA2BC the Line-A frame */
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* 0x0EA2D0 andi.w #$7f,d0 */
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x019852: queue a copy of 0x20 units of 4 bytes from 0x01988C+(D1.w<<7)
 * to 0x445000+(D0.w<<8), where D0.w/D1.w are the two word arguments. */
static void h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w, d1w;

    wr32(m, sp - 8u, r->d[0]);                 /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, r->d[1]);
    r->a[7] = sp - 8u;                         /* movem moved SP down too */
    d0w = (uint16_t)(rd16(m, sp + 6u) << 8);   /* 0x019856-0x01985A */
    d1w = (uint16_t)(rd16(m, sp + 4u) << 7);   /* 0x01985C-0x019860 */
    push_long(m, r, 0x0001988Cu + (uint32_t)(int32_t)(int16_t)d1w); /* 0x019862 */
    push_long(m, r, 0x00445000u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x019866 */
    push_word(m, r, 0x0020u);                  /* 0x01986E */
    push_word(m, r, 4u);                       /* 0x019872 */
    push_word(m, r, 4u);                       /* 0x019876 */
    push_word(m, r, 4u);                       /* 0x01987A */
    queue_copy(m, r, 0x019882u);             /* 0x01987E dc.w $a01f ; 0x019880 nop */
    r->a[7] += 0x10u;                          /* 0x019880 adda.w #$10,a7 */
    r->d[0] = rd32(m, sp - 8u);                /* 0x019882 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                         /* 0x019886 rts */
}

/* ROM 0x00385A: zero the 0x4000 longs at 0x630000. */
static void h_00385A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = 0x00630000u;
    uint16_t d0 = 0x3FFFu;

    wr32(m, sp - 12u, r->d[0]);                /* 0x00385A movem.l d0-d1/a0,-(a7) */
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 4u, r->a[0]);
    do {                                       /* 0x003864-0x00386C */
        wr32(m, a0, 0u);                       /* 0x00386A move.l d1,(a0)+ */
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);              /* 0x00386C dbra d0 */
    } while (d0 != 0xFFFFu);
    r->d[0] = rd32(m, sp - 12u);               /* 0x003870 movem.l (a7)+ ; 0x003874 rts */
    r->d[1] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
}

int Bb_00C6D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                             /* 0x00C6D6 addq.l #$2,a7 */
    r->a[3] = a5 + 0x0190u;                    /* 0x00C6D8 lea.l $190(a5),a3 */
    r->a[0] = a5 - 0x3280u;                    /* 0x00C6DC lea.l -$3280(a5),a0 */
    r->a[6] = a5 - 0x36B8u;                    /* 0x00C6E0 lea.l -$36b8(a5),a6 */
    r->d[2] = set_word(r->d[2], 3u);           /* 0x00C6E4 move.w #$3,d2 */
    r->d[4] = 0u;                              /* 0x00C6E8 moveq #$0,d4 */
    r->d[5] = ((rd32(m, 0x004001B4u) >> 18) & 3u) + 1u; /* 0x00C6EA bfextu {12:2} ; addq.l #1,d5 */

    do {
        uint8_t st = rd8(m, r->a[0]);           /* 0x00C6F4 cmpi.b #1,(a0) */
        if (st == 1u || st == 2u) {             /* 0x00C6F8 / 0x00C6FE */
            uint32_t sv_d[8], sv_a[7];
            unsigned i;

            wr8(m, r->a[0], 2u);                /* 0x00C700 move.b #$2,(a0) */
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[4] << 7)); /* 0x00C704-0x00C706 */
            r->d[1] = set_word(r->d[1], rd16(m, r->a[3])); /* 0x00C708 move.w (a3),d1 */
            wr16(m, a5 - 0x364Au + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0],
                 (uint16_t)r->d[1]);            /* 0x00C70A */
            r->d[1] = set_word(r->d[1],
                (uint16_t)((uint16_t)r->d[1] +
                rd16(m, a5 - 0x3652u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]))); /* 0x00C710 */
            wr32(m, a5 + 0x0230u + r->d[4] * 4u, 0u);      /* 0x00C716 */
            wr16(m, a5 + 0x0242u + r->d[4] * 2u, 0u);      /* 0x00C71C */
            wr8(m, a5 + 0x02A2u,
                (uint8_t)(rd8(m, a5 + 0x02A2u) | (uint8_t)(1u << (r->d[4] & 7u)))); /* 0x00C722 bset.b */
            wr8(m, 0x00408272u + (uint16_t)r->d[4], (uint8_t)r->d[5]); /* 0x00C726 */
            push_word(m, r, (uint16_t)r->d[4]); /* 0x00C72E */
            push_word(m, r, (uint16_t)r->d[1]); /* 0x00C730 */
            push_long(m, r, 0x0000C738u);       /* 0x00C732 jsr 0x019852 */
            h_019852(m, r);
            r->a[7] += 2u;                      /* 0x00C738 adda.w #$4,a7 (only 2 after the callee's own pops) */
            r->a[7] += 2u;

            /* 0x00C73C movem.l d0-d7/a0-a6,-(a7): 15 longs at SP-0x3C, d0 lowest */
            for (i = 0; i < 8; i++) sv_d[i] = r->d[i];
            for (i = 0; i < 7; i++) sv_a[i] = r->a[i];
            r->a[7] -= 60u;
            for (i = 0; i < 8; i++)
                wr32(m, r->a[7] + (uint32_t)(i * 4), sv_d[i]);
            for (i = 0; i < 7; i++)
                wr32(m, r->a[7] + 32u + (uint32_t)(i * 4), sv_a[i]);
            push_word(m, r, 0u);                /* 0x00C740 move.w #$0,-(a7) */
            r->a[7] -= 2u;                      /* 0x00C744 move.b d4,-(a7) */
            wr8(m, r->a[7], (uint8_t)r->d[4]);
            push_long(m, r, 0x0000C74Cu);       /* 0x00C746 jsr 0x0F4C50 */
            Bb_0F4C50(m, r);
            r->a[7] += 4u;                      /* 0x00C74C addq.l #$4,a7 */
            r->a[7] += 60u;                     /* 0x00C74E movem.l (a7)+,d0-d7/a0-a6 */
            for (i = 0; i < 8; i++) r->d[i] = sv_d[i];
            for (i = 0; i < 7; i++) r->a[i] = sv_a[i];
            wr8(m, a5 + 0x0200u, 0u);           /* 0x00C752 move.b #$0,$200(a5) */
        }
        r->a[0] += 1u;                          /* 0x00C758 adda.w #$1,a0 */
        r->a[3] += 2u;                          /* 0x00C75C adda.w #$2,a3 */
        r->d[4] += 1u;                          /* 0x00C760 addq.l #$1,d4 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u)); /* 0x00C762 dbra */
    } while ((uint16_t)r->d[2] != 0xFFFFu);

    push_long(m, r, a5 - 0x6BB8u);             /* 0x00C766 pea.l -$6bb8(a5) */
    push_word(m, r, 0x0020u);                  /* 0x00C76A move.w #$20,-(a7) */
    push_word(m, r, 0x0023u);                  /* 0x00C76E move.w #$23,-(a7) */
    push_long(m, r, 0x0000C778u);              /* 0x00C772 jsr 0x01754C */
    Bb_01754C(m, r);
    r->a[7] += 6u;                             /* 0x00C778 adda.w #$8,a7 */
    r->a[7] += 2u;
    push_word(m, r, 0x000Du);                  /* 0x00C77C move.w #$d,-(a7) */
    push_long(m, r, 0x0000C786u);              /* 0x00C780 jsr 0x01C78C */
    Bb_01C78C(m, r);
    r->a[7] += 2u;                             /* 0x00C786 adda.w #$2,a7 */
    push_long(m, r, 0x0000C790u);              /* 0x00C78A jsr 0x00385A */
    h_00385A(m, r);
    push_word(m, r, 1u);                       /* 0x00C790 move.w #$1,-(a7) */
    /* 0x00C794 dc.w $a010: task yield; the capture's post state is taken at
     * this instruction, with the registers as the 0x00C766..0x00C790 calls
     * left them (they are not restored). */
    return 0;
}
