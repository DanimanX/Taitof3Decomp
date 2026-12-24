/* ROM 0x063838: advance four motion slots (0x05DE70) and twelve UI sprite animation slots (0x05FB8A via 0x0638E2..0x06397C). */
#include "kk_auto.h"

static int sKk_wrap_5fb8a(const f3mem_t *m, f3regs_t *r, uint32_t ret_caller,
                          uint32_t val_d0, uint32_t ret_5fb8a)
{
    push_long(m, r, ret_caller);
    r->d[0] = val_d0;
    push_long(m, r, ret_5fb8a);
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;
    return 0;
}

static int sKk_step_slot(const f3mem_t *m, f3regs_t *r, uint32_t slot_d0, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    r->d[0] = slot_d0;
    push_long(m, r, ret_pc);
    if (Kk_05DE70(m, r) < 0) {
        return -1;
    }
    uint32_t d1 = r->d[1];
    wr16(m, a5 + 0x677Eu, (uint16_t)(d1 & 0xFFFFu));               /* move.w d1,$677e(a5) */
    d1 = (d1 >> 16) | (d1 << 16);                                  /* swap d1 */
    r->d[1] = d1;
    wr16(m, a5 + 0x6782u, (uint16_t)(d1 & 0xFFFFu));               /* move.w d1,$6782(a5) */
    r->d[4] = 0u;                                                  /* moveq #$0,d4 */
    return 0;
}

int Kk_063838(const f3mem_t *m, f3regs_t *r)
{
    /* Group 0: 0x063838..0x06385C */
    if (sKk_step_slot(m, r, 0x00030000u, 0x00063844u) < 0) return -1; /* 0x063838..0x06384E */
    if (sKk_wrap_5fb8a(m, r, 0x00063856u, 0x8003001Eu, 0x000638EEu) < 0) return -1; /* 0x063850 -> 0x0638E2 */
    if (sKk_wrap_5fb8a(m, r, 0x0006385Cu, 0x80050020u, 0x0006390Au) < 0) return -1; /* 0x063856 -> 0x0638FE */
    if (sKk_wrap_5fb8a(m, r, 0x00063862u, 0x80080025u, 0x00063934u) < 0) return -1; /* 0x06385C -> 0x063928 */

    /* Group 1: 0x063862..0x063886 */
    if (sKk_step_slot(m, r, 0x00040001u, 0x0006386Eu) < 0) return -1; /* 0x063862..0x063878 */
    if (sKk_wrap_5fb8a(m, r, 0x00063880u, 0x8004001Fu, 0x000638FCu) < 0) return -1; /* 0x06387A -> 0x0638F0 */
    if (sKk_wrap_5fb8a(m, r, 0x00063886u, 0x80070024u, 0x00063926u) < 0) return -1; /* 0x063880 -> 0x06391A */
    if (sKk_wrap_5fb8a(m, r, 0x0006388Cu, 0x800E002Du, 0x00063988u) < 0) return -1; /* 0x063886 -> 0x06397C */

    /* Group 2: 0x06388C..0x0638B0 */
    if (sKk_step_slot(m, r, 0x00050002u, 0x00063898u) < 0) return -1; /* 0x06388C..0x0638A2 */
    if (sKk_wrap_5fb8a(m, r, 0x000638AAu, 0x80060021u, 0x00063918u) < 0) return -1; /* 0x0638A4 -> 0x06390C */
    if (sKk_wrap_5fb8a(m, r, 0x000638B0u, 0x80090026u, 0x00063942u) < 0) return -1; /* 0x0638AA -> 0x063936 */
    if (sKk_wrap_5fb8a(m, r, 0x000638B6u, 0x800D002Cu, 0x0006397Au) < 0) return -1; /* 0x0638B0 -> 0x06396E */

    /* Group 3: 0x0638B6..0x0638DA */
    if (sKk_step_slot(m, r, 0x00060003u, 0x000638C2u) < 0) return -1; /* 0x0638B6..0x0638CC */
    if (sKk_wrap_5fb8a(m, r, 0x000638D4u, 0x800A0027u, 0x00063950u) < 0) return -1; /* 0x0638CE -> 0x063944 */
    if (sKk_wrap_5fb8a(m, r, 0x000638DAu, 0x800B002Au, 0x0006395Eu) < 0) return -1; /* 0x0638D4 -> 0x063952 */
    if (sKk_wrap_5fb8a(m, r, 0x000638E0u, 0x800C002Bu, 0x0006396Cu) < 0) return -1; /* 0x0638DA -> 0x063960 */

    r->a[7] += 4u;                                                 /* 0x0638E0 rts */
    return 0;
}
