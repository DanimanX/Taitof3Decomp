/* ROM 0x001E3A: debug menu item "speed": the joystick chooses A5-0x1E42 (0 to 6, set by 0x001E94), a button leaves. */
#include "kk_auto.h"
int Kk_001E94(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_001E3A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x001E46u: goto L_001E46;          /* part (0x001E4A: after reading the ports) */
    case 0x001E4Au: goto L_001E4A;          /* part (0x001E4A: after reading the ports) */
    default: break;
    }
    CALL(Kk_0025DA, 0x0025DAu, 0x001E3Eu);                           /* 0x001E3A jsr $25da.w */
    CALL(Kk_001E94, 0x001E94u, 0x001E42u);                           /* 0x001E3E jsr $1e94(pc) */
L_001E42:
    push_long(m, r, 0x001E46u);                                      /* 0x001E42 jsr $1bdc(pc) */
    r->pc = 0x001BDCu;
    return 0;
L_001E46:
    CALL(Kk_0008C0, 0x0008C0u, 0x001E4Au);                           /* 0x001E46 jsr $8c0.w */
L_001E4A:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[5] + 0x138Bu))); /* 0x001E4A move.b $138b(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)~r->d[0]);                  /* 0x001E4E not.b d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & rd8(m, r->a[5] + 0x138Au))); /* 0x001E50 and.b $138a(a5), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[0]);                   /* 0x001E54 move.b d0, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xAu));          /* 0x001E56 andi.b #$a, d1 */
    if ((uint8_t)r->d[1] != 0u) goto L_001E70;                       /* 0x001E5A bne.b $1e70 */
    r->d[1] = set_byte(r->d[1], (uint8_t)r->d[0]);                   /* 0x001E5C move.b d0, d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 5u));            /* 0x001E5E andi.b #$5, d1 */
    if ((uint8_t)r->d[1] != 0u) goto L_001E82;                       /* 0x001E62 bne.b $1e82 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0x70u));         /* 0x001E64 andi.b #$70, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_001E42;                       /* 0x001E68 beq.b $1e42 */
    CALL(Kk_0025DA, 0x0025DAu, 0x001E6Eu);                           /* 0x001E6A jsr $25da.w */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001E6E rts */
    r->a[7] += 4u;
    return 0;
L_001E70:
    wr16(m, r->a[5] - 0x1E42u, rd16(m, r->a[5] - 0x1E42u) + 1u);     /* 0x001E70 addq.w #$1, -$1e42(a5) */
    if ((int16_t)rd16(m, r->a[5] - 0x1E42u) <= 6) goto L_001E8E;     /* 0x001E74 cmpi.w #$6, -$1e42(a5) ; 0x001E7A ble.b $1e8e */
    wr16(m, r->a[5] - 0x1E42u, 0u);                                  /* 0x001E7C clr.w -$1e42(a5) */
    goto L_001E8E;                                                   /* 0x001E80 bra.b $1e8e */
L_001E82:
    wr16(m, r->a[5] - 0x1E42u, rd16(m, r->a[5] - 0x1E42u) - 1u);     /* 0x001E82 subq.w #$1, -$1e42(a5) */
    if ((int16_t)rd16(m, r->a[5] - 0x1E42u) >= 0) goto L_001E8E;     /* 0x001E86 bpl.b $1e8e */
    wr16(m, r->a[5] - 0x1E42u, 6u);                                  /* 0x001E88 move.w #$6, -$1e42(a5) */
L_001E8E:
    CALL(Kk_001E94, 0x001E94u, 0x001E92u);                           /* 0x001E8E jsr $1e94(pc) */
    goto L_001E42;                                                   /* 0x001E92 bra.b $1e42 */
}
