/* ROM 0x09B6DC: clear the suspend flag of task slots 2, 3, 4, 5, 6, 0xC, 0xD
 * and 0xE, one Line-A $A017 per slot, then return:
 *
 *   09B6DC  move.w #$2,-(a7) ; dc.w $a017 ; nop ; addq.l #$2,a7
 *   ...     (same for 3 4 5 6 C D E)
 *   09B72A  rts
 *
 * 0x09B72E (tst.b A5+0x1FA / jsr 0x0D0BC / jsr 0x0D11E / rts) is the next
 * routine, not part of this one.
 *
 * Fixed (stack check): the Line-A frame's SR word (0x2700 | CCR of the pushed
 * slot id; the fn capture has no SR column). */
#include "bb_auto.h"

/* One Line-A trap through the 0x0EA2BC dispatcher: the caller's argument word
 * sits at A6+0xC, and the dispatcher keeps D0/A0 in the frame so the handler's
 * D0 reaches the caller. */
static int h_trap(const f3mem_t *m, f3regs_t *r, uint8_t code, uint32_t retpc, uint16_t arg)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;
    uint16_t ccr = (uint16_t)((arg == 0u ? 0x04u : 0u) | ((arg & 0x8000u) ? 0x08u : 0u));

    push_word(m, r, arg);                          /* e.g. 0x09B6DC move.w #id,-(a7) */
    y = r->a[7];
    r->a[7] -= 8u;                                 /* exception frame (SR, PC, SR) */
    wr16(m, r->a[7] + 0u, (uint16_t)(0x2700u | ccr));
    wr32(m, r->a[7] + 2u, retpc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                        /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = code;                                /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);                 /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    if (code != 0x17u)
        return -1;
    if (Bb_0E96F2(m, r) < 0)                       /* 0x0EA340 */
        return -1;
    r->d[0] = rd32(m, frame - 8u);                 /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                      /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;                                   /* the caller pops its own word */
    return 0;
}

int Bb_09B6DC(const f3mem_t *m, f3regs_t *r)
{
    static const struct { uint16_t task; uint32_t retpc; } slots[] = {
        { 0x0002u, 0x0009B6E4u },                  /* 0x09B6DC */
        { 0x0003u, 0x0009B6EEu },                  /* 0x09B6E6 */
        { 0x0004u, 0x0009B6F8u },                  /* 0x09B6F0 */
        { 0x0005u, 0x0009B702u },                  /* 0x09B6FA */
        { 0x0006u, 0x0009B70Cu },                  /* 0x09B704 */
        { 0x000Cu, 0x0009B716u },                  /* 0x09B70E */
        { 0x000Du, 0x0009B720u },                  /* 0x09B718 */
        { 0x000Eu, 0x0009B72Au }                   /* 0x09B722 */
    };

    for (unsigned i = 0; i < 8u; ++i) {
        if (h_trap(m, r, 0x17u, slots[i].retpc, slots[i].task) < 0)
            return -1;
        r->a[7] += 2u;                             /* addq.l #$2,a7 after each trap */
    }
    r->a[7] += 4u;                                 /* 0x09B72A rts */
    return 0;
}
