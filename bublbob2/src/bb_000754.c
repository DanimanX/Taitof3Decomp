/* ROM 0x000754: stage/reset prologue. It copies the seven record tables of
 * the long table 0x003896 (src 0x003BFA.. -> work RAM 0x404DA0..) through
 * 0x0039EA, runs 0x0175AC, then queues the 0x200-byte palette copy
 * 0x000FB88C -> 0x444000 (steps 4/4/4) through Line-A 0x0EA2BC/0xA01F and
 * yields one frame: the last call, 0x00CE12, is a task-body prefix whose
 * `move.w #$1,-(a7) ; dc.w $a010` at 0x00CE3A suspends the task, so this
 * routine never returns through its own rts. The captured segment stops at
 * that yield; the A5 clears after 0x000772 and the fall-through into
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * 0x000790 are never reached by a capture and are not translated. */
#include "bb_auto.h"

/* ROM 0x0EA2BC Line-A 0xA01F dispatcher helper: queue one block copy. The 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already on
 * the stack; the handler returns its result in the dispatcher's D0 slot. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* andi.w #$7f,d0 ($a01f) */
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);             /* jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);             /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* unlk a6 ; rte */
    r->a[7] = sp0;
}

/* ROM 0x003876: copy the (src, dst) record-table pairs of 0x003896 (a long
 * pair list, 0 terminator) through 0x0039EA. D0/D1/A0 are saved. */
static void sub_003876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0, d1;

    wr32(m, sp - 12u, r->d[0]);                /* 0x003876 movem.l d0-d1/a0,-(a7) */
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 4u, r->a[0]);
    r->a[7] = sp - 12u;
    a0 = 0x00003896u;                          /* 0x00387A lea.l $3896(pc),a0 */
    for (;;) {
        d1 = rd32(m, a0);                      /* 0x00387E move.l (a0)+,d1 */
        a0 += 4u;
        if (d1 == 0u)                          /* 0x003880 beq */
            break;
        push_long(m, r, d1);                   /* 0x003882 move.l d1,-(a7) */
        push_long(m, r, rd32(m, a0));          /* 0x003884 move.l (a0)+,-(a7) */
        a0 += 4u;
        push_long(m, r, 0x0000388Au);          /* 0x003886 bsr.w 0x0039EA */
        Bb_0039EA(m, r);
        r->a[7] += 8u;                         /* 0x00388A adda.w #$8,a7 */
    }
    r->d[0] = rd32(m, sp - 12u);               /* 0x003890 movem.l (a7)+ */
    r->d[1] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                         /* 0x003894 rts */
}

int Bb_000754(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000075Au);              /* 0x000754 jsr 0x003876 */
    sub_003876(m, r);
    push_long(m, r, 0x00000760u);              /* 0x00075A jsr 0x0175AC */
    Bb_0175AC(m, r);
    push_long(m, r, 0x00000766u);              /* 0x000760 jsr 0x00CE12 */
    push_long(m, r, 0x000FB88Cu);              /* 0x00CE12 pea.l $fb88c.l */
    push_long(m, r, 0x00444000u);              /* 0x00CE18 pea.l $444000.l */
    push_word(m, r, 0x0200u);                  /* 0x00CE1E move.w #$200,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CE22 */
    push_word(m, r, 4u);                       /* 0x00CE26 */
    push_word(m, r, 4u);                       /* 0x00CE2A */
    queue_copy(m, r, 0x00CE32u);             /* 0x00CE2E dc.w $a01f ; nop */
    r->a[7] += 16u;                            /* 0x00CE32 adda.w #$10,a7 */
    push_word(m, r, 1u);                       /* 0x00CE36 move.w #$1,-(a7) */
    /* 0x00CE3A dc.w $a010: task yield; the capture's post state is taken at
     * this instruction (0x00CE3E addq.l #$2,a7 is resumed on a later frame,
     * and the rest of 0x000754 after 0x000766 never runs in one call). */
    return 0;
}
