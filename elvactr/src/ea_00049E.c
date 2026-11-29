/* ROM 0x00049E: console message - push the byte at 4(SP) with 0xB0 ORed in
 * through the ring-buffer putter 0x77C, print the sign-extended word at 6(SP)
 * as a 2-digit decimal number with 0x722, then push the 0xFF terminator. */
#include "ea_auto.h"

/* ROM 0x00077C: append one byte to the ring buffer at A5-0x8000 (write index
 * A5-0x7F80, read index A5-0x7F7E). D0 = 1 when it was stored, 0 when the
 * buffer is full. The byte comes from 4(SP). */
static void s_77c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x8000u;                    /* 0x00077C lea.l -$8000(a5),a0 */
    uint32_t d0 = set_word(r->d[0], rd16(m, a5 - 0x7F80u)); /* 0x000780 */
    uint8_t b = rd8(m, r->a[7] + 4u);              /* 0x000784 move.b $4(a7) */

    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0, b);
    r->a[0] = a0;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u)); /* 0x00078A addq.w #$1,d0 */
    if ((uint16_t)d0 == 0x0080u)                   /* 0x00078C cmpi.w #$80,d0 */
        d0 = 0u;                                   /* 0x000792 moveq #$0,d0 */
    if ((uint16_t)d0 == rd16(m, a5 - 0x7F7Eu)) {   /* 0x000794 cmp.w -$7f7e(a5),d0 */
        r->d[0] = 0u;                              /* 0x00079A moveq #$0,d0 */
        r->a[7] += 4u;                             /* 0x0007A4 rts */
        return;
    }
    wr16(m, a5 - 0x7F80u, (uint16_t)d0);           /* 0x00079E move.w d0,-$7f80(a5) */
    r->d[0] = 1u;                                  /* 0x0007A2 moveq #$1,d0 */
    r->a[7] += 4u;                                 /* 0x0007A4 rts */
}

int Ea_00049E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t val;
    uint8_t cmd;

    /* 0x00049E link.w a6,#0 -> A6 = SP-4, so 8(A6) = SP+4 and 0xA(A6) = SP+6. */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];

    cmd = (uint8_t)(rd8(m, r->a[6] + 0x08u) | 0xB0u); /* 0x0004A2/0x0004A6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    r->a[7] -= 2u;                                 /* 0x0004AA move.b d0,-(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x0004B0u);                    /* 0x0004AC bsr.w $77c */
    s_77c(m, r);
    r->a[7] += 2u;                                 /* 0x0004B0 addq.l #$2,a7 */

    val = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 0x0Au); /* 0x0004B2/0x0004B6 */
    r->d[0] = val;
    push_word(m, r, 2u);                           /* 0x0004B8 move.w #$2,-(a7) */
    push_long(m, r, val);                          /* 0x0004BC move.l d0,-(a7) */
    push_long(m, r, 0x0004C2u);                    /* 0x0004BE bsr.w $722 */
    (void)Ea_000722(m, r);
    r->a[7] += 6u;                                 /* 0x0004C2 addq.l #$6,a7 */

    r->a[7] -= 2u;                                 /* 0x0004C4 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x0004CCu);                    /* 0x0004C8 bsr.w $77c */
    s_77c(m, r);
    r->a[7] += 2u;                                 /* 0x0004CC addq.l #$2,a7 */

    r->a[6] = rd32(m, r->a[7]);                    /* 0x0004CE unlk a6 */
    r->a[7] = sp + 4u;                             /* 0x0004D0 rts */
    return 0;
}
