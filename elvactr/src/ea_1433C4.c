/* ROM 0x1433C4: one state handler of the small two-slot state machine at
 * 0x1433A4. If the word the caller points A0 at is negative (bit 15 set, the
 * "trigger present" flag), it advances the slot's state word at 8(A1) to 1 and
 * sets bit (D0 mod 8) of the byte at 0x23(A4). Otherwise it does nothing:
 *
 *   1433C4  tst.w (A0)
 *   1433C6  bpl.w 1433D4        ; word >= 0 -> rts
 *   1433CA  move.w #1,8(A1)
 *   1433D0  bset.b D0,0x23(A4)  ; bit D0 mod 8 of the byte, others untouched
 *   1433D4  rts
 *
 * Callers (0x1433A4 dispatcher, entered from 0x14338E/0x14339E with D0=0/1,
 * A0 = A5-0x842 / A5+0x9A, A1 = A4+0x24 / A4+0x42) only reach it for slot
 * state index 0. No register other than SP changes. */
#include "ea_auto.h"

int Ea_1433C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4];
    uint8_t b;

    if ((int16_t)rd16(m, a0) < 0) {                 /* 0x1433C4 tst.w (A0) ; bpl */
        wr16(m, a1 + 8u, 1u);                        /* 0x1433CA move.w #1,8(A1) */
        b = rd8(m, a4 + 0x23u);                      /* 0x1433D0 bset.b D0,0x23(A4) */
        b = (uint8_t)(b | (1u << (r->d[0] & 7u)));
        wr8(m, a4 + 0x23u, b);
    }
    r->a[7] += 4u;                                   /* 0x1433D4 rts pops the PC */
    return 0;
}
