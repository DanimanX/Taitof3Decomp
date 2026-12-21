/* ROM 0x0327A4: CPU fighter AI action (row handler of the 0x031B64 picker): play action $1F
 * through 0x02A96A, then, unless D6 bit 31 is set or D2 > $64, follow up at random with
 * actions $1D + $F / $F / nothing; clear $138(A2) and go back to the AI loop 0x030FBC.
 * Task body: each 0x02A96A yields via 0x000A86, so it is verified by segments. */
#include "kk_auto.h"

/* ROM 0x001FF4: two PRNG steps, D0 = step1:step2. */
static int rng_1ff4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) != 0)
        return -1;
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* 0x001FFA .. rts */
}

/* move.w #code,d0 ; jsr $2a96a.l : runs to the first yield at 0x000A86 */
static int call_2a96a(const f3mem_t *m, f3regs_t *r, uint16_t code, uint32_t ret)
{
    r->d[0] = (r->d[0] & 0xFFFF0000u) | code;
    push_long(m, r, ret);
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}

int Kk_0327A4(const f3mem_t *m, f3regs_t *r)
{
    int8_t rnd;

    switch (r->pc) {
    case 0x0327A4u: goto L_0327A4;
    case 0x0327AEu: goto L_0327AE;
    case 0x0327BEu: goto L_0327BE;
    case 0x0327D4u: goto L_0327D4;
    case 0x0327DEu: goto L_0327DE;
    default: return -1;
    }

L_0327A4:
    return call_2a96a(m, r, 0x001Fu, 0x000327AEu);                 /* 0x0327A4 move.w #$1f, d0 ; 0x0327A8 jsr $2a96a.l */

L_0327AE:
    if (r->d[6] & 0x80000000u)                                     /* 0x0327AE btst #$1f, d6 ; 0x0327B2 bne.w $30fbc */
        goto L_exit;
    if ((uint16_t)r->d[2] > 0x0064u)                               /* 0x0327B6 cmpi.w #$64, d2 ; 0x0327BA bhi.w $327de */
        goto L_0327DE;

L_0327BE:
    push_long(m, r, 0x000327C2u);                                  /* 0x0327BE jsr $1ff4.w */
    if (rng_1ff4(m, r) < 0)
        return -1;
    rnd = (int8_t)(uint8_t)r->d[0];                                /* 0x0327C2 tst.b d0 */
    if (rnd < 0)                                                   /* 0x0327C4 bmi.b $327d4 */
        goto L_0327D4;
    if (rnd != 0)                                                  /* 0x0327C6 beq.b $327ca ; 0x0327C8 bra.b $327de */
        goto L_0327DE;
    return call_2a96a(m, r, 0x001Du, 0x000327D4u);                 /* 0x0327CA move.w #$1d, d0 ; 0x0327CE jsr $2a96a.l */

L_0327D4:
    return call_2a96a(m, r, 0x000Fu, 0x000327DEu);                 /* 0x0327D4 move.w #$f, d0 ; 0x0327D8 jsr $2a96a.l */

L_0327DE:
    wr16(m, r->a[2] + 0x138u, 0u);                                 /* 0x0327DE clr.w $138(a2) */

L_exit:
    r->pc = 0x030FBCu;                                             /* 0x0327E2 bra.w $30fbc */
    return 0;
}
