/* ROM 0x0337C8: reload task SP from A2+0x122; if D7 bits 26/31/29 are set, clear A2+0x58 and yield via 0x02A8A2 (jsr $A86); else branch to 0x03608A (D6 bit 12) or 0x033BAE (D6 bit 26 and A3+0x1A!=0), otherwise call Kk_033896 and dispatch via jump table 0x03381A[A2+0x138]. */
#include "kk_auto.h"

int Kk_0337C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t d0w;
    uint32_t target;

    switch (r->pc) {
    case 0x03380Cu: goto L_03380C;
    case 0x033806u: goto L_033806;
    case 0x0337EEu: goto L_0337EE;
    case 0x0337E0u: goto L_0337E0;
    case 0x000337C8u:
        goto L_0337C8;
    case 0x000337EAu:
        goto L_0337C8;                                             /* 0x0337EA bra.w $337c8 */
    default:
        return -1;
    }

L_0337C8:
    r->a[7] = rd32(m, a2 + 0x122u);                                /* 0x0337C8 movea.l $122(a2),a7 */
    if ((d7 & ((1u << 26) | (1u << 31) | (1u << 29))) != 0u) {     /* 0x0337CC..0x0337DE btst #26/#31/#29,d7 ; bne $337e0 */
L_0337E0:
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x0337E0 clr.w $58(a2) */
        push_long(m, r, 0x000337EAu);                              /* 0x0337E4 jsr $2a8a2.l */
        push_word(m, r, 1u);                                       /* 0x02A8A2 move.w #$1,-(a7) */
        push_long(m, r, 0x0002A8AAu);                              /* 0x02A8A6 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

L_0337EE:
    if ((d6 & (1u << 12)) != 0u) {                                 /* 0x0337EE..0x0337F2 btst #$c,d6 ; bne.w $3608a */
        r->pc = 0x0003608Au;
        return 0;
    }

    if ((d6 & (1u << 26)) != 0u) {                                 /* 0x0337F6..0x0337FA btst #$1a,d6 ; beq.w $33806 */
        if (rd16(m, a3 + 0x1Au) != 0u) {                           /* 0x0337FE..0x033802 tst.w $1a(a3) ; bne.w $33bae */
            r->pc = 0x00033BAEu;
            return 0;
        }
    }

L_033806:
    push_long(m, r, 0x0003380Cu);                                  /* 0x033806 jsr $33896.l */
    if (Kk_033896(m, r) < 0) {
        return -1;
    }
L_03380C:
    d0w = (uint16_t)(rd16(m, a2 + 0x138u) * 4u);                   /* 0x03380C..0x033812 move.w $138(a2),d0 ; add.w d0,d0 ; add.w d0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    target = rd32(m, 0x0003381Au + (uint32_t)(int32_t)(int16_t)d0w); /* 0x033814 movea.l $3381a(pc,d0.w),a0 */
    r->a[0] = target;
    r->pc = target;                                                /* 0x033818 jmp (a0) */
    return 0;
}
