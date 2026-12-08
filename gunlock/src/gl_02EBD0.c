/* ROM 0x02EBD0: append a sound/cue pair (counter, D2) to the queue at
 * 0x4056E8 and one 20-byte sprite record (cleared word, D4, D3, X, Y, D5,
 * object pointer, script 0x32404) to the queue at 0x4056EC. Gives up (record
 * invalid: D0=D1=0x7ff, D2=0xffff) when the counter at 0x4056E6 already reads
 * 0x7f or more, or when D2 is zero/negative. D6 is saved on the stack. */
#include "gl_auto.h"

int Gl_02EBD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1;
    uint16_t cnt;

    push_long(m, r, r->d[6]);                      /* 0x02EBD0 move.l d6,-(a7) */
    r->d[6] = set_word(r->d[6], rd16(m, 0x4056E6u)); /* 0x02EBD2 move.w -$291a(a5),d6 */

    if ((int16_t)(uint16_t)r->d[6] >= 0x7F            /* 0x02EBD6 cmpi.w #$7f,d6 ; bge */
        || (uint16_t)r->d[2] == 0u                    /* 0x02EBDC tst.w d2 ; beq */
        || ((uint16_t)r->d[2] & 0x8000u) != 0u) {     /* 0x02EBDE bmi */
        /* 0x02EC14 (no capture reaches it yet, not counted) */
        r->d[6] = rd32(m, sp - 4u);                /* move.l (a7)+,d6 */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] = sp + 4u;
        return 0;
    }

    cnt = (uint16_t)((uint16_t)r->d[6] + 1u);       /* 0x02EBE2 addq.w #1,d6 */
    r->d[6] = set_word(r->d[6], cnt);
    wr16(m, 0x4056E6u, cnt);                        /* 0x02EBE4 move.w d6,-$291a(a5) */

    a1 = rd32(m, 0x4056E8u);                        /* 0x02EBE8 movea.l -$2918(a5),a1 */
    wr16(m, a1, cnt);                               /* 0x02EBEC move.w d6,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);                 /* 0x02EBEE move.w d2,(a1)+ */
    a1 += 2u;
    wr32(m, 0x4056E8u, a1);                         /* 0x02EBF0 move.l a1,-$2918(a5) */

    a1 = rd32(m, 0x4056ECu);                        /* 0x02EBF4 movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                                /* 0x02EBF8 clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                 /* 0x02EBFA move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                 /* 0x02EBFC move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                 /* 0x02EBFE move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                 /* 0x02EC00 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                 /* 0x02EC02 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                           /* 0x02EC04 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032404u);                       /* 0x02EC06 move.l #$32404,(a1)+ */
    a1 += 4u;
    wr32(m, 0x4056ECu, a1);                         /* 0x02EC0C move.l a1,-$2914(a5) */

    r->a[1] = a1;
    r->d[6] = rd32(m, sp - 4u);                     /* 0x02EC10 move.l (a7)+,d6 */
    r->a[7] = sp + 4u;                              /* 0x02EC12 rts */
    return 0;
}
