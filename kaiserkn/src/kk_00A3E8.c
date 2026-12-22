/* ROM 0x00A3E8: pause/service poll: kick the watchdog (0x4A0000), read the
 * input word at 0x4A0001; while bit 1 of 0x4A0002 is clear, run the task
 * scheduler or spin on bits 4/5 of 0x4A0002; finally clear A5-0x7EEF.
 * The inputs of the capture states have bit 1 set, so the branch for a held switch is
 * captured from inside: r->pc = 0x00A3FA, 0x00A408, 0x00A40E or 0x00A42C.
 *
 * inj.py 00A3E8 P_play2500 000276 N=20 F3_PORTS=1 F3_NOIRQ=1 F3_POKE8=408111=01
 *        "F3_INJECT_REGS=D0=00001234|FFFF0000|0000ABCD"   (ports are MMIO) */
#include "kk_auto.h"

int Kk_00A3E8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t w;

    switch (r->pc) {
    case 0x00A3FAu: goto L_00A3FA;
    case 0x00A408u: goto L_00A408;
    case 0x00A40Eu: goto L_00A40E;
    case 0x00A42Cu: goto L_00A42C;
    default: break;
    }
L_00A3E8:
    /* 0x00A3E8 move.w d0,$4a0000 (watchdog kick; write-only, the harness
       keeps the input image, so it is not modelled) */
    w = (uint16_t)((rd8(m, 0x4A0001u) << 8) | rd8(m, 0x4A0002u));     /* 0x00A3EE move.w $4a0001,d0 */
    r->d[0] = set_word(r->d[0], w);
    if ((r->d[0] & 2u) != 0u) goto L_00A436;                          /* 0x00A3F4 btst #1,d0 ; 0x00A3F8 bne.b $a436 */
L_00A3FA:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x4A0002u);            /* 0x00A3FA move.b $4a0002.l,d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);                   /* 0x00A400 move.w d1,d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0x30u));         /* 0x00A402 andi.w #$30,d1 */
    if ((uint16_t)r->d[1] != 0u) goto L_00A414;                       /* 0x00A406 bne.b $a414 */
L_00A408:
    push_long(m, r, 0x00A40Eu);                                       /* 0x00A408 jsr $a46.l: the scheduler, comes back at 0x00A40E */
    r->pc = 0x000A46u; return 0;
L_00A40E:
    r->pc = 0x000A46u; return 0;                                      /* 0x00A40E jmp $a46.l */
L_00A414:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x302Au));               /* 0x00A414 move.w $302a(a5),d0 */
    wr16(m, a5 + 0x302Au, (uint16_t)r->d[2]);                         /* 0x00A418 move.w d2,$302a(a5) */
    r->d[0] = set_word(r->d[0], (uint16_t)~r->d[0]);                  /* 0x00A41C not.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] | r->d[2]));       /* 0x00A41E or.w d2,d0 */
    if ((r->d[0] & 0x10u) == 0u) goto L_00A436;                       /* 0x00A420 btst #4,d0 ; 0x00A424 beq.b $a436 */
    if ((r->d[2] & 0x20u) != 0u) goto L_00A3E8;                       /* 0x00A426 btst #5,d2 ; 0x00A42A bne.b $a3e8 */
L_00A42C:
    r->d[0] = 0x1046Bu;                                               /* 0x00A42C move.l #$1046b,d0 */
    do {
        r->d[0]--;                                                    /* 0x00A432 subq.l #1,d0 */
    } while (r->d[0] != 0u);                                          /* 0x00A434 bne.b $a432 */
L_00A436:
    wr8(m, a5 - 0x7EEFu, 0u);                                         /* 0x00A436 clr.b -$7eef(a5) */
    r->pc = rd32(m, r->a[7]);                                         /* 0x00A43A rts */
    r->a[7] += 4u;
    return 0;
}
