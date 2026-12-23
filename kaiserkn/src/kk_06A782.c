/* ROM 0x06A782: play the list at A0 (10-byte records: source, size, colour base; ends with a zero word, then starts again) for 41 frames,
 * one fade queued per frame, with bit 5 of A5+0x67C2 set; waits for the last fade. */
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

int Kk_06A782(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06A7C8u: goto L_06A7C8;
    case 0x0028A0u: goto L_0028A0;
    case 0x06A7B6u: goto L_06A7B6;
    default: goto L_06A782;
    }

L_06A782:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u));  /* 0x06A782 bset.b #$5, $67c2(a5) */
    r->a[1] = r->a[0];                                              /* 0x06A788 movea.l a0, a1 */
    r->a[2] = r->a[1];                                              /* 0x06A78A movea.l a1, a2 */
    r->d[1] = set_word(r->d[1], 0x0028u);                           /* 0x06A78C move.w #$28, d1 */
L_06A790:
    push_long(m, r, r->a[2]);                                       /* 0x06A790 movem.l d1/a1-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[1]);
    r->a[0] = rd32(m, r->a[2]); r->a[2] += 4u;                      /* 0x06A794 movea.l (a2)+, a0 */
    r->d[1] = rd32(m, r->a[2]); r->a[2] += 4u;                      /* 0x06A796 move.l (a2)+, d1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2])); r->a[2] += 2u;   /* 0x06A798 move.w (a2)+, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06A79A swap d0 */
    r->d[0] = set_word(r->d[0], 0x001Fu);                           /* 0x06A79C move.w #$1f, d0 */
    if (call(m, r, 0x0006A7A6u, Kk_0028AA) < 0) return -1;          /* 0x06A7A0 jsr $28aa.l */
    pop_long(m, r, &r->d[1]);                                       /* 0x06A7A6 movem.l (a7)+, d1/a1-a2 */
    pop_long(m, r, &r->a[1]);
    pop_long(m, r, &r->a[2]);
    r->a[2] += 10u;                                                 /* 0x06A7AA adda.w #$a, a2 */
    return yield(m, r, 0x0001u, 0x0006A7B6u);                       /* 0x06A7AE..0x06A7B2 move.w #$1, -(a7) ; jsr $a86.w */
L_06A7B6:
    r->a[7] += 2u;                                                  /* 0x06A7B6 addq.l #$2, a7 */
    if (rd16(m, r->a[2]) != 0u) goto L_06A7BE;                      /* 0x06A7B8..0x06A7BA tst.w (a2) ; bne.b $6a7be */
    r->a[2] = r->a[1];                                              /* 0x06A7BC movea.l a1, a2 */
L_06A7BE:
    if (dbra(&r->d[1])) goto L_06A790;                              /* 0x06A7BE dbra d1, $6a790 */
    push_long(m, r, 0x0006A7C8u);                                   /* 0x06A7C2 jsr $28a2.l */
L_0028A2:
    if (rd16(m, a5 - 0x048Eu) != 0u) return yield(m, r, 0x0001u, 0x000028A0u); /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898: 0x002898 move.w #$1, -(a7) ; jsr $a86.w */
    goto L_0028A8;
L_0028A0:
    r->a[7] += 2u; goto L_0028A2;                                   /* 0x0028A0 addq.l #$2, a7 */
L_0028A8:
    {
        const uint32_t ra = rd32(m, r->a[7]);                         /* 0x0028A8 rts */
        r->a[7] += 4u;
        if (ra != 0x0006A7C8u) { r->pc = ra; return 0; }                 /* called from another place */
    }
L_06A7C8:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06A7C8 bclr.b #$5, $67c2(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x06A7CE rts */
}
