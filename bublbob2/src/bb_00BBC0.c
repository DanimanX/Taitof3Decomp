/* ROM 0x00BBC0: one iteration of the 0x00BBAC wait loop, entered after
 * `subq.w #1,d7` at 0x00BBBE: on the frame count 0x10E it creates task
 * 0xF49F2 in scheduler slot 15 through Line-A $A011 (arguments: request 0xF,
 * 1, entry); then d7 >= 0 goes back to the 0x00BBB0 $A010 yield head and
 * d7 < 0 falls into the 0x00BBDE teardown (jsr 0x01C7AE, a Line-A $A038
 * text plot that is not translated).
 * Capture: injected call with D7 = 0x010E and exit PC 0x00BBB0 (the loop
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * head), so only the task-create arm is covered; it does not rts. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: 68020 Line-A frame (SR, PC, 0x0028) plus the dispatcher's
 * link/movem, so a handler sees its arguments at A6+0xC and returns through
 * the A6-8 slot (same model as bb_0004F6.c). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);               /* jsr ([$ea2e4,pc,d0.w*4]) */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

/* 0x0EA2E4[0x11] -> ROM 0x0E9812: allocate a scheduler task slot; the
 * handler leaves the slot number (or -1) in the A6-8 slot, so the caller's
 * D0 becomes that value. */
static int line_a_a011(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, &frame);
    if (Bb_0E9812(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

int Bb_00BBC0(const f3mem_t *m, f3regs_t *r)
{
    if ((uint16_t)r->d[7] == 0x010Eu) {         /* 0x00BBC0 cmpi.w #$10e,d7 ; 0x00BBC4 bne 0xbbda */
        push_word(m, r, 0x000Fu);               /* 0x00BBC6 move.w #$f,-(a7) */
        push_word(m, r, 1u);                    /* 0x00BBCA move.w #$1,-(a7) */
        push_long(m, r, 0x000F49F2u);           /* 0x00BBCE pea.l $f49f2.l */
        if (line_a_a011(m, r, 0x00BBD8u) < 0)   /* 0x00BBD4 dc.w $a011 */
            return -1;
        r->a[7] += 8u;                          /* 0x00BBD8 addq.l #$8,a7 */
    }
    if ((int16_t)(uint16_t)r->d[7] < 0) {       /* 0x00BBDA tst.w d7 ; 0x00BBDC bpl 0xbbb0 */
        /* 0x00BBDE jsr $1c7ae.l + the rest of the teardown: no capture
         * reaches it (0x01C7AE is a Line-A $A038 text plot, not translated). */
        return -1;
    }
    /* 0x00BBB0 move.w #$1,-(a7) ; dc.w $a010: the loop head yields, outside
     * this entry (captured exit). */
    return 0;
}
