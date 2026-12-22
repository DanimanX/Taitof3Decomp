/* ROM 0x02D37A: AI aggressiveness check via Kk_02AE04; on miss update A2+0x11E from difficulty table 0x02D49A and exit to 0x02C068. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D37A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D3B0u: goto L_02D3B0;
    case 0x02D3BCu: goto L_02D3BC;
    case 0x02D3CAu: goto L_02D3CA;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02D380u);                           /* 0x02D37A jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D48A;                      /* 0x02D380 beq.w $2d48a */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02D3B4;               /* 0x02D384 tst.w $1a(a3) ; 0x02D388 bne.b $2d3b4 */
    if ((int32_t)r->d[6] < 0) goto L_02D3C0;                         /* 0x02D38A tst.l d6 ; 0x02D38C bmi.b $2d3c0 */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_02D3C0;                 /* 0x02D38E btst.b #$1a, d6 ; 0x02D392 bne.b $2d3c0 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02D394 move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02D3A4;          /* 0x02D398 btst.b #$0, $c(a2) ; 0x02D39E beq.b $2d3a4 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02D3A0 move.b #$fb, d0 */
L_02D3A4:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02D3A4 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x02D3A6 move.w #$9, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02D3B0u);                           /* 0x02D3AA jsr $2a902.l */
L_02D3B0:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D3B0 bra.w $2c068 */
L_02D3B4:
    r->d[0] = 6u;                                                    /* 0x02D3B4 moveq #$6, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02D3BCu);                           /* 0x02D3B6 jsr $2aa3c.l */
L_02D3BC:
    r->pc = 0x02C068u; return 0;                                     /* 0x02D3BC bra.w $2c068 */
L_02D3C0:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02D3C0 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02D3CAu);                           /* 0x02D3C4 jsr $2a8a2.l */
L_02D3CA:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02D3CA tst.l d6 ; 0x02D3CC bpl.w $2c068 */
    goto L_02D3C0;                                                   /* 0x02D3D0 bra.b $2d3c0 */
L_02D48A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02D48A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02D48E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02D49Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02D490 move.w $2d49a(pc, d0.w), $11e(a2) */
    r->pc = 0x02C068u; return 0;                                     /* 0x02D496 bra.w $2c068 */
}
