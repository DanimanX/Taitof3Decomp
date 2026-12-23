/* ROM 0x03A58E: unused CPU step: approach with 0x03A548 (Z: it did not work), then the move 0x1D up to 0x48 away or 0x0D up to 0x60. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03A58E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A592u: goto L_03A592;
    default: goto L_03A58E;
    }
L_03A58E:
    push_long(m, r, 0x03A592u);                                         /* 0x03A58E jsr $3a548(pc) */
    return leave(r, 0x03A548u);
L_03A592:
    if ((r->sr & 4u) != 0u) return leave(r, 0x03A03Eu);                 /* 0x03A592 beq.w $3a03e */
    if ((uint16_t)r->d[2] <= 0x48u) goto L_03A5A4;                      /* 0x03A596 cmpi.w #$48, d2 ; 0x03A59A bls.b $3a5a4 */
    if ((uint16_t)r->d[2] <= 0x60u) goto L_03A5AE;                      /* 0x03A59C cmpi.w #$60, d2 ; 0x03A5A0 bls.b $3a5ae */
    return rts(m, r);                                                   /* 0x03A5A2 rts */
L_03A5A4:
    r->d[0] = set_word(r->d[0], 0x1Du);                                 /* 0x03A5A4 move.w #$1d, d0 */
    return leave(r, 0x02A96Au);                                         /* 0x03A5A8 jmp $2a96a.l */
L_03A5AE:
    r->d[0] = set_word(r->d[0], 0x0Du);                                 /* 0x03A5AE move.w #$d, d0 */
    return leave(r, 0x02A96Au);                                         /* 0x03A5B2 jmp $2a96a.l */
}
