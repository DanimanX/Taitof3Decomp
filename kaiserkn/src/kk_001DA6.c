/* ROM 0x001DA6: debug menu item "hit display": the joystick steps the mode A5+0x4486 (0 to 3, shown by 0x001DE6), a button leaves. */
#include "kk_auto.h"
int Kk_001DE6(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_001DA6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x001DAEu: goto L_001DAE;          /* part (0x001DB8: after reading the ports) */
    case 0x001DB2u: goto L_001DB2;          /* part (0x001DB8: after reading the ports) */
    case 0x001DB8u: goto L_001DB8;          /* part (0x001DB8: after reading the ports) */
    default: break;
    }
    CALL(Kk_0025DA, 0x0025DAu, 0x001DAAu);                           /* 0x001DA6 jsr $25da.w */
    CALL(Kk_001DE6, 0x001DE6u, 0x001DAEu);                           /* 0x001DAA jsr $1de6(pc) */
L_001DAE:
    push_long(m, r, 0x001DB2u);                                      /* 0x001DAE jsr $1bdc(pc) */
    r->pc = 0x001BDCu;
    return 0;
L_001DB2:
    CALL(Kk_0008C0, 0x0008C0u, 0x001DB8u);                           /* 0x001DB2 jsr $8c0.l */
L_001DB8:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[5] + 0x138Bu))); /* 0x001DB8 move.b $138b(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)~r->d[0]);                  /* 0x001DBC not.b d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & rd8(m, r->a[5] + 0x138Au))); /* 0x001DBE and.b $138a(a5), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[0]);                   /* 0x001DC2 move.b d0, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x001DC4 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] != 0u) goto L_001DD8;                       /* 0x001DC8 bne.b $1dd8 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0x70u));         /* 0x001DCA andi.b #$70, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_001DAE;                       /* 0x001DCE beq.b $1dae */
    CALL(Kk_0025DA, 0x0025DAu, 0x001DD6u);                           /* 0x001DD0 jsr $25da.l */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001DD6 rts */
    r->a[7] += 4u;
    return 0;
L_001DD8:
    wr8(m, r->a[5] + 0x4486u, rd8(m, r->a[5] + 0x4486u) + 1u);       /* 0x001DD8 addq.b #$1, $4486(a5) */
    wr8(m, r->a[5] + 0x4486u, rd8(m, r->a[5] + 0x4486u) & 3u);       /* 0x001DDC andi.b #$3, $4486(a5) */
    push_long(m, r, 0x001DAEu);                                      /* 0x001DE2 pea.l $1dae(pc) */
    r->pc = 0x001DE6u; if (Kk_001DE6(m, r) < 0) return -1; goto L_001DAE;
}
