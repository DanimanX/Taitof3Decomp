/* ROM 0x06A7D0: queue the palette fades of the list at A5+0x6A52 (colour base words, ends with 0) 41 times with bit 5 of A5+0x67C2 set,
 * one pass per frame, and wait for the last one. */
#include "kk_auto.h"

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_06A7D0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06A81Eu: goto L_06A81E;
    case 0x0028A0u: goto L_0028A0;
    case 0x06A7D0u: goto L_06A7D0;
    case 0x06A812u: goto L_06A812;
    default: return -1;
    }

L_06A7D0:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u));  /* 0x06A7D0 bset.b #$5, $67c2(a5) */
    r->a[1] = a5 + 0x6A52u;                                         /* 0x06A7D6 lea.l $6a52(a5), a1 */
    r->a[2] = r->a[1];                                              /* 0x06A7DA movea.l a1, a2 */
    r->d[1] = set_word(r->d[1], 0x0028u);                           /* 0x06A7DC move.w #$28, d1 */
L_06A7E0:
    push_long(m, r, r->a[2]);                                       /* 0x06A7E0 movem.l d1/a1-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[1]);
    r->a[0] = 0x00066EC4u;                                          /* 0x06A7E4 lea.l $66ec4.l, a0 */
    r->d[1] = 0x300C0010u;                                          /* 0x06A7EA move.l #$300c0010, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2])); r->a[2] += 2u;   /* 0x06A7F0 move.w (a2)+, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06A7F2 swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                           /* 0x06A7F4 move.w #$1f, d0 */
    if (call(m, r, 0x0006A7FEu, Kk_0028AA) < 0) return -1;          /* 0x06A7F8 jsr $28aa.l */
    pop_long(m, r, &r->d[1]);                                       /* 0x06A7FE movem.l (a7)+, d1/a1-a2 */
    pop_long(m, r, &r->a[1]);
    pop_long(m, r, &r->a[2]);
    r->a[2] += 2u;                                                  /* 0x06A802 addq.w #$2, a2 */
    if (rd16(m, r->a[2]) != 0u) goto L_06A814;                      /* 0x06A804..0x06A806 tst.w (a2) ; bne.b $6a814 */
    r->a[2] = r->a[1];                                              /* 0x06A808 movea.l a1, a2 */
    return yield(m, r, 0x0001u, 0x0006A812u);                       /* 0x06A80A..0x06A80E move.w #$1, -(a7) ; jsr $a86.w */
L_06A812:
    r->a[7] += 2u;                                                  /* 0x06A812 addq.l #$2, a7 */
L_06A814:
    if (dbra(&r->d[1])) goto L_06A7E0;                              /* 0x06A814 dbra d1, $6a7e0 */
    push_long(m, r, 0x0006A81Eu); goto L_0028A2;                    /* 0x06A818 jsr $28a2.l */
L_06A81E:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06A81E bclr.b #$5, $67c2(a5) */
    goto RTS;                                                       /* 0x06A824 rts */
L_0028A0:
    r->a[7] += 2u;                                                  /* 0x0028A0 addq.l #$2, a7 */
L_0028A2:
    if (rd16(m, a5 - 0x048Eu) != 0u) return yield(m, r, 0x0001u, 0x000028A0u); /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898: wait for the fades */
    goto RTS;                                                       /* 0x0028A8 rts */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x06A81Eu: goto L_06A81E;
    default: return 0;
    }
}
