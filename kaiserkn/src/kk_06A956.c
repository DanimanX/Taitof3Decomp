/* ROM 0x06A956: six palette list tasks. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_06A956(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x06A956u: goto L_06A956;
    case 0x06A960u: goto L_06A960;
    case 0x06A964u: goto L_06A964;
    case 0x06A96Eu: goto L_06A96E;
    case 0x06A972u: goto L_06A972;
    case 0x06A97Cu: goto L_06A97C;
    case 0x06A980u: goto L_06A980;
    case 0x06A98Au: goto L_06A98A;
    case 0x06A98Eu: goto L_06A98E;
    case 0x06A998u: goto L_06A998;
    case 0x06A99Cu: goto L_06A99C;
    case 0x06A9A6u: goto L_06A9A6;
    default: return -1;
    }
L_06A956:
    r->a[0] = 0x0006A9CAu;                                       /* 0x06A956 lea.l $6a9ca.l, a0 */
    push_long(m, r, 0x0006A960u);                                /* 0x06A95C jsr $6a782(pc) */
    r->pc = 0x0006A782u;
    return Kk_06A782(m, r);
L_06A960:
    push_long(m, r, 0x0006A964u);                                /* 0x06A960 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_06A964:
    r->a[0] = 0x0006A9F4u;                                       /* 0x06A964 lea.l $6a9f4.l, a0 */
    push_long(m, r, 0x0006A96Eu);                                /* 0x06A96A jsr $6a782(pc) */
    r->pc = 0x0006A782u;
    return Kk_06A782(m, r);
L_06A96E:
    push_long(m, r, 0x0006A972u);                                /* 0x06A96E jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_06A972:
    r->a[0] = 0x0006AA1Eu;                                       /* 0x06A972 lea.l $6aa1e.l, a0 */
    push_long(m, r, 0x0006A97Cu);                                /* 0x06A978 jsr $6a782(pc) */
    r->pc = 0x0006A782u;
    return Kk_06A782(m, r);
L_06A97C:
    push_long(m, r, 0x0006A980u);                                /* 0x06A97C jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_06A980:
    r->a[0] = 0x0006AA3Eu;                                       /* 0x06A980 lea.l $6aa3e.l, a0 */
    push_long(m, r, 0x0006A98Au);                                /* 0x06A986 jsr $6a782(pc) */
    r->pc = 0x0006A782u;
    return Kk_06A782(m, r);
L_06A98A:
    push_long(m, r, 0x0006A98Eu);                                /* 0x06A98A jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_06A98E:
    r->a[0] = 0x0006AA68u;                                       /* 0x06A98E lea.l $6aa68.l, a0 */
    push_long(m, r, 0x0006A998u);                                /* 0x06A994 jsr $6a782(pc) */
    r->pc = 0x0006A782u;
    return Kk_06A782(m, r);
L_06A998:
    push_long(m, r, 0x0006A99Cu);                                /* 0x06A998 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_06A99C:
    r->a[0] = 0x0006AAA6u;                                       /* 0x06A99C lea.l $6aaa6.l, a0 */
    push_long(m, r, 0x0006A9A6u);                                /* 0x06A9A2 jsr $6a782(pc) */
    r->pc = 0x0006A782u;
    return Kk_06A782(m, r);
L_06A9A6:
    push_long(m, r, 0x0006A9AAu);                                /* 0x06A9A6 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
