/* ROM 0x02D410: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068, or exit to 0x02C068 if A3+0x5C != 0xE. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D410(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02D48Au: goto L_02D48A;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D432u: goto L_02D432;
    case 0x02D43Eu: goto L_02D43E;
    case 0x02D442u: goto L_02D442;          /* entered by a branch from another fragment */
    case 0x02D46Cu: goto L_02D46C;
    case 0x02D486u: goto L_02D486;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02D416u);                           /* 0x02D410 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D48A;                      /* 0x02D416 beq.b $2d48a */
L_02D418:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xEu) { r->pc = 0x02C068u; return 0; } /* 0x02D418 cmpi.w #$e, $5c(a3) ; 0x02D41E bne.w $2c068 */
    if ((uint16_t)r->d[2] <= 0x88u) goto L_02D434;                   /* 0x02D422 cmpi.w #$88, d2 ; 0x02D426 bls.b $2d434 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02D428 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02D432u);                           /* 0x02D42C jsr $2a8a2.l */
L_02D432:
    goto L_02D418;                                                   /* 0x02D432 bra.b $2d418 */
L_02D434:
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02D434 move.w #$3c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D43Eu);                           /* 0x02D438 jsr $2a96a.l */
L_02D43E:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D43E bra.w $2c068 */
L_02D442:
    CALL(Kk_02AE04, 0x02AE04u, 0x02D448u);                           /* 0x02D442 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D48A;                      /* 0x02D448 beq.b $2d48a */
L_02D44A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));           /* 0x02D44A move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xEAu));        /* 0x02D44E addi.w #$ea, d0 */
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[3] + 0x18u)) goto L_02D46E; /* 0x02D452 cmp.w $18(a3), d0 ; 0x02D456 ble.b $2d46e */
L_02D458:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) { r->pc = 0x02C068u; return 0; } /* 0x02D458 cmpi.w #$f, $5c(a3) ; 0x02D45E bne.w $2c068 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02D462 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02D46Cu);                           /* 0x02D466 jsr $2a8a2.l */
L_02D46C:
    goto L_02D44A;                                                   /* 0x02D46C bra.b $2d44a */
L_02D46E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));           /* 0x02D46E move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xECu));        /* 0x02D472 addi.w #$ec, d0 */
    if ((int16_t)r->d[0] < (int16_t)rd16(m, r->a[3] + 0x18u)) goto L_02D458; /* 0x02D476 cmp.w $18(a3), d0 ; 0x02D47A blt.b $2d458 */
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x02D47C move.w #$3c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D486u);                           /* 0x02D480 jsr $2a96a.l */
L_02D486:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D486 bra.w $2c068 */
L_02D48A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02D48A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02D48E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02D49Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02D490 move.w $2d49a(pc, d0.w), $11e(a2) */
    r->pc = 0x02C068u; return 0;                                     /* 0x02D496 bra.w $2c068 */
}
