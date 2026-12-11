/* ROM 0x067DAC: Flag arrival when the active object is within both target bounds. */
#include "gl_auto.h"

int Gl_067DAC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[4];
    uint16_t extend = r->sr & 0x10u;

    if (rd16(m, object + 0x80u) != 0u) {                             /* 0x067DAC..067DB0 */
        r->a[3] = object + 0x90u;                                    /* 0x067DB2 */
        uint32_t y = (uint32_t)((int32_t)rd32(m, r->a[3] + 8u) >> 8); /* 0x067DB6..067DBA */
        uint32_t target_y = rd32(m, object + 0x7Cu);
        uint32_t dy = y - target_y;                                  /* 0x067DBC */
        extend = y < target_y ? 0x10u : 0u;
        if ((int32_t)dy < 0) {                                       /* 0x067DC0 */
            dy = 0u - dy;                                            /* 0x067DC2 */
            extend = 0x10u;
        }

        if ((int32_t)dy <= 0xC00) {                                  /* 0x067DC4..067DCA */
            uint32_t x = (uint32_t)((int32_t)rd32(m, r->a[3] + 4u) >> 8); /* 0x067DCC..067DD0 */
            uint32_t target_x = rd32(m, object + 0x78u);
            uint32_t dx = x - target_x;                              /* 0x067DD2 */
            extend = x < target_x ? 0x10u : 0u;
            if ((int32_t)dx < 0) {                                   /* 0x067DD6 */
                dx = 0u - dx;                                        /* 0x067DD8 */
                extend = 0x10u;
            }
            if ((int32_t)dx <= 0x1C00) {                             /* 0x067DDA..067DE0 */
                wr16(m, object + 0x82u, 1u);                         /* 0x067DE2 */
                r->d[0] = 1u;                                        /* 0x067DE8 */
                r->sr = (uint16_t)((r->sr & ~0x1Fu) | extend);
                r->a[7] += 4u;                                       /* 0x067DEA */
                return 0;
            }
        }
    }

    r->d[0] = 0u;                                                     /* 0x067DEC */
    r->sr = (uint16_t)((r->sr & ~0x1Fu) | extend | 4u);
    r->a[7] += 4u;                                                    /* 0x067DEE */
    return 0;
}
