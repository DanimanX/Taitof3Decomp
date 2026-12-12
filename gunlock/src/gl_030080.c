/* ROM 0x030080: Initialize two banks of player records from the entry inside 0x03007E. */
#include "gl_auto.h"

int Gl_030080(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *d = r->d, *a = r->a;
    d[0] |= 0x4B14;                                   /* 0x030080 */
    d[3] = 0x404C14;                                  /* 0x030084 */
    a[0] = a[5]+0x4600;                               /* 0x03008A */
    do {
        for (unsigned bank = 0; bank < 2; ++bank) {
            uint32_t base = a[0]+bank*0xE00;
            wr32(m, base, d[1]);                      /* 0x03008E, 0x030090 */
            wr32(m, base+0x30, d[0]);                 /* 0x030094, 0x030098 */
            wr32(m, base+0x32, d[0]);                 /* 0x03009C, 0x0300A0 */
            wr32(m, base+0x54, d[2+bank]);            /* 0x0300A4, 0x0300A8 */
            wr16(m, base+0x52, d[7]);                 /* 0x0300AC, 0x0300B0 */
            wr32(m, base+0x44, d[0]);                 /* 0x0300B4, 0x0300B8 */
            wr16(m, base+0x50, d[0]);                 /* 0x0300BC, 0x0300C0 */
        }
        a[1] = a[0]+0x80;                             /* 0x0300C4 */
        for (unsigned i = 0; i < 4; ++i) {           /* 0x0300C8..0x0300EC */
            wr32(m, a[1], d[0]);
            wr32(m, a[1]+0xE00, d[0]);
            a[1] += 0x18;
        }
        a[0] += 0x1C0;                                /* 0x0300F0 */
        d[7] = set_word(d[7], d[7]+1);                /* 0x0300F4 */
    } while ((uint16_t)d[7] < 8);                     /* 0x0300F6, 0x0300FA */
    for (unsigned i = 0; i < 2; ++i) {
        uint32_t base = a[5]-0x3460+i*0x100;
        wr16(m, base, 0);                             /* 0x0300FC, 0x03010E */
        wr16(m, base+2, 4);                           /* 0x030100, 0x030112 */
        wr8(m, base+6, 0);                            /* 0x030106, 0x030118 */
        wr8(m, base+4, 0);                            /* 0x03010A, 0x03011C */
    }
    a[7] += 4;                                        /* 0x030120 */
    return 0;
}
