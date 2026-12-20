/* ROM 0x03D5E0: task: alternate between two 0x8000-byte sprite list buffers (0x603430 / 0x60B430), clearing the used entries of the back one every frame. */
#include "kk_auto.h"

int Kk_03D5E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t t, a0;
    uint16_t cnt;

    if (r->pc == 0x03D608u) goto L_03D608;
    if (r->pc != 0x03D5E0u) return -1;

    r->a[2] = 0x00603430u;                         /* 0x03D5E0 */
    r->a[3] = r->a[2] + 0x8000u;                   /* 0x03D5E6 */
    r->d[2] = r->a[2];                             /* 0x03D5EE */
    r->d[3] = r->a[3];                             /* 0x03D5F0 */
    if (!(r->d[2] < rd32(m, r->a[5] - 0x7EA4u))) { /* 0x03D5F2 cmp.l ; bcs */
        goto L_03D5F8;
    }
    goto L_03D5FC;

L_03D5F8:
    t = r->d[3]; r->d[3] = r->d[2]; r->d[2] = t;   /* 0x03D5F8 exg */
    t = r->a[3]; r->a[3] = r->a[2]; r->a[2] = t;   /* 0x03D5FA exg */
L_03D5FC:
    wr32(m, r->a[5] + 0x4548u, r->a[2]);           /* 0x03D5FC */
    push_word(m, r, 1u);                           /* 0x03D600 */
    push_long(m, r, 0x0003D608u);                  /* 0x03D604 jsr $a86 */
    r->pc = 0x000A86u;
    return 0;

L_03D608:
    r->a[7] += 2u;                                 /* 0x03D608 */
    r->d[0] = rd32(m, r->a[5] + 0x4548u);          /* 0x03D60A */
    if (!(r->d[0] > r->d[2])) {                    /* 0x03D60E sub.l ; 0x03D610 bhi */
        r->d[0] -= r->d[2];
        r->d[2] += r->d[0];                        /* 0x03D614 */
        goto L_03D5F8;                             /* 0x03D616 */
    }
    r->d[0] -= r->d[2];
    cnt = (uint16_t)((uint16_t)r->d[0] >> 4);      /* 0x03D618 */
    cnt = (uint16_t)(cnt - 1u);                    /* 0x03D61A */
    a0 = r->d[2];                                  /* 0x03D61C */
    do {
        wr32(m, a0, 0u);                           /* 0x03D61E */
        a0 += 0x10u;                               /* 0x03D620 */
        wr16(m, a0 - 8u, 0u);                      /* 0x03D624 */
    } while (cnt-- != 0u);                         /* 0x03D628 dbra */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->d[2] = a0;                                  /* 0x03D62C */
    goto L_03D5F8;                                 /* 0x03D62E */
}
