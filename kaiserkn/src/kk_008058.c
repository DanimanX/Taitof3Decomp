/* ROM 0x008058: lists of the second page of the test menu for the region word 0x1FFFFE: 1 = 0x008084, 2 = 0x008142, else 0x00824C; 0x009264 prints them (this set has the region 3, so 0x008076 is never reached) */
#include "kk_auto.h"

int Kk_008058(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x00008058u: goto L_008058;
    case 0x00008076u: goto L_008076;
    case 0x0000807Cu: goto L_00807C;
    default: return -1;
    }

L_008058:
    r->a[0] = 0x0061CCBAu;                                             /* 0x008058 lea.l $61ccba.l, a0 */
    r->a[1] = 0x00008084u;                                             /* 0x00805E lea.l $8084(pc), a1 */
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_008080;                /* 0x008062..0x00806A cmpi.w #$1, $1ffffe.l ; beq.b $8080 */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_00807C;                /* 0x00806C..0x008074 cmpi.w #$2, $1ffffe.l ; bne.b $807c */
L_008076:
    r->a[1] = 0x00008142u;                                             /* 0x008076 lea.l $8142(pc), a1 */
    goto L_008080;                                                     /* 0x00807A bra.b $8080 */
L_00807C:
    r->a[1] = 0x0000824Cu;                                             /* 0x00807C lea.l $824c(pc), a1 */
L_008080:
    { r->pc = 0x00009264u; return 0; }                                 /* 0x008080 jmp $9264(pc) */
}
