/* ROM 0x0641F0: palette transfer task body: set bit 5 of A5+0x67C2, queue the job D0=0x83A0001F D1=0x40060030 A0=0x0A2740 via Kk_0028AA, wait for the queue via 0x0028A2 (yielding at 0x000A86), then kill the task via 0x000CFE. */
#include "kk_auto.h"

/* ROM 0x0028A2: wait until the job count at A5-0x48E is zero, yielding 1 frame at a time via 0x000A86. */
static int sKk_0028A2(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x048Eu) != 0u) {                        /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898 */
        push_word(m, r, 1u);                                       /* 0x002898 move.w #$1,-(a7) */
        push_long(m, r, 0x000028A0u);                              /* 0x00289C jsr $a86.w */
        r->pc = 0x00000A86u;
        return 1;
    }
    r->a[7] += 4u;                                                 /* 0x0028A8 rts (not run in this copy, not counted here: validated in another file) */
    return 0;
}

int Kk_0641F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000641F0u:
        goto L_0641F0;
    case 0x00064218u:                                              /* back from the wait at 0x0028A2 */
        goto L_064218;
    default:
        return -1;
    }

L_0641F0:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u)); /* 0x0641F0 bset.b #$5,$67c2(a5) */
    r->d[0] = 0x83A0001Fu;                                         /* 0x0641F6 move.l #$83a0001f,d0 */
    r->d[1] = 0x40060030u;                                         /* 0x0641FC move.l #$40060030,d1 */
    r->a[0] = 0x000A2000u;                                         /* 0x064202 lea.l $a2000.l,a0 */
    r->a[0] += 0x0740u;                                            /* 0x064208 adda.w #$740,a0 */
    push_long(m, r, 0x00064212u);                                  /* 0x06420C jsr $28aa.l */
    if (Kk_0028AA(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00064218u);                                  /* 0x064212 jsr $28a2.l */
    if (sKk_0028A2(m, r) != 0) {
        return 0;
    }

L_064218:
    push_long(m, r, 0x0006421Cu);                                  /* 0x064218 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                           /* 0x000D08 bra.w $a92 */
    return 0;
}
