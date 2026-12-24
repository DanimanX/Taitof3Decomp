/* ROM 0x00434C: end of a match: count the win of the human player(s), then stop the tasks 0xC, 0xD (0x004388). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_00434C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x004376u) goto L_004376;
    r->a[0] = r->a[5] + 0x31CCu;                                     /* 0x00434C lea.l $31cc(a5), a0 */
    r->a[1] = r->a[5] + 0x33CCu;                                     /* 0x004350 lea.l $33cc(a5), a1 */
    if (rd8(m, r->a[5] + 0x139Bu) == 0u) goto L_00435E;              /* 0x004354 tst.b $139b(a5) ; 0x004358 beq.b $435e */
    wr32(m, r->a[0] + 0xE0u, rd32(m, r->a[0] + 0xE0u) + 1u);         /* 0x00435A addq.l #$1, $e0(a0) */
L_00435E:
    if (rd8(m, r->a[5] + 0x139Cu) == 0u) goto L_004368;              /* 0x00435E tst.b $139c(a5) ; 0x004362 beq.b $4368 */
    wr32(m, r->a[1] + 0xE0u, rd32(m, r->a[1] + 0xE0u) + 1u);         /* 0x004364 addq.l #$1, $e0(a1) */
L_004368:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[5] + 0x139Eu))); /* 0x004368 move.b $139e(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] + rd8(m, r->a[5] + 0x13A0u))); /* 0x00436C add.b $13a0(a5), d0 */
    if ((uint8_t)r->d[0] != 0u) goto L_004376;                       /* 0x004370 bne.b $4376 */
    wr8(m, r->a[5] + 0x13CFu, 0u);                                   /* 0x004372 sf.b $13cf(a5) */
L_004376:
    wr8(m, r->a[5] - 0x7EA0u, 0u);                                   /* 0x004376 sf.b -$7ea0(a5) */
    wr16(m, r->a[5] + 0x13BEu, rd16(m, r->a[5] + 0x13C0u));          /* 0x00437A move.w $13c0(a5), $13be(a5) */
    push_word(m, r, 0xCu);                                           /* 0x004380 move.w #$c, -(a7) */
    CALL(Kk_000B56, 0x000B56u, 0x004388u);                           /* 0x004384 jsr $b56.w */
    r->pc = 0x004388u; return 0;
}
