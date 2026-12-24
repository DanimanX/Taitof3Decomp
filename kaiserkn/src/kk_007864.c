/* ROM 0x007882: shared part, also translated in this file */
/* ROM 0x007864: shared routine (was private in 14 files) */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }
int Kk_00798C(const f3mem_t *m, f3regs_t *r);

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x007864: charge command with the bits of "down" (D1 = 1) and "up" (D2 = 0): shared part 0x007882 */
int Kk_007864(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 1u;                                                    /* 0x007864 moveq #$1, d1 */
    r->d[2] = 0u;                                                    /* 0x007866 moveq #$0, d2 */
    goto L_007882;                                                   /* 0x007868 bra.b $7882 */
L_007882:
    if ((rd8(m, r->a[2] + 2u) & 0x80u) != 0u) goto L_0078BC;         /* 0x007882 btst.b #$7, $2(a2) ; 0x007888 bne.b $78bc */
    r->d[4] = set_word(r->d[4], 7u);                                 /* 0x00788A move.w #$7, d4 */
    r->a[0] = rd32(m, r->a[2] + 0x70u);                              /* 0x00788E movea.l $70(a2), a0 */
L_007892:
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[0])));         /* 0x007892 move.b (a0), d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)~r->d[3]);                  /* 0x007894 not.b d3 */
    if (((r->d[3] >> (r->d[2] & 31u)) & 1u) != 0u) goto L_0078A2;    /* 0x007896 btst.l d2, d3 ; 0x007898 bne.b $78a2 */
    r->a[0] += 1u;                                                   /* 0x00789A addq.w #$1, a0 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));           /* 0x00789C dbra d4, $7892 */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_007892;
    goto L_0078BC;                                                   /* 0x0078A0 bra.b $78bc */
L_0078A2:
    r->a[0] += 10u;                                                  /* 0x0078A2 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xAu));         /* 0x0078A6 subi.w #$a, d0 */
L_0078AA:
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[0])));         /* 0x0078AA move.b (a0), d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)~r->d[3]);                  /* 0x0078AC not.b d3 */
    if (((r->d[3] >> (r->d[1] & 31u)) & 1u) == 0u) goto L_0078BC;    /* 0x0078AE btst.l d1, d3 ; 0x0078B0 beq.b $78bc */
    r->a[0] += 1u;                                                   /* 0x0078B2 addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0078B4 dbra d0, $78aa */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0078AA;
    r->d[0] = 1u;                                                    /* 0x0078B8 moveq #$1, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0078BA rts */
    r->a[7] += 4u;
    return 0;
L_0078BC:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x0078BC moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0078BE rts */
    r->a[7] += 4u;
    return 0;
}
