/* ROM 0x002964: clear palette dirty flags (0x00) at A5-0x48C for the range packed in D0 (high word start, low word count). */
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

int Kk_002964(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t d0_w, d1_w, cnt;
    uint32_t a0;

    r->a[7] = sp - 12u;                                            /* 0x002964 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    push_long(m, r, 0x0000296Au);                                  /* 0x002968 bsr.b $2956 */
    sKk_002956(m, r);

    d0_w = (uint16_t)(((uint16_t)((r->d[0] & 0xFFFFu) + 0x0Fu)) >> 4); /* 0x00296A..0x00296E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    d1_w = (uint16_t)(((uint16_t)((r->d[1] & 0xFFFFu) + 1u)) >> 4);    /* 0x002970..0x002972 */
    d1_w = (uint16_t)(d1_w - 1u);                                  /* 0x002974 subq.w #$1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;
    if ((d1_w & 0x8000u) == 0u) {                                  /* 0x002976 bmi.b $2950 */
        cnt = (uint16_t)(d1_w - d0_w);                             /* 0x002978 sub.w d0,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | cnt;
        if ((cnt & 0x8000u) == 0u) {                               /* 0x00297A bmi.b $2950 */
            a0 = a5 - 0x048Cu + (uint32_t)(int32_t)(int16_t)d0_w;  /* 0x00297C lea.l $fb74(a5,d0.w),a0 */
            do {
                wr8(m, a0, 0x00u);                                 /* 0x002982 sf.b (a0)+ */
                a0 += 1u;
            } while (cnt-- != 0u);                                 /* 0x002984 dbra d1,$2982 */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x002988 bra.b $2950 ; 0x002950 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                             /* 0x002954 rts */
    return 0;
}
