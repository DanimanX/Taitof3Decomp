/* ROM 0x0EF502: tail of the bubble-block builder (entered after the caller's
 * Line-A 0xA01B copy at 0x0EF4FE): copy D6+1 16-byte blocks from the A0 table
 * (indexed by the words of the A1 list, 4 bytes per entry) into the eight
 * block records at A5-0x789C, release the two blocks D2 and D3 through Line-A
 * 0xA051 (0x0E94D4), then claim the first of the eight A5-0x78AC records whose
 * +0xC marker is 0x5555, clear the marker and hand it back at A6-8.
 *
 *   0EF502  adda.w #$10,a7
 *   0EF506  lea.l -$789c(a5),a2
 *   0EF50A  subq.w #$1,d6
 *   0EF50C  move.w (a1),d0 ; addq.l #$4,a1 ; mulu.w #$10,d0 ; moveq #$f,d1
 *   0EF516  move.b (a0,d0.w),(a2)+ ; addq.w #$1,d0 ; dbra d1,0EF516
 *   0EF520  dbra d6,0EF50C
 *   0EF524  move.l d2,-(a7) ; dc.w $a051 ; move.l d3,-(a7) ; dc.w $a051
 *   0EF530  addq.l #$8,a7
 *   0EF532  lea.l -$78ac(a5),a0 ; moveq #$7,d7
 *   0EF538  adda.w #$10,a0 ; cmpi.w #$5555,$c(a0) ; dbeq d7,0EF538
 *   0EF546  clr.w $c(a0) ; move.l a0,-$8(a6)
 *   0EF54E  movem.l (a7)+,d1-d3/d6-d7/a1-a2 ; rts                     */
#include "bb_auto.h"

/* ROM 0x0EA2BC: the 68020 Line-A frame and its handler dispatch (see
 * bb_0004BA.c). */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    /* 0x0EA2C4-0x0EA2CC: the dispatcher reads the opcode at the stacked PC and
     * stores stacked PC + 4 back, so the rte resumes after the trap's nop. */
    wr32(m, frame + 6u, opc_pc + 4u);
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* The Line-A frame stacks the current SR. The only flag-setting instruction
 * between the entry and each trap is the preceding `move.l dN,-(a7)`, which
 * rewrites N/Z from the moved value and leaves X/V/C alone (0x0E94D4 has no
 * arithmetic), so the frame's SR is the entry SR with N/Z recomputed. */
static uint16_t sr_after_move(uint16_t sr, uint32_t v)
{
    return (uint16_t)((sr & 0xFFF8u) | (v & 0x80000000u ? 0x0008u : 0u) |
                      (v == 0u ? 0x0004u : 0u));
}

int Bb_0EF502(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2;
    uint16_t d0, d1, d6, d7;

    r->a[7] = sp + 16u;                         /* 0x0EF502 adda.w #$10,a7 */
    a2 = a5 - 0x789Cu;                          /* 0x0EF506 lea.l -$789c(a5),a2 */
    d6 = (uint16_t)((uint16_t)r->d[6] - 1u);    /* 0x0EF50A subq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], d6);
    for (;;) {
        d0 = rd16(m, a1);                       /* 0x0EF50C move.w (a1),d0 */
        a1 += 4u;                               /* 0x0EF50E addq.l #$4,a1 */
        r->d[0] = (uint32_t)(uint16_t)d0 * 0x10u; /* 0x0EF510 mulu.w #$10,d0 */
        d0 = (uint16_t)r->d[0];
        r->d[1] = 0x0000000Fu;                  /* 0x0EF514 moveq #$f,d1 */
        d1 = 0x000Fu;
        do {
            wr8(m, a2, rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0)); /* 0x0EF516 */
            a2 += 1u;
            d0 = (uint16_t)(d0 + 1u);           /* 0x0EF51A addq.w #$1,d0 */
            r->d[0] = set_word(r->d[0], d0);
            d1 = (uint16_t)(d1 - 1u);           /* 0x0EF51C dbra d1 */
        } while (d1 != 0xFFFFu);
        r->d[1] = set_word(r->d[1], d1);
        d6 = (uint16_t)(d6 - 1u);               /* 0x0EF520 dbra d6 */
        r->d[6] = set_word(r->d[6], d6);
        if (d6 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    r->sr = sr_after_move(r->sr, r->d[2]);
    push_long(m, r, r->d[2]);                   /* 0x0EF524 move.l d2,-(a7) */
    if (line_a(m, r, 0x000EF526u, 0xA051u, Bb_0E94D4) < 0) /* 0x0EF526 */
        return -1;                              /* 0x0EF528 nop: the argument stays */

    r->sr = sr_after_move(r->sr, r->d[3]);
    push_long(m, r, r->d[3]);                   /* 0x0EF52A move.l d3,-(a7) */
    if (line_a(m, r, 0x000EF52Cu, 0xA051u, Bb_0E94D4) < 0) /* 0x0EF52C */
        return -1;
    r->a[7] += 8u;                              /* 0x0EF530 addq.l #$8,a7 */

    a0 = a5 - 0x78ACu;                          /* 0x0EF532 lea.l -$78ac(a5),a0 */
    r->d[7] = set_word(r->d[7], 0x0007u);       /* 0x0EF536 moveq #$7,d7 */
    d7 = 0x0007u;
    for (;;) {
        a0 += 0x10u;                            /* 0x0EF538 adda.w #$10,a0 */
        if (rd16(m, a0 + 0x0Cu) == 0x5555u)     /* 0x0EF53C cmpi.w #$5555,$c(a0) */
            break;                              /* 0x0EF542 dbeq: cc true, fall through */
        d7 = (uint16_t)(d7 - 1u);               /* 0x0EF542 dbeq d7,0x0EF538 */
        r->d[7] = set_word(r->d[7], d7);
        if (d7 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    wr16(m, a0 + 0x0Cu, 0u);                    /* 0x0EF546 clr.w $c(a0) */
    wr32(m, a6 - 8u, a0);                       /* 0x0EF54A move.l a0,-$8(a6) */

    /* 0x0EF54E movem.l (a7)+,d1-d3/d6-d7/a1-a2 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    /* 0x0EF552 rts: the captured exit is the rts itself (the caller's
     * arguments make its SP S+0x2C, so the injection cannot return). */
    return 0;
}
