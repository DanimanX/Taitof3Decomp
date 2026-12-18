/* ROM 0x002938: mark palette dirty flags (0xFF) at A5-0x48C for the range packed in D0 (high word start, low word count). */
#include "kk_auto.h"

static int sKk_002956(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0] & 0x1FFF1FFFu;                           /* 0x002956 andi.l #$1fff1fff,d0 */
    uint16_t lo = (uint16_t)(d0 & 0xFFFFu);                        /* 0x00295C move.w d0,d1 */
    uint16_t hi = (uint16_t)(d0 >> 16);                            /* 0x00295E swap d0 */
    r->d[0] = (lo << 16) | hi;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(lo + hi);       /* 0x002960 add.w d0,d1 */
    (void)m;
    r->a[7] += 4u;                                                 /* 0x002962 rts */
    return 0;
}

int Kk_002938(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t d0_w, d1_w, cnt;
    uint32_t a0;

    r->a[7] = sp - 12u;                                            /* 0x002938 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    push_long(m, r, 0x0000293Eu);                                  /* 0x00293C bsr.b $2956 */
    sKk_002956(m, r);

    d0_w = (uint16_t)((r->d[0] & 0xFFFFu) >> 4);                   /* 0x00293E lsr.w #$4,d0 */
    d1_w = (uint16_t)((r->d[1] & 0xFFFFu) >> 4);                   /* 0x002940 lsr.w #$4,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    cnt = (uint16_t)(d1_w - d0_w);                                 /* 0x002942 sub.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | cnt;

    a0 = a5 - 0x048Cu + (uint32_t)(int32_t)(int16_t)d0_w;          /* 0x002944 lea.l $fb74(a5,d0.w),a0 */
    do {
        wr8(m, a0, 0xFFu);                                         /* 0x00294A st.b (a0)+ */
        a0 += 1u;
    } while (cnt-- != 0u);                                         /* 0x00294C dbra d1,$294a */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x002950 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x002954 rts */
    return 0;
}
