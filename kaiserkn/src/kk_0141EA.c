/* ROM 0x0141EA: call Kk_006A32; if bit 5 of A2+1 is set, clear it and exit to 0x013A98, else continue into Kk_014200 (exits at 0x005BE8). */
#include "kk_auto.h"

int Kk_0141EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t flags;

    push_long(m, r, 0x000141EEu);                                  /* 0x0141EA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }
    flags = rd8(m, a2 + 1u);
    if ((flags & 0x20u) != 0u) {                                   /* 0x0141EE..0x0141F4 btst.b #$5, $1(a2) ; beq.b $14200 */
        wr8(m, a2 + 1u, (uint8_t)(flags & ~0x20u));                /* 0x0141F6 bclr.b #$5, $1(a2) */
        r->pc = 0x00013A98u;                                       /* 0x0141FC bra.w $13a98 (stack untouched) */
        return 0;
    }
    if (Kk_014200(m, r) < 0) {                                     /* 0x014200 fallthrough */
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */
    r->pc = 0x00005BE8u;                                           /* Kk_014200 exits at 0x005BE8 jmp (a0) */
    return 0;
}
