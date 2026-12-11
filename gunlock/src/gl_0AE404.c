/* ROM 0x0AE404: smooth scroll and 3D camera velocities via 1/64 exponential approach, then update trig table via Gl_02E3AC. */
#include "gl_auto.h"

static uint32_t approach64(const f3mem_t *m, uint32_t target_addr, uint32_t vel_addr, uint32_t pos_addr)
{
    int32_t diff = (int32_t)rd32(m, target_addr) - (int32_t)rd32(m, vel_addr);
    uint32_t vel;
    if (diff != 0) {
        vel = (uint32_t)((int32_t)rd32(m, vel_addr) + (diff >> 6));
        wr32(m, vel_addr, vel);
    } else {
        vel = rd32(m, vel_addr);
    }
    wr32(m, pos_addr, rd32(m, pos_addr) + vel);
    return vel;
}

int Gl_0AE404(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    approach64(m, a4 + 0x74u, a4 + 0x6Cu, 0x004000C0u); /* 0x0AE404..0x0AE418 */
    approach64(m, a4 + 0x70u, a4 + 0x68u, 0x004000C4u); /* 0x0AE41E..0x0AE432 */
    approach64(m, a4 + 0x78u, a5 - 0x2958u, a5 - 0x2968u); /* 0x0AE438..0x0AE44C */
    approach64(m, a4 + 0x7Cu, a5 - 0x2954u, a5 - 0x2964u); /* 0x0AE450..0x0AE464 */
    r->d[0] = approach64(m, a4 + 0x80u, a5 - 0x2950u, a5 - 0x2960u); /* 0x0AE468..0x0AE47C */

    push_long(m, r, 0x000AE486u);                       /* 0x0AE480 jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                      /* 0x0AE486 rts */
    return 0;
}
