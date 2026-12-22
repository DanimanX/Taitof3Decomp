/* ROM 0x02C3B6: pop return address into A4, pick sound/action ID (0x43 or 0x38..0x3A) using A5+0x1398/0x13A6, A2+0x60 and RNG (0x001FFA), call Kk_02A96A, and jump to A4. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C3B6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C3E4u: goto L_02C3E4;
    case 0x02C3FEu: goto L_02C3FE;
    default: break;
    }
    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02C3B6 movem.l (a7)+, a4 */
    r->a[7] += 4u;
L_02C3BA:
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_02C3E6;        /* 0x02C3BA tst.b $1398(a5) ; 0x02C3BE bgt.b $2c3e6 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_02C3E6;             /* 0x02C3C0 cmpi.w #$1, $13a6(a5) ; 0x02C3C6 beq.b $2c3e6 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_02C3E6;     /* 0x02C3C8 cmpi.w #$22, $60(a2) ; 0x02C3CE bgt.b $2c3e6 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02C3D4u);                           /* 0x02C3D0 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x02C3D4 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02C3E6;                      /* 0x02C3D8 bne.b $2c3e6 */
    r->d[0] = set_word(r->d[0], 0x43u);                              /* 0x02C3DA move.w #$43, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C3E4u);                           /* 0x02C3DE jsr $2a96a.l */
L_02C3E4:
    r->pc = r->a[4];                                                 /* 0x02C3E4 jmp (a4) */
    return 0;
L_02C3E6:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C3EAu);                           /* 0x02C3E6 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C3EA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 3u) goto L_02C3BA;                      /* 0x02C3EE cmpi.w #$3, d0 ; 0x02C3F2 beq.b $2c3ba */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x38u));        /* 0x02C3F4 addi.w #$38, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C3FEu);                           /* 0x02C3F8 jsr $2a96a.l */
L_02C3FE:
    r->pc = r->a[4];                                                 /* 0x02C3FE jmp (a4) */
    return 0;
}
