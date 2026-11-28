/* ROM 0x0D0C38: test the elevator service direction and active controls. */
#include "ea_auto.h"

/* 0x0D0C6A, 0x0D0C7A: test the two words in an elevator control. */
static int active_control(const f3mem_t *m, uint32_t control)
{
    int16_t status = (int16_t)rd16(m, control + 2u);
    return status > 0 || (status < 0 && (int16_t)rd16(m, control) < 0);
}

int Ea_0D0C38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0D0C38: MOVEM.W restores a sign-extended D0 on every path. */
    push_word(m, r, r->d[0]);
    int enabled = !rd16(m, a5 + 0x34FAu) && (rd16(m, a5 + 0x1BD4u) & 3u);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;
    if (!enabled) {
        r->a[7] += 4u;                             /* 0x0D0C54, 0x0D0C5C */
        return 0;
    }

    /* 0x0D0C62: compare the controls and sign-extend D0-D2 on restore. */
    for (unsigned i = 3; i > 0; )
        push_word(m, r, r->d[--i]);
    int left = active_control(m, a5 - 0x842u);
    int right = active_control(m, a5 + 0x9Au);
    for (unsigned i = 0; i < 3; ++i) {
        r->d[i] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
    }
    if (left == right)                            /* 0x0D0C92 */
        return Ea_0D0D0E(m, r);

    /* 0x0D0C94: the one-control path tests the position and returns its
     * verdict in the CCR. Its saved D0 and A4 are the only data outputs. */
    push_movem(m, r, 0x1001u);
    r->d[0] = rd32(m, r->a[7]);
    r->a[4] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                                /* 0x0D0CDC, 0x0D0D08 */
    return 0;
}
