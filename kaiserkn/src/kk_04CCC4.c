/* ROM 0x04CCC4: queue the four palette sets of stage A5+0x45AC (table 0x04CBDC; 0x04CCBC when bit 0 of A5+0x13A5 is clear), a task body: 0x04CD1A yields */
/* DATA 0x04CCBC-0x04CCC3: 4 self-relative word offsets, read through lea $4ccbc(pc),a2 at 0x04CCD0 */
#include "kk_auto.h"

int Kk_04CCC4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004CCC4u: goto L_04CCC4;
    case 0x0004CCF0u: goto L_04CCF0;
    case 0x0004CCFCu: goto L_04CCFC;
    case 0x0004CD08u: goto L_04CD08;
    case 0x0004CD14u: goto L_04CD14;
    default: return -1;
    }

L_04CCC4:
    push_long(m, r, r->a[3]);                                          /* 0x04CCC4 movem.l d2-d3/a2-a3, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    if ((rd8(m, a5 + 0x13A5u) & 0x1u) != 0u) goto L_04CCDA;            /* 0x04CCC8..0x04CCCE btst.b #$0, $13a5(a5) ; bne.b $4ccda */
    r->a[2] = 0x0004CCBCu;                                             /* 0x04CCD0 lea.l $4ccbc(pc), a2 */
    goto L_04CCE4;                                                     /* 0x04CCD4 bra.b $4cce4 */
L_04CCDA:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x45ACu));                /* 0x04CCDA move.w $45ac(a5), d0 */
    r->a[2] = 0x0004CBDCu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u;  /* 0x04CCDE lea.l $fefc(a16, d0.w * 8), a2 */
L_04CCE4:
    r->d[2] = 0xFFFFFFFFu;                                             /* 0x04CCE4 moveq #$ff, d2 */
    r->a[3] = r->a[2];                                                 /* 0x04CCE6 movea.l a2, a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]);           /* 0x04CCE8 adda.w (a3), a3 */
    r->d[0] = set_word(r->d[0], 0x0E00u);                              /* 0x04CCEA move.w #$e00, d0 */
    push_long(m, r, 0x0004CCF0u);                                      /* 0x04CCEE bsr.b $4cd1a */
    r->pc = 0x0004CD1Au;
    if (Kk_04CD1A(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    r->a[7] += 4u;                                                     /* its rts (Kk_04CD1A stops at 0x04CD58) */
L_04CCF0:
    r->a[3] = r->a[2] + 0x2u;                                          /* 0x04CCF0 lea.l $2(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]);           /* 0x04CCF4 adda.w (a3), a3 */
    r->d[0] = set_word(r->d[0], 0x1200u);                              /* 0x04CCF6 move.w #$1200, d0 */
    push_long(m, r, 0x0004CCFCu);                                      /* 0x04CCFA bsr.b $4cd1a */
    r->pc = 0x0004CD1Au;
    if (Kk_04CD1A(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    r->a[7] += 4u;                                                     /* its rts (Kk_04CD1A stops at 0x04CD58) */
L_04CCFC:
    r->a[3] = r->a[2] + 0x4u;                                          /* 0x04CCFC lea.l $4(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]);           /* 0x04CD00 adda.w (a3), a3 */
    r->d[0] = set_word(r->d[0], 0x1B00u);                              /* 0x04CD02 move.w #$1b00, d0 */
    push_long(m, r, 0x0004CD08u);                                      /* 0x04CD06 bsr.b $4cd1a */
    r->pc = 0x0004CD1Au;
    if (Kk_04CD1A(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    r->a[7] += 4u;                                                     /* its rts (Kk_04CD1A stops at 0x04CD58) */
L_04CD08:
    r->a[3] = r->a[2] + 0x6u;                                          /* 0x04CD08 lea.l $6(a2), a3 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]);           /* 0x04CD0C adda.w (a3), a3 */
    r->d[0] = set_word(r->d[0], 0x1F00u);                              /* 0x04CD0E move.w #$1f00, d0 */
    push_long(m, r, 0x0004CD14u);                                      /* 0x04CD12 bsr.b $4cd1a */
    r->pc = 0x0004CD1Au;
    if (Kk_04CD1A(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
    r->a[7] += 4u;                                                     /* its rts (Kk_04CD1A stops at 0x04CD58) */
L_04CD14:
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x04CD14 movem.l (a7)+, d2-d3/a2-a3 */
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04CD18 rts  */
    return 0;
}

