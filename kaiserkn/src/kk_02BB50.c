/* ROM 0x02BB50: AI aggressiveness check via Kk_02AE04 (cooldown from 0x02C02A on miss), then Kk_02A770 and exit to 0x02AE64 when A3+0x5C != 2. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02BB50(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02BB7Cu: goto L_02BB7C;
    case 0x02BB8Cu: goto L_02BB8C;
    case 0x02BBACu: goto L_02BBAC;
    case 0x02BBBAu: goto L_02BBBA;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02BB56u);                           /* 0x02BB50 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C01A;                      /* 0x02BB56 beq.w $2c01a */
    CALL(Kk_02A770, 0x02A770u, 0x02BB60u);                           /* 0x02BB5A jsr $2a770.l */
L_02BB60:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) { r->pc = 0x02AE64u; return 0; } /* 0x02BB60 cmpi.w #$2, $5c(a3) ; 0x02BB66 bne.w $2ae64 */
    if ((uint16_t)r->d[2] <= 0x44u) goto L_02BB7E;                   /* 0x02BB6A cmpi.w #$44, d2 ; 0x02BB6E bls.b $2bb7e */
    wr16(m, r->a[2] + 0x58u, 1u);                                    /* 0x02BB70 move.w #$1, $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02BB7Cu);                           /* 0x02BB76 jsr $2a8a2.l */
L_02BB7C:
    goto L_02BB60;                                                   /* 0x02BB7C bra.b $2bb60 */
L_02BB7E:
    if ((int32_t)r->d[6] >= 0) goto L_02BB8E;                        /* 0x02BB7E tst.l d6 ; 0x02BB80 bpl.b $2bb8e */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02BB82 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02BB8Cu);                           /* 0x02BB86 jsr $2a8a2.l */
L_02BB8C:
    goto L_02BB7E;                                                   /* 0x02BB8C bra.b $2bb7e */
L_02BB8E:
    r->d[0] = 0u;                                                    /* 0x02BB8E moveq #$0, d0 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02BB90 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02BBA0;          /* 0x02BB94 btst.b #$0, $c(a2) ; 0x02BB9A beq.b $2bba0 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02BB9C move.b #$f7, d0 */
L_02BBA0:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02BBA0 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x02BBA2 move.w #$9, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02BBACu);                           /* 0x02BBA6 jsr $2a902.l */
L_02BBAC:
    if (r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }              /* 0x02BBAC beq.w $2ae64 */
    r->d[0] = set_word(r->d[0], 6u);                                 /* 0x02BBB0 move.w #$6, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02BBBAu);                           /* 0x02BBB4 jsr $2aa3c.l */
L_02BBBA:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BBBA bra.w $2ae64 */
L_02C01A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C01A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C01E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02C02Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C020 move.w $2c02a(pc, d0.w), $11e(a2) */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C026 bra.w $2ae64 */
}
