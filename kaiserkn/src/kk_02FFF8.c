/* ROM 0x02FFF8: AI spacing check (mid-function entry at bne.b $2ff90 after 0x02FFF4 tst.w $1a(a3)): check D2 range [0xAC, 0xD0] (or call Kk_02AC2E if D2 > 0xD0 unsigned), roll PRNG (0x001FFA), and exit to 0x02FDDE when negative. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FFF8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x03000Cu: goto L_03000C;
    case 0x030024u: goto L_030024;
    case 0x03005Au: goto L_03005A;
    case 0x030070u: goto L_030070;
    case 0x030074u: goto L_030074;          /* entered by a branch from another fragment */
    case 0x030086u: goto L_030086;
    case 0x03009Eu: goto L_03009E;
    case 0x02FFF4u:                         /* the real start of the block: the compare just before 0x02FFF8 */
        r->sr = (uint16_t)((r->sr & ~0xFu) | (rd16(m, r->a[3] + 0x1Au) == 0u ? 4u : 0u)
                           | ((rd16(m, r->a[3] + 0x1Au) & 0x8000u) ? 8u : 0u));   /* 0x02FFF4 tst.w $1a(a3) */
        break;
    default: break;
    }
    if ((r->sr & 4u) == 0u) { r->pc = 0x02FF90u; return 0; }         /* 0x02FFF8 bne.b $2ff90 */
    if ((uint16_t)r->d[2] >= 0xACu) goto L_030012;                   /* 0x02FFFA cmpi.w #$ac, d2 ; 0x02FFFE bcc.b $30012 */
    r->d[0] = 0x12000ACu;                                            /* 0x030000 move.l #$12000ac, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x03000Cu);                           /* 0x030006 jsr $2ac20.l */
L_03000C:
    if (r->d[0] == 0u) { r->pc = 0x02FDDEu; return 0; }              /* 0x03000C beq.w $2fdde */
    goto L_030028;                                                   /* 0x030010 bra.b $30028 */
L_030012:
    if ((uint16_t)r->d[2] <= 0xD0u) goto L_030028;                   /* 0x030012 cmpi.w #$d0, d2 ; 0x030016 bls.b $30028 */
    r->d[0] = 0x12000D0u;                                            /* 0x030018 move.l #$12000d0, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x030024u);                           /* 0x03001E jsr $2ac2e.l */
L_030024:
    if (r->d[0] == 0u) { r->pc = 0x02FDDEu; return 0; }              /* 0x030024 beq.w $2fdde */
L_030028:
    CALL(Kk_001FFA, 0x001FFAu, 0x03002Cu);                           /* 0x030028 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02FDDEu; return 0; }       /* 0x03002C bmi.w $2fdde */
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_03005E;        /* 0x030030 tst.b $1398(a5) ; 0x030034 bgt.b $3005e */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_03005E;             /* 0x030036 cmpi.w #$1, $13a6(a5) ; 0x03003C beq.b $3005e */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_03005E;     /* 0x03003E cmpi.w #$22, $60(a2) ; 0x030044 bgt.b $3005e */
    CALL(Kk_001FFA, 0x001FFAu, 0x03004Au);                           /* 0x030046 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x03004A andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_03005E;                      /* 0x03004E bne.b $3005e */
    r->d[0] = set_word(r->d[0], 0x3Au);                              /* 0x030050 move.w #$3a, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x03005Au);                           /* 0x030054 jsr $2a96a.l */
L_03005A:
    r->pc = 0x02FDDEu; return 0;                                     /* 0x03005A bra.w $2fdde */
L_03005E:
    CALL(Kk_001FFA, 0x001FFAu, 0x030062u);                           /* 0x03005E jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x030062 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x38u));        /* 0x030066 addi.w #$38, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x030070u);                           /* 0x03006A jsr $2a96a.l */
L_030070:
    r->pc = 0x02FDDEu; return 0;                                     /* 0x030070 bra.w $2fdde */
L_030074:
    if ((uint16_t)r->d[2] >= 0x74u) goto L_03008C;                   /* 0x030074 cmpi.w #$74, d2 ; 0x030078 bcc.b $3008c */
    r->d[0] = 0x1200074u;                                            /* 0x03007A move.l #$1200074, d0 */
    CALL(Kk_02AC20, 0x02AC20u, 0x030086u);                           /* 0x030080 jsr $2ac20.l */
L_030086:
    if (r->d[0] == 0u) { r->pc = 0x02FDDEu; return 0; }              /* 0x030086 beq.w $2fdde */
    r->pc = 0x0300A2u; return 0;                                     /* 0x03008A bra.b $300a2 */
L_03008C:
    if ((uint16_t)r->d[2] <= 0xCCu) { r->pc = 0x0300A2u; return 0; } /* 0x03008C cmpi.w #$cc, d2 ; 0x030090 bls.b $300a2 */
    r->d[0] = 0x12000CCu;                                            /* 0x030092 move.l #$12000cc, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x03009Eu);                           /* 0x030098 jsr $2ac2e.l */
L_03009E:
    if (r->d[0] == 0u) { r->pc = 0x02FDDEu; return 0; }              /* 0x03009E beq.w $2fdde */
    r->pc = 0x0300A2u; return 0;
}
