/* ROM 0x130E5C: per-frame music/sound sequencer step. It counts the A5+0x34E8
 * timer down; when it expires it reloads the (step, timer) pair of entry
 * A5+0x34EC from the two interleaved word columns at 0x130EFA/0x130EFC (entry
 * stride 4 bytes, a negative step = 0xFFFF ends the sequence), advances the
 * entry and fires sound 0x29 at the end of the sequence (entry 2). Then it
 * pushes two display-list records onto the A5+0x1D00 list: the first with the
 * per-step long from the 0x130F10 table (only while A5+0x1CF0 has slots), the
 * second a fixed 0x2292E record:
 *
 *   130E5C  subq.w #1,A5+0x34E8 ; bgt 0x130E9A
 *   130E64  d0 = w[A5+0x34EC]
 *   130E68  w[A5+0x34EA] = w[0x130EFA + d0.w*4]   (full-format PC-indexed)
 *   130E72  if negative: rts                       (sequence finished)
 *   130E76  w[A5+0x34E8] = w[0x130EFC + d0.w*4]
 *   130E80  w[A5+0x34EC] += 1 ; if == 2: jsr 0x2F3A with 0x29
 *   130E9A  d0 = w[A5+0x34EA] ; two 18-byte records onto the +0x1D00 list,
 *           the first carrying l[0x130F10 + d0.w*4]
 *   130EF8  rts
 */
#include "ea_auto.h"

int Ea_130E5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t idx;

    /* 0x130E5C subq.w #$1,$34e8(a5) ; 0x130E60 bgt.w $130e9a */
    wr16(m, a5 + 0x34E8u, (uint16_t)(rd16(m, a5 + 0x34E8u) - 1u));
    if ((int16_t)rd16(m, a5 + 0x34E8u) > 0)
        goto L4E9A;

    /* 0x130E64 move.w $34ec(a5),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34ECu));
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];

    /* 0x130E68 move.w (0x90,PC,D0.w*4),$34ea(a5) — full-format indexed EA,
     * base = extension word 0x130E6A + 0x90 = 0x130EFA */
    wr16(m, a5 + 0x34EAu, rd16(m, 0x130EFAu + idx * 4u)); /* memory to memory: D0 keeps the index */
    /* 0x130E70 nop ; 0x130E72 bmi.w $130ef8 */
    if ((int16_t)rd16(m, a5 + 0x34EAu) < 0) {
        r->a[7] += 4u;                              /* 0x130EF8 rts */
        return 0;
    }

    /* 0x130E76 move.w (0x84,PC,D0.w*4),$34e8(a5) — base 0x130E78 + 0x84 */
    wr16(m, a5 + 0x34E8u, rd16(m, 0x130EFCu + idx * 4u));
    /* 0x130E7E nop */

    /* 0x130E80 addq.w #$1,$34ec(a5) ; 0x130E84 cmpi.w #$2,$34ec(a5) ;
     * 0x130E8A bne.w $130e9a */
    wr16(m, a5 + 0x34ECu, (uint16_t)(rd16(m, a5 + 0x34ECu) + 1u));
    if (rd16(m, a5 + 0x34ECu) == 2u) {
        /* 0x130E8E move.w #$29,-(a7) ; 0x130E92 jsr $2f3a.l ; 0x130E98 addq */
        push_word(m, r, 0x0029u);
        push_long(m, r, 0x00130E98u);
        (void)Ea_002F3A(m, r);                      /* the verified sound request */
        r->a[7] += 2u;
    }

L4E9A:
    /* 0x130E9A move.w $34ea(a5),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34EAu));

    /* 0x130E9E tst.w $1cf0(a5) ; 0x130EA2 beq.b $130ecc */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        /* 0x130EA4 movea.l $1d00(a5),a0 ; 7 word pushes + the table long */
        r->a[0] = rd32(m, a5 + 0x1D00u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0x0102u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0x0040u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0x0078u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0u);
        r->a[0] -= 2u; wr16(m, r->a[0], 0u);
        /* 0x130EBC move.l (0x52,PC,D0.w*4),-(a0) — base 0x130EBE + 0x52 */
        r->a[0] -= 4u;
        wr32(m, r->a[0],
             rd32(m, 0x130F10u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u));
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 0x130EC4 */
        wr32(m, a5 + 0x1D00u, r->a[0]);                                /* 0x130EC8 */
    }

    /* 0x130ECC tst.w $1cf0(a5) ; 0x130ED0 beq.b $130ef8 */
    if (rd16(m, a5 + 0x1CF0u) == 0u) {
        r->a[7] += 4u;                              /* 0x130EF8 rts */
        return 0;
    }

    /* 0x130ED2 movea.l $1d00(a5),a0 — the fixed 0x2292E record */
    r->a[0] = rd32(m, a5 + 0x1D00u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x0102u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x0020u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x0088u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0u);
    r->a[0] -= 4u; wr32(m, r->a[0], 0x0002292Eu);
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));     /* 0x130EF0 */
    wr32(m, a5 + 0x1D00u, r->a[0]);                                    /* 0x130EF4 */
    r->a[7] += 4u;                                  /* 0x130EF8 rts */
    return 0;
}
