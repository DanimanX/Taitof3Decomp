/* ROM 0x0017A0: Sum ROM words through 0x0FFFFC and branch on checksum failure. */
#include "gl_auto.h"

int Gl_0017A0(const f3mem_t *m, f3regs_t *r)
{
    /* Independent RAM-test entries included in the overlapping function span. */
    switch (r->pc) {
    case 0x0017C4u: return Gl_0017C4(m, r);    /* 0x0017C4..0x0017D4 */
    case 0x0017D8u: return Gl_0017D8(m, r);    /* 0x0017D8..0x0017F2 */
    case 0x0017F6u:                            /* 0x0017F6..0x0017FA */
        r->pc = (r->sr & 4u) ? r->a[0] : 0x0018DAu;
        return 0;
    case 0x0017FCu:
        r->a[1] = rd32(m, r->a[7]);            /* 0x0017FC */
        r->a[7] += 4u;
        return Gl_0017FE(m, r);                /* 0x0017FE..0x001806 */
    case 0x0017FEu: return Gl_0017FE(m, r);
    case 0x001808u:                            /* 0x001808..0x001814 */
        if (!(r->sr & 4u)) r->pc = r->a[1];
        else {
            r->d[1] = set_word(r->d[1], 0x5555u);
            r->a[6] = 0x001816u;
            r->pc = 0x001870u;
        }
        return 0;
    case 0x001816u: return Gl_001816(m, r);    /* 0x001816..0x001822 */
    case 0x001824u: return Gl_001824(m, r);    /* 0x001824..0x001832 */
    case 0x001834u:
        r->a[1] = rd32(m, r->a[7]);            /* 0x001834 */
        r->a[7] += 4u;
        return Gl_001836(m, r);                /* 0x001836..0x001840 */
    case 0x001836u: return Gl_001836(m, r);
    }
    r->d[7] = set_word(r->d[7], 0);           /* 0x0017A0 */
    uint16_t sum = 0;                          /* 0x0017A2 */
    r->a[0] = 0;                               /* 0x0017A4 */
    do {
        sum += rd16(m, r->a[0]);               /* 0x0017A8 */
        r->a[0] += 2u;
        wr16(m, 0x4A0000u, 0);                 /* 0x0017AA */
    } while (r->a[0] <= 0xFFFFCu);             /* 0x0017B0, 0x0017B6 */
    r->d[0] = set_word(r->d[0], sum);
    wr16(m, 0x400000u, sum);                   /* 0x0017B8 */
    if (sum) {                                 /* 0x0017BE */
        r->pc = 0x0018ECu;
        return 0;
    }
    r->pc = rd32(m, r->a[7]);                  /* 0x0017C2 */
    r->a[7] += 4u;
    return 0;
}
