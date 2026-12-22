/* ROM 0x001AE8, 0x001B50, 0x001B82, 0x001BB4: end of the four "COIN n  ERROR" screens: interrupts off and an endless loop (one turn per call),
 * so that the watchdog resets the machine. */
#include "kk_auto.h"

int Kk_001AE8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x001AECu: goto L_001AEC;          /* coin 2, 3, 4, or a turn of a loop */
    case 0x001B50u: goto L_001B50;          /* coin 2, 3, 4, or a turn of a loop */
    case 0x001B54u: goto L_001B54;          /* coin 2, 3, 4, or a turn of a loop */
    case 0x001B82u: goto L_001B82;          /* coin 2, 3, 4, or a turn of a loop */
    case 0x001B86u: goto L_001B86;          /* coin 2, 3, 4, or a turn of a loop */
    case 0x001BB4u: goto L_001BB4;          /* coin 2, 3, 4, or a turn of a loop */
    case 0x001BB8u: goto L_001BB8;          /* coin 2, 3, 4, or a turn of a loop */
    default: break;
    }
    r->sr |= 0x0700u;                                                /* 0x001AE8 ori.w #$700, sr */
L_001AEC:
    r->pc = 0x001AECu;                                               /* 0x001AEC bra.b $1aec */
    return 0;
L_001B50:
    r->sr |= 0x0700u;                                                /* 0x001B50 ori.w #$700, sr */
L_001B54:
    r->pc = 0x001B54u;                                               /* 0x001B54 bra.b $1b54 */
    return 0;
L_001B82:
    r->sr |= 0x0700u;                                                /* 0x001B82 ori.w #$700, sr */
L_001B86:
    r->pc = 0x001B86u;                                               /* 0x001B86 bra.b $1b86 */
    return 0;
L_001BB4:
    r->sr |= 0x0700u;                                                /* 0x001BB4 ori.w #$700, sr */
L_001BB8:
    r->pc = 0x001BB8u;                                               /* 0x001BB8 bra.b $1bb8 */
    return 0;
}
