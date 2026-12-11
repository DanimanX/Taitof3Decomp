/* ROM 0x0400FA: gate the 0x040104 transition on the vertical velocity: when the
 * +0x8(A4) speed is already at/below -0x1c00 skip the retime block and go
 * straight to the 0x040122 re-aim, otherwise run 0x040104's block first. Both
 * paths continue at 0x040122:
 *
 *   0400FA  cmpi.l #$ffffe400, $8(a4) ; bmi.b $40122
 *   040104  move.l #$40176,$4(a4) ; move.w #$10,$88(a4) ; asr.l #3,$64(a4) ;
 *           move.w #$4000,$60(a4)
 *   040122  moveq #0,d6 ; move.b $38(a4),d6 ; move.l $64(a4),d2 ;
 *           jsr $40942 ; jmp $409ba
 */
#include "gl_auto.h"

int Gl_0400FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0400FA cmpi.l #$ffffe400, $8(a4) ; 0x040102 bmi.b $40122 */
    if ((int32_t)rd32(m, a4 + 0x0008u) >= (int32_t)0xFFFFE400u) {
        /* 0x040104 move.l #$40176, $4(a4) */
        wr32(m, a4 + 0x0004u, 0x00040176u);
        /* 0x04010C move.w #$10, $88(a4) */
        wr16(m, a4 + 0x0088u, 0x0010u);
        /* 0x040112 move.l $64(a4), d0 ; 0x040116 asr.l #$3, d0 ; 0x040118 move.l d0, $64(a4) */
        r->d[0] = rd32(m, a4 + 0x0064u);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);
        wr32(m, a4 + 0x0064u, r->d[0]);
        /* 0x04011C move.w #$4000, $60(a4) */
        wr16(m, a4 + 0x0060u, 0x4000u);
    }

    /* 0x040122 moveq #$0, d6 ; 0x040124 move.b $38(a4), d6 */
    r->d[6] = 0u;
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    /* 0x040128 move.l $64(a4), d2 */
    r->d[2] = rd32(m, a4 + 0x0064u);
    /* 0x04012C jsr $40942(pc) */
    push_long(m, r, 0x00040130u);
    Gl_040942(m, r);
    /* 0x040130 jmp $409ba(pc) */
    return Gl_0409BA(m, r);
}
