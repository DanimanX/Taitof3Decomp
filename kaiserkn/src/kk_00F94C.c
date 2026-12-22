/* ROM 0x00F94C: move of the character with the table at 0x00EE64, number 0x2D: animation 0x14, starts task 0x27 at the mark of the script. */
#include "kk_auto.h"

int Kk_00F94C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00F998u: goto L_00F998;
    default: goto L_00F94C;
    }
L_00F94C:
    wr16(m, a2 + 0x5Au, 0x0014u);                                      /* 0x00F94C move.w #$14, $5a(a2) */
    push_long(m, r, 0x00F956u);                                        /* 0x00F952 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x00F956 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x00F95A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x00F95E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x00F962 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x00F966 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x00F96A move.w #$b, $10(a2) */
    wr32(m, a2 + 0xB8u, 0xF9A2u);                                      /* 0x00F970 move.l #$f9a2, $b8(a2) */
L_00F978:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_00F99A;                      /* 0x00F978..0x00F97C tst.w $5e(a2) ; bne.b $f99a */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_00F990;                  /* 0x00F97E..0x00F982 tst.b $6(a4) ; beq.b $f990 */
    push_long(m, r, a2);                                               /* 0x00F984 move.l a2, -(a7) */
    push_word(m, r, 0x0027u);                                          /* 0x00F986 move.w #$27, -(a7) */
    push_long(m, r, 0x00F98Eu);                                        /* 0x00F98A jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x00F98E addq.l #$6, a7 */
L_00F990:
    push_long(m, r, 0x00F994u);                                        /* 0x00F990 jsr $7b8a.w */
    if (Kk_007B8A(m, r) < 0) return -1;
    push_long(m, r, 0x00F998u);                                        /* 0x00F994 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_00F998:
    goto L_00F978;                                                     /* 0x00F998 bra.b $f978 */
L_00F99A:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x00F99A..0x00F99E clr.w $5e(a2) ; bra.w $ee56 */
    r->pc = 0x00EE56u; return 0;
}
