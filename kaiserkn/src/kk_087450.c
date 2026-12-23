/* ROM 0x087450: step the word at A5+0x40DC from 0x0EFE down to 0x07F7 by -0x0101 every 3 frames (yielding via 0x000A86), then return at 0x08746C. */
#include "kk_auto.h"

int Kk_087450(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x08746Cu) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x08746C rts */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a5 = r->a[5];
    uint16_t d0w;

    switch (r->pc) {
    case 0x00087450u:
        goto L_087450;
    case 0x00087464u:
        goto L_087464;
    default:
        return -1;
    }

L_087450:
    d0w = 0x0FFFu;                                                 /* 0x087450 move.w #$fff, d0 */
    goto L_087454;

L_087464:
    r->a[7] += 2u;                                                 /* 0x087464 addq.l #$2, a7 */
    d0w = (uint16_t)r->d[0];
    if (d0w == 0x07F7u) {                                          /* 0x087466..0x08746A cmpi.w #$7f7, d0 ; bne.b $87454 */
        r->pc = 0x0008746Cu;                                       /* Stop before the return instruction. */
        return 0;
    }

L_087454:
    d0w = (uint16_t)(d0w - 0x0101u);                               /* 0x087454 subi.w #$101, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 + 0x40DCu, d0w);                                    /* 0x087458 move.w d0, $40dc(a5) */
    push_word(m, r, 0x0003u);                                      /* 0x08745C move.w #$3, -(a7) */
    push_long(m, r, 0x00087464u);                                  /* 0x087460 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
