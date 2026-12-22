/* ROM 0x008714: test menu: print "WRITING", load the default settings. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x009424: leave a menu item: drop its frame, then clear the box (0x00942A) */
static int sub_009424(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] = r->a[6];                                               /* 0x009424 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);                                      /* 0x009426 movem.l (a7)+, d2-d7/a0-a2 */
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    { uint32_t ret = rd32(m, r->a[7]); if (Kk_00942A(m, r) < 0) return -1; r->pc = ret; }
    return 0;
}

int Kk_008714(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x61C8B0u;                                             /* 0x008714 lea.l $61c8b0.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8700u);                            /* 0x00871A move.w #$8700, d6 */
    print_text(m, r, 0x008722u);                              /* DATA 0x008722-0x008729: inline text "WRITING" read by 0x0022B2 */ /* 0x00871E jsr $22b2.w */
    CALL(Kk_00C1F2, 0x00C1F2u, 0x008730u);                           /* 0x00872A jsr $c1f2.l */
    r->a[0] = 0x61C39Au;                                             /* 0x008730 lea.l $61c39a.l, a0 */
    print_text(m, r, 0x00873Au);                              /* DATA 0x00873A-0x00873D: inline text "  " read by 0x0022B2 */ /* 0x008736 jsr $22b2.w */
    r->pc = 0x009424u; return sub_009424(m, r);                       /* 0x00873E jmp $9424(pc) */
}
