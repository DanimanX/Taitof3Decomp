/* ROM 0x091C1C: Activate the first free fragment and seed its two velocities. */
#include "gl_auto.h"

int Gl_091C1C(const f3mem_t *m, f3regs_t *r)
{
    r->a[3] = r->a[4] + 0x80u;                         /* 0x091C1C lea */
    r->d[0] = set_word(r->d[0], 5u);                    /* 0x091C20 move.w */
    while ((int16_t)rd16(m, r->a[3]) >= 0) {           /* 0x091C24 tst, 0x091C26 bmi */
        r->a[3] += 0x10u;                              /* 0x091C28 lea */
        r->d[0] = set_word(r->d[0], r->d[0] - 1u);      /* 0x091C2C dbra */
        if ((uint16_t)r->d[0] == 0xFFFFu)
            goto done;                                 /* 0x091C30 bra */
    }

    wr8(m, r->a[3], 0u);                               /* 0x091C32 clr.b */
    wr16(m, r->a[3] + 2u, 4u);                         /* 0x091C34 move.w */
    r->d[0] = rd32(m, r->a[5] - 0x7F0Au);               /* 0x091C3A move.l */
    /* 0x091C3E..0x091C4E: DIVS packs the remainder in the high word;
       SWAP/EXT/LSL use only that remainder. */
    r->d[1] = ((uint16_t)r->d[0] % 0x258u) << 8;
    wr32(m, r->a[3] + 4u, r->d[1]);                    /* 0x091C50 move.l */
    r->d[0] = (r->d[0] >> 3) | (r->d[0] << 29);         /* 0x091C54 ror.l */
    r->d[1] = ((uint16_t)r->d[0] % 0x258u) << 8;        /* 0x091C56..0x091C66: second remainder */
    wr32(m, r->a[3] + 8u, r->d[1]);                    /* 0x091C68 move.l */

done:
    r->a[7] += 4u;                                     /* 0x091C6C rts */
    return 0;
}
