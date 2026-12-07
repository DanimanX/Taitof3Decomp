/* ROM 0x16ABEE: stage a spawn record at A5-0x60C6 (x = 0), A5-0x60C4 (y = 0)
 * and A5-0x60C2 (id = 0x179), create the object with 0x00393C (which reads the
 * type from A5-0x60C0) and, when one was created, run the type-0x179
 * initialiser 0x16AC14 on it and tag it with +0x5C = 2.
 *
 *   16ABEE  move.w #$0,-$60c6(a5) ; move.w #$0,-$60c4(a5)
 *   16ABFA  move.w #$179,-$60c2(a5)
 *   16AC00  jsr $393c.l
 *   16AC06  tst.l d0 ; beq.b 16ac12
 *   16AC0A  movea.l d0,a0 ; move.w #$2,$5c(a0)
 *   16AC12  rts */
#include "ea_auto.h"

/* 0x16AC14: type 0x179 initialiser - point the script field +0x1C at 0x16AC58
 * and run the shared object-init tail at 0x3A4A (four step handlers, work area
 * A4+0x34 in +0x20, A6 and +0 re-armed at 0x3A7A). The 0x3A4A rts returns to
 * 0x0039B2 inside 0x393C, so this is not a call: it uses no stack. */
static void s_init_179(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    wr32(m, obj + 0x001Cu, 0x0016AC58u);          /* 0x16AC14 */
    wr32(m, obj + 0x000Cu, 0x00003A9Au);          /* 0x003A4A jmp $3a4a.w */
    wr32(m, obj + 0x0010u, 0x00003AA0u);          /* 0x003A52 */
    wr32(m, obj + 0x0014u, 0x00003AA6u);          /* 0x003A5A */
    wr32(m, obj + 0x0018u, 0x00003AACu);          /* 0x003A62 */
    wr32(m, obj + 0x0020u, obj + 0x0034u);        /* 0x003A6A / 0x003A6E */
    r->a[6] = 0x00003A7Au;                        /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, obj + 0x0000u, r->a[6]);              /* 0x003A76 move.l a6,(a4) */
}

int Ea_16ABEE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0;

    wr16(m, a5 - 0x60C6u, 0x0000u);                 /* 0x16ABEE */
    wr16(m, a5 - 0x60C4u, 0x0000u);                 /* 0x16ABF4 */
    wr16(m, a5 - 0x60C2u, 0x0179u);                 /* 0x16ABFA */
    push_long(m, r, 0x16AC06u);                     /* 0x16AC00 jsr $393c.l */
    if (Ea_00393C(m, r) != 0) return -1;

    d0 = r->d[0];                                   /* 0x16AC06 tst.l d0 */
    if (d0 == 0u)                                   /* 0x16AC08 beq.b 16ac12 */
        goto L_16AC12;
    s_init_179(m, r, d0);                           /* 0x0039B0 jsr (a1) -> 0x16AC14 */
    r->a[0] = d0;                                   /* 0x16AC0A movea.l d0,a0 */
    wr16(m, r->a[0] + 0x005Cu, 0x0002u);            /* 0x16AC0C move.w #$2,$5c(a0) */

L_16AC12:
    r->a[7] += 4u;                                  /* 0x16AC12 rts */
    return 0;
}
