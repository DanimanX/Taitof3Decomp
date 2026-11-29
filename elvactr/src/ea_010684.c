/* ROM 0x010684: reset/boot gate. If either status bit 4 or bit 3 of the byte
 * at A5-0x7F4F (0x4000B1) is set it wipes the 32-entry word table at 0x416180
 * (stride 6) through 0x000D38, clears every task bit except task 0 through
 * TRAP #2 (0x0013B8) with the pushed mask 0x7FFE, creates task slot 1 at
 * 0x1742D8 through TRAP #1 (0x001420) with argument 0x7FFE, clears the three
 * flag bytes at A5-0x7F33/-0x7F38/-0x7EB0 and yields through TRAP #5
 * (0x001522), which saves the register set and tail-enters the scheduler at
 * 0x1820. With both bits clear it does nothing and returns.
 *
 *   010684  btst.b  #$4,-$7F4F(A5) ; bne 0x10696
 *   01068C  btst.b  #$3,-$7F4F(A5) ; bne 0x10696
 *   010694  bra.b   0x106E6 (rts)
 *   010696  jsr $000D38 (clear 32 words, stride 6, from 0x416180)
 *   01069C  move.l #$7FFE,-(A7) ; trap #2 ; addq.l #4,A7
 *   0106A6  move.l #1,-(A7) ; pea.l $1742D8 ; trap #1 ; addq.l #8,A7
 *   0106B6  move.b #$FF,A5-0x7F33 ; move.b #0,A5-0x7F38 ; move.b #0,A5-0x7EB0
 *   0106C8  trap #5 ; 0106CA..0106E0 the five boot-chain jsr's (0x4E38,
 *           0x6D96, 0x132724, 0x0B58, 0x3200), reached only when the
 *           scheduler resumes this task; 0106E2 trap #5 ; bra.s 0x106E2
 *   0106E6  rts
 *
 * The capture's post is taken at 0x001820 (the scheduler entry Ea_001522
 * tail-branches to), so this translation ends after Ea_001522 and does not
 * run the resumption half (0x106CA..0x106E4): on this path the ROM never
 * returns to 0x106A4/0x106B4 either, and never reaches its own rts.
 *
 * TRAP n pushes the 68020 format-0 frame {SR.w, PC.l (next instruction),
 * vector.w} and jumps to the handler; the handlers pop that 8-byte frame
 * themselves with rte, so each is a call with the frame as its return link.
 * Ea_001420 reads its arguments from frame+8 (arg1) / frame+0xC (arg2) /
 * frame+0x10 (arg3), which is exactly the pushed 0x1742D8 / 1 / the long at
 * the entry SP. */
#include "ea_auto.h"

/* Push the 8-byte format-0 exception frame for a TRAP at PC `pc`. */
static void s_trap_frame(const f3mem_t *m, f3regs_t *r, uint32_t pc, uint16_t vec)
{
    uint32_t sp = r->a[7] - 8u;

    r->a[7] = sp;
    wr16(m, sp + 0u, r->sr);                       /* SR.w */
    wr32(m, sp + 2u, pc);                          /* PC.l of the next instruction */
    wr16(m, sp + 6u, vec);                         /* vector number * 4 */
}

int Ea_010684(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint8_t f;

    /* 0x010684 btst.b #$4,-$7F4F(A5) ; 0x01068C btst.b #$3,-$7F4F(A5) */
    f = rd8(m, a5 - 0x7F4Fu);
    if ((f & 0x18u) == 0u) {
        r->a[7] = sp + 4u;                          /* 0x010694 bra 0x106E6 rts */
        return 0;
    }

    push_long(m, r, 0x01069Cu);                     /* 0x010696 jsr $0D38 */
    Ea_000D38(m, r);

    push_long(m, r, 0x00007FFEu);                   /* 0x01069C move.l #$7FFE,-(A7) */
    s_trap_frame(m, r, 0x0106A4u, 0x0088u);         /* 0x0106A2 trap #2 (vector 0x22) */
    Ea_0013B8(m, r);
    r->a[7] += 4u;                                  /* 0x0106A4 addq.l #4,A7 */

    push_long(m, r, 0x00000001u);                   /* 0x0106A6 move.l #1,-(A7) */
    push_long(m, r, 0x001742D8u);                   /* 0x0106AC pea.l $1742D8 */
    s_trap_frame(m, r, 0x0106B4u, 0x0084u);         /* 0x0106B2 trap #1 (vector 0x21) */
    Ea_001420(m, r);
    r->a[7] += 8u;                                  /* 0x0106B4 addq.l #8,A7 */

    wr8(m, a5 - 0x7F33u, 0xFFu);                    /* 0x0106B6 move.b #$FF */
    wr8(m, a5 - 0x7F38u, 0x00u);                    /* 0x0106BC move.b #0 */
    wr8(m, a5 - 0x7EB0u, 0x00u);                    /* 0x0106C2 move.b #0 */

    /* 0x0106C8 trap #5 (vector 0x25) -> 0x001522, which never returns to
     * 0x106CA: it saves the registers, records A7 in the task cell and
     * branches to the scheduler 0x1820. */
    s_trap_frame(m, r, 0x0106CAu, 0x0094u);
    Ea_001522(m, r);
    return 0;
}
