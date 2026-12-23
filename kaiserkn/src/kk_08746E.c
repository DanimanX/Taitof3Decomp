/* ROM 0x08746E: step the word at A5+0x40DC from 0x08F8 up to 0x0EFE by +0x0101 every 3 frames (yielding via 0x000A86), then write 0x0FFF and return at 0x087490. */
#include "kk_auto.h"

int Kk_08746E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x087490u) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x087490 rts */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a5 = r->a[5];
    uint16_t d0w;

    switch (r->pc) {
    case 0x0008746Eu:
        goto L_08746E;
    case 0x00087482u:
        goto L_087482;
    default:
        return -1;
    }

L_08746E:
    d0w = 0x07F7u;                                                 /* 0x08746E move.w #$7f7, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    goto L_087472;

L_087482:
    r->a[7] += 2u;                                                 /* 0x087482 addq.l #$2, a7 */
    d0w = (uint16_t)r->d[0];
    if (d0w == 0x0EFEu) {                                          /* 0x087484..0x087488 cmpi.w #$efe, d0 ; bne.b $87472 */
        wr16(m, a5 + 0x40DCu, 0x0FFFu);                            /* 0x08748A move.w #$fff, $40dc(a5) */
        r->pc = 0x00087490u;                                       /* Stop before the return instruction. */
        return 0;
    }

L_087472:
    d0w = (uint16_t)(d0w + 0x0101u);                               /* 0x087472 addi.w #$101, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 + 0x40DCu, d0w);                                    /* 0x087476 move.w d0, $40dc(a5) */
    push_word(m, r, 0x0003u);                                      /* 0x08747A move.w #$3, -(a7) */
    push_long(m, r, 0x00087482u);                                  /* 0x08747E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
