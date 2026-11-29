/* ROM 0x142A16: run the two per-record animation dispatchers of one object.
 * Both use the same 0x142A44 table of four handlers, selected by the record's
 * +8 word: 0x142A54 (idle: object inactive -> state 1), 0x142A62, 0x142ABC and
 * 0x142B32. The first dispatch runs on the object word at A5-0x842 with the
 * record at A4+0x38, the second on the word at A5+0x9A with the record at
 * A4+0x56:
 *
 *   142A16  A0 = A5-0x842, A1 = A4+0x38, D0 = w(A1+8), A2 = table[D0], jsr (A2)
 *   142A2C  A0 = A5+0x9A,  A1 = A4+0x56, D0 = w(A1+8), A2 = table[D0], jsr (A2)
 *   142A42  rts */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x142A54: the idle handler -- an active object (negative first word) is put
 * back to state 1. */
static void h_142a54(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[0]) < 0)           /* 0x142A54 tst.w (a0) ; bpl */
        wr16(m, r->a[1] + 8u, 1u);               /* 0x142A5A move.w #$1,$8(a1) */
    r->a[7] += 4u;                               /* 0x142A60 rts */
}

/* the shared dispatch: D0 = w(A1+8), A2 = table[D0], jsr (A2) */
static int dispatch(const f3mem_t *m, f3regs_t *r, uint32_t a0v, uint32_t a1v,
                    uint32_t ret)
{
    uint32_t a2;

    r->a[0] = a0v;                               /* 0x142A16/0x142A2C lea */
    r->a[1] = a1v;                               /* 0x142A1A/0x142A30 lea */
    r->d[0] = wset(r->d[0], rd16(m, a1v + 8u));  /* 0x142A1E/0x142A34 move.w $8(a1),d0 */
    a2 = rd32(m, 0x00142A44u                     /* 0x142A22/0x142A38 movea.l table(pc,d0.w) */
              + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u);
    r->a[2] = a2;

    switch (a2) {                                /* 0x142A2A/0x142A40 jsr (a2) */
    case 0x00142A54u:
        push_long(m, r, ret);
        h_142a54(m, r);
        return 0;
    case 0x00142A62u:
        push_long(m, r, ret);
        return Ea_142A62(m, r);
    case 0x00142ABCu:
        push_long(m, r, ret);
        return Ea_142ABC(m, r);
    case 0x00142B32u:
        push_long(m, r, ret);
        return Ea_142B32(m, r);
    }
    return -1;                                   /* no other code pointer in the table */
}

int Ea_142A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    if (dispatch(m, r, a5 - 0x842u, a4 + 0x38u, 0x00142A2Cu) != 0)
        return -1;                               /* 0x142A16..0x142A2A */
    if (dispatch(m, r, a5 + 0x9Au, a4 + 0x56u, 0x00142A42u) != 0)
        return -1;                               /* 0x142A2C..0x142A40 */

    r->a[7] += 4u;                               /* 0x142A42 rts */
    return 0;
}
