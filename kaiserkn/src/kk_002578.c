/* ROM 0x002578: clear/initialize four video RAM regions via memset-like helpers */
#include "kk_auto.h"

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mask = 0xFE00u;
    uint32_t d1 = r->d[1] >> 1;
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], mask);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & mask));
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);
        if (cnt == 0xFFFFu)
            break;
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

int Kk_002578(const f3mem_t *m, f3regs_t *r)
{
    /* 0x002578: lea.l $613000, a0 */
    r->a[0] = 0x00613000u;

    /* 0x00257E: move.l #$1000, d1 */
    r->d[1] = 0x00001000u;

    /* 0x002584: jsr $1FC4 — memset(a0, ?, d1) */
    push_long(m, r, 0x00258Au);
    Kk_001FC4(m, r);

    /* 0x00258A: lea.l $62A600, a0 */
    r->a[0] = 0x0062A600u;

    /* 0x002590: move.l #$200, d1 */
    r->d[1] = 0x00000200u;

    /* 0x002596: move.w #$3F, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x003Fu;

    /* 0x00259A: jsr $1FC6 — memset(a0, d0, d1) */
    push_long(m, r, 0x0025A0u);
    Kk_001FC6(m, r);

    /* 0x0025A0: lea.l $624600, a0 */
    r->a[0] = 0x00624600u;

    /* 0x0025A6: move.l #$200, d1 */
    r->d[1] = 0x00000200u;

    /* 0x0025AC: jsr $25CA(PC): and.w #$FE00 over 0x100 words (not a clear) */
    push_long(m, r, 0x0025B0u);
    sKk_0025CA(m, r);

    /* 0x0025B0: lea.l $628600, a0 */
    r->a[0] = 0x00628600u;

    /* 0x0025B6: adda.w -$7EF8(A5), A0 */
    r->a[0] = (uint32_t)((int32_t)r->a[0] + (int16_t)rd16(m, r->a[5] - 0x7EF8));

    /* 0x0025BA: move.w #$80, D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0080u;

    /* 0x0025BE: move.l #$1C0, D1 */
    r->d[1] = 0x000001C0u;

    /* 0x0025C4: jmp $1FC6 — tail-call memset(a0, d0, d1) */
    Kk_001FC6(m, r);

    return 0;
}
