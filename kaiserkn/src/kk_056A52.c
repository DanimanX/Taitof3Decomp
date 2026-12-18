/* ROM 0x056A52: queue palette upload (0x1800001F) from 0x051B36 (+0x40 if A1+0xF0 != 0) when A1+0x56 == 5. */
#include "kk_auto.h"

int Kk_056A52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    int i;
    int rc;

    r->a[7] -= 52u;                                                /* 0x056A52 movem.l d0-d7/a0-a4,-(a7) */
    sp = r->a[7];
    for (i = 0; i < 8; i++) {
        wr32(m, sp + (uint32_t)(i * 4), r->d[i]);
    }
    for (i = 0; i < 5; i++) {
        wr32(m, sp + 32u + (uint32_t)(i * 4), r->a[i]);
    }

    if (rd16(m, r->a[1] + 0x56u) == 5u) {                          /* 0x056A56..0x056A5C cmpi.w #$5,$56(a1) ; bne.w $56a82 */
        r->a[0] = 0x00051B36u;                                     /* 0x056A60 lea.l $51b36(pc),a0 */
        if (rd16(m, r->a[1] + 0xF0u) != 0u) {                      /* 0x056A64..0x056A68 tst.w $f0(a1) ; beq.w $56a70 */
            r->a[0] += 0x40u;                                      /* 0x056A6C adda.w #$40,a0 */
        }
        r->d[0] = 0x1800001Fu;                                     /* 0x056A70 move.l #$1800001f,d0 */
        push_long(m, r, 0x00056A7Cu);                              /* 0x056A76 jsr $27fa.l */
        rc = Kk_0027FA(m, r);
        if (rc < 0) {
            return rc;
        }
    }

    sp = r->a[7];                                                  /* 0x056A7C / 0x056A82 movem.l (a7)+,d0-d7/a0-a4 */
    for (i = 0; i < 8; i++) {
        r->d[i] = rd32(m, sp + (uint32_t)(i * 4));
    }
    for (i = 0; i < 5; i++) {
        r->a[i] = rd32(m, sp + 32u + (uint32_t)(i * 4));
    }
    r->a[7] = sp + 52u + 4u;                                       /* 0x056A80 / 0x056A86 rts */
    return 0;
}
