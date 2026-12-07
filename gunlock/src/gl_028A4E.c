/* ROM 0x028A4E: clamp scroll delta and enqueue 0x028A78 task entry at A5-0x2BA8 */
#include "gl_auto.h"

/* ROM 0x029454: append task/callback entry (A0=fn, A4=data) to list at A5+0xE88 */
static int sGl_029454(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;

    /* 0x029454 movea.l $e88(a5),a1 ; cmpa.l #$40938e,a1 ; bcc.b $29478 */
    a1 = rd32(m, r->a[5] + 0x0E88u);
    r->a[1] = a1;
    if (a1 >= 0x0040938Eu) {
        /* 0x029478 rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x029460..0x029474 */
    wr16(m, r->a[5] + 0x0E8Cu, (uint16_t)(rd16(m, r->a[5] + 0x0E8Cu) + 1u));
    wr16(m, a1, 0xFFFFu);
    wr32(m, a1 + 0x0Cu, r->a[0]);
    wr32(m, a1 + 6u, r->a[4]);
    r->a[1] = a1 + 0x14u;
    wr32(m, r->a[5] + 0x0E88u, r->a[1]);
    /* 0x029478 rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_028A4E(const f3mem_t *m, f3regs_t *r)
{
    int32_t d0s;

    /* 0x028A4E move.l -$294c(a5),d0 ; bmi.b $28a58 */
    d0s = (int32_t)rd32(m, r->a[5] - 0x294Cu);
    if (d0s >= 0) {
        /* 0x028A54 moveq #$0,d0 */
        d0s = 0;
    } else if (d0s < (int32_t)0xFFFFFF00u) {
        /* 0x028A58 cmpi.l #$ffffff00,d0 ; bge.b $28a66 ; move.l #$ffffff00,d0 */
        d0s = (int32_t)0xFFFFFF00u;
    }

    /* 0x028A66 move.l d0,-$2bbc(a5) */
    r->d[0] = (uint32_t)d0s;
    wr32(m, r->a[5] - 0x2BBCu, r->d[0]);
    /* 0x028A6A lea.l -$2ba8(a5),a4 */
    r->a[4] = r->a[5] - 0x2BA8u;
    /* 0x028A6E lea.l $28a78(pc),a0 */
    r->a[0] = 0x00028A78u;
    /* 0x028A72 jmp $29454.l */
    return sGl_029454(m, r);
}
