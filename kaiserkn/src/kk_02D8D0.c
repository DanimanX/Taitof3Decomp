/* ROM 0x02D8D0: select AI move 0x49 or 0x2E..0x30 and wait for the first frame. */
#include "kk_auto.h"

int Kk_02D8D0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x02D8D0u: break;
    /* back from 0x02A96A, a frame later: return through the address kept in A4 */
    case 0x02D8FEu: r->pc = r->a[4]; return 0;              /* 0x02D8FE jmp (a4) */
    case 0x02D918u: r->pc = r->a[4]; return 0;              /* 0x02D918 jmp (a4) */
    default: return -1;
    }

    r->a[4] = rd32(m, r->a[7]);                             /* 0x02D8D0 movem.l (a7)+,a4 */
    r->a[7] += 4u;
    for (;;) {
        if ((int8_t)rd8(m, a5 + 0x1398u) <= 0 &&            /* 0x02D8D4..0x02D8D8 tst.b, bgt $2d900 */
            rd16(m, a5 + 0x13A6u) != 1u &&                  /* 0x02D8DA..0x02D8E0 cmpi.w #1, beq $2d900 */
            (int16_t)rd16(m, r->a[2] + 0x60u) <= 0x22) {    /* 0x02D8E2..0x02D8E8 cmpi.w #$22, bgt $2d900 */
            push_long(m, r, 0x02D8EEu);                     /* 0x02D8EA jsr $1ffa.w */
            if (Kk_001FFA(m, r) < 0) return -1;
            r->d[0] = set_word(r->d[0], r->d[0] & 15u);     /* 0x02D8EE andi.w #$f,d0 */
            if ((uint16_t)r->d[0] == 0u) {                  /* 0x02D8F2 bne $2d900 */
                r->d[0] = set_word(r->d[0], 0x49u);         /* 0x02D8F4 move.w #$49,d0 */
                push_long(m, r, 0x02D8FEu);                 /* 0x02D8F8 jsr $2a96a.l */
                break;
            }
        }

        push_long(m, r, 0x02D904u);                         /* 0x02D900 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], r->d[0] & 3u);          /* 0x02D904 andi.w #3,d0 */
        if ((uint16_t)r->d[0] == 3u) continue;              /* 0x02D908..0x02D90C cmpi.w #3,d0, beq $2d8d4 */
        r->d[0] += 0x2Eu;                                   /* 0x02D90E addi.w #$2e,d0 (low word was 0..2) */
        push_long(m, r, 0x02D918u);                         /* 0x02D912 jsr $2a96a.l */
        break;
    }

    /* Both calls yield before the jmp (a4) behind them. */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}
