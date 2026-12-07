/* ROM 0x0039D4: decode coin and service switch edge states from -$5D8C(A5) and -$5D8A(A5) via 0x003A36 (bits 0/1/4, plus 2/3/5 when -$5D1B(A5) is 1 or 2). */
#include "gl_auto.h"

/* ROM 0x003A36: decode bit D3 of D1/D0 into 2-bit state at (A0). */
static int sGl_003A36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t bit = r->d[3] & 31u;
    uint16_t state = 0u;

    r->a[7] = sp - 12u;                         /* 0x003A36 movem.l d0-d2, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);

    if ((d1 & (1u << bit)) != 0u) {             /* 0x003A3C..0x003A40 */
        state += 1u;
    }
    if ((d0 & (1u << bit)) == 0u) {             /* 0x003A42..0x003A46 */
        state += 2u;
    }
    wr16(m, r->a[0], state);                    /* 0x003A48 move.w d2, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x003A4A movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                          /* 0x003A4E rts */
    return 0;
}

static void call_decode(const f3mem_t *m, f3regs_t *r, uint8_t bit, uint32_t addr, uint32_t ret_pc)
{
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | bit;
    r->a[0] = addr;
    push_long(m, r, ret_pc);
    sGl_003A36(m, r);
}

int Gl_0039D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b3;

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5D8Cu)); /* 0x0039D4..0x0039D6 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5D8Au)); /* 0x0039DA */

    call_decode(m, r, 0u, a5 - 0x5D86u, 0x000039EAu); /* 0x0039DE..0x0039E6 */
    call_decode(m, r, 1u, a5 - 0x5D84u, 0x000039F6u); /* 0x0039EA..0x0039F2 */
    call_decode(m, r, 4u, a5 - 0x5D7Eu, 0x00003A02u); /* 0x0039F6..0x0039FE */

    b3 = (uint8_t)(rd8(m, a5 - 0x5D1Bu) - 1u);  /* 0x003A02..0x003A06 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | b3;
    if (b3 < 2u) {                              /* 0x003A08..0x003A0C cmpi.b #2 ; bcs */
        call_decode(m, r, 2u, a5 - 0x5D82u, 0x00003A1Cu); /* 0x003A10..0x003A18 */
        call_decode(m, r, 3u, a5 - 0x5D80u, 0x00003A28u); /* 0x003A1C..0x003A24 */
        call_decode(m, r, 5u, a5 - 0x5D7Cu, 0x00003A34u); /* 0x003A28..0x003A30 */
    }

    r->a[7] += 4u;                              /* 0x003A0E / 0x003A34 rts */
    return 0;
}
