/* ROM 0x064F20: upload the palettes of entry D0 of the pointer table A0 (0x40 bytes each, ended by a zero long) to palette
 * rows D1, D1+2, ..; rows listed at A1 are skipped. Yields one frame after each upload. */
#include "kk_auto.h"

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

int Kk_064F20(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x064F4Au: goto L_064F4A;
    default: goto L_064F20;
    }

L_064F20:
    push_long(m, r, r->a[1]);                                       /* 0x064F20 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x064F24 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x064F26 add.w d0, d0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x064F28 movea.l (a0, d0.w), a0 */
    if (r->a[0] == 0u) goto L_064F5A;                               /* 0x064F2C..0x064F2E tst.l a0 ; beq.b $64f5a */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                 /* 0x064F30 move.w d1, d0 */
L_064F32:
    if (call(m, r, 0x00064F36u, Kk_064F60) < 0) return -1;          /* 0x064F32 jsr $64f60(pc) */
    if ((uint8_t)r->d[7] == 0u) goto L_064F50;                      /* 0x064F36..0x064F38 tst.b d7 ; beq.b $64f50 */
    push_long(m, r, r->a[1]);                                       /* 0x064F3A movem.l a1, -(a7) */
    if (call(m, r, 0x00064F42u, Kk_064EEE) < 0) return -1;          /* 0x064F3E jsr $64eee(pc) */
    return yield(m, r, 0x0001u, 0x00064F4Au);                       /* 0x064F42..0x064F46 move.w #$1, -(a7) ; jsr $a86.w */
L_064F4A:
    r->a[7] += 2u;                                                  /* 0x064F4A addq.l #$2, a7 */
    pop_long(m, r, &r->a[1]);                                       /* 0x064F4C movem.l (a7)+, a1 */
L_064F50:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0002u)); /* 0x064F50 addq.w #$2, d0 */
    r->a[0] += 64u;                                                 /* 0x064F52 adda.w #$40, a0 */
    if (rd32(m, r->a[0]) != 0u) goto L_064F32;                      /* 0x064F56..0x064F58 tst.l (a0) ; bne.b $64f32 */
L_064F5A:
    pop_long(m, r, &r->a[0]);                                       /* 0x064F5A movem.l (a7)+, a0-a1 */
    pop_long(m, r, &r->a[1]);
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x064F5E rts */
}
