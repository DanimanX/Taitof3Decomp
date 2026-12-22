/* ROM 0x036AF6: AI handlers 0x036AF6-0x036B3B (reached by bge 0x036B2E) */
#include "kk_auto.h"

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x036AF6u;
}

int Kk_036AF6(const f3mem_t *m, f3regs_t *r)
{
dispatch:
    switch (r->pc) {
    case 0x036B20u: goto L_036B20;
    case 0x036B3Au: goto L_036B3A;
    default: goto L_036AF6;
    }

L_036AF6:
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_036B22;          /* 0x036AF6 tst.b $1398(a5); 0x036AFA bgt.b $36b22 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_036B22;               /* 0x036AFC cmpi.w #$1, $13a6(a5); 0x036B02 beq.b $36b22 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_036B22;       /* 0x036B04 cmpi.w #$22, $60(a2); 0x036B0A bgt.b $36b22 */
    push_long(m, r, 0x036B10u);                                        /* 0x036B0C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));           /* 0x036B10 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_036B22;                        /* 0x036B14 bne.b $36b22 */
    r->d[0] = set_word(r->d[0], 0x43u);                                /* 0x036B16 move.w #$43, d0 */
    push_long(m, r, 0x036B20u);                                        /* 0x036B1A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036B20:
    r->pc = r->a[4];                                                   /* 0x036B20 jmp (a4) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
L_036B22:
    push_long(m, r, 0x036B26u);                                        /* 0x036B22 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x036B26 andi.w #$7, d0 */
    if ((int16_t)r->d[0] >= 5) goto L_036AF6;                          /* 0x036B2A cmpi.w #$5, d0; 0x036B2E bge.b $36af6 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x3Du));          /* 0x036B30 addi.w #$3d, d0 */
    push_long(m, r, 0x036B3Au);                                        /* 0x036B34 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036B3A:
    r->pc = r->a[4];                                                   /* 0x036B3A jmp (a4) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
}
