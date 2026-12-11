/* ROM 0x01426A: Generate two scroll tables and arm the next layer update. */
#include "gl_auto.h"

int Gl_01426A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[4]);                         /* 0x01426A */

    r->d[0] = 0;                                      /* 0x01426C */
    r->d[1] = 0x07000000u;                            /* 0x01426E */
    r->d[2] = 0xFF600000u;                            /* 0x014274 */
    r->d[3] = 0;                                      /* 0x01427A */
    r->d[4] = 0;                                      /* 0x01427C */
    r->d[5] = set_word(r->d[5], 0);                   /* 0x01427E */
    r->d[6] = 3;                                      /* 0x014282 */
    r->d[7] = 0x80u;                                  /* 0x014284 */
    r->a[1] = 0x4028C0u;                              /* 0x01428A */
    push_long(m, r, 0x014296u);                       /* 0x014290 */
    if (Gl_00DCC6(m, r) < 0)
        return -1;

    r->d[0] = 0;                                      /* 0x014296 */
    r->d[1] = 0x07000000u;                            /* 0x014298 */
    r->d[2] = 0x00A00000u;                            /* 0x01429E */
    r->d[3] = 0;                                      /* 0x0142A4 */
    r->d[4] = 0;                                      /* 0x0142A6 */
    r->d[5] = set_word(r->d[5], 0);                   /* 0x0142A8 */
    r->d[6] = 3;                                      /* 0x0142AC */
    r->d[7] = 0x80u;                                  /* 0x0142AE */
    r->a[1] = 0x4030C0u;                              /* 0x0142B4 */
    push_long(m, r, 0x0142C0u);                       /* 0x0142BA */
    if (Gl_00DCC6(m, r) < 0)
        return -1;

    r->a[4] = rd32(m, r->a[7]);                       /* 0x0142C0 */
    r->a[7] += 4u;
    wr32(m, r->a[5] - 0x7F44u, 0x4000u);            /* 0x0142C2 */
    wr32(m, r->a[5] - 0x7F48u, 0);                  /* 0x0142CA */
    wr16(m, r->a[5] - 0x7F1Au, 0xB005u);            /* 0x0142CE */
    wr32(m, r->a[4], 0x0142DCu);                     /* 0x0142D4 */
    r->a[7] += 4u;                                    /* 0x0142DA */
    return 0;
}
