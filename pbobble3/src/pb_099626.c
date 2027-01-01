/* ROM 0x099626: poll A5+0x30CF / A5-0x03F1 / A5-0x03EE flags and advance sub-state handler A5+0x30D6. */
#include "pb_auto.h"

int Pb_099626(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flag = rd8(m, a5 + 0x30CFu);            /* 0x099626 */
    uint32_t d0;

    wr8(m, a5 + 0x30E2u, (flag != 0u) ? 0xFFu : 0x00u); /* 0x09962A */
    if (flag != 0u) {                               /* 0x09962E */
        wr32(m, a5 + 0x30D6u, 0x00099696u);         /* 0x09968C */
        r->a[7] += 4u;                              /* 0x099694 */
        return 0;
    }

    wr16(m, a5 - 0x03F2u, (uint16_t)(rd16(m, a5 - 0x03F2u) + 1u)); /* 0x099632 */
    push_long(m, r, r->d[0]);                       /* 0x099636 */
    d0 = rd32(m, a5 - 0x03EEu);                     /* 0x09963A */
    d0 &= ~0x00000008u;                             /* 0x09963E */
    wr32(m, a5 - 0x03EEu, d0);                      /* 0x099642 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099646 */
    r->a[7] += 4u;

    if ((rd8(m, a5 - 0x03F1u) & 0x02u) != 0u) {     /* 0x09964A 0x099650 */
        push_long(m, r, r->d[0]);                   /* 0x099652 */
        d0 = rd32(m, a5 - 0x03EEu);                 /* 0x099656 */
        d0 |= 0x00000008u;                          /* 0x09965A */
        wr32(m, a5 - 0x03EEu, d0);                  /* 0x09965E */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x099662 */
        r->a[7] += 4u;
    }

    push_long(m, r, r->d[0]);                       /* 0x099666 */
    d0 = rd32(m, a5 - 0x03EEu);                     /* 0x09966A */
    /* 0x09966E btst.b #$4, d0 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099672 */
    r->a[7] += 4u;
    if ((d0 & 0x00000010u) == 0u) {                 /* 0x099676 */
        wr32(m, a5 + 0x30D6u, 0x00099626u);
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, r->d[0]);                       /* 0x099678 */
    d0 = rd32(m, a5 - 0x03EEu);                     /* 0x09967C */
    d0 &= ~0x00000008u;                             /* 0x099680 */
    wr32(m, a5 - 0x03EEu, d0);                      /* 0x099684 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099688 */
    r->a[7] += 4u;

    wr32(m, a5 + 0x30D6u, 0x00099696u);             /* 0x09968C */
    r->a[7] += 4u;                                  /* 0x099694 */
    return 0;
}
