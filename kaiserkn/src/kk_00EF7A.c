/* ROM 0x00EF7A: move of the character with the table at 0x00EE64, number 6: on the ground it calls 0x00EEF0 first; goes on at 0x0058CC. */
#include "kk_auto.h"

int Kk_00EF7A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (r->pc == 0x00EF86u) goto L_00EF86;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_00EF86;                     /* 0x00EF7A..0x00EF80 btst.b #$7, $0(a2) ; bne.b $ef86 */
    push_long(m, r, 0x00EF86u);                                        /* 0x00EF82 jsr $eef0(pc) */
    if (Kk_00EEF0(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */
L_00EF86:
    r->pc = 0x0058CCu; return 0;                                       /* 0x00EF86 jmp $58cc.w */
}
