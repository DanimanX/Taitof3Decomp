/* ROM 0x068788, 0x068798, 0x0687A4, 0x0687B4, 0x0687C0, 0x0687D2: move one sprite script (0x05FB8A) of the letter scene. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

int Kk_068788(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x068788u: goto L_068788;
    case 0x068798u: goto L_068798;
    case 0x0687A4u: goto L_0687A4;
    case 0x0687B4u: goto L_0687B4;
    case 0x0687C0u: goto L_0687C0;
    case 0x0687D2u: goto L_0687D2;
    default: return -1;
    }

L_068788:
    r->d[0] = 0x00000007u;                                          /* 0x068788 moveq #$7, d0 */
    r->d[1] = set_byte(r->d[1], 0xFFu);                             /* 0x06878A move.b #$ff, d1 */
    r->d[4] = 0x00000002u;                                          /* 0x06878E moveq #$2, d4 */
    if (call(m, r, 0x00068796u, Kk_05FB8A) < 0) return -1;          /* 0x068790 jsr $5fb8a.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x068796 rts */
L_068798:
    r->d[0] = 0x00000006u;                                          /* 0x068798 moveq #$6, d0 */
    r->d[4] = 0x00000000u;                                          /* 0x06879A moveq #$0, d4 */
    if (call(m, r, 0x000687A2u, Kk_05FB8A) < 0) return -1;          /* 0x06879C jsr $5fb8a.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x0687A2 rts */
L_0687A4:
    r->d[0] = 0x0004006Au;                                          /* 0x0687A4 move.l #$4006a, d0 */
    r->d[1] = 0x00000004u;                                          /* 0x0687AA moveq #$4, d1 */
    if (call(m, r, 0x000687B2u, Kk_05FB8A) < 0) return -1;          /* 0x0687AC jsr $5fb8a.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x0687B2 rts */
L_0687B4:
    r->d[0] = 0x0000006Bu;                                          /* 0x0687B4 moveq #$6b, d0 */
    r->d[1] = 0x00000004u;                                          /* 0x0687B6 moveq #$4, d1 */
    if (call(m, r, 0x000687BEu, Kk_05FB8A) < 0) return -1;          /* 0x0687B8 jsr $5fb8a.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x0687BE rts */
L_0687C0:
    r->d[0] = 0x0005006Du;                                          /* 0x0687C0 move.l #$5006d, d0 */
    r->d[1] = set_word(r->d[1], 0x0008u);                           /* 0x0687C6 move.w #$8, d1 */
    if (call(m, r, 0x000687D0u, Kk_05FB8A) < 0) return -1;          /* 0x0687CA jsr $5fb8a.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x0687D0 rts */
L_0687D2:
    r->d[0] = 0x00010005u;                                          /* 0x0687D2 move.l #$10005, d0 */
    r->d[1] = set_word(r->d[1], 0x0001u);                           /* 0x0687D8 move.w #$1, d1 */
    if (call(m, r, 0x000687E2u, Kk_05FB8A) < 0) return -1;          /* 0x0687DC jsr $5fb8a.l */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x0687E2 rts */
}
