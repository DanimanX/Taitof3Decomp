/* ROM 0x03F4AC: idle/kill task segment; if A5+0x45B8 == 0 kill current task via 0x000CFE (exiting to scheduler 0x000A92), else loop yielding 1 frame via jsr $A86. */
#include "kk_auto.h"

/* ROM 0x000CFE: free the current task slot and go to the scheduler. */
static int kill_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                     /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                                /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_03F4AC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0003F4ACu: goto L_03F4AC;
    case 0x0003F4BEu: goto L_03F4BE;
    default: return -1;
    }

L_03F4AC:
    if (rd8(m, r->a[5] + 0x45B8u) != 0u) goto L_03F4B6;                 /* 0x03F4AC tst.b $45b8(a5); 0x03F4B0 bne $3f4b6 */
    push_long(m, r, 0x0003F4B6u); return kill_task(m, r);                /* 0x03F4B2 jsr $cfe.w */
L_03F4B6:
    push_word(m, r, 0x0001u);                                           /* 0x03F4B6 move.w #$1,-(a7) */
    push_long(m, r, 0x0003F4BEu); r->pc = 0x00000A86u; return 0;        /* 0x03F4BA jsr $a86.w */
L_03F4BE:
    r->a[7] += 2u;                                                      /* 0x03F4BE addq.l #2,a7 */
    goto L_03F4B6;                                                      /* 0x03F4C0 bra $3f4b6 */
}
