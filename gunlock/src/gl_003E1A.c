/* ROM 0x003E1A: Print the test-switch prompt before polling the input ports. */
#include "gl_auto.h"

/* ROM 0x001D58: Copy inline characters into the text layer and align the return PC. */
static void inline_text(const f3mem_t *m, f3regs_t *r, uint32_t start)
{
    push_long(m, r, start);
    r->a[1] = start; /* 0x001D58 */
    for (;;) {
        uint8_t ch = rd8(m, r->a[1]++); /* 0x001D5A */
        r->d[1] = (r->d[1] & ~255u) | ch;
        if (!ch) break; /* 0x001D5C */
        wr16(m, r->a[0], r->d[1]); /* 0x001D5E */
        r->a[0] += 128; /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1]+1) & ~1u; /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]); /* 0x001D6E */
    r->a[7] += 4; /* 0x001D70 */
}

int Gl_003E1A(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1],0x200); /* 0x003E1A */
    inline_text(m,r,0x003E24); /* 0x003E1E */
    /* DATA 0x003E24-0x003E35: PUSH TEST SWITCH and alignment padding */
    r->pc = r->d[0];
    return 0;
}
