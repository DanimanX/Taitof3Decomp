/* ROM 0x02D270: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068, or exit if A3+0x5C==0 && D4.w>0x44. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D270(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D29Eu: goto L_02D29E;
    case 0x02D2AAu: goto L_02D2AA;
    case 0x02D2D2u: goto L_02D2D2;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02D276u);                           /* 0x02D270 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D48A;                      /* 0x02D276 beq.w $2d48a */
L_02D27A:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) goto L_02D2AE;               /* 0x02D27A tst.w $5c(a3) ; 0x02D27E beq.w $2d2ae */
    if ((uint16_t)r->d[2] > 0x5Eu) goto L_02D28E;                    /* 0x02D282 cmpi.w #$5e, d2 ; 0x02D286 bhi.b $2d28e */
    if ((int16_t)r->d[3] <= 0x54) goto L_02D2A0;                     /* 0x02D288 cmpi.w #$54, d3 ; 0x02D28C ble.b $2d2a0 */
L_02D28E:
    CALL(Kk_02A770, 0x02A770u, 0x02D294u);                           /* 0x02D28E jsr $2a770.l */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02D294 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02D29Eu);                           /* 0x02D298 jsr $2a8a2.l */
L_02D29E:
    goto L_02D27A;                                                   /* 0x02D29E bra.b $2d27a */
L_02D2A0:
    r->d[0] = set_word(r->d[0], 0x34u);                              /* 0x02D2A0 move.w #$34, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D2AAu);                           /* 0x02D2A4 jsr $2a96a.l */
L_02D2AA:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D2AA bra.w $2c068 */
L_02D2AE:
    if ((int16_t)r->d[4] > 0x44) { r->pc = 0x02C068u; return 0; }    /* 0x02D2AE cmpi.w #$44, d4 ; 0x02D2B2 bgt.w $2c068 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02D2B6 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02D2C6;          /* 0x02D2BA btst.b #$0, $c(a2) ; 0x02D2C0 beq.b $2d2c6 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02D2C2 move.b #$f7, d0 */
L_02D2C6:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02D2C6 swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                 /* 0x02D2C8 move.w #$8, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02D2D2u);                           /* 0x02D2CC jsr $2a902.l */
L_02D2D2:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D2D2 bra.w $2c068 */
L_02D48A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02D48A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02D48E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02D49Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02D490 move.w $2d49a(pc, d0.w), $11e(a2) */
    r->pc = 0x02C068u; return 0;                                     /* 0x02D496 bra.w $2c068 */
}
