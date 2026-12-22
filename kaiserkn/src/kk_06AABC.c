/* ROM 0x06AABC: wipe the message box (0x05C3F8, one step per frame) until it is done, clear its layer, wait 8 frames. */
#include "kk_auto.h"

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

int Kk_06AABC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06AABCu: goto L_06AABC;
    case 0x06AAD4u: goto L_06AAD4;
    case 0x06AB0Eu: goto L_06AB0E;
    default: return -1;
    }

L_06AABC:
    wr8(m, a5 + 0x6A63u, 0xFFu);                                    /* 0x06AABC move.b #$ff, $6a63(a5) */
    r->d[0] = set_word(r->d[0], 0xFF03u);                           /* 0x06AAC2 move.w #$ff03, d0 */
    if (call(m, r, 0x0006AACCu, Kk_05C3F8) < 0) return -1;          /* 0x06AAC6 jsr $5c3f8.l */
L_06AACC:
    return yield(m, r, 0x0001u, 0x0006AAD4u);                       /* 0x06AACC..0x06AAD0 move.w #$1, -(a7) ; jsr $a86.w */
L_06AAD4:
    r->a[7] += 2u;                                                  /* 0x06AAD4 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x06AAD6 move.w #$3, d0 */
    if (call(m, r, 0x0006AAE0u, Kk_05C3F8) < 0) return -1;          /* 0x06AADA jsr $5c3f8.l */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_06AACC;             /* 0x06AAE0..0x06AAE2 tst.w d0 ; bpl.b $6aacc */
    if (call(m, r, 0x0006AAEAu, Kk_05C712) < 0) return -1;          /* 0x06AAE4 jsr $5c712.l */
    if (call(m, r, 0x0006AAF0u, Kk_05FD72) < 0) return -1;          /* 0x06AAEA jsr $5fd72.l */
    wr32(m, a5 - 0x7EBCu, 0x00000000u);                             /* 0x06AAF0 move.l #$0, -$7ebc(a5) */
    wr32(m, a5 - 0x7EB4u, 0x00000000u);                             /* 0x06AAF8 move.l #$0, -$7eb4(a5) */
    wr8(m, a5 + 0x6A63u, 0x00u);                                    /* 0x06AB00 move.b #$0, $6a63(a5) */
    return yield(m, r, 0x0008u, 0x0006AB0Eu);                       /* 0x06AB06..0x06AB0A move.w #$8, -(a7) ; jsr $a86.w */
L_06AB0E:
    r->a[7] += 2u;                                                  /* 0x06AB0E addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x06AB10 rts */
}
