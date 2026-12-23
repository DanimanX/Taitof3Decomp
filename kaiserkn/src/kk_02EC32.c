/* ROM 0x02EC32: pop return address into A4; if byte (rd32(A2+0x2C)+1) is negative call Kk_02A96A(7), else roll Kk_001FFA mod 8 until <5, add 0x2E, and call Kk_02A96A (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_02EC32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ptr;
    uint16_t d0w;

    switch (r->pc) {                                               /* back from 0x02A96A, a frame later */
    case 0x02EC58u:
        r->pc = r->a[4];                                           /* 0x02EC58 jmp (a4) */
        return 0;
    case 0x02EC62u:
        r->d[0] = 0u;                                              /* 0x02EC62 moveq #$0, d0 */
        r->pc = r->a[4];                                           /* 0x02EC64 jmp (a4) */
        return 0;
    default:
        break;
    }

    r->a[4] = rd32(m, r->a[7]);                                    /* 0x02EC32 movem.l (a7)+, a4 */
    r->a[7] += 4u;

    /* 0x02EC36 tst.b ([$2c, a2], $1) (full ext 0x0162, BD=0x002C, OD=0x0001) */
    ptr = rd32(m, r->a[2] + 0x2Cu) + 1u;
    if ((rd8(m, ptr) & 0x80u) != 0u) {                             /* 0x02EC3E bmi.b $2ec5a */
        r->d[0] = 7u;                                              /* 0x02EC5A moveq #$7, d0 */
        push_long(m, r, 0x0002EC62u);                              /* 0x02EC5C jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);                                    /* yields at 0x000A86 */
    }

    do {
        push_long(m, r, 0x0002EC44u);                              /* 0x02EC40 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0)
            return -1;
        d0w = (uint16_t)(r->d[0] & 0x0007u);                       /* 0x02EC44 andi.w #$7, d0 */
        r->d[0] = set_word(r->d[0], d0w);
    } while ((int16_t)d0w >= 5);                                   /* 0x02EC48..0x02EC4C cmpi.w #$5, d0 ; bge.b $2ec40 */

    d0w = (uint16_t)(d0w + 0x002Eu);                               /* 0x02EC4E addi.w #$2e, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0002EC58u);                                  /* 0x02EC52 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);                                        /* yields at 0x000A86 */
}
