/* ROM 0x0052D2: the record loop of the sprite-queue flush. 0x0052D2 is the
 * loop-continuation label that 0x0052C2 pushes (`pea.l $52d2(pc)`) before
 * encoding the next queued record, so entering here is entering the loop with
 * the pass counter as the top word of the stack:
 *
 *   0052D2  subq.w #1,(a7)          pass counter (word at A7)
 *   0052D4  bpl.b  $52c2            another pass
 *   0052D6  addq.w #$2,a7           drop the counter
 *   0052D8  move.l a6,$1ce2(a5)     publish the new sprite-list end
 *   0052DC  movem.l (a7)+,d0-d7/a0-a4/a6
 *   0052E0  rts
 *
 *   0052C2  pea.l $52d2(pc)         loop return address
 *   0052C6  movea.l (a4)+,a0        A4 = the queue of record pointers
 *   0052C8  move.l (a0)+,d7         first long of the record
 *   0052CA  beq.b $52e2             zero -> one plain sprite
 *   0052CE  bra.w $531a             else the wide/high sprite encoders
 *
 *   0052E2..0x5318  the plain record: write the attribute word and five more
 *   words into the sprite list at A6 (.w stores do not advance A6), then
 *   addq.w #$6,a6 ; rts.
 *
 * The 0x531A encoders (records whose first long is nonzero) are not
 * translated: the captured passes all take the 0x52E2 arm, so the draft
 * returns -1 there. */
#include "ea_auto.h"

int Ea_0052D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t sp = r->a[7];
    uint32_t a0, d0, d1, d7;
    uint16_t cnt;

    for (;;) {
        /* 0x0052D2 subq.w #1,(a7) ; 0x0052D4 bpl.b $52c2 */
        cnt = (uint16_t)(rd16(m, sp) - 1u);
        wr16(m, sp, cnt);
        if ((int16_t)cnt < 0)
            break;

        /* 0x0052C2 pea.l $52d2(pc) */
        sp -= 4u;
        wr32(m, sp, 0x000052D2u);
        /* 0x0052C6 movea.l (a4)+,a0 */
        a0 = rd32(m, a4);
        a4 += 4u;
        /* 0x0052C8 move.l (a0)+,d7 ; 0x0052CA beq.b $52e2 ; 0x0052CE bra $531a */
        d7 = rd32(m, a0);
        a0 += 4u;
        if (d7 != 0u) {
            r->a[4] = a4;
            r->a[6] = a6;
            r->a[7] = sp;
            r->d[7] = d7;
            return -1;                             /* 0x00531A: not translated */
        }

        /* 0x0052E2 move.l (a0),d1 ; 0x0052E4 move.w d1,(a6)+ */
        d1 = rd32(m, a0);
        wr16(m, a6, (uint16_t)d1);
        a6 += 2u;
        /* 0x0052E6 move.l (a4)+,d0 ; 0x0052E8 lsl.w #$8,d0 ; 0x0052EA lsr.l #$8,d0 */
        d0 = rd32(m, a4);
        a4 += 4u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 8);
        d0 = (d0 >> 8) | (d0 << 24);
        /* 0x0052EC move.w d0,(a6)+ */
        wr16(m, a6, (uint16_t)d0);
        a6 += 2u;
        /* 0x0052EE move.w (a4)+,d0 ; 0x0052F0 andi.w #$fff,d0 ; 0x0052F4 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4);
        a4 += 2u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
        wr16(m, a6, (uint16_t)d0);
        a6 += 2u;
        /* 0x0052F6 move.w (a4)+,d0 ; 0x0052F8 andi.w #$fff,d0 ; 0x0052FC */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4);
        a4 += 2u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
        wr16(m, a6, (uint16_t)d0);
        a6 += 2u;
        /* 0x0052FE move.w (a4)+,d0 ; 0x005300 ror.l #$8,d0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4);
        a4 += 2u;
        d0 = (d0 >> 8) | (d0 << 24);
        /* 0x005302 move.w (a4)+,d0 ; 0x005304 ror.l #$1,d0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4);
        a4 += 2u;
        d0 = (d0 >> 1) | (d0 << 31);
        /* 0x005306 move.w (a4)+,d0 ; 0x005308 rol.l #$1,d0 ; 0x00530A rol.l #$8,d0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4);
        a4 += 2u;
        d0 = (d0 << 1) | (d0 >> 31);
        d0 = (d0 << 8) | (d0 >> 24);
        /* 0x00530C andi.w #$3ff,d0 ; 0x005310 swap d1 ; 0x005312 eor.w d1,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x03FFu);
        d1 = (d1 << 16) | (d1 >> 16);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 ^ (uint16_t)d1);
        /* 0x005314 move.w d0,(a6)+ ; 0x005316 addq.w #$6,a6 ; 0x005318 rts */
        wr16(m, a6, (uint16_t)d0);
        a6 += 2u;
        a6 += 6u;
        sp += 4u;                                  /* 0x005318 rts -> 0x0052D2 */
    }

    /* 0x0052D6 addq.w #$2,a7 */
    sp += 2u;
    /* 0x0052D8 move.l a6,$1ce2(a5) */
    wr32(m, a5 + 0x1CE2u, a6);
    /* 0x0052DC movem.l (a7)+,d0-d7/a0-a4/a6 ; 0x0052E0 rts (the capture's exit) */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[6] = rd32(m, sp + 52u);
    r->a[7] = sp + 56u;
    return 0;
}
